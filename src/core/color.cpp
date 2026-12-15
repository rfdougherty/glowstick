#include "color.h"

#include <algorithm>
#include <cmath>

#include "white_table.h"

namespace color {

namespace {

// Primaries and the optimized whites are generated from modelled LED spectra by
// tools/spectral/gen_white_table.py (see white_table.h). setPrimary() can override a primary
// with a measurement; the generated whites then no longer match, so the mixer falls back to
// the geometric white below until the table is regenerated.
std::array<Primary, kN> prims = [] {
  std::array<Primary, kN> a{};
  for (int i = 0; i < kN; i++) a[i] = table::kPrims[i];
  return a;
}();
bool calibrated = false;  // a primary was overridden: don't trust the generated whites

constexpr float kPi = 3.14159265358979f;

// Gamut hull: indices of primaries in counter-clockwise order around W.
int hull[kN];
int hullN = 0;
Chan whiteS{};  // white mix in S units (sum 1)
float whiteY = 0;  // luminance of white() at full duty
bool ready = false;

float angleOf(Xy p, Xy w) { return std::atan2(p.y - w.y, p.x - w.x); }

float cross(Xy o, Xy a, Xy b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }

Xy xyOf(int i) { return {prims[i].x, prims[i].y}; }

// Edge mix (S units, sum 1) where the ray from W in direction (dx,dy) meets the gamut. Also
// returns the edge point.
Chan edgeS(float dx, float dy, Xy* edgePt) {
  Chan s{};
  const Xy w = kD65;
  for (int k = 0; k < hullN; k++) {
    const int ia = hull[k], ib = hull[(k + 1) % hullN];
    const Xy a = xyOf(ia), b = xyOf(ib);
    // Solve w + u*d = a + t*(b-a)
    const float ex = b.x - a.x, ey = b.y - a.y;
    const float den = dx * ey - dy * ex;
    if (std::fabs(den) < 1e-9f) continue;
    const float ax = a.x - w.x, ay = a.y - w.y;
    const float u = (ax * ey - ay * ex) / den;
    const float t = (ax * dy - ay * dx) / den;
    if (u <= 0 || t < -1e-5f || t > 1 + 1e-5f) continue;
    const float tc = std::clamp(t, 0.0f, 1.0f);
    s[ia] += 1 - tc;  // xy is linear in S weights
    s[ib] += tc;
    if (edgePt) *edgePt = {a.x + tc * ex, a.y + tc * ey};
    return s;
  }
  // Degenerate (shouldn't happen with a sane table): fall back to white.
  if (edgePt) *edgePt = w;
  return whiteS;
}

Chan sToDuty(const Chan& s);

void init() {
  if (ready) return;
  // Sort by angle around W, then drop any primary that isn't on the convex hull (it still
  // contributes through the white mix).
  int idx[kN];
  for (int i = 0; i < kN; i++) idx[i] = i;
  std::sort(idx, idx + kN, [](int a, int b) { return angleOf(xyOf(a), kD65) < angleOf(xyOf(b), kD65); });
  hullN = kN;
  for (int i = 0; i < kN; i++) hull[i] = idx[i];
  bool changed = true;
  while (changed && hullN > 3) {
    changed = false;
    for (int k = 0; k < hullN; k++) {
      const Xy p = xyOf(hull[(k + hullN - 1) % hullN]), c = xyOf(hull[k]), n = xyOf(hull[(k + 1) % hullN]);
      if (cross(p, c, n) <= 0) {  // not a left turn: c is inside the hull
        for (int j = k; j < hullN - 1; j++) hull[j] = hull[j + 1];
        hullN--;
        changed = true;
        break;
      }
    }
  }
  // White: the generated D65 mix, chosen for colour rendering (TM-30 Rf), converted to S units.
  // After a calibration override, fall back to the geometric white: the sum of complementary
  // edge pairs in 6 directions. Each pair mixes exactly to W, so the sum does too.
  whiteS = {};
  const Xy w = kD65;
  if (!calibrated) {
    for (int i = 0; i < kN; i++) whiteS[i] = table::kD65Duty[i] * prims[i].lm / prims[i].y;
  } else {
    for (int k = 0; k < 6; k++) {
      const float th = kPi * k / 6.0f + 0.13f;
      Xy e1, e2;
      const Chan s1 = edgeS(std::cos(th), std::sin(th), &e1);
      const Chan s2 = edgeS(-std::cos(th), -std::sin(th), &e2);
      const float d1 = std::hypot(e1.x - w.x, e1.y - w.y), d2 = std::hypot(e2.x - w.x, e2.y - w.y);
      const float f1 = d2 / (d1 + d2);  // S share of e1 so the pair lands on W
      for (int i = 0; i < kN; i++) whiteS[i] += f1 * s1[i] + (1 - f1) * s2[i];
    }
  }
  float sum = 0;
  for (float v : whiteS) sum += v;
  for (float& v : whiteS) v /= sum;
  const Chan wd = sToDuty(whiteS);
  whiteY = 0;
  for (int i = 0; i < kN; i++) whiteY += wd[i] * prims[i].lm;
  ready = true;  // last: other tasks may read the tables as soon as this is set
}

// S units -> duty (Y = S*y, duty = Y / lm), normalised to max 1.
Chan sToDuty(const Chan& s) {
  Chan d{};
  for (int i = 0; i < kN; i++) d[i] = s[i] * prims[i].y / prims[i].lm;
  return normalized(d);
}

Chan mixDir(float dx, float dy, float sat) {
  init();
  sat = std::clamp(sat, 0.0f, 1.0f);
  const float len = std::hypot(dx, dy);
  if (len < 1e-6f || sat <= 0) return sToDuty(whiteS);
  const Chan e = edgeS(dx / len, dy / len, nullptr);
  Chan s{};
  for (int i = 0; i < kN; i++) s[i] = (1 - sat) * whiteS[i] + sat * e[i];
  return sToDuty(s);
}

}  // namespace

const Primary& primary(int i) { return prims[i]; }

void prepare() { init(); }

void setPrimary(int i, const Primary& p) {
  if (i < 0 || i >= kN || !(p.lm > 0) || !(p.y > 0)) return;
  prims[i] = p;
  calibrated = true;
  ready = false;
}

Chan mixXy(Xy t) {
  init();
  const Xy w = kD65;
  const float dx = t.x - w.x, dy = t.y - w.y;
  const float len = std::hypot(dx, dy);
  if (len < 1e-6f) return sToDuty(whiteS);
  Xy e;
  edgeS(dx / len, dy / len, &e);
  const float edgeLen = std::hypot(e.x - w.x, e.y - w.y);
  return mixDir(dx, dy, edgeLen > 0 ? len / edgeLen : 0);
}

Chan mixHueSat(Xy hueDir, float sat) { return mixDir(hueDir.x - kD65.x, hueDir.y - kD65.y, sat); }

Chan white() {
  init();
  return sToDuty(whiteS);
}

Xy srgbToXy(float r, float g, float b) {
  auto lin = [](float c) { return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f); };
  const float R = lin(r), G = lin(g), B = lin(b);
  const float X = 0.4124f * R + 0.3576f * G + 0.1805f * B;
  const float Y = 0.2126f * R + 0.7152f * G + 0.0722f * B;
  const float Z = 0.0193f * R + 0.1192f * G + 0.9505f * B;
  const float s = X + Y + Z;
  if (s <= 0) return kD65;
  return {X / s, Y / s};
}

