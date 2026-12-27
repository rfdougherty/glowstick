#include "web.h"

#include <ArduinoJson.h>
#include <AsyncJson.h>
#include <ESPAsyncWebServer.h>
#if defined(ESP32)
#include <Update.h>
#else
#include <Updater.h>

#include "index_html.h"  // generated from data/index.html by tools/embed_html.py
#endif

#include <cmath>

#include "engine.h"
#include "flicker.h"
#include "leds.h"
#include "mqtt_ha.h"
#include "platform.h"
#include "settings.h"
#include "solar.h"
#include "version.h"
#include "wifi_net.h"

#if defined(ESP32)
// data/index.html is compiled into the firmware (board_build.embed_txtfiles in platformio.ini)
extern const char index_html_start[] asm("_binary_data_index_html_start");
#endif

namespace {

AsyncWebServer server(80);
String adminPass;
constexpr const char* kRealm = "Glowstick";
volatile bool restartPending = false;
volatile uint32_t restartAt = 0;
volatile uint32_t lastUploadMs = 0;  // non-zero while an upload is arriving
volatile bool uploadOk = false;

void requestRestart() {
  restartAt = millis() + 500;
  restartPending = true;
}

float r3(float v) { return roundf(v * 1000.0f) / 1000.0f; }

void sendJson(AsyncWebServerRequest* req, const JsonDocument& doc, int code = 200) {
  String out;
  serializeJson(doc, out);
  req->send(code, "application/json", out);
}

void sendError(AsyncWebServerRequest* req, int code, const char* msg) {
  JsonDocument d;
  d["error"] = msg;
  sendJson(req, d, code);
}

String hex(const uint8_t rgb[3]) {
  char b[8];
  snprintf(b, sizeof b, "#%02x%02x%02x", rgb[0], rgb[1], rgb[2]);
  return b;
}

void stateJson(JsonDocument& d) {
  const engine::Snapshot s = engine::snapshot();
  const engine::LightState& l = s.light;
  d["on"] = l.on;
  d["brightness"] = l.brightness;
  d["color_mode"] = l.mode == ha::ColorMode::Hs ? "hs" : "color_temp";
  d["hue"] = l.hue;
  d["sat"] = l.sat;
  d["kelvin"] = l.kelvin;
  d["effect"] = fx::name(l.effect);
  d["speed"] = l.speed;
  d["intensity"] = l.intensity;
  d["duration"] = l.durationMin;
  d["flicker"] = l.flicker;
  d["flicker_hz"] = roundf(l.flickerHz * 10) / 10;
  d["flicker_amplitude"] = l.flickerAmp;
  d["flicker_max_hz"] = flicker::kMaxHz;
  d["raw"] = s.raw;
  // What the LEDs are doing right now, logical (spectral) order.
  JsonObject out = d["out"].to<JsonObject>();
  for (int i = 0; i < color::kN; i++) out[color::primary(i).name] = r3(s.out[i]);
  uint8_t rgb[3];
  const float m = color::maxOf(s.out);
  color::toSrgb8(m > 0 ? color::scaled(s.out, 1 / m) : s.out, 1.0f, rgb);
  d["preview"] = hex(rgb);
  d["level"] = r3(m);
  d["max_duty"] = leds::kMaxDuty;
  d["time_valid"] = s.timeValid;
  d["utc"] = (uint32_t)s.utc;
  d["sun_utc"] = (uint32_t)s.sunUtc;
  d["sun_speed"] = s.sunSpeed;
  JsonObject info = d["info"].to<JsonObject>();
  info["elevation"] = roundf(s.info.elevation * 10) / 10;
  info["morning"] = s.info.morning;
  info["progress"] = r3(s.info.progress);
  info["sky"] = ha::skyText(s.info.event);
  info["vividness"] = r3(s.info.event.vividness);
  info["fog"] = r3(s.info.event.fog);
  info["flavour"] = r3(s.info.event.flavour);
  d["temp_mv"] = s.tempMv;
  d["fps"] = roundf(s.fps);
  JsonArray fxl = d["effects"].to<JsonArray>();
  for (int i = 0; i < fx::kCount; i++) fxl.add(fx::name((fx::Id)i));
}

void configJson(JsonDocument& d) {
  const engine::Config c = engine::config();
  d["lat"] = c.lat;
  d["lon"] = c.lon;
  d["night_level"] = c.nightLevel;
  d["total_max"] = c.limits.totalMax;
  d["transition"] = c.defaultTransitionS;
  d["version"] = GLOW_FW_VERSION;
  d["variant"] = GLOW_VARIANT;
  d["notes"] = GLOW_FW_NOTES;
  d["built"] = GLOW_FW_BUILT;
  d["max_duty"] = leds::kMaxDuty;
  d["partition"] = plat::firmwareSlot();
  d["ip"] = net::ip();
  d["ssid"] = net::ssid();
  d["rssi"] = net::rssi();
  d["uptime_s"] = (uint32_t)(millis() / 1000);
  d["heap_free"] = plat::freeHeap();
  d["mqtt"] = mqtt_ha::status();
  d["admin_pass_set"] = adminPass.length() > 0;
}

// A day of the Sun effect, for the web page's preview strip: one sample every 10 minutes from
// local solar midnight, plus sunrise/sunset.
void sunDayJson(JsonDocument& d, double at) {
  const engine::Config c = engine::config();
  fx::Params p;
  p.lat = c.lat;
  p.lon = c.lon;
  p.nightLevel = c.nightLevel;
  const solar::Day day = solar::day(at, c.lat, c.lon);
  const double start = day.noon - 12 * 3600;
  d["start"] = (uint32_t)start;
  d["step_s"] = 600;
  d["noon"] = (uint32_t)day.noon;
  d["rise"] = (uint32_t)day.rise;
  d["set"] = (uint32_t)day.set;
  JsonArray cols = d["colors"].to<JsonArray>();
  JsonArray lev = d["levels"].to<JsonArray>();
  JsonArray el = d["elevation"].to<JsonArray>();
  for (int i = 0; i <= 144; i++) {
    fx::Info info;
    const color::Chan ch = fx::sunAt(start + i * 600.0, p, &info);
    const float m = color::maxOf(ch);
    uint8_t rgb[3];
    color::toSrgb8(m > 0 ? color::scaled(ch, 1 / m) : ch, 1.0f, rgb);
    cols.add(hex(rgb));
    lev.add(r3(color::toXyz(ch).Y));
    el.add(roundf(info.elevation * 10) / 10);
    if (i == 72) {
      d["sky_am"] = ha::skyText(sky::drawEvent(solar::solarDayNumber(day.noon, c.lon), true, fx::monthOf(day.noon, c.lon)));
      d["sky_pm"] = ha::skyText(sky::drawEvent(solar::solarDayNumber(day.noon, c.lon), false, fx::monthOf(day.noon, c.lon)));
    }
  }
}

void addJsonPost(const char* uri, ArJsonRequestHandlerFunction fn) {
  auto* h = new AsyncCallbackJsonWebHandler(uri, fn);
  h->setMethod(HTTP_POST);
  server.addHandler(h);
}

}  // namespace

