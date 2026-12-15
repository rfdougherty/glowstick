#include <unity.h>

#include <cmath>

#include "color.h"
#include "output.h"

using namespace color;

void setUp() {}
void tearDown() {}

// Chromaticity of a duty mix (inverse of the mixer).
static Xy xyOf(const Chan& d) {
  const Xyz c = toXyz(d);
  const float s = c.X + c.Y + c.Z;
  return {c.X / s, c.Y / s};
}

void test_white_hits_d65() {
  const Chan w = white();
  const Xy p = xyOf(w);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, kD65.x, p.x);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, kD65.y, p.y);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 1.0f, maxOf(w));
  // The white is optimized for colour rendering, not for using every LED (green adds nothing
  // to it), but it is still a broad mix.
  int used = 0;
  for (float v : w) used += v > 0.01f;
  TEST_ASSERT_TRUE(used >= 5);
}

void test_mix_xy_is_exact_inside_gamut() {
  const Xy targets[] = {{0.45f, 0.41f}, {0.60f, 0.35f}, {0.20f, 0.12f}, {0.25f, 0.45f}, {0.35f, 0.18f}, {0.50f, 0.45f}};
  for (const Xy& t : targets) {
    const Chan d = mixXy(t);
    const Xy p = xyOf(d);
    TEST_ASSERT_FLOAT_WITHIN(0.003f, t.x, p.x);
    TEST_ASSERT_FLOAT_WITHIN(0.003f, t.y, p.y);
    for (float v : d) TEST_ASSERT_TRUE(v >= 0 && v <= 1.0001f);
  }
}

void test_out_of_gamut_clips_to_edge() {
  const Chan d = mixXy({0.80f, 0.25f});  // redder than the red LED
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.0f, d[Red]);
  TEST_ASSERT_TRUE(d[Cyan] < 0.01f && d[Green] < 0.01f);
}

void test_saturated_red_is_mostly_deep_red() {
  const Chan d = mixHs(0, 100);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.0f, d[Red]);
  TEST_ASSERT_TRUE(d[Lime] < 0.05f && d[Green] < 0.01f && d[Cyan] < 0.01f);
}

void test_zero_saturation_is_white() {
  const Chan a = mixHs(123, 0), w = white();
  for (int i = 0; i < kN; i++) TEST_ASSERT_FLOAT_WITHIN(1e-4f, w[i], a[i]);
}

// Share of a mix's light (Y) that comes from LED i.
static float lumShare(const Chan& d, int i) {
  float sum = 0;
  for (int j = 0; j < kN; j++) sum += d[j] * primary(j).lm;
  return d[i] * primary(i).lm / sum;
}

void test_kelvin_follows_planck_and_warm_uses_amber() {
  const Xy p2700 = planckXy(2700);
  TEST_ASSERT_FLOAT_WITHIN(0.003f, 0.460f, p2700.x);
  TEST_ASSERT_FLOAT_WITHIN(0.003f, 0.411f, p2700.y);
  const Chan warm = mixKelvin(2000), cool = mixKelvin(6500);
  TEST_ASSERT_TRUE(lumShare(warm, Amber) + lumShare(warm, Red) > lumShare(cool, Amber) + lumShare(cool, Red));
  TEST_ASSERT_TRUE(lumShare(cool, RoyalBlue) > lumShare(warm, RoyalBlue));
}

void test_kelvin_stays_on_the_locus() {
  // Through the generated table (to 10000 K) and the geometric fallback above it. From 1667 K:
  // planckXy() (Kim et al.) clamps below that.
  for (float k = 1667; k <= 20000; k += k < 10000 ? 37 : 500) {
    const Chan d = mixKelvin(k);
    const Xy p = xyOf(d), t = planckXy(k);
    TEST_ASSERT_FLOAT_WITHIN(0.002f, t.x, p.x);
    TEST_ASSERT_FLOAT_WITHIN(0.002f, t.y, p.y);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 1.0f, maxOf(d));
    for (float v : d) TEST_ASSERT_TRUE(v >= 0 && v <= 1.0001f);
  }
}