Chan mixHs(float hueDeg, float satPct) {
  // The HA colour wheel's hue, as a direction: the fully saturated sRGB colour of that hue.
  float h = std::fmod(hueDeg, 360.0f);
  if (h < 0) h += 360;
  const float hp = h / 60.0f;
  const float x = 1 - std::fabs(std::fmod(hp, 2.0f) - 1);
  float r = 0, g = 0, b = 0;
  switch ((int)hp % 6) {
    case 0: r = 1, g = x; break;
    case 1: r = x, g = 1; break;
    case 2: g = 1, b = x; break;
    case 3: g = x, b = 1; break;
    case 4: r = x, b = 1; break;
    default: r = 1, b = x; break;
  }
  return mixHueSat(srgbToXy(r, g, b), satPct / 100.0f);
}

Xy planckXy(float k) {
  // Kim et al. (2002) cubic approximation of the Planckian locus, 1667..25000 K.
  k = std::clamp(k, 1667.0f, 25000.0f);
  const float k2 = k * k, k3 = k2 * k;
  float x;
  if (k <= 4000) x = -0.2661239e9f / k3 - 0.2343589e6f / k2 + 0.8776956e3f / k + 0.179910f;
  else x = -3.0258469e9f / k3 + 2.1070379e6f / k2 + 0.2226347e3f / k + 0.240390f;
  const float x2 = x * x, x3 = x2 * x;
  float y;
  if (k <= 2222) y = -1.1063814f * x3 - 1.34811020f * x2 + 2.18555832f * x - 0.20219683f;
  else if (k <= 4000) y = -0.9549476f * x3 - 1.37418593f * x2 + 2.09137015f * x - 0.16748867f;
  else y = 3.0817580f * x3 - 5.87338670f * x2 + 3.75112997f * x - 0.37001483f;
  return {x, y};
}

