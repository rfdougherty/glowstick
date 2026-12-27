// Home Assistant over MQTT: discovery, state, commands.
// ESP32 (mqtt_ha_esp32.cpp): the esp-mqtt client in a worker task of its own, so a dead broker
// can never stall the web server or the main loop.
// Pico (mqtt_ha_rp2350.cpp): PubSubClient, polled from the main loop on core 0. A connection
// attempt to a dead broker blocks the main loop for up to the TCP timeout (the LEDs, on core 1,
// and the web server, in the network interrupt, keep running).
#pragma once
#include <Arduino.h>

namespace mqtt_ha {

void begin();        // ESP32: starts the worker task; it waits for Wi-Fi by itself
void loop();         // Pico: call from the main loop (ESP32: does nothing)
void reconfigure();  // settings changed: reconnect with the new config (non-blocking)
bool connected();
String status();     // "connected", "connecting", "disabled", "waiting for Wi-Fi", ...
String nodeId();     // "glowstick_<last 6 hex of MAC>"

}  // namespace mqtt_ha
