#include "effects.h"

#include <algorithm>
#include <cctype>
#include <cmath>

#include "noise.h"
#include "solar.h"

namespace fx {

using color::Chan;
using color::Led;

namespace {

constexpr float kTau = 6.2831853f;

float clamp01(float v) { return std::clamp(v, 0.0f, 1.0f); }
float lerpf(float a, float b, float t) { return a + (b - a) * t; }
float smooth(float t) {
  t = clamp01(t);
  return t * t * (3 - 2 * t);
}
// First-order low-pass step toward target with time constant tau (seconds).
float approach(float cur, float target, float dt, float tau) { return cur + (target - cur) * (1 - std::exp(-dt / tau)); }

constexpr const char* kNames[kCount] = {"Solid", "Sun",      "Sunrise", "Sunset", "Fire",  "Candle",
                                        "Breathe", "Spectrum", "Aurora",  "Ocean",  "Storm", "Prism"};

// Civil date from days since 1970-01-01 (H. Hinnant).
void civil(long z, int& y, int& m, int& d) {
  z += 719468;
  const long era = (z >= 0 ? z : z - 146096) / 146097;
  const unsigned doe = (unsigned)(z - era * 146097);
  const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const unsigned mp = (5 * doy + 2) / 153;
  d = (int)(doy - (153 * mp + 2) / 5 + 1);
  m = (int)(mp < 10 ? mp + 3 : mp - 9);
  y = (int)(yoe + era * 400 + (m <= 2));
}

// Moonlight for the Sun effect's night level: a dim, cool blue.
constexpr color::Xy kMoon{0.240f, 0.235f};

// ---------------------------------------------------------------------------------------------
class Solid : public Effect {
 public:
  Chan render(const Clock&, const Params& p, Info&) override { return p.color; }
};

// ---------------------------------------------------------------------------------------------
class Sun : public Effect {
 public:
  void start(uint32_t seed) override { seed_ = seed; }
  Chan render(const Clock& c, const Params& p, Info& info) override {
    if (!c.valid) {  // no wall clock yet: a steady, dim warm glow
      return color::scaled(color::mixKelvin(2700), 0.25f);
    }
    const float drift = std::clamp((noise::fbm(c.utc / 300.0, seed_) - 0.5f) * 3.2f, -1.0f, 1.0f);
    return light(c.utc, p, &info, drift);
  }

  static Chan light(double utc, const Params& p, Info* info, float drift) {
    const solar::Pos pos = solar::position(utc, p.lat, p.lon);
    const bool morning = pos.hourAngle < 0;
    const sky::Event ev = sky::drawEvent(solar::solarDayNumber(utc, p.lon), morning, monthOf(utc, p.lon));
    sky::Out o = sky::light(pos.elevation, morning, ev, drift);
    if (info) {
      info->elevation = (float)pos.elevation;
      info->morning = morning;
      info->event = ev;
    }
    if (p.nightLevel > 0 && o.level < p.nightLevel) {
      // Fade from twilight into moonlight rather than switching.
      const float t = 1 - o.level / p.nightLevel;
      o.xy = {lerpf(o.xy.x, kMoon.x, t), lerpf(o.xy.y, kMoon.y, t)};
      o.level = p.nightLevel;
    }
    return sky::toDuty(o);
  }

 private:
  uint32_t seed_ = 1;
};

// ---------------------------------------------------------------------------------------------
// A sunrise (or sunset) played over 'durationMin', independent of the real sun: a wake-up light
// and a wind-down light. Each run draws its own sky, always at least moderately vivid.
class Ramp : public Effect {
 public:
  explicit Ramp(bool rise) : rise_(rise) {}
  void start(uint32_t seed) override {
    noise::Rng r(seed);
    r.next();
    ev_.vividness = r.range(0.45f, 1.0f);
    ev_.flavour = r.uniform() * (rise_ ? 0.6f : 1.0f);
    ev_.fog = 0;
    seed_ = seed;
  }
  Chan render(const Clock& c, const Params& p, Info& info) override {
    const float dur = std::max(1.0f, p.durationMin) * 60.0f;
    const float u = clamp01((float)(c.t / dur));
    info.progress = u;
    // Elevation path: sunrise -14° -> +14°; sunset +12° -> -20° (fully dark), then stays dark.
    const float e = rise_ ? lerpf(-14.0f, 14.0f, u) : lerpf(12.0f, -20.0f, u);
    info.elevation = e;
    info.morning = rise_;
    info.event = ev_;
    info.finished = !rise_ && u >= 1;
    if (info.finished) return {};
    const float drift = std::clamp((noise::fbm(c.t / 25.0, seed_) - 0.5f) * 3.0f, -1.0f, 1.0f);
    sky::Out o = sky::light(e, rise_, ev_, drift);
    // Compress the dynamic range a little so the first minutes aren't invisible.
    o.level = std::pow(o.level, 0.8f);
    return sky::toDuty(o);
  }

