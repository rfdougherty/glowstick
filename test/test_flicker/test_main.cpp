#include <unity.h>

#include <cmath>
#include <initializer_list>

#include "flicker.h"

using namespace flicker;

void setUp() {}
void tearDown() {}

void test_gain_bounds() {
  TEST_ASSERT_EQUAL_FLOAT(1.0f, gain(0, 0.25));  // no contrast: exactly 1, any phase
  TEST_ASSERT_EQUAL_FLOAT(1.0f, gain(0, 0.75));
  for (float m : {0.1f, 0.5f, 1.0f}) {
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 1.0f, gain(m, 0.25));                  // peak = unflickered
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, (1 - m) / (1 + m), gain(m, 0.75));      // trough
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 1 / (1 + m), gain(m, 0.0));             // mean
    // Michelson contrast of the output is m.
    const float hi = gain(m, 0.25), lo = gain(m, 0.75);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, m, (hi - lo) / (hi + lo));
  }
  TEST_ASSERT_EQUAL_FLOAT(1.0f, gain(NAN, 0.25));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, gain(5, 0.75));  // clamped to 1
}

void test_clamps() {
  TEST_ASSERT_EQUAL_FLOAT(kMinHz, clampHz(0));
  TEST_ASSERT_EQUAL_FLOAT(kMaxHz, clampHz(1000));
  TEST_ASSERT_EQUAL_FLOAT(40.0f, clampHz(NAN));
}

// 1 ms steps for 10 s at 40 Hz: the gain never exceeds 1, eases in, and has the right frequency
// (count upward crossings of the mean).
void test_modulator_frequency_and_ease() {
  Modulator mod;
  TEST_ASSERT_FALSE(mod.active());
  TEST_ASSERT_EQUAL_FLOAT(1.0f, mod.step(0.001f));
  mod.set(true, 40, 1.0f);
  TEST_ASSERT_TRUE(mod.active());
  float first = mod.step(0.001f);
  TEST_ASSERT_TRUE(first > 0.99f);  // starts gently (contrast ~0)
  int crossings = 0;
  float prev = 0;
  for (int i = 0; i < 10000; i++) {
    const float g = mod.step(0.001f);
    TEST_ASSERT_TRUE(g <= 1.0f + 1e-6f && g >= 0);
    if (i > 1000) {  // after the ease-in
      const float mean = 0.5f;
      if (prev < mean && g >= mean) crossings++;
    }
    prev = g;
  }
  TEST_ASSERT_EQUAL_FLOAT(1.0f, mod.contrast());
  TEST_ASSERT_INT_WITHIN(1, 360, crossings);  // 40 Hz over the last 9 s
}

// Turning off eases out, then returns exactly 1 and goes inactive.
void test_modulator_off() {
  Modulator mod;
  mod.set(true, 40, 0.5f);
  for (int i = 0; i < 1000; i++) mod.step(0.001f);
  mod.set(false, 40, 0.5f);
  TEST_ASSERT_TRUE(mod.active());
  int n = 0;
  while (mod.active() && n < 2000) mod.step(0.001f), n++;
  TEST_ASSERT_FALSE(mod.active());
  TEST_ASSERT_INT_WITHIN(5, 250, n);  // 0.5 contrast at 2/s
  TEST_ASSERT_EQUAL_FLOAT(1.0f, mod.step(0.001f));
}

// Changing the frequency keeps the phase continuous (no jump in the gain).
void test_frequency_change_is_continuous() {
  Modulator mod;
  mod.set(true, 10, 1.0f);
  for (int i = 0; i < 1000; i++) mod.step(0.001f);
  const float before = mod.step(0.001f);
  mod.set(true, 40, 1.0f);
  const float after = mod.step(0.001f);
  TEST_ASSERT_TRUE(std::fabs(after - before) < 0.15f);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_gain_bounds);
  RUN_TEST(test_clamps);
  RUN_TEST(test_modulator_frequency_and_ease);
  RUN_TEST(test_modulator_off);
  RUN_TEST(test_frequency_change_is_continuous);
  return UNITY_END();
}