void test_kelvin_is_continuous() {
  // A slow sunrise sweeps the kelvin; a jump at a table row would show as a step. (Above the
  // table's 10000 K the geometric fallback is a different mix; nothing uses it: HA stops at
  // 6500 K and the effects at 7500 K.)
  Chan prev = mixKelvin(1000);
  for (float k = 1005; k <= 10000; k += 5) {
    const Chan d = mixKelvin(k);
    for (int i = 0; i < kN; i++) TEST_ASSERT_FLOAT_WITHIN(0.02f, prev[i], d[i]);
    prev = d;
  }
}

void test_srgb_preview_of_red_is_red() {
  uint8_t rgb[3];
  toSrgb8(mixHs(0, 100), 1.0f, rgb);
  TEST_ASSERT_TRUE(rgb[0] > 200 && rgb[1] < 80 && rgb[2] < 80);
}

void test_brightness_curve() {
  TEST_ASSERT_EQUAL_FLOAT(0.0f, output::brightnessToLinear(0));
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 1.0f, output::brightnessToLinear(1));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.184f, output::brightnessToLinear(0.5f));  // L*=50 -> Y=18.4%
  float prev = -1;
  for (int i = 0; i <= 100; i++) {
    const float v = output::brightnessToLinear(i / 100.0f);
    TEST_ASSERT_TRUE(v > prev);
    prev = v;
  }
}

void test_limits_clamp_and_budget() {
  output::Limits l;
  Chan d;
  d.fill(1.0f);
  Chan o = output::limit(d, l);
  float sum = 0;
  for (float v : o) sum += v;
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, l.totalMax, sum);
  TEST_ASSERT_TRUE(o[Amber] <= 0.75f && o[Red] <= 0.75f);
  // A colour pushed past one LED's ceiling is dimmed, not hue-shifted.
  d = {};
  d[Amber] = 1.0f;
  d[Lime] = 0.5f;
  o = output::limit(d, l);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.75f, o[Amber]);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.375f, o[Lime]);
  d = {};
  d[Red] = NAN;
  d[Blue] = -1;
  o = output::limit(d, l);
  TEST_ASSERT_EQUAL_FLOAT(0, o[Red]);
  TEST_ASSERT_EQUAL_FLOAT(0, o[Blue]);
}

void test_board_mapping_roundtrip() {
  // Board channels 0..6 are Cyan, Red, RoyalBlue, Blue, Lime, Green, Amber.
  Chan l{};
  l[Cyan] = 1;
  float b[kN];
  output::toBoard(l, b);
  TEST_ASSERT_EQUAL_FLOAT(1, b[0]);
  l = {};
  l[Amber] = 1;
  output::toBoard(l, b);
  TEST_ASSERT_EQUAL_FLOAT(1, b[6]);
  Chan back;
  output::fromBoard(b, back);
  TEST_ASSERT_EQUAL_FLOAT(1, back[Amber]);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_white_hits_d65);
  RUN_TEST(test_mix_xy_is_exact_inside_gamut);
  RUN_TEST(test_out_of_gamut_clips_to_edge);
  RUN_TEST(test_saturated_red_is_mostly_deep_red);
  RUN_TEST(test_zero_saturation_is_white);
  RUN_TEST(test_kelvin_follows_planck_and_warm_uses_amber);
  RUN_TEST(test_kelvin_stays_on_the_locus);
  RUN_TEST(test_kelvin_is_continuous);
  RUN_TEST(test_srgb_preview_of_red_is_red);
  RUN_TEST(test_brightness_curve);
  RUN_TEST(test_limits_clamp_and_budget);
  RUN_TEST(test_board_mapping_roundtrip);
  return UNITY_END();
}