 private:
  bool rise_;
  sky::Event ev_;
  uint32_t seed_ = 1;
};

// ---------------------------------------------------------------------------------------------
// Fire: three "flames" with Fire2012-style heat (random cooling, random sparks), low-passed.
// Each colour channel follows a different flame, so the colours move around in the crystal:
// deep red is the bed of embers, amber the body of the flames, lime the hottest tips.
class Fire : public Effect {
 public:
  void start(uint32_t seed) override {
    rng_ = noise::Rng(seed);
    for (auto& f : flames_) f = {0.5f, 0.5f};
  }
  Chan render(const Clock& c, const Params& p, Info&) override {
    const float k = 0.5f + 1.5f * p.speed;              // flicker rate
    const float spark = (3.0f + 9.0f * p.intensity) * k;  // sparks per second per flame
    const float dt = std::min(c.dt, 0.1f);
    for (auto& f : flames_) {
      f.heat -= dt * 1.6f * k * rng_.range(0.4f, 1.6f);
      if (rng_.chance(dt * spark)) f.heat += rng_.range(0.2f, 0.55f);
      f.heat = clamp01(f.heat);
      f.shown = approach(f.shown, f.heat, dt, 0.045f / k);
    }
    const float gust = noise::fbm(c.t * 0.35 * k, 77);  // slow wind
    const float base = 0.25f + 0.25f * p.intensity;
    const float h0 = flames_[0].shown, h1 = flames_[1].shown, h2 = flames_[2].shown;
    const float bed = clamp01(base + 0.45f * (0.6f * (h0 + h1 + h2) / 3 + 0.4f * gust));
    Chan o{};
    o[Led::Red] = clamp01(0.35f + 0.65f * bed);
    o[Led::Amber] = 0.85f * std::pow(clamp01((h1 * 0.8f + gust * 0.3f) * (0.8f + 0.5f * p.intensity)), 1.4f);
    o[Led::Lime] = 0.30f * std::pow(clamp01((h2 - 0.45f) * 2.0f), 1.5f) * (0.5f + p.intensity);
    o[Led::Amber] += 0.25f * std::pow(h0, 2.0f);
    // A rare whisper of blue at the base of a hot flame.
    o[Led::RoyalBlue] = 0.04f * p.intensity * std::pow(clamp01((h0 + h2) - 1.1f), 1.0f);
    for (float& v : o) v = clamp01(v);
    return o;
  }

 private:
  struct Flame {
    float heat, shown;
  };
  Flame flames_[3]{};
  noise::Rng rng_{1};
};

// ---------------------------------------------------------------------------------------------
// Candle: one gentle flame. Picks a new target brightness every so often, with the occasional
// draught that makes it dip.
class Candle : public Effect {
 public:
  void start(uint32_t seed) override { rng_ = noise::Rng(seed); }
  Chan render(const Clock& c, const Params& p, Info&) override {
    const float dt = std::min(c.dt, 0.1f);
    const float k = 0.4f + 1.2f * p.speed;
    next_ -= dt * k;
    if (next_ <= 0) {
      next_ = rng_.range(0.05f, 0.35f);
      target_ = rng_.range(0.72f, 1.0f);
      if (rng_.chance(0.04f + 0.12f * p.intensity)) target_ = rng_.range(0.35f, 0.6f);  // draught
    }
    level_ = approach(level_, target_, dt, 0.09f / k);
    const float kel = 1750 + 350 * level_;
    return color::scaled(color::mixKelvin(kel), level_);
  }

 private:
  noise::Rng rng_{1};
  float level_ = 0.9f, target_ = 0.9f, next_ = 0;
};

// ---------------------------------------------------------------------------------------------
class Breathe : public Effect {
 public:
  Chan render(const Clock& c, const Params& p, Info&) override {
    const float period = lerpf(14.0f, 2.5f, p.speed);
    phase_ += c.dt / period;
    phase_ -= std::floor(phase_);
    const float s = (1 - std::cos(kTau * phase_)) / 2;
    const float floor = 0.12f * (1 - p.intensity);
    return color::scaled(p.color, floor + (1 - floor) * s * s);
  }

