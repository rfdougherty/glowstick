#include "settings.h"

#include <Preferences.h>

#include <cmath>

#include "flicker.h"

namespace {

float finiteOr(float v, float dflt, float lo, float hi) { return std::isfinite(v) ? constrain(v, lo, hi) : dflt; }

}  // namespace

namespace settings {

// Light state is saved by the main loop a few seconds after it settles (flash wear).
engine::LightState loadLight() {
  engine::LightState s;
  Preferences p;
  p.begin("light", false);
  s.on = p.getBool("on", s.on);
  s.brightness = p.getUChar("bri", s.brightness);
  s.mode = (ha::ColorMode)p.getUChar("mode", (uint8_t)s.mode);
  s.hue = finiteOr(p.getFloat("hue", s.hue), 30, 0, 360);
  s.sat = finiteOr(p.getFloat("sat", s.sat), 60, 0, 100);
  s.kelvin = constrain(p.getUShort("k", s.kelvin), ha::kMinKelvin, ha::kMaxKelvin);
  const uint8_t e = p.getUChar("fx", (uint8_t)s.effect);
  s.effect = e < fx::kCount ? (fx::Id)e : fx::Id::Solid;
  s.speed = constrain(p.getUChar("spd", s.speed), 0, 100);
  s.intensity = constrain(p.getUChar("int", s.intensity), 0, 100);
  s.durationMin = constrain(p.getUShort("dur", s.durationMin), 1, 120);
  s.flickerHz = flicker::clampHz(p.getFloat("fhz", s.flickerHz));
  s.flickerAmp = constrain(p.getUChar("famp", s.flickerAmp), 0, 100);
  p.end();
  s.flicker = false;  // flicker is never on at power-up: only when asked for
  if ((uint8_t)s.mode > (uint8_t)ha::ColorMode::ColorTemp) s.mode = ha::ColorMode::ColorTemp;
  // Ramps are one-shot: after a reboot, don't restart a half-finished sunrise/sunset.
  if (s.effect == fx::Id::Sunrise || s.effect == fx::Id::Sunset) s.effect = fx::Id::Solid;
  return s;
}

void saveLight(const engine::LightState& s) {
  Preferences p;
  p.begin("light", false);
  p.putBool("on", s.on);
  p.putUChar("bri", s.brightness);
  p.putUChar("mode", (uint8_t)s.mode);
  p.putFloat("hue", s.hue);
  p.putFloat("sat", s.sat);
  p.putUShort("k", s.kelvin);
  p.putUChar("fx", (uint8_t)s.effect);
  p.putUChar("spd", s.speed);
  p.putUChar("int", s.intensity);
  p.putUShort("dur", s.durationMin);
  p.putFloat("fhz", s.flickerHz);
  p.putUChar("famp", s.flickerAmp);
  p.end();
}

engine::Config loadConfig() {
  engine::Config c;
  Preferences p;
  p.begin("cfg", false);
  c.lat = finiteOr(p.getFloat("lat", c.lat), c.lat, -90, 90);
  c.lon = finiteOr(p.getFloat("lon", c.lon), c.lon, -180, 180);
  c.nightLevel = finiteOr(p.getFloat("night", c.nightLevel), 0, 0, 0.2f);
  c.limits.totalMax = finiteOr(p.getFloat("tmax", c.limits.totalMax), 3.5f, 0.1f, 7.0f);
  c.defaultTransitionS = finiteOr(p.getFloat("trans", c.defaultTransitionS), 0.7f, 0, 30);
  p.end();
  return c;
}

void saveConfig(const engine::Config& c) {
  Preferences p;
  p.begin("cfg", false);
  p.putFloat("lat", c.lat);
  p.putFloat("lon", c.lon);
  p.putFloat("night", c.nightLevel);
  p.putFloat("tmax", c.limits.totalMax);
  p.putFloat("trans", c.defaultTransitionS);
  p.end();
}

MqttConfig loadMqtt() {
  MqttConfig m;
  Preferences p;
  p.begin("mqtt", false);
  m.enabled = p.getBool("en", m.enabled);
  if (p.isKey("host")) m.host = p.getString("host", m.host);
  m.port = p.getUShort("port", m.port);
  if (p.isKey("user")) m.user = p.getString("user", m.user);
  if (p.isKey("pass")) m.pass = p.getString("pass", m.pass);
  p.end();
  if (m.port == 0) m.port = 1883;
  return m;
}

void saveMqtt(const MqttConfig& m) {
  Preferences p;
  p.begin("mqtt", false);
  p.putBool("en", m.enabled);
  p.putString("host", m.host);
  p.putUShort("port", m.port);
  p.putString("user", m.user);
  p.putString("pass", m.pass);
  p.end();
}

String loadAdminPass() {
  Preferences p;
  p.begin("web", false);
  String s = p.isKey("pass") ? p.getString("pass", "") : String("");
  p.end();
  return s;
}

void saveAdminPass(const String& s) {
  Preferences p;
  p.begin("web", false);
  p.putString("pass", s);
  p.end();
}

}  // namespace settings