namespace web {

void loop() {
  const uint32_t last = lastUploadMs;
  if (last && !restartPending && (int32_t)(millis() - last) > 30000) {
    Serial.println("[ota] upload stalled for 30 s: aborting and rebooting into the current firmware");
    lastUploadMs = 0;
    requestRestart();
  }
  if (restartPending && (int32_t)(millis() - restartAt) >= 0) {
    leds::off();
    settings::flush();  // e.g. forgotten Wi-Fi credentials
    plat::restart();
  }
}

void begin() {
  adminPass = settings::loadAdminPass();
  server.addMiddleware([](AsyncWebServerRequest* req, ArMiddlewareNext next) {
    if (adminPass.length() && !req->authenticate("admin", adminPass.c_str(), kRealm)) {
      return req->requestAuthentication(AsyncAuthType::AUTH_DIGEST, kRealm);
    }
    next();
  });

  server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
    AsyncWebServerResponse* r = req->beginResponse(200, "text/html", index_html_start);
    r->addHeader("Cache-Control", "no-cache");
    req->send(r);
  });

  // ---- light: same JSON as Home Assistant's light/set, plus speed/intensity/duration
  server.on("/api/state", HTTP_GET, [](AsyncWebServerRequest* req) {
    JsonDocument d;
    stateJson(d);
    sendJson(req, d);
  });
  addJsonPost("/api/light", [](AsyncWebServerRequest* req, JsonVariant& b) {
    String body;
    serializeJson(b, body);
    ha::Command c;
    if (!ha::parseLightJson(body.c_str(), body.length(), c))
      return sendError(req, 400, "bad light command (see docs/API.md)");
    engine::apply(c);
    struct {
      const char* key;
      ha::Command::Kind kind;
      float lo, hi;
    } const nums[] = {{"speed", ha::Command::Kind::Speed, 0, 100},
                      {"intensity", ha::Command::Kind::Intensity, 0, 100},
                      {"duration", ha::Command::Kind::Duration, 1, 120}};
    for (auto& n : nums) {
      if (!b[n.key].is<float>()) continue;
      ha::Command k;
      k.kind = n.kind;
      k.value = constrain(b[n.key].as<float>(), n.lo, n.hi);
      engine::apply(k);
    }
    // Flicker overlay: {"flicker": true, "flicker_hz": 40, "flicker_amplitude": 50}
    if (b["flicker"].is<bool>() || b["flicker_hz"].is<float>() || b["flicker_amplitude"].is<float>()) {
      const engine::LightState l = engine::light();
      const bool on = b["flicker"].is<bool>() ? b["flicker"].as<bool>() : l.flicker;
      const float hz = b["flicker_hz"].is<float>() ? b["flicker_hz"].as<float>() : l.flickerHz;
      const float amp = b["flicker_amplitude"].is<float>() ? b["flicker_amplitude"].as<float>() : l.flickerAmp;
      engine::setFlicker(on, hz, (uint8_t)lroundf(std::isfinite(amp) ? constrain(amp, 0.0f, 100.0f) : 0.0f));
    }
    JsonDocument d;
    stateJson(d);
    sendJson(req, d);
  });

  // ---- low level: exact per-LED duties (0..1), by LED name, or an array in spectral order
  addJsonPost("/api/channels", [](AsyncWebServerRequest* req, JsonVariant& b) {
    color::Chan duty{};
    if (b["duty"].is<JsonArray>()) {
      JsonArray a = b["duty"];
      if (a.size() != color::kN) return sendError(req, 400, "duty needs 7 values");
      for (int i = 0; i < color::kN; i++) duty[i] = a[i] | 0.0f;
    } else if (b.is<JsonObject>()) {
      const engine::Snapshot s = engine::snapshot();
      duty = s.raw ? s.out : color::Chan{};  // unnamed LEDs keep their raw value
      bool any = false;
      for (int i = 0; i < color::kN; i++) {
        const char* n = color::primary(i).name;
        if (b[n].is<float>()) duty[i] = b[n].as<float>(), any = true;
      }
      if (!any) return sendError(req, 400, "give duty:[7] or LED names (royal_blue, blue, cyan, green, lime, amber, red)");
    }
    engine::setRaw(duty);
    JsonDocument d;
    stateJson(d);
    sendJson(req, d);
  });

  // ---- sun
  server.on("/api/sun/day", HTTP_GET, [](AsyncWebServerRequest* req) {
    double at = engine::nowUtc();
    if (req->hasParam("t")) at = req->getParam("t")->value().toDouble();
    if (!engine::timeValid() && !req->hasParam("t")) return sendError(req, 503, "clock not set yet");
    JsonDocument d;
    sunDayJson(d, at);
    sendJson(req, d);
  });
  // Time-lapse: {"speed":720,"start":"sunrise"|"sunset"|"now"|<unix>}; {"speed":1} = real time.
  addJsonPost("/api/sun/clock", [](AsyncWebServerRequest* req, JsonVariant& b) {
    const float speed = constrain(b["speed"] | 1.0f, 1.0f, 10000.0f);
    double start = 0;
    if (speed != 1) {
      const engine::Config c = engine::config();
      const solar::Day day = solar::day(engine::nowUtc(), c.lat, c.lon);
      if (b["start"].is<const char*>()) {
        const String s = b["start"].as<const char*>();
        if (s == "sunrise") start = day.rise - 3600;
        else if (s == "sunset") start = day.set - 2400;
        else if (s == "noon") start = day.noon;
      } else if (b["start"].is<double>()) {
        start = b["start"].as<double>();
      }
    }
    engine::setSunClock(speed, start);
    JsonDocument d;
    stateJson(d);
    sendJson(req, d);
  });

  // ---- config
  server.on("/api/config", HTTP_GET, [](AsyncWebServerRequest* req) {
    JsonDocument d;
    configJson(d);
    sendJson(req, d);
  });
  addJsonPost("/api/config", [](AsyncWebServerRequest* req, JsonVariant& b) {
    engine::Config c = engine::config();
    if (b["lat"].is<float>()) c.lat = constrain(b["lat"].as<float>(), -90.0f, 90.0f);
    if (b["lon"].is<float>()) c.lon = constrain(b["lon"].as<float>(), -180.0f, 180.0f);
    if (b["night_level"].is<float>()) c.nightLevel = constrain(b["night_level"].as<float>(), 0.0f, 0.2f);
    if (b["total_max"].is<float>()) c.limits.totalMax = constrain(b["total_max"].as<float>(), 0.1f, 7.0f);
    if (b["transition"].is<float>()) c.defaultTransitionS = constrain(b["transition"].as<float>(), 0.0f, 30.0f);
    engine::setConfig(c);
    settings::saveConfig(c);
    JsonDocument d;
    configJson(d);
    sendJson(req, d);
  });

  // ---- Home Assistant (MQTT). The password is write-only.
  server.on("/api/mqtt", HTTP_GET, [](AsyncWebServerRequest* req) {
    const MqttConfig m = settings::loadMqtt();
    JsonDocument d;
    d["enabled"] = m.enabled;
    d["host"] = m.host;
    d["port"] = m.port;
    d["user"] = m.user;
    d["pass_set"] = m.pass.length() > 0;
    d["status"] = mqtt_ha::status();
    d["node"] = mqtt_ha::nodeId();
    sendJson(req, d);
  });
  addJsonPost("/api/mqtt", [](AsyncWebServerRequest* req, JsonVariant& b) {
    MqttConfig m = settings::loadMqtt();
    if (b["enabled"].is<bool>()) m.enabled = b["enabled"];
    if (b["host"].is<const char*>()) m.host = b["host"].as<const char*>(), m.host.trim();
    if (b["port"].is<int>()) m.port = constrain(b["port"].as<int>(), 1, 65535);
    if (b["user"].is<const char*>()) m.user = b["user"].as<const char*>();
    if (b["pass"].is<const char*>()) m.pass = b["pass"].as<const char*>();
    settings::saveMqtt(m);
    mqtt_ha::reconfigure();
    req->send(200, "application/json", "{\"ok\":true}");
  });

  // ---- admin password (HTTP Digest, user "admin"; also guards espota). "" removes it.
  addJsonPost("/api/admin", [](AsyncWebServerRequest* req, JsonVariant& b) {
    if (!b["pass"].is<const char*>()) return sendError(req, 400, "need pass");
    String p = b["pass"].as<const char*>();
    if (p.length() && p.length() < 4) return sendError(req, 400, "use at least 4 characters");
    settings::saveAdminPass(p);
    adminPass = p;
    req->send(200, "application/json", "{\"ok\":true}");
  });

  server.on("/api/reboot", HTTP_POST, [](AsyncWebServerRequest* req) {
    req->send(200, "application/json", "{\"ok\":true}");
    requestRestart();
  });
  server.on("/api/wifi/reset", HTTP_POST, [](AsyncWebServerRequest* req) {
    req->send(200, "application/json", "{\"ok\":true}");
    net::resetWifi();
    requestRestart();
  });

  // Firmware upload: curl -F "firmware=@.pio/build/lamp/firmware.bin" http://glowstick.local/update
  server.on(
      "/update", HTTP_POST,
      [](AsyncWebServerRequest* req) {
        const bool ok = uploadOk;
        uploadOk = false;
#if defined(ESP32)
        String msg = ok ? "OK, rebooting\n" : String("Update failed (") + Update.errorString() + ")\n";
#else
        String msg = ok ? "OK, rebooting\n" : String("Update failed (error ") + Update.getError() + ")\n";
#endif
        req->send(ok ? 200 : 500, "text/plain", msg);
        if (ok) requestRestart();
      },
      [](AsyncWebServerRequest* req, const String&, size_t index, uint8_t* data, size_t len, bool final) {
        if (adminPass.length() && !req->authenticate("admin", adminPass.c_str(), kRealm)) return;
        if (index == 0) {
          Serial.println("[ota] HTTP upload started");
#if defined(ESP32)
          if (!Update.begin(UPDATE_SIZE_UNKNOWN)) Update.printError(Serial);
#else
          // The Pico stages the image in LittleFS: don't start while the main loop writes settings.
          // The multipart body is a little larger than the image; end(true) accepts the shortfall.
          if (settings::flashBusy()) Serial.println("[ota] settings write in progress: retry");
          else if (!Update.begin(req->contentLength())) Update.printError(Serial);
#endif
          req->onDisconnect([]() {
            if (Update.isRunning() && !Update.isFinished()) {
              Serial.println("[ota] client disconnected mid-upload: aborting");
#if defined(ESP32)
              Update.abort();
#else
              Update.end(false);  // discards a short image
#endif
              lastUploadMs = 0;
            }
          });
        }
        lastUploadMs = millis() | 1;
        if (Update.isRunning() && !Update.hasError() && Update.write(data, len) != len) Update.printError(Serial);
        if (final) {
          lastUploadMs = 0;
          uploadOk = Update.isRunning() && !Update.hasError() && Update.end(true);
          if (uploadOk) Serial.printf("[ota] HTTP upload done: %u bytes\n", (unsigned)(index + len));
          else Update.printError(Serial);
        }
      });

  server.onNotFound([](AsyncWebServerRequest* req) { req->send(404, "text/plain", "Not found"); });
  server.begin();
}

