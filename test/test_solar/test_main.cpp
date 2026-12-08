#include <unity.h>

#include <cmath>

#include "solar.h"

void setUp() {}
void tearDown() {}

// 2024-06-20 20:51 UTC = June solstice; 2024-03-20 03:06 UTC = March equinox.
constexpr double kJun21 = 1718928000.0;  // 2024-06-21 00:00 UTC
constexpr double kMar20 = 1710892800.0;  // 2024-03-20 00:00 UTC
constexpr double kSfLat = 37.7749, kSfLon = -122.4194;

void test_equinox_noon_elevation_is_90_minus_lat() {
  const solar::Day d = solar::day(kMar20 + 20 * 3600, kSfLat, kSfLon);
  const solar::Pos p = solar::position(d.noon, kSfLat, kSfLon);
  TEST_ASSERT_FLOAT_WITHIN(0.3, 90.0 - kSfLat, p.elevation);
  TEST_ASSERT_FLOAT_WITHIN(0.5, 180.0, p.azimuth);  // due south at noon
}

void test_solstice_noon_elevation() {
  const solar::Day d = solar::day(kJun21 + 20 * 3600, kSfLat, kSfLon);
  const solar::Pos p = solar::position(d.noon, kSfLat, kSfLon);
  TEST_ASSERT_FLOAT_WITHIN(0.2, 90.0 - kSfLat + 23.44, p.elevation);
}

void test_solar_noon_near_local_mean_noon() {
  // At -122.42° solar noon is ~20:10 UTC (±16 min equation of time).
  const solar::Day d = solar::day(kMar20 + 20 * 3600, kSfLat, kSfLon);
  const double noonUtcH = std::fmod(d.noon, 86400.0) / 3600.0;
  TEST_ASSERT_FLOAT_WITHIN(0.3, 12.0 + 122.4194 / 15.0, noonUtcH);
}

void test_rise_set_symmetric_and_at_horizon() {
  const solar::Day d = solar::day(kJun21 + 20 * 3600, kSfLat, kSfLon);
  TEST_ASSERT_FALSE(d.polarDay);
  TEST_ASSERT_FALSE(d.polarNight);
  TEST_ASSERT_FLOAT_WITHIN(120.0, d.noon - d.rise, d.set - d.noon);  // within 2 min
  // SF summer solstice: ~14.8 h of daylight.
  TEST_ASSERT_FLOAT_WITHIN(0.15, 14.8, (d.set - d.rise) / 3600.0);
  // At the event the geometric centre is ~0.833° below the horizon.
  TEST_ASSERT_FLOAT_WITHIN(0.1, -0.833, solar::position(d.rise, kSfLat, kSfLon).elevation);
  TEST_ASSERT_FLOAT_WITHIN(0.1, -0.833, solar::position(d.set, kSfLat, kSfLon).elevation);
  TEST_ASSERT_TRUE(solar::position(d.rise, kSfLat, kSfLon).hourAngle < 0);
}

void test_equinox_day_length_is_about_12h() {
  const solar::Day d = solar::day(kMar20 + 20 * 3600, kSfLat, kSfLon);
  TEST_ASSERT_FLOAT_WITHIN(0.15, 12.1, (d.set - d.rise) / 3600.0);
}

void test_polar() {
  const solar::Day summer = solar::day(kJun21 + 12 * 3600, 78.2, 15.6);  // Svalbard
  TEST_ASSERT_TRUE(summer.polarDay);
  const solar::Day winter = solar::day(kJun21 + 12 * 3600, -78.0, 15.6);
  TEST_ASSERT_TRUE(winter.polarNight);
}

void test_midnight_is_dark() {
  const solar::Day d = solar::day(kMar20 + 20 * 3600, kSfLat, kSfLon);
  TEST_ASSERT_TRUE(solar::position(d.noon + 12 * 3600, kSfLat, kSfLon).elevation < -40);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_equinox_noon_elevation_is_90_minus_lat);
  RUN_TEST(test_solstice_noon_elevation);
  RUN_TEST(test_solar_noon_near_local_mean_noon);
  RUN_TEST(test_rise_set_symmetric_and_at_horizon);
  RUN_TEST(test_equinox_day_length_is_about_12h);
  RUN_TEST(test_polar);
  RUN_TEST(test_midnight_is_dark);
  return UNITY_END();
}
