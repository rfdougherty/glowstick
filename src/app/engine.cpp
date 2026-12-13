#include "engine.h"

#include <esp_random.h>
#include <sys/time.h>

#include <cmath>

#include "board_pins.h"
#include "flicker.h"
#include "leds.h"

namespace engine {

namespace {

SemaphoreHandle_t mtx = nullptr;
struct Lock {
  Lock() { xSemaphoreTake(mtx, portMAX_DELAY); }
  ~Lock() { xSemaphoreGive(mtx); }
};

// ---- shared state (guarded by mtx)
LightState st;
Config cfg;
bool raw = false;
color::Chan rawDuty{};
uint32_t rev = 1;
float fadeReq = -1;         // >= 0: start a cross-fade of this many seconds
bool restartEffect = true;  // effect changed: create it anew
float sunSpeed = 1;
double sunStart = 0, sunAnchor = 0;  // time-lapse: sunUtc = sunStart + (utc - sunAnchor) * speed
Snapshot snap;

// ---- render task only
std::unique_ptr<fx::Effect> effect;
fx::Id effectId = fx::Id::Solid;
double effectT = 0;
color::Chan shown{};  // last output (pre-limit), the start point of the next fade
color::Chan fadeFrom{};
float fadeDur = 0, fadeT = 0;
flicker::Modulator flick;
uint32_t lastUs = 0, lastTempMs = 0, fpsMs = 0, frames = 0, tempMv = 0;
float fps = 0;

color::Chan userColor(const LightState& s) {
  return s.mode == ha::ColorMode::Hs ? color::mixHs(s.hue, s.sat) : color::mixKelvin((float)s.kelvin);
}

void changed(float transition) {
  rev++;
  fadeReq = transition >= 0 ? transition : cfg.defaultTransitionS;
}

float smoothstep(float u) { return u * u * (3 - 2 * u); }

// One frame: effect, brightness, fade, limits. Returns the duties to drive (logical order,
// before flicker) and updates the snapshot.
color::Chan renderFrame() {
  const uint32_t nowUs = micros();
  const float dt = (nowUs - lastUs) * 1e-6f;
  lastUs = nowUs;

  LightState s;
  Config c;
  bool isRaw, restart;
  color::Chan rd;
  float fade;
  double sunUtc;
  const bool valid = timeValid();
  const double utc = nowUtc();
  {
    Lock l;
    s = st;
    c = cfg;
    isRaw = raw;
    rd = rawDuty;
    fade = fadeReq;
    fadeReq = -1;
    restart = restartEffect;
    restartEffect = false;
    sunUtc = sunSpeed == 1 && sunStart == 0 ? utc : sunStart + (utc - sunAnchor) * sunSpeed;
  }

  if (restart || !effect || s.effect != effectId) {
    effectId = s.effect;
    effect = fx::create(effectId);
    effect->start(esp_random());
    effectT = 0;
  }
  effectT += dt;
  if (fade >= 0) {
    fadeFrom = shown;
    fadeDur = fade;
    fadeT = 0;
  }

  fx::Params p;
  p.color = userColor(s);
  p.speed = s.speed / 100.0f;
  p.intensity = s.intensity / 100.0f;
  p.durationMin = s.durationMin;
  p.lat = c.lat;
  p.lon = c.lon;
  p.nightLevel = c.nightLevel;
  fx::Clock clk;
  clk.utc = sunUtc;
  clk.valid = valid;
  clk.t = effectT;
  clk.dt = dt;
  fx::Info info;
  const color::Chan frame = effect->render(clk, p, info);

  color::Chan target;
  if (isRaw) target = s.on ? rd : color::Chan{};
  // Effects: the build's ceiling (35% on USB) is a master gain, so 100% brightness = the
  // ceiling and flicker keeps its full range at every setting. Raw duties are absolute.
  else target = color::scaled(frame, s.on ? output::brightnessToLinear(s.brightness / 255.0f) * leds::kMaxDuty : 0.0f);

  color::Chan out = target;
  if (fadeDur > 0 && fadeT < fadeDur) {
    fadeT += dt;
    out = color::lerp(fadeFrom, target, smoothstep(std::fmin(1.0f, fadeT / fadeDur)));
  }
  shown = out;
  out = output::limit(out, c.limits);
  // Raw duties above the build's ceiling: scale the whole mix so the colour survives (the
  // driver clamps again regardless).
  const float m = color::maxOf(out);
  if (m > leds::kMaxDuty) out = color::scaled(out, leds::kMaxDuty / m);

  frames++;
  if (millis() - fpsMs >= 1000) {
    fps = frames * 1000.0f / (millis() - fpsMs);
    frames = 0;
    fpsMs = millis();
  }
  if (millis() - lastTempMs >= 2000) {
    lastTempMs = millis();
    tempMv = analogReadMilliVolts(pins::kTempSense);
  }

  flick.set(s.flicker, s.flickerHz, s.flickerAmp / 100.0f);

  Lock l;
  if (info.finished && st.on && st.effect == fx::Id::Sunset) {
    st.on = false;  // the sunset has set: the light is off (HA sees it)
    rev++;
  }
  snap.light = st;
  snap.raw = raw;
  snap.out = out;
  snap.info = info;
  snap.timeValid = valid;
  snap.utc = utc;
  snap.sunUtc = sunUtc;
  snap.sunSpeed = sunSpeed;
  snap.tempMv = tempMv;
  snap.fps = fps;
  return out;
}

void writeLeds(const color::Chan& logical, float gain) {
  float board[color::kN];
  output::toBoard(gain == 1 ? logical : color::scaled(logical, gain), board);
  leds::write(board);
}

// The task ticks every 1 ms (one FreeRTOS tick; the PWM period is 2 ms). Every 10th tick it
// renders a frame (effect, brightness, fade, limits: 100 fps as before); every tick it applies
// the flicker gain to that frame, so a 40 Hz sinusoid gets a fresh duty every PWM period instead
// of 2.5 samples per cycle. Without flicker the in-between ticks write nothing.
void renderTask(void*) {
  constexpr int kTicksPerFrame = 10;
  TickType_t wake = xTaskGetTickCount();
  lastUs = micros();
  fpsMs = millis();
  tempMv = analogReadMilliVolts(pins::kTempSense);
  uint32_t tickUs = lastUs;
  int tick = 0;
  color::Chan out{};  // the current frame (after limits), before flicker
  for (;;) {
    vTaskDelayUntil(&wake, 1);
    const uint32_t tickNowUs = micros();
    const float tickDt = (tickNowUs - tickUs) * 1e-6f;
    tickUs = tickNowUs;

    // Flicker last of all, after the limits and the ceiling: its gain is <= 1, so it can only
    // dim. 'shown' and the snapshot stay pre-flicker (fades start from the steady frame; the UI
    // doesn't jitter). The sample goes out before a frame renders, so a slow frame doesn't
    // delay it; a new frame reaches the LEDs on the next tick.
    const bool wasActive = flick.active();
    const float g = flick.step(tickDt);
    if (wasActive) writeLeds(out, g);
    if (++tick >= kTicksPerFrame) {
      tick = 0;
      out = renderFrame();
      if (!flick.active()) writeLeds(out, 1);
    }
  }
}

}  // namespace

bool timeValid() { return time(nullptr) > 1700000000; }

double nowUtc() {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  return tv.tv_sec + tv.tv_usec * 1e-6;
}

void begin(const LightState& s, const Config& c) {
  mtx = xSemaphoreCreateMutex();
  st = s;
  cfg = c;
  fadeReq = 1.5f;  // gentle power-on
  xTaskCreatePinnedToCore(renderTask, "render", 6144, nullptr, 3, nullptr, 1);
}

LightState light() {
  Lock l;
  return st;
}

void apply(const ha::Command& c) {
  Lock l;
  using K = ha::Command::Kind;
  switch (c.kind) {
    case K::Light: {
      const fx::Id before = st.effect;
      if (c.hasState) st.on = c.on;
      if (c.hasBrightness) {
        st.brightness = c.brightness;
        if (c.brightness == 0) st.on = false;
        else if (!c.hasState) st.on = true;  // HA: a brightness command turns the light on
      }
      if (c.hasHs) {
        st.mode = ha::ColorMode::Hs;
        st.hue = c.hue;
        st.sat = c.sat;
      }
      if (c.hasKelvin) {
        st.mode = ha::ColorMode::ColorTemp;
        st.kelvin = c.kelvin;
      }
      if (c.hasEffect) st.effect = c.effect;
      // Picking a colour while an animated effect runs means "this colour, steady".
      if ((c.hasHs || c.hasKelvin) && !c.hasEffect && st.effect != fx::Id::Breathe) st.effect = fx::Id::Solid;
      if (c.hasHs || c.hasKelvin || c.hasEffect) raw = false;
      // Re-selecting Sunrise/Sunset restarts it, as does turning on into one.
      if ((c.hasEffect && (c.effect == fx::Id::Sunrise || c.effect == fx::Id::Sunset)) || st.effect != before)
        restartEffect = true;
      if (c.hasState && c.on && (st.effect == fx::Id::Sunrise || st.effect == fx::Id::Sunset)) restartEffect = true;
      // Only a visible change cross-fades (a fade starts from a frozen frame, so fading on
      // every speed tweak would stall the animation).
      if (c.hasState || c.hasBrightness || c.hasHs || c.hasKelvin || c.hasEffect)
        changed(c.hasTransition ? c.transitionS : -1);
      break;
    }
    case K::Speed: st.speed = (uint8_t)lroundf(c.value), rev++; break;
    case K::Intensity: st.intensity = (uint8_t)lroundf(c.value), rev++; break;
    case K::Duration: st.durationMin = (uint16_t)lroundf(c.value), rev++; break;
    default: break;
  }
}

void setRaw(const color::Chan& duty) {
  Lock l;
  for (int i = 0; i < color::kN; i++) rawDuty[i] = std::isfinite(duty[i]) ? constrain(duty[i], 0.0f, 1.0f) : 0;
  raw = true;
  st.on = true;
  st.effect = fx::Id::Solid;
  rev++;
  fadeReq = 0.15f;
}

Config config() {
  Lock l;
  return cfg;
}

void setFlicker(bool on, float hz, uint8_t amplitude) {
  Lock l;
  st.flicker = on;
  st.flickerHz = flicker::clampHz(hz);
  st.flickerAmp = amplitude > 100 ? 100 : amplitude;
  rev++;  // saved and published, but no cross-fade: the modulator eases on its own
}

void setConfig(const Config& c) {
  Lock l;
  cfg = c;
}

void setSunClock(float speed, double startUtc) {
  Lock l;
  sunSpeed = speed > 0 ? speed : 1;
  sunAnchor = nowUtc();
  sunStart = (speed == 1 && startUtc == 0) ? 0 : (startUtc > 0 ? startUtc : sunAnchor);
  fadeReq = 0.3f;
}

Snapshot snapshot() {
  Lock l;
  Snapshot s = snap;  // output as of the last frame...
  s.light = st;       // ...but the settings as of now (API replies reflect the request)
  s.raw = raw;
  return s;
}

uint32_t revision() {
  Lock l;
  return rev;
}

}  // namespace engine