 private:
  float phase_ = 0;
};

// ---------------------------------------------------------------------------------------------
// Spectrum: walk the hue all the way around the LEDs' gamut (far beyond sRGB).
class Spectrum : public Effect {
 public:
  Chan render(const Clock& c, const Params& p, Info&) override {
    const float period = lerpf(240.0f, 6.0f, p.speed);
    phase_ += c.dt / period;
    phase_ -= std::floor(phase_);
    const float th = kTau * phase_;
    const color::Xy dir{color::kD65.x + 0.1f * std::cos(th), color::kD65.y + 0.1f * std::sin(th)};
    return color::mixHueSat(dir, 0.55f + 0.45f * p.intensity);
  }

 private:
  float phase_ = 0;
};

// ---------------------------------------------------------------------------------------------
// Aurora: a deep blue night sky with slowly folding green curtains, cyan glints and the
// occasional red upper fringe.
class Aurora : public Effect {
 public:
  void start(uint32_t seed) override { seed_ = seed; }
  Chan render(const Clock& c, const Params& p, Info&) override {
    const double s = c.t * lerpf(0.03f, 0.5f, p.speed);
    const float con = 0.6f + 0.8f * p.intensity;
    auto n = [&](double f, uint32_t k) { return noise::fbm(s * f, seed_ + k); };
    const float curtain = clamp01((n(1.0, 1) - 0.25f) * 1.6f * con);
    Chan o{};
    o[Led::Green] = 0.08f + 0.92f * curtain * curtain;
    o[Led::Cyan] = 0.45f * std::pow(clamp01((n(1.3, 2) - 0.35f) * 2.0f * con), 2.0f);
    o[Led::Lime] = 0.10f * std::pow(curtain, 3.0f);
    o[Led::RoyalBlue] = 0.30f + 0.25f * n(0.4, 3);
    o[Led::Blue] = 0.10f * n(0.6, 4);
    o[Led::Red] = 0.7f * std::pow(clamp01((n(0.7, 5) - 0.55f) * 2.5f * con), 1.5f);
    for (float& v : o) v = clamp01(v);
    return o;
  }

 private:
  uint32_t seed_ = 1;
};

// ---------------------------------------------------------------------------------------------
// Ocean: light through moving water.
class Ocean : public Effect {
 public:
  void start(uint32_t seed) override { seed_ = seed; }
  Chan render(const Clock& c, const Params& p, Info&) override {
    const double s = c.t * lerpf(0.05f, 0.8f, p.speed);
    const float con = 0.5f + p.intensity;
    auto n = [&](double f, uint32_t k) { return noise::fbm(s * f, seed_ + k); };
    const float swell = n(0.5, 1);
    const float caustic = std::pow(clamp01((n(2.2, 2) - 0.45f) * 2.2f * con), 2.0f);
    Chan o{};
    o[Led::Blue] = 0.45f + 0.45f * swell;
    o[Led::RoyalBlue] = 0.55f + 0.3f * n(0.7, 3);
    o[Led::Cyan] = 0.15f + 0.55f * caustic + 0.2f * swell;
    o[Led::Green] = 0.08f * caustic + 0.06f * n(0.3, 4);
    for (float& v : o) v = clamp01(v);
    return o;
  }

 private:
  uint32_t seed_ = 1;
};

// ---------------------------------------------------------------------------------------------
// Storm: brooding blue-grey cloud, and lightning in bursts of 1-4 flickering strokes.
class Storm : public Effect {
 public:
  void start(uint32_t seed) override {
    rng_ = noise::Rng(seed);
    seed_ = seed;
    wait_ = rng_.range(1.0f, 4.0f);
  }
  Chan render(const Clock& c, const Params& p, Info&) override {
    const float dt = std::min(c.dt, 0.1f);
    const float cloud = noise::fbm(c.t * 0.15, seed_);
    Chan o{};
    o[Led::RoyalBlue] = 0.20f + 0.12f * cloud;
    o[Led::Blue] = 0.10f + 0.08f * cloud;
    o[Led::Cyan] = 0.025f * cloud;
    o[Led::Red] = 0.03f;
    // Lightning state machine.
    if (strokes_ == 0) {
      wait_ -= dt;
      if (wait_ <= 0) {
        strokes_ = 1 + (int)(rng_.uniform() * (1 + 3 * p.intensity));
        startStroke();
      }
    } else {
      strokeT_ -= dt;
      if (strokeT_ <= 0) {
        if (--strokes_ > 0) startStroke();
        else wait_ = rng_.range(0.5f, 2.0f) * lerpf(20.0f, 2.0f, p.speed) * rng_.range(0.3f, 1.7f);
      }
    }
    if (strokes_ > 0 && strokeT_ > gap_) flash_ = std::max(flash_, peak_);
    flash_ *= std::exp(-dt / 0.06f);
    if (flash_ > 0.002f) {
      const Chan w = color::mixKelvin(7500);
      for (int i = 0; i < color::kN; i++) o[i] = std::max(o[i], flash_ * w[i]);
    }
    return o;
  }

