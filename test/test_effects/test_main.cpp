#include <unity.h>

#include <cmath>
#include <cstring>

#include "effects.h"
#include "sky.h"
#include "solar.h"

using namespace fx;

void setUp() {}
void tearDown() {}

constexpr double kJun21 = 1718928000.0;  // 2024-06-21 00:00 UTC

static Params sf() {
  Params p;
  p.color = color::white();
  return p;
}

void test_names_roundtrip() {
  for (int i = 0; i < kCount; i++) {
    Id id;
    TEST_ASSERT_TRUE(fromName(name((Id)i), id));
    TEST_ASSERT_EQUAL((int)i, (int)id);
  }
  Id id;
  TEST_ASSERT_TRUE(fromName("fire", id));
  TEST_ASSERT_EQUAL((int)Id::Fire, (int)id);
  TEST_ASSERT_FALSE(fromName("Fir", id));
  TEST_ASSERT_FALSE(fromName("Fireworks", id));
}

// Every effect, a few minutes at 100 Hz with varied params: values stay finite and in [0,1].
void test_all_effects_stay_in_range() {
  const float settings[][2] = {{0, 0}, {0.5f, 0.5f}, {1, 1}};
  for (int i = 0; i < kCount; i++) {
    for (auto& s : settings) {
      auto e = create((Id)i);
      e->start(1234 + i);
      Params p = sf();
      p.speed = s[0];
      p.intensity = s[1];
      p.durationMin = 1;
      Clock c;
      c.utc = kJun21 + 3 * 3600;  // around sunset in SF
      c.valid = true;
      c.dt = 0.01f;
      float maxSeen = 0;
      for (int f = 0; f < 18000; f++) {
        c.t = f * 0.01;
        c.utc += 0.01;
        Info info;
        const color::Chan o = e->render(c, p, info);
        for (float v : o) {
          TEST_ASSERT_TRUE_MESSAGE(std::isfinite(v), name((Id)i));
          TEST_ASSERT_TRUE_MESSAGE(v >= 0 && v <= 1.0001f, name((Id)i));
          maxSeen = std::fmax(maxSeen, v);
        }
      }
      TEST_ASSERT_TRUE_MESSAGE(maxSeen > 0.01f, name((Id)i));  // it actually lights up
    }
  }
}

void test_effects_are_deterministic_per_seed() {
  for (Id id : {Id::Fire, Id::Storm, Id::Prism, Id::Aurora}) {
    auto a = create(id), b = create(id);
    a->start(42);
    b->start(42);
    Params p = sf();
    Clock c;
    c.valid = true;
    for (int f = 0; f < 2000; f++) {
      c.t = f * 0.01;
      Info ia, ib;
      const color::Chan x = a->render(c, p, ia), y = b->render(c, p, ib);
      TEST_ASSERT_EQUAL_MEMORY(x.data(), y.data(), sizeof(float) * color::kN);
    }
  }
}

void test_fire_flickers_and_is_warm() {
  auto e = create(Id::Fire);
  e->start(7);
  Params p = sf();
  Clock c;
  float lo = 1, hi = 0, blueGreen = 0;
  for (int f = 0; f < 3000; f++) {
    c.t = f * 0.01;
    Info info;
    const color::Chan o = e->render(c, p, info);
    lo = std::fmin(lo, o[color::Amber]);
    hi = std::fmax(hi, o[color::Amber]);
    blueGreen = std::fmax(blueGreen, o[color::Green] + o[color::Cyan] + o[color::Blue]);
  }
  TEST_ASSERT_TRUE(hi - lo > 0.3f);  // real flicker
  TEST_ASSERT_EQUAL_FLOAT(0, blueGreen);
}

