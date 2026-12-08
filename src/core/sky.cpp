#include "sky.h"

#include <algorithm>
#include <cmath>

#include "noise.h"

namespace sky {

namespace {

struct Key {
  float elev;
  float x, y;
  float level;
};

// Plain twilight: a clean, mostly clear sky.
constexpr Key kPlain[] = {
    {-18, 0.200f, 0.120f, 0.0004f}, {-12, 0.190f, 0.130f, 0.004f}, {-8, 0.215f, 0.165f, 0.015f},
    {-5, 0.290f, 0.215f, 0.035f},   {-3, 0.380f, 0.290f, 0.060f},  {-1, 0.500f, 0.370f, 0.100f},
    {0.5, 0.560f, 0.395f, 0.160f},  {2, 0.545f, 0.410f, 0.240f},   {5, 0.495f, 0.415f, 0.380f},
    {10, 0.440f, 0.405f, 0.580f},   {20, 0.385f, 0.380f, 0.850f},  {35, 0.333f, 0.345f, 1.000f},
};

// Spectacular, rose/magenta flavour: violet blue hour, hot pink afterglow.
constexpr Key kRose[] = {
    {-18, 0.185f, 0.085f, 0.0004f}, {-12, 0.175f, 0.080f, 0.005f}, {-8, 0.230f, 0.105f, 0.018f},
    {-5, 0.330f, 0.150f, 0.040f},   {-3, 0.440f, 0.225f, 0.070f},  {-1, 0.560f, 0.300f, 0.110f},
    {0.5, 0.620f, 0.335f, 0.170f},  {2, 0.590f, 0.380f, 0.250f},   {5, 0.520f, 0.415f, 0.380f},
    {10, 0.440f, 0.405f, 0.580f},   {20, 0.385f, 0.380f, 0.850f},  {35, 0.333f, 0.345f, 1.000f},
};

// Spectacular, fire flavour: deep crimson and red-orange (smoke, high cloud lit from below).
constexpr Key kFire[] = {
    {-18, 0.190f, 0.100f, 0.0004f}, {-12, 0.185f, 0.100f, 0.005f}, {-8, 0.260f, 0.130f, 0.018f},
    {-5, 0.420f, 0.200f, 0.042f},   {-3, 0.560f, 0.270f, 0.075f},  {-1, 0.650f, 0.320f, 0.115f},
    {0.5, 0.665f, 0.330f, 0.170f},  {2, 0.620f, 0.365f, 0.250f},   {5, 0.545f, 0.410f, 0.380f},
    {10, 0.445f, 0.405f, 0.580f},   {20, 0.385f, 0.380f, 0.850f},  {35, 0.333f, 0.345f, 1.000f},
};

constexpr int kKeys = sizeof(kPlain) / sizeof(kPlain[0]);
static_assert(sizeof(kRose) == sizeof(kPlain) && sizeof(kFire) == sizeof(kPlain), "tables must align");

constexpr color::Xy kFogGrey{0.295f, 0.305f};  // overcast: slightly cool grey

Key sample(const Key* t, double e) {
  if (e <= t[0].elev) {
    // Below astronomical twilight: fade the last glimmer out over 2 degrees.
    Key k = t[0];
    k.level *= (float)std::clamp((e - (t[0].elev - 2)) / 2.0, 0.0, 1.0);
    return k;
  }
  if (e >= t[kKeys - 1].elev) return t[kKeys - 1];
  int i = 0;
  while (i < kKeys - 2 && e > t[i + 1].elev) i++;
  const Key& a = t[i];
  const Key& b = t[i + 1];
  const float u = (float)((e - a.elev) / (b.elev - a.elev));
  Key k;
  k.elev = (float)e;
  k.x = a.x + (b.x - a.x) * u;
  k.y = a.y + (b.y - a.y) * u;
  k.level = std::exp(std::log(a.level) + (std::log(b.level) - std::log(a.level)) * u);  // geometric
  return k;
}

}  // namespace

Event drawEvent(long solarDay, bool morning, int month, uint32_t salt) {
  noise::Rng r(noise::hash2((uint32_t)solarDay * 2u + (morning ? 0u : 1u), 0x5117u + salt));
  r.next();
  Event ev;
  // Vividness: most days moderate, about one in six spectacular.
  const float q = r.uniform();
  if (q < 0.45f) ev.vividness = r.range(0.10f, 0.40f);
  else if (q < 0.83f) ev.vividness = r.range(0.40f, 0.75f);
  else ev.vividness = r.range(0.75f, 1.00f);
  ev.flavour = r.uniform();
  if (morning) {  // sunrises: cleaner air, more pastel and rosy
    ev.vividness *= 0.85f;
    ev.flavour *= 0.6f;
  }
  // SF marine layer: summer is fog season.
  static constexpr float kFogOdds[12] = {0.12f, 0.12f, 0.15f, 0.20f, 0.35f, 0.55f,
                                         0.60f, 0.60f, 0.40f, 0.20f, 0.12f, 0.12f};
  const float odds = kFogOdds[std::clamp(month, 1, 12) - 1] * (morning ? 1.15f : 0.85f);
  ev.fog = r.chance(odds) ? r.range(0.35f, 1.0f) : 0.0f;
  return ev;
}

Out light(double e, bool morning, const Event& ev, float drift) {
  (void)morning;
  const float twilight = (float)std::clamp((14.0 - e) / 8.0, 0.0, 1.0);  // 1 below 6°, 0 above 14°
  float viv = std::clamp(ev.vividness + 0.2f * drift * twilight, 0.0f, 1.0f) * (1 - ev.fog);
  const Key p = sample(kPlain, e), r = sample(kRose, e), f = sample(kFire, e);
  const float fl = std::clamp(ev.flavour, 0.0f, 1.0f);
  Key v;
  v.x = r.x + (f.x - r.x) * fl;
  v.y = r.y + (f.y - r.y) * fl;
  v.level = r.level + (f.level - r.level) * fl;
  Out o;
  o.xy = {p.x + (v.x - p.x) * viv, p.y + (v.y - p.y) * viv};
  o.level = p.level + (v.level - p.level) * viv;
  if (ev.fog > 0) {
    const float g = ev.fog * (0.45f + 0.35f * twilight);
    o.xy = {o.xy.x + (kFogGrey.x - o.xy.x) * g, o.xy.y + (kFogGrey.y - o.xy.y) * g};
    o.level *= 1 - 0.45f * ev.fog;
  }
  o.level *= 1 + 0.08f * drift * (0.4f + 0.6f * twilight);  // clouds passing
  o.level = std::clamp(o.level, 0.0f, 1.0f);
  return o;
}

color::Chan toDuty(const Out& o) {
  if (o.level <= 0) return {};
  const color::Chan mix = color::mixXy(o.xy);
  const float y = color::toXyz(mix).Y;  // luminance of this mix at full duty (white = 1)
  if (y <= 0) return {};
  return color::scaled(mix, std::min(1.0f, o.level / y));
}

}  // namespace sky
