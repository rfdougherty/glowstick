#if defined(ESP32)
#include "mqtt_ha.h"

#include <WiFi.h>
#include <mqtt_client.h>

#include "engine.h"
#include "ha_mqtt.h"
#include "settings.h"
#include "version.h"
#include "wifi_net.h"

namespace {

esp_mqtt_client_handle_t client = nullptr;
ha::Ids ids;
MqttConfig cfg;
String uri;  // must outlive the client config

volatile bool reconfigReq = true;
volatile bool isConnected = false;
volatile bool announceReq = false;
volatile bool publishNow = false;
const char* statusText = "starting";

void handleData(esp_mqtt_event_handle_t e) {
  if (e->current_data_offset != 0 || e->data_len != e->total_data_len) return;  // fragmented: not ours
  const std::string topic(e->topic, e->topic_len);
  if (topic == ha::kHaStatusTopic) {
    if (e->data_len == 6 && !memcmp(e->data, "online", 6)) announceReq = true;  // HA restarted
    return;
  }
  ha::Command c;
  if (!ha::parseCommand(ids, e->topic, e->topic_len, e->data, e->data_len, c)) {
    if (e->data_len) Serial.printf("[mqtt] ignored %.*s: %.*s\n", e->topic_len, e->topic, e->data_len, e->data);
    return;
  }
  engine::apply(c);
  publishNow = true;
}

void onEvent(void*, esp_event_base_t, int32_t id, void* data) {
  auto* e = static_cast<esp_mqtt_event_handle_t>(data);
  switch ((esp_mqtt_event_id_t)id) {
    case MQTT_EVENT_CONNECTED:
      isConnected = true;
      announceReq = true;
      statusText = "connected";
      Serial.printf("[mqtt] connected to %s\n", uri.c_str());
      break;
    case MQTT_EVENT_DISCONNECTED:
      if (isConnected) {
        Serial.println("[mqtt] disconnected");
        statusText = "reconnecting";
      }
      isConnected = false;
      break;
    case MQTT_EVENT_DATA: handleData(e); break;
    case MQTT_EVENT_ERROR: {
      const char* reason = statusText;
      if (e->error_handle && e->error_handle->error_type == MQTT_ERROR_TYPE_CONNECTION_REFUSED) {
        const int rc = e->error_handle->connect_return_code;
        reason = (rc == MQTT_CONNECTION_REFUSE_NOT_AUTHORIZED || rc == MQTT_CONNECTION_REFUSE_BAD_USERNAME)
                     ? "refused: check user/password"
                     : "refused by broker";
      } else if (!isConnected) {
        reason = "can't reach broker";
      }
      if (reason != statusText) Serial.printf("[mqtt] %s\n", reason);
      statusText = reason;
      break;
    }
    default: break;
  }
}

void stopClient() {
  if (!client) return;
  esp_mqtt_client_stop(client);
  esp_mqtt_client_destroy(client);
  client = nullptr;
  isConnected = false;
}

void startClient() {
  uri = "mqtt://" + cfg.host + ":" + String(cfg.port);
  static const std::string availTopic = ha::availabilityTopic(ids);
  static const std::string clientId = ids.node;
  esp_mqtt_client_config_t c = {};
  c.broker.address.uri = uri.c_str();
  c.credentials.client_id = clientId.c_str();
  if (cfg.user.length()) c.credentials.username = cfg.user.c_str();
  if (cfg.pass.length()) c.credentials.authentication.password = cfg.pass.c_str();
  c.session.last_will.topic = availTopic.c_str();
  c.session.last_will.msg = "offline";
  c.session.last_will.msg_len = 7;
  c.session.last_will.qos = 1;
  c.session.last_will.retain = 1;
  c.session.keepalive = 30;
  c.network.reconnect_timeout_ms = 10000;
  c.network.timeout_ms = 5000;
  c.buffer.size = 2048;
  c.buffer.out_size = 2048;
  c.task.stack_size = 6144;
  client = esp_mqtt_client_init(&c);
  if (!client) {
    statusText = "client init failed";
    return;
  }
  esp_mqtt_client_register_event(client, MQTT_EVENT_ANY, onEvent, nullptr);
  esp_mqtt_client_start(client);
  statusText = "connecting";
  Serial.printf("[mqtt] connecting to %s as %s\n", uri.c_str(), clientId.c_str());
}

bool pub(const std::string& topic, const std::string& payload, bool retain) {
  const int id = esp_mqtt_client_publish(client, topic.c_str(), payload.data(), payload.size(), 1, retain);
  if (id < 0) Serial.printf("[mqtt] publish to %s failed (%d)\n", topic.c_str(), id);
  return id >= 0;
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
  // Sun sensors follow the real sun even when another effect is playing.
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
  for (auto& t : ha::commandTopics(ids)) esp_mqtt_client_subscribe(client, t.c_str(), 1);
  esp_mqtt_client_subscribe(client, ha::kHaStatusTopic, 1);
  bool ok = true;
  for (auto& m : ha::discovery(ids)) ok &= pub(m.topic, m.payload, true);
  ok &= pub(ha::availabilityTopic(ids), "online", true);
  publishNow = true;
  Serial.printf("[mqtt] announced to Home Assistant%s\n", ok ? "" : " WITH ERRORS");
}

void worker(void*) {
  std::string lastLight, lastState;
  uint32_t lastStateMs = 0, lastCheckMs = 0, lastRev = 0;
  for (;;) {
    delay(100);
    if (reconfigReq) {
      reconfigReq = false;
      stopClient();
      cfg = settings::loadMqtt();
      if (!cfg.enabled || !cfg.host.length()) {
        statusText = "disabled";
        continue;
      }
      statusText = "waiting for Wi-Fi";
    }
    if (!cfg.enabled || !cfg.host.length()) continue;
    if (!client) {
      if (!net::connected()) {
        statusText = "waiting for Wi-Fi";
        continue;
      }
      startClient();
      continue;
    }
    if (!isConnected) continue;
    if (announceReq) {
      announceReq = false;
      announce();
      lastLight.clear();
      lastState.clear();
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
  xTaskCreatePinnedToCore(worker, "mqtt_ha", 6144, nullptr, 2, nullptr, 0);
}

void loop() {}  // the worker task does it all
void reconfigure() { reconfigReq = true; }
bool connected() { return isConnected; }
String status() { return statusText; }
String nodeId() { return ids.node.c_str(); }

}  // namespace mqtt_ha
#endif
