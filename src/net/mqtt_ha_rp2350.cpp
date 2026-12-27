// Home Assistant over MQTT on the Pico 2 W: PubSubClient, polled from the main loop (see
// mqtt_ha.h). Same behaviour as the ESP32 worker: discovery on connect and whenever HA comes
// back online, retained state on every change and every 30 s.
#if defined(ARDUINO_ARCH_RP2040)
#include <PubSubClient.h>
#include <WiFi.h>

#include "engine.h"
#include "ha_mqtt.h"
#include "mqtt_ha.h"
#include "settings.h"
#include "version.h"
#include "wifi_net.h"

namespace {

WiFiClient tcp;
PubSubClient mq(tcp);
ha::Ids ids;
MqttConfig cfg;
std::string availTopic;

volatile bool reconfigReq = true;
volatile bool wasConnected = false;  // read by web handlers
bool announceReq = false, publishNow = false;
const char* statusText = "starting";
uint32_t lastAttempt = 0, lastStateMs = 0, lastCheckMs = 0, lastRev = 0;
std::string lastLight, lastState;
constexpr uint32_t kRetryMs = 10000;

void onMessage(char* topic, uint8_t* data, unsigned int len) {
  const size_t topicLen = strlen(topic);
  if (!strcmp(topic, ha::kHaStatusTopic)) {
    if (len == 6 && !memcmp(data, "online", 6)) announceReq = true;  // HA restarted
    return;
  }
  ha::Command c;
  if (!ha::parseCommand(ids, topic, topicLen, (const char*)data, len, c)) {
    if (len) Serial.printf("[mqtt] ignored %s: %.*s\n", topic, (int)len, (const char*)data);
    return;
  }
  engine::apply(c);
  publishNow = true;
}

bool pub(const std::string& topic, const std::string& payload, bool retain) {
  const bool ok = mq.publish(topic.c_str(), (const uint8_t*)payload.data(), payload.size(), retain);
  if (!ok) Serial.printf("[mqtt] publish to %s failed (%u bytes)\n", topic.c_str(), (unsigned)payload.size());
  return ok;
}

ha::State currentState() {
  const engine::Snapshot s = engine::snapshot();
  const engine::LightState& l = s.light;
  ha::State h;
  h.on = l.on;
  h.brightness = l.brightness;
  h.mode = l.mode;
  h.hue = l.hue;
  h.sat = l.sat;
  h.kelvin = l.kelvin;
  h.effect = l.effect;
  h.speed = l.speed;
  h.intensity = l.intensity;
  h.durationMin = l.durationMin;
  h.timeValid = s.timeValid;
  const engine::Config c = engine::config();
  fx::Params p;
  p.lat = c.lat;
  p.lon = c.lon;
  fx::Info info;
  if (s.timeValid) fx::sunAt(s.utc, p, &info);
  h.elevation = info.elevation;
  h.sky = info.event;
  h.skyMorning = info.morning;
  h.tempMv = s.tempMv;
  h.rssi = WiFi.RSSI();
  h.uptimeS = millis() / 1000;
  return h;
}

void announce() {
  for (auto& t : ha::commandTopics(ids)) pub(t, "", true);  // clear stale retained commands
  for (auto& t : ha::commandTopics(ids)) mq.subscribe(t.c_str(), 1);
  mq.subscribe(ha::kHaStatusTopic, 1);
  bool ok = true;
  for (auto& m : ha::discovery(ids)) ok &= pub(m.topic, m.payload, true);
  ok &= pub(availTopic, "online", true);
  publishNow = true;
  lastLight.clear();
  lastState.clear();
  Serial.printf("[mqtt] announced to Home Assistant%s\n", ok ? "" : " WITH ERRORS");
}

void tryConnect() {
  lastAttempt = millis();
  mq.setServer(cfg.host.c_str(), cfg.port);
  statusText = "connecting";
  const bool ok = mq.connect(ids.node.c_str(), cfg.user.length() ? cfg.user.c_str() : nullptr,
                             cfg.pass.length() ? cfg.pass.c_str() : nullptr, availTopic.c_str(), 1, true, "offline");
  if (ok) {
    wasConnected = true;
    statusText = "connected";
    Serial.printf("[mqtt] connected to %s:%u\n", cfg.host.c_str(), cfg.port);
    announce();
    return;
  }
  const int rc = mq.state();
  const char* reason = rc == MQTT_CONNECT_BAD_CREDENTIALS || rc == MQTT_CONNECT_UNAUTHORIZED ? "refused: check user/password"
                       : rc > 0                                                             ? "refused by broker"
                                                                                            : "can't reach broker";
  if (reason != statusText) Serial.printf("[mqtt] %s (%d)\n", reason, rc);
  statusText = reason;
}

}  // namespace

namespace mqtt_ha {

void begin() {
  uint8_t mac[6];
  WiFi.macAddress(mac);
  char node[32];
  snprintf(node, sizeof node, "glowstick_%02x%02x%02x", mac[3], mac[4], mac[5]);
  ids.node = node;
  ids.swVersion = GLOW_FW_VERSION;
  availTopic = ha::availabilityTopic(ids);
  mq.setBufferSize(2048);
  mq.setKeepAlive(30);
  mq.setSocketTimeout(5);
  mq.setCallback(onMessage);
  tcp.setTimeout(3000);
}

void loop() {
  if (reconfigReq) {
    reconfigReq = false;
    if (mq.connected()) mq.disconnect();
    wasConnected = false;
    cfg = settings::loadMqtt();
    lastAttempt = 0;
    statusText = cfg.enabled && cfg.host.length() ? "waiting for Wi-Fi" : "disabled";
  }
  if (!cfg.enabled || !cfg.host.length()) return;
  if (!net::connected()) {
    statusText = "waiting for Wi-Fi";
    return;
  }
  if (!mq.connected()) {
    if (wasConnected) {
      Serial.println("[mqtt] disconnected");
      wasConnected = false;
      statusText = "reconnecting";
    }
    if (!lastAttempt || millis() - lastAttempt > kRetryMs) tryConnect();
    return;
  }
  mq.loop();
  if (announceReq) {
    announceReq = false;
    announce();
  }
  const uint32_t rev = engine::revision();
  if (rev != lastRev || publishNow || millis() - lastCheckMs > 30000) {
    lastCheckMs = millis();
    publishNow = false;
    lastRev = rev;
    const ha::State h = currentState();
    const std::string ls = ha::lightStateJson(h);
    if (ls != lastLight && pub(ha::lightStateTopic(ids), ls, true)) lastLight = ls;
    const std::string ss = ha::stateJson(h);
    if ((ss != lastState || millis() - lastStateMs > 60000) && pub(ha::stateTopic(ids), ss, true)) {
      lastState = ss;
      lastStateMs = millis();
    }
  }
}

// Called from web handlers (an interrupt on the Pico): only raises a flag.
void reconfigure() { reconfigReq = true; }
bool connected() { return wasConnected; }
String status() { return statusText; }
String nodeId() { return ids.node.c_str(); }

}  // namespace mqtt_ha
#endif
