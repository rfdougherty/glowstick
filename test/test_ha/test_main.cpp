#include <unity.h>

#include <ArduinoJson.h>

#include <cstring>

#include "ha_mqtt.h"

void setUp() {}
void tearDown() {}

static ha::Ids ids() {
  ha::Ids i;
  i.node = "glowstick_abc123";
  i.swVersion = "0.2.0";
  return i;
}

static bool parse(const char* topic, const char* payload, ha::Command& c) {
  return ha::parseCommand(ids(), topic, strlen(topic), payload, strlen(payload), c);
}

void test_discovery_light_config() {
  auto msgs = ha::discovery(ids());
  bool found = false;
  for (auto& m : msgs) {
    if (m.topic != "homeassistant/light/glowstick_abc123/light/config") continue;
    found = true;
    JsonDocument d;
    TEST_ASSERT_TRUE(deserializeJson(d, m.payload) == DeserializationError::Ok);
    TEST_ASSERT_EQUAL_STRING("json", d["schema"]);
    TEST_ASSERT_EQUAL_STRING("~/light/set", d["command_topic"]);
    TEST_ASSERT_TRUE(d["name"].isNull());
    TEST_ASSERT_EQUAL(fx::kCount, d["effect_list"].size());
    TEST_ASSERT_EQUAL_STRING("Fire", d["effect_list"][(int)fx::Id::Fire]);
    TEST_ASSERT_TRUE(d["color_temp_kelvin"].as<bool>());
  }
  TEST_ASSERT_TRUE(found);
  for (auto& m : msgs) TEST_ASSERT_TRUE(m.payload.size() < 2000);  // fits the MQTT buffer
}

void test_parse_light_full() {
  ha::Command c;
  TEST_ASSERT_TRUE(parse("glowstick/light/set",
                         R"({"state":"ON","brightness":77,"color":{"h":20.5,"s":90},"effect":"fire","transition":2.5})", c));
  TEST_ASSERT_TRUE(c.kind == ha::Command::Kind::Light);
  TEST_ASSERT_TRUE(c.hasState && c.on);
  TEST_ASSERT_TRUE(c.hasBrightness);
  TEST_ASSERT_EQUAL(77, c.brightness);
  TEST_ASSERT_TRUE(c.hasHs);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 20.5f, c.hue);
  TEST_ASSERT_TRUE(c.hasEffect);
  TEST_ASSERT_EQUAL((int)fx::Id::Fire, (int)c.effect);
  TEST_ASSERT_TRUE(c.hasTransition);
  TEST_ASSERT_FALSE(c.hasKelvin);
}

void test_parse_light_partial_and_clamped() {
  ha::Command c;
  TEST_ASSERT_TRUE(parse("glowstick/light/set", R"({"color_temp":12000})", c));
  TEST_ASSERT_FALSE(c.hasState);
  TEST_ASSERT_TRUE(c.hasKelvin);
  TEST_ASSERT_EQUAL(ha::kMaxKelvin, c.kelvin);
  TEST_ASSERT_TRUE(parse("glowstick/light/set", R"({"state":"OFF"})", c));
  TEST_ASSERT_TRUE(c.hasState && !c.on);
}

void test_parse_rejects_garbage() {
  ha::Command c;
  TEST_ASSERT_FALSE(parse("glowstick/light/set", "ON", c));
  TEST_ASSERT_FALSE(parse("glowstick/light/set", R"({"state":"MAYBE"})", c));
  TEST_ASSERT_FALSE(parse("glowstick/light/set", R"({"effect":"Disco"})", c));
  TEST_ASSERT_FALSE(parse("glowstick/speed/set", "fast", c));
  TEST_ASSERT_FALSE(parse("other/light/set", R"({"state":"ON"})", c));
}

void test_parse_numbers() {
  ha::Command c;
  TEST_ASSERT_TRUE(parse("glowstick/speed/set", "72", c));
  TEST_ASSERT_TRUE(c.kind == ha::Command::Kind::Speed);
  TEST_ASSERT_EQUAL_FLOAT(72, c.value);
  TEST_ASSERT_TRUE(parse("glowstick/duration/set", "500", c));
  TEST_ASSERT_EQUAL_FLOAT(120, c.value);
}

void test_state_json() {
  ha::State s;
  s.on = true;
  s.mode = ha::ColorMode::Hs;
  s.hue = 200;
  s.sat = 50;
  s.effect = fx::Id::Aurora;
  JsonDocument d;
  deserializeJson(d, ha::lightStateJson(s));
  TEST_ASSERT_EQUAL_STRING("ON", d["state"]);
  TEST_ASSERT_EQUAL_STRING("hs", d["color_mode"]);
  TEST_ASSERT_EQUAL_STRING("Aurora", d["effect"]);
  TEST_ASSERT_EQUAL_FLOAT(200, d["color"]["h"].as<float>());
  sky::Event e;
  e.vividness = 0.9f;
  e.flavour = 0.8f;
  TEST_ASSERT_EQUAL_STRING("spectacular fire", ha::skyText(e).c_str());
  e.fog = 0.8f;
  TEST_ASSERT_EQUAL_STRING("foggy", ha::skyText(e).c_str());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_discovery_light_config);
  RUN_TEST(test_parse_light_full);
  RUN_TEST(test_parse_light_partial_and_clamped);
  RUN_TEST(test_parse_rejects_garbage);
  RUN_TEST(test_parse_numbers);
  RUN_TEST(test_state_json);
  return UNITY_END();
}
