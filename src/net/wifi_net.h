// Wi-Fi (with a setup portal on first boot), mDNS and over-the-air updates (espota).
#pragma once
#include <Arduino.h>

namespace net {

constexpr const char* kHostname = "glowstick";
constexpr const char* kSetupAp = "Glowstick-Setup";

void begin();
void loop();
bool connected();
bool portalActive();
String ip();
String ssid();
int rssi();
void resetWifi();  // forget credentials and reboot into the setup portal

}  // namespace net