void test_sun_dark_at_night_bright_at_noon() {
  Params p = sf();
  const solar::Day d = solar::day(kJun21 + 20 * 3600, p.lat, p.lon);
  Info info;
  const color::Chan noon = sunAt(d.noon, p, &info);
  TEST_ASSERT_TRUE(info.elevation > 70);
  TEST_ASSERT_TRUE(color::maxOf(noon) > 0.5f);
  const color::Chan night = sunAt(d.noon + 12 * 3600, p, &info);
  TEST_ASSERT_EQUAL_FLOAT(0, color::maxOf(night));
  p.nightLevel = 0.01f;  // moonlight
  const color::Chan moon = sunAt(d.noon + 12 * 3600, p, &info);
  TEST_ASSERT_TRUE(color::maxOf(moon) > 0);
  TEST_ASSERT_TRUE(moon[color::Blue] + moon[color::RoyalBlue] > moon[color::Amber]);
}

void test_sunset_is_warm_and_dimmer_than_noon() {
  Params p = sf();
  const solar::Day d = solar::day(kJun21 + 20 * 3600, p.lat, p.lon);
  const color::Chan noon = sunAt(d.noon, p), set = sunAt(d.set, p);
  const color::Xyz a = color::toXyz(noon), b = color::toXyz(set);
  TEST_ASSERT_TRUE(b.Y < a.Y * 0.5f);
  TEST_ASSERT_TRUE(set[color::Red] + set[color::Amber] > set[color::Cyan] + set[color::Green]);
}

void test_sky_events_stable_and_varied() {
  // Same day/event -> same draw; across a year -> variety, more fog in summer.
  const sky::Event a = sky::drawEvent(19000, false, 7), b = sky::drawEvent(19000, false, 7);
  TEST_ASSERT_EQUAL_FLOAT(a.vividness, b.vividness);
  int vivid = 0, fogSummer = 0, fogWinter = 0;
  for (long day = 19000; day < 19000 + 365; day++) {
    if (sky::drawEvent(day, false, 7).vividness > 0.75f) vivid++;
    if (sky::drawEvent(day, true, 7).fog > 0) fogSummer++;
    if (sky::drawEvent(day, true, 1).fog > 0) fogWinter++;
  }
  TEST_ASSERT_TRUE(vivid > 25 && vivid < 110);
  TEST_ASSERT_TRUE(fogSummer > fogWinter * 2);
}

void test_sky_level_monotonic_through_twilight() {
  sky::Event ev;
  float prev = -1;
  for (double e = -20; e <= 40; e += 0.25) {
    const sky::Out o = sky::light(e, false, ev, 0);
    TEST_ASSERT_TRUE(o.level >= prev - 1e-6f);
    prev = o.level;
  }
}

void test_sunset_ramp_finishes() {
  auto e = create(Id::Sunset);
  e->start(3);
  Params p = sf();
  p.durationMin = 1;
  Clock c;
  Info info;
  c.t = 30;
  e->render(c, p, info);
  TEST_ASSERT_FALSE(info.finished);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.5f, info.progress);
  c.t = 61;
  const color::Chan o = e->render(c, p, info);
  TEST_ASSERT_TRUE(info.finished);
  TEST_ASSERT_EQUAL_FLOAT(0, color::maxOf(o));
}

void test_month_of() {
  TEST_ASSERT_EQUAL(6, monthOf(kJun21 + 3600, -122.4f));
  TEST_ASSERT_EQUAL(1, monthOf(1704067200.0 + 12 * 3600, -122.4f));  // 2024-01-01
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_names_roundtrip);
  RUN_TEST(test_all_effects_stay_in_range);
  RUN_TEST(test_effects_are_deterministic_per_seed);
  RUN_TEST(test_fire_flickers_and_is_warm);
  RUN_TEST(test_sun_dark_at_night_bright_at_noon);
  RUN_TEST(test_sunset_is_warm_and_dimmer_than_noon);
  RUN_TEST(test_sky_events_stable_and_varied);
  RUN_TEST(test_sky_level_monotonic_through_twilight);
  RUN_TEST(test_sunset_ramp_finishes);
  RUN_TEST(test_month_of);
  return UNITY_END();
}
