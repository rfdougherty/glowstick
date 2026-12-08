// Home Assistant over MQTT: discovery, state, commands. The esp-mqtt client lives in a worker
// task of its own so a dead broker can never stall the web server or the main loop.
#pragma once
#include <Arduino.h>

namespace mqtt_ha {

void begin();        // starts the worker task; it waits for Wi-Fi by itself
void reconfigure();  // settings changed: reconnect with the new config (non-blocking)
bool connected();
String status();     // "connected", "connecting", "disabled", "waiting for Wi-Fi", ...
String nodeId();     // "glowstick_<last 6 hex of MAC>"

}  // namespace mqtt_ha
