#include "ha_mqtt.h"

#include <ArduinoJson.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace ha {

namespace {

std::string t(const Ids& ids, const char* suffix) { return ids.base + "/" + suffix; }

void device(JsonObject d, const Ids& ids) {
  d["identifiers"].to<JsonArray>().add(ids.node);
  d["name"] = ids.name;
  d["manufacturer"] = "Glowstick (DIY)";
  d["model"] = ids.model;
  d["sw_version"] = ids.swVersion;
}

JsonDocument base(const Ids& ids, const char* object, const char* name) {
  JsonDocument d;
  d["~"] = ids.base;
  if (name) d["name"] = name;
  else d["name"] = nullptr;  // the device's own name (main entity)
  d["unique_id"] = ids.node + "_" + object;
  d["availability_topic"] = "~/status";
  device(d["device"].to<JsonObject>(), ids);
  return d;
}

Msg config(const Ids& ids, const char* component, const char* object, const JsonDocument& d) {
  Msg m;
  m.topic = std::string("homeassistant/") + component + "/" + ids.node + "/" + object + "/config";
  serializeJson(d, m.payload);
  return m;
}

bool topicIs(const Ids& ids, const char* topic, size_t n, const char* suffix) {
  const std::string want = t(ids, suffix);
  return n == want.size() && memcmp(topic, want.data(), n) == 0;
}

bool parseNumber(const char* data, size_t n, float& v) {
  char buf[24];
  if (!data || n == 0 || n >= sizeof buf) return false;
  memcpy(buf, data, n);
  buf[n] = 0;
  char* end = nullptr;
  v = strtof(buf, &end);
  if (!end || end == buf) return false;
  while (*end == ' ' || *end == '\n' || *end == '\r') ++end;
  return *end == 0 && std::isfinite(v);
}

Msg number(const Ids& ids, const char* object, const char* name, const char* cmd, const char* key, float lo,
           float hi, const char* unit, const char* icon) {
  JsonDocument d = base(ids, object, name);
  d["command_topic"] = std::string("~/") + cmd;
  d["state_topic"] = "~/state";
  d["value_template"] = std::string("{{ value_json.") + key + " }}";
  d["min"] = lo;
  d["max"] = hi;
  d["step"] = 1;
  d["mode"] = "slider";
  if (unit) d["unit_of_measurement"] = unit;
  d["icon"] = icon;
  return config(ids, "number", object, d);
}

}  // namespace

std::vector<std::string> commandTopics(const Ids& ids) {
  return {t(ids, "light/set"), t(ids, "speed/set"), t(ids, "intensity/set"), t(ids, "duration/set")};
}
std::string lightStateTopic(const Ids& ids) { return t(ids, "light"); }
std::string stateTopic(const Ids& ids) { return t(ids, "state"); }
std::string availabilityTopic(const Ids& ids) { return t(ids, "status"); }

std::vector<Msg> discovery(const Ids& ids) {
  std::vector<Msg> out;
  {
    JsonDocument d = base(ids, "light", nullptr);
    d["schema"] = "json";
    d["command_topic"] = "~/light/set";
    d["state_topic"] = "~/light";
    d["brightness"] = true;
    d["brightness_scale"] = 255;
    JsonArray modes = d["supported_color_modes"].to<JsonArray>();
    modes.add("hs");
    modes.add("color_temp");
    d["color_temp_kelvin"] = true;
    d["min_kelvin"] = kMinKelvin;
    d["max_kelvin"] = kMaxKelvin;
    d["effect"] = true;
    JsonArray fxl = d["effect_list"].to<JsonArray>();
    for (int i = 0; i < fx::kCount; i++) fxl.add(fx::name((fx::Id)i));
    d["icon"] = "mdi:lamp";
    out.push_back(config(ids, "light", "light", d));
  }
  out.push_back(number(ids, "speed", "Effect speed", "speed/set", "speed", 0, 100, "%", "mdi:speedometer"));
  out.push_back(number(ids, "intensity", "Effect intensity", "intensity/set", "intensity", 0, 100, "%", "mdi:fire"));
  out.push_back(number(ids, "duration", "Sunrise/sunset duration", "duration/set", "duration", 1, 120, "min",
                       "mdi:timer-sand"));
  {
    JsonDocument d = base(ids, "elevation", "Sun elevation");
    d["state_topic"] = "~/state";
    d["value_template"] = "{{ value_json.elevation }}";
    d["unit_of_measurement"] = "°";
    d["state_class"] = "measurement";
    d["icon"] = "mdi:weather-sunny";
    out.push_back(config(ids, "sensor", "elevation", d));
  }
  {
    JsonDocument d = base(ids, "sky", "Sky outlook");
    d["state_topic"] = "~/state";
    d["value_template"] = "{{ value_json.sky }}";
    d["json_attributes_topic"] = "~/state";
    d["json_attributes_template"] =
        "{{ {'vividness': value_json.vividness, 'fog': value_json.fog, 'flavour': value_json.flavour, "
        "'event': value_json.sky_event} | tojson }}";
    d["icon"] = "mdi:weather-sunset";
    out.push_back(config(ids, "sensor", "sky", d));
  }
  {
    JsonDocument d = base(ids, "temp_mv", "Driver thermistor");
    d["state_topic"] = "~/state";
    d["value_template"] = "{{ value_json.temp_mv }}";
    d["unit_of_measurement"] = "mV";
    d["device_class"] = "voltage";
    d["state_class"] = "measurement";
    d["entity_category"] = "diagnostic";
    out.push_back(config(ids, "sensor", "temp_mv", d));
  }
  {
    JsonDocument d = base(ids, "rssi", "Wi-Fi signal");
    d["state_topic"] = "~/state";
    d["value_template"] = "{{ value_json.rssi }}";
    d["unit_of_measurement"] = "dBm";
    d["device_class"] = "signal_strength";
    d["state_class"] = "measurement";
    d["entity_category"] = "diagnostic";
    d["enabled_by_default"] = false;
    out.push_back(config(ids, "sensor", "rssi", d));
  }
  {
    JsonDocument d = base(ids, "uptime", "Uptime");
    d["state_topic"] = "~/state";
    d["value_template"] = "{{ value_json.uptime_s }}";
    d["unit_of_measurement"] = "s";
    d["device_class"] = "duration";
    d["entity_category"] = "diagnostic";
    d["enabled_by_default"] = false;
    out.push_back(config(ids, "sensor", "uptime", d));
  }
  return out;
}

