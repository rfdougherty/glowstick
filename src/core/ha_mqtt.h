// Home Assistant MQTT discovery for the lamp: topics, payloads, command parsing.
// Pure C++ (ArduinoJson is header-only), unit-tested. The network side is src/net/mqtt_ha.cpp.
//
// Entities (one "Glowstick" device):
//   light   Glowstick            JSON schema: on/off, brightness, hs colour, colour temperature
//                                (kelvin), effect list, transition
//   number  Effect speed / Effect intensity (0-100), Ramp duration (minutes)
//   sensor  Sun elevation, Sky (today's sunset outlook), diagnostics (board temp mV, RSSI, uptime)
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "effects.h"

namespace ha {

struct Ids {
  std::string base = "glowstick";   // all topics live under this
  std::string node;                 // unique per device, e.g. "glowstick_e1d780"
  std::string name = "Glowstick";
  std::string swVersion;
  std::string model = "Glowstick 7-channel (LOLIN S3 Mini)";
};

struct Msg {
  std::string topic;
  std::string payload;
};

constexpr const char* kHaStatusTopic = "homeassistant/status";
constexpr int kMinKelvin = 1800;
constexpr int kMaxKelvin = 6500;

std::vector<std::string> commandTopics(const Ids& ids);
std::string lightStateTopic(const Ids& ids);   // JSON-schema light state
std::string stateTopic(const Ids& ids);        // everything else (numbers, sensors)
std::string availabilityTopic(const Ids& ids);

std::vector<Msg> discovery(const Ids& ids);

enum class ColorMode : uint8_t { Hs, ColorTemp };

struct State {
  bool on = false;
  uint8_t brightness = 128;  // 0..255 (HA scale)
  ColorMode mode = ColorMode::ColorTemp;
  float hue = 30, sat = 60;  // HA hs
  int kelvin = 2700;
  fx::Id effect = fx::Id::Solid;
  uint8_t speed = 50, intensity = 50;  // 0..100
  uint16_t durationMin = 30;
  // sensors
  float elevation = 0;
  bool timeValid = false;
  sky::Event sky;      // tonight's (or this morning's) sunset/sunrise
  bool skyMorning = false;
  uint32_t tempMv = 0;
  int rssi = 0;
  uint32_t uptimeS = 0;
};
std::string lightStateJson(const State& s);
std::string stateJson(const State& s);
std::string skyText(const sky::Event& e);  // "foggy", "muted", "colourful", "spectacular rose", ...

// A command from HA. Each field is applied only if its 'has' flag is set.
struct Command {
  enum class Kind : uint8_t { None, Light, Speed, Intensity, Duration } kind = Kind::None;
  bool hasState = false, on = false;
  bool hasBrightness = false;
  uint8_t brightness = 0;
  bool hasHs = false;
  float hue = 0, sat = 0;
  bool hasKelvin = false;
  int kelvin = 0;
  bool hasEffect = false;
  fx::Id effect = fx::Id::Solid;
  bool hasTransition = false;
  float transitionS = 0;
  float value = 0;  // numbers
};
// Payloads are not NUL-terminated; anything malformed returns false.
bool parseLightJson(const char* data, size_t len, Command& out);  // the light/set payload
bool parseCommand(const Ids& ids, const char* topic, size_t topicLen, const char* data, size_t dataLen, Command& out);

}  // namespace ha