 private:
  void startStroke() {
    const float on = rng_.range(0.03f, 0.12f);
    gap_ = rng_.range(0.04f, 0.18f);
    strokeT_ = on + gap_;
    peak_ = rng_.range(0.5f, 1.0f);
  }
  noise::Rng rng_{1};
  uint32_t seed_ = 1;
  float wait_ = 2, strokeT_ = 0, gap_ = 0, peak_ = 0, flash_ = 0;
  int strokes_ = 0;
};

// ---------------------------------------------------------------------------------------------
// Prism: every LED twinkles on its own, so pure spectral colours bloom and fade in the crystal.
class Prism : public Effect {
 public:
  void start(uint32_t seed) override { rng_ = noise::Rng(seed); }
  Chan render(const Clock& c, const Params& p, Info&) override {
    const float dt = std::min(c.dt, 0.1f);
    const float rate = 0.08f + 0.9f * p.speed;  // twinkles per second per LED
    Chan o{};
    for (int i = 0; i < color::kN; i++) {
      Tw& w = tw_[i];
      if (w.phase == 0 && rng_.chance(dt * rate)) {
        w.phase = 1;
        w.peak = rng_.range(0.4f, 1.0f);
        w.attack = rng_.range(0.15f, 0.5f) / (0.5f + p.speed);
        w.decay = rng_.range(0.5f, 2.2f) / (0.5f + p.speed);
      }
      if (w.phase == 1) {
        w.env += dt / w.attack;
        if (w.env >= 1) w.env = 1, w.phase = 2;
      } else if (w.phase == 2) {
        w.env *= std::exp(-dt / w.decay);
        if (w.env < 0.01f) w.env = 0, w.phase = 0;
      }
      // Balance: the bright LEDs (lime, green) would otherwise drown the deep ones.
      const float bal = std::sqrt(color::primary(Led::RoyalBlue).lm / color::primary(i).lm);
      const float floor = 0.06f * p.intensity;
      o[i] = clamp01((floor + w.env * w.peak) * bal);
    }
    return o;
  }

 private:
  struct Tw {
    int phase = 0;  // 0 idle, 1 attack, 2 decay
    float env = 0, peak = 0, attack = 0.3f, decay = 1;
  };
  Tw tw_[color::kN];
  noise::Rng rng_{1};
};

}  // namespace

const char* name(Id id) { return (int)id < kCount ? kNames[(int)id] : "?"; }

bool fromName(const char* s, Id& out) {
  if (!s) return false;
  for (int i = 0; i < kCount; i++) {
    const char* a = kNames[i];
    const char* b = s;
    while (*a && *b && std::tolower((unsigned char)*a) == std::tolower((unsigned char)*b)) a++, b++;
    if (!*a && !*b) {
      out = (Id)i;
      return true;
    }
  }
  return false;
}

std::unique_ptr<Effect> create(Id id) {
  switch (id) {
    case Id::Solid: return std::make_unique<Solid>();
    case Id::Sun: return std::make_unique<Sun>();
    case Id::Sunrise: return std::make_unique<Ramp>(true);
    case Id::Sunset: return std::make_unique<Ramp>(false);
    case Id::Fire: return std::make_unique<Fire>();
    case Id::Candle: return std::make_unique<Candle>();
    case Id::Breathe: return std::make_unique<Breathe>();
    case Id::Spectrum: return std::make_unique<Spectrum>();
    case Id::Aurora: return std::make_unique<Aurora>();
    case Id::Ocean: return std::make_unique<Ocean>();
    case Id::Storm: return std::make_unique<Storm>();
    case Id::Prism: return std::make_unique<Prism>();
    default: return std::make_unique<Solid>();
  }
}

int monthOf(double unixUtc, float lonDeg) {
  int y, m, d;
  civil(solar::solarDayNumber(unixUtc, lonDeg), y, m, d);
  return m;
}

color::Chan sunAt(double unixUtc, const Params& p, Info* info) { return Sun::light(unixUtc, p, info, 0); }

}  // namespace fx
