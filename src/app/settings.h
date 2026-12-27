// Persistent settings (NVS via Preferences on the ESP32; LittleFS JSON on the Pico).
//
// The light state and config are read straight from flash at boot. Everything a web or MQTT
// handler can change (config, MQTT, admin password, Wi-Fi) is cached in RAM: load*() reads the
// cache and save*() updates it, and flush() writes what changed from the main loop. On the Pico
// the web handlers run in an interrupt, where writing flash could collide with the main loop's
// own writes.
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

struct WifiCreds {  // Pico only (the ESP32 build keeps WiFiManager's own store)
  String ssid;
  String pass;
};

namespace settings {
void begin();  // fills the cache; call once in setup(), before anything uses it
engine::LightState loadLight();
void saveLight(const engine::LightState& s);  // main loop only: writes flash now
engine::Config loadConfig();
void saveConfig(const engine::Config& c);
MqttConfig loadMqtt();
void saveMqtt(const MqttConfig& m);
String loadAdminPass();  // "" = none
void saveAdminPass(const String& p);
WifiCreds loadWifi();
void saveWifi(const WifiCreds& w);
bool flush();     // main loop: write cached changes to flash; true if anything was written
bool flashBusy();  // a settings write is in progress (an OTA upload must not start now)
}  // namespace settings