Chan mixKelvin(float k) {
  init();
  using table::kWhite;
  using table::kWhites;
  // Above the table: the geometric mix (same colour as the last row, but a different blend of
  // LEDs, so the duties step at 10000 K; HA and the effects stay below 7500 K).
  if (calibrated || !(k <= kWhite[kWhites - 1].kelvin)) return mixXy(planckXy(k));
  // Below the table, hold its warmest row (planckXy() can't go below 1667 K anyway).
  if (k <= kWhite[0].kelvin) {
    Chan d{};
    for (int i = 0; i < kN; i++) d[i] = kWhite[0].duty[i];
    return normalized(d);
  }
  // Interpolate between the two nearest generated whites, linearly in mired (1/K, closer to
  // perceptually even), at equal luminance. Mixing is linear, so the result lies on the chord
  // between two neighbouring points of the Planckian locus: within ~0.0005 of it.
  int j = 0;
  while (j < kWhites - 2 && k > kWhite[j + 1].kelvin) j++;
  const auto& a = kWhite[j];
  const auto& b = kWhite[j + 1];
  const float t = (1 / k - 1 / a.kelvin) / (1 / b.kelvin - 1 / a.kelvin);
  float ya = 0, yb = 0;
  for (int i = 0; i < kN; i++) {
    ya += a.duty[i] * prims[i].lm;
    yb += b.duty[i] * prims[i].lm;
  }
  Chan d{};
  for (int i = 0; i < kN; i++) d[i] = (1 - t) * a.duty[i] / ya + t * b.duty[i] / yb;
  return normalized(d);
}

Xyz toXyz(const Chan& duty) {
  // Y relative to the full white mix at max duty (so white() -> Y = 1).
  init();
  Xyz o{0, 0, 0};
  for (int i = 0; i < kN; i++) {
    const float Y = duty[i] * prims[i].lm / whiteY;
    const float S = Y / prims[i].y;
    o.X += S * prims[i].x;
    o.Y += Y;
    o.Z += S * (1 - prims[i].x - prims[i].y);
  }
  return o;
}

void toSrgb8(const Chan& duty, float exposure, uint8_t rgb[3]) {
  const Xyz c = toXyz(duty);
  float v[3] = {3.2406f * c.X - 1.5372f * c.Y - 0.4986f * c.Z, -0.9689f * c.X + 1.8758f * c.Y + 0.0415f * c.Z,
                0.0557f * c.X - 0.2040f * c.Y + 1.0570f * c.Z};
  // Out-of-gamut colours (most of this lamp's saturated ones): desaturate toward grey rather
  // than clipping each channel, so hue is kept.
  const float mn = std::min({v[0], v[1], v[2]});
  if (mn < 0) {
    for (float& e : v) e -= mn;
  }
  float mx = std::max({v[0], v[1], v[2]}) * exposure;
  const float k = mx > 1 ? 1 / mx : 1;
  for (int i = 0; i < 3; i++) {
    float e = std::clamp(v[i] * exposure * k, 0.0f, 1.0f);
    e = e <= 0.0031308f ? 12.92f * e : 1.055f * std::pow(e, 1 / 2.4f) - 0.055f;
    rgb[i] = (uint8_t)std::lround(e * 255);
  }
}

Chan scaled(const Chan& c, float k) {
  Chan o;
  for (int i = 0; i < kN; i++) o[i] = c[i] * k;
  return o;
}

float maxOf(const Chan& c) { return *std::max_element(c.begin(), c.end()); }

Chan lerp(const Chan& a, const Chan& b, float t) {
  Chan o;
  for (int i = 0; i < kN; i++) o[i] = a[i] + (b[i] - a[i]) * t;
  return o;
}

Chan normalized(const Chan& c) {
  const float m = maxOf(c);
  return m > 0 ? scaled(c, 1 / m) : Chan{};
}

}  // namespace color