std::string lightStateJson(const State& s) {
  JsonDocument d;
  d["state"] = s.on ? "ON" : "OFF";
  d["brightness"] = s.brightness;
  d["effect"] = fx::name(s.effect);
  if (s.mode == ColorMode::Hs) {
    d["color_mode"] = "hs";
    JsonObject c = d["color"].to<JsonObject>();
    c["h"] = std::round(s.hue * 10) / 10;
    c["s"] = std::round(s.sat * 10) / 10;
  } else {
    d["color_mode"] = "color_temp";
    d["color_temp"] = s.kelvin;
  }
  std::string out;
  serializeJson(d, out);
  return out;
}

std::string skyText(const sky::Event& e) {
  if (e.fog >= 0.6f) return "foggy";
  std::string s;
  if (e.vividness < 0.3f) s = "muted";
  else if (e.vividness < 0.55f) s = "soft";
  else if (e.vividness < 0.75f) s = "colourful";
  else s = "spectacular";
  if (e.vividness >= 0.55f) s += e.flavour < 0.5f ? " rose" : " fire";
  if (e.fog > 0) s += ", hazy";
  return s;
}

std::string stateJson(const State& s) {
  JsonDocument d;
  d["speed"] = s.speed;
  d["intensity"] = s.intensity;
  d["duration"] = s.durationMin;
  if (s.timeValid) d["elevation"] = std::round(s.elevation * 10) / 10;
  else d["elevation"] = nullptr;
  d["sky"] = skyText(s.sky);
  d["sky_event"] = s.skyMorning ? "sunrise" : "sunset";
  d["vividness"] = std::round(s.sky.vividness * 100) / 100;
  d["fog"] = std::round(s.sky.fog * 100) / 100;
  d["flavour"] = s.sky.flavour < 0.5f ? "rose" : "fire";
  d["temp_mv"] = s.tempMv;
  d["rssi"] = s.rssi;
  d["uptime_s"] = s.uptimeS;
  std::string out;
  serializeJson(d, out);
  return out;
}

bool parseLightJson(const char* data, size_t len, Command& out) {
  out = Command{};
  {
    if (!data || len == 0 || len > 1024) return false;
    JsonDocument d;
    if (deserializeJson(d, data, len) != DeserializationError::Ok || !d.is<JsonObject>()) return false;
    out.kind = Command::Kind::Light;
    if (d["state"].is<const char*>()) {
      const char* st = d["state"];
      if (!strcmp(st, "ON")) out.hasState = true, out.on = true;
      else if (!strcmp(st, "OFF")) out.hasState = true, out.on = false;
      else return false;
    }
    if (d["brightness"].is<float>()) {
      const float b = d["brightness"];
      if (!std::isfinite(b)) return false;
      out.hasBrightness = true;
      out.brightness = (uint8_t)std::clamp((int)std::lround(b), 0, 255);
    }
    if (d["color"]["h"].is<float>() && d["color"]["s"].is<float>()) {
      out.hasHs = true;
      out.hue = std::fmod(std::fmax(0.0f, d["color"]["h"].as<float>()), 360.0f);
      out.sat = std::clamp(d["color"]["s"].as<float>(), 0.0f, 100.0f);
    }
    if (d["color_temp"].is<float>()) {
      out.hasKelvin = true;
      out.kelvin = std::clamp((int)std::lround(d["color_temp"].as<float>()), kMinKelvin, kMaxKelvin);
    }
    if (d["effect"].is<const char*>()) {
      if (!fx::fromName(d["effect"], out.effect)) return false;
      out.hasEffect = true;
    }
    if (d["transition"].is<float>()) {
      out.hasTransition = true;
      out.transitionS = std::clamp(d["transition"].as<float>(), 0.0f, 3600.0f);
    }
    return true;
  }
  return false;
}

bool parseCommand(const Ids& ids, const char* topic, size_t n, const char* data, size_t len, Command& out) {
  out = Command{};
  if (topicIs(ids, topic, n, "light/set")) return parseLightJson(data, len, out);
  struct {
    const char* suffix;
    Command::Kind kind;
    float lo, hi;
  } const nums[] = {{"speed/set", Command::Kind::Speed, 0, 100},
                    {"intensity/set", Command::Kind::Intensity, 0, 100},
                    {"duration/set", Command::Kind::Duration, 1, 120}};
  for (const auto& m : nums) {
    if (!topicIs(ids, topic, n, m.suffix)) continue;
    float v;
    if (!parseNumber(data, len, v)) return false;
    out.kind = m.kind;
    out.value = std::clamp(v, m.lo, m.hi);
    return true;
  }
  return false;
}

}  // namespace ha
