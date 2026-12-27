// Wi-Fi (with a setup portal on first boot), mDNS and over-the-air updates (espota).
// ESP32: wifi_net_esp32.cpp (WiFiManager). Pico: wifi_net_rp2350.cpp (our own setup page; the
// CYW43 driver can't run the access point and a station together).
#pragma once
#include <Arduino.h>

#include <vector>

namespace net {

constexpr const char* kHostname = "glowstick";  // ESP32 lamp: glowstick.local
constexpr const char* kSetupAp = "Glowstick-Setup";

void begin();
void loop();
bool connected();
bool portalActive();
String ip();
String ssid();
int rssi();
void resetWifi();  // forget credentials (ESP32: and reboot; Pico: the caller reboots)

// Pico setup portal: networks seen by the scan made before the access point came up.
std::vector<String> scannedNetworks();

// mDNS / DHCP name. ESP32: kHostname. Pico: "glowstick-<last 6 hex of MAC>", matching the MQTT
// node id, so it doesn't collide with the v1 lamp's glowstick.local (mDNS probing would find the
// clash and the Pico would go silent).
const char* hostname();

}  // namespace net