bool uploading() { return lastUploadMs != 0; }

// Setup portal (Pico, access-point mode): pick a network, save, reboot.
void beginSetup() {
  static const char kSetupPage[] = R"glowhtml(<!doctype html><html><head><meta name=viewport content="width=device-width,initial-scale=1"><title>Glowstick setup</title>
<style>body{font:16px system-ui;margin:2em auto;max-width:26em;padding:0 1em}input,select,button{font:inherit;width:100%;margin:.3em 0 1em;padding:.4em;box-sizing:border-box}</style></head>
<body><h2>Glowstick Wi-Fi</h2><form id=f><label>Network<select id=s></select><input id=o placeholder="or type a name"></label>
<label>Password<input id=p type=password></label><button>Save and connect</button></form><p id=m></p>
<script>
fetch('/api/wifi/scan').then(r=>r.json()).then(l=>{for(const n of l){const o=document.createElement('option');o.textContent=n;s.append(o)}});
f.onsubmit=async e=>{e.preventDefault();const ssid=o.value||s.value;
const r=await(await fetch('/api/wifi',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ssid,pass:p.value})})).json();
m.textContent='Saved. The lamp reboots and joins '+ssid+'; then open http://'+r.host+'.local';};
</script></body></html>)glowhtml";
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) { req->send(200, "text/html", kSetupPage); });
  server.on("/api/wifi/scan", HTTP_GET, [](AsyncWebServerRequest* req) {
    JsonDocument d;
    JsonArray a = d.to<JsonArray>();
    for (const String& s : net::scannedNetworks()) a.add(s);
    sendJson(req, d);
  });
  addJsonPost("/api/wifi", [](AsyncWebServerRequest* req, JsonVariant& b) {
    if (!b["ssid"].is<const char*>() || !strlen(b["ssid"].as<const char*>())) return sendError(req, 400, "need ssid");
    WifiCreds w;
    w.ssid = b["ssid"].as<const char*>();
    w.pass = b["pass"] | "";
    settings::saveWifi(w);
    JsonDocument d;
    d["ok"] = true;
    d["host"] = net::hostname();
    sendJson(req, d);
    Serial.printf("[net] saved Wi-Fi '%s', rebooting\n", w.ssid.c_str());
    requestRestart();
  });
  // Phones probe these to detect a captive portal; send them to the setup page.
  server.onNotFound([](AsyncWebServerRequest* req) { req->redirect("http://192.168.4.1/"); });
  server.begin();
}

}  // namespace web
