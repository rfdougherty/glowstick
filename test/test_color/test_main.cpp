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

void test_white_hits_d65_and_uses_every_led() {
  const Chan w = white();
  const Xy p = xyOf(w);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, kD65.x, p.x);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, kD65.y, p.y);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 1.0f, maxOf(w));
  for (float v : w) TEST_ASSERT_TRUE(v > 0.01f);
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

void test_kelvin_follows_planck_and_warm_uses_amber() {
  const Xy p2700 = planckXy(2700);
  TEST_ASSERT_FLOAT_WITHIN(0.003f, 0.460f, p2700.x);
  TEST_ASSERT_FLOAT_WITHIN(0.003f, 0.411f, p2700.y);
  const Chan warm = mixKelvin(2000), cool = mixKelvin(6500);
  TEST_ASSERT_TRUE(warm[Amber] > cool[Amber]);
  TEST_ASSERT_TRUE(cool[RoyalBlue] > warm[RoyalBlue]);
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
  RUN_TEST(test_white_hits_d65_and_uses_every_led);
  RUN_TEST(test_mix_xy_is_exact_inside_gamut);
  RUN_TEST(test_out_of_gamut_clips_to_edge);
  RUN_TEST(test_saturated_red_is_mostly_deep_red);
  RUN_TEST(test_zero_saturation_is_white);
  RUN_TEST(test_kelvin_follows_planck_and_warm_uses_amber);
  RUN_TEST(test_srgb_preview_of_red_is_red);
  RUN_TEST(test_brightness_curve);
  RUN_TEST(test_limits_clamp_and_budget);
  RUN_TEST(test_board_mapping_roundtrip);
  return UNITY_END();
}
