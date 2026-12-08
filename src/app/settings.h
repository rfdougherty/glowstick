// Persistent settings (NVS flash via Preferences).
#pragma once
#include <Arduino.h>

#include "engine.h"

struct MqttConfig {
  bool enabled = true;
  String host = "192.168.1.10";
  uint16_t port = 1883;
  String user;
  String pass;  // write-only: never returned by any API
};

namespace settings {
engine::LightState loadLight();
void saveLight(const engine::LightState& s);
engine::Config loadConfig();
void saveConfig(const engine::Config& c);
MqttConfig loadMqtt();
void saveMqtt(const MqttConfig& m);
String loadAdminPass();  // "" = none
void saveAdminPass(const String& p);
}  // namespace settings
