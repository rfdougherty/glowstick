// Glowstick: a 7-channel LED art lamp. setup() once, loop() forever. The LEDs are driven by the
// engine's render loop on core 1 (src/app/engine.cpp); loop() runs networking, saving and the
// console. GLOW_HAS_NET=0 builds without Wi-Fi, web and MQTT (the Pico 2 W port so far).
#include <Arduino.h>

#ifndef GLOW_HAS_NET
#define GLOW_HAS_NET 1
#endif

#include "board_pins.h"
#include "engine.h"
#include "leds.h"
#include "platform.h"
#if GLOW_HAS_NET
#include "mqtt_ha.h"
#include "web.h"
#include "wifi_net.h"
#endif
#include "settings.h"
#include "solar.h"
#include "version.h"

namespace {

void printState() {
  const engine::Snapshot s = engine::snapshot();
  if (s.light.flicker) Serial.printf("flicker %.1f Hz, %u%% contrast\n", s.light.flickerHz, s.light.flickerAmp);
  Serial.printf("%s %s bri=%u %s fps=%.0f temp=%lumV time=%s elev=%.1f sky=%s\n  out:", s.light.on ? "ON" : "OFF",
                fx::name(s.light.effect), s.light.brightness, s.raw ? "(raw)" : "", s.fps, (unsigned long)s.tempMv,
                s.timeValid ? "ok" : "unset", s.info.elevation, ha::skyText(s.info.event).c_str());
  for (int i = 0; i < color::kN; i++) Serial.printf(" %s=%.3f", color::primary(i).name, s.out[i]);
  Serial.println();
}

void console() {
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.startsWith("solo ")) {  // solo <led name|0-6 spectral> [percent]
    int sp = line.indexOf(' ', 5);
    const String who = line.substring(5, sp > 0 ? sp : line.length());
    const float pct = sp > 0 ? line.substring(sp + 1).toFloat() : 10.0f;
    color::Chan d{};
    int idx = -1;
    for (int i = 0; i < color::kN; i++)
      if (who == color::primary(i).name || who == String(i)) idx = i;
    if (idx < 0) return (void)Serial.println("LEDs: royal_blue blue cyan green lime amber red (or 0-6)");
    d[idx] = pct / 100.0f;
    engine::setRaw(d);
  } else if (line.startsWith("fx ")) {
    fx::Id id;
    if (!fx::fromName(line.substring(3).c_str(), id)) return (void)Serial.println("unknown effect");
    ha::Command c;
    c.kind = ha::Command::Kind::Light;
    c.hasEffect = true;
    c.effect = id;
    c.hasState = c.on = true;
    engine::apply(c);
  } else if (line.startsWith("bri ")) {  // bri <0-255>
    ha::Command c;
    c.kind = ha::Command::Kind::Light;
    c.hasBrightness = true;
    c.brightness = constrain(line.substring(4).toInt(), 0, 255);
    engine::apply(c);
  } else if (line.startsWith("k ")) {  // colour temperature
    ha::Command c;
    c.kind = ha::Command::Kind::Light;
    c.hasKelvin = true;
    c.kelvin = constrain(line.substring(2).toInt(), ha::kMinKelvin, ha::kMaxKelvin);
    engine::apply(c);
  } else if (line.startsWith("hs ")) {  // hs <hue> <sat>
    int sp = line.indexOf(' ', 3);
    ha::Command c;
    c.kind = ha::Command::Kind::Light;
    c.hasHs = true;
    c.hue = line.substring(3, sp).toFloat();
    c.sat = sp > 0 ? line.substring(sp + 1).toFloat() : 100;
    engine::apply(c);
  } else if (line.startsWith("speed ") || line.startsWith("int ")) {
    ha::Command c;
    c.kind = line.startsWith("speed") ? ha::Command::Kind::Speed : ha::Command::Kind::Intensity;
    c.value = constrain(line.substring(line.indexOf(' ') + 1).toFloat(), 0.0f, 100.0f);
    engine::apply(c);
  } else if (line.startsWith("lapse")) {  // lapse <speed> [sunrise|sunset|noon]; lapse 1 = real time
    float speed = line.length() > 6 ? line.substring(6).toFloat() : 1;
    double start = 0;
    const engine::Config c = engine::config();
    const solar::Day day = solar::day(engine::nowUtc(), c.lat, c.lon);
    if (line.endsWith("sunrise")) start = day.rise - 3600;
    else if (line.endsWith("sunset")) start = day.set - 2400;
    else if (line.endsWith("noon")) start = day.noon;
    engine::setSunClock(speed < 1 ? 1 : speed, start);
  } else if (line.startsWith("flicker")) {  // flicker <hz> [amplitude %] | flicker off
    const engine::LightState l = engine::light();
    if (line == "flicker off") engine::setFlicker(false, l.flickerHz, l.flickerAmp);
    else if (line.length() > 8) {
      const String rest = line.substring(8);
      const int sp = rest.indexOf(' ');
      const float hz = rest.toFloat();
      const int amp = sp > 0 ? constrain(rest.substring(sp + 1).toInt(), 0, 100) : l.flickerAmp;
      engine::setFlicker(true, hz > 0 ? hz : l.flickerHz, (uint8_t)amp);
    } else engine::setFlicker(!l.flicker, l.flickerHz, l.flickerAmp);
  } else if (line == "on" || line == "off") {
    ha::Command c;
    c.kind = ha::Command::Kind::Light;
    c.hasState = true;
    c.on = line == "on";
    engine::apply(c);
  } else if (line == "state" || line == "s") {
  } else if (line == "info") {
    Serial.printf("%s; PWM %lu Hz, %lu steps; uptime %lu s\n", plat::info().c_str(), (unsigned long)leds::pwmFreq(),
                  (unsigned long)leds::pwmMax(), (unsigned long)(millis() / 1000));
    return;
#if GLOW_HAS_NET
  } else if (line == "mqtt") {
    Serial.printf("MQTT %s (%s)\n", mqtt_ha::status().c_str(), mqtt_ha::nodeId().c_str());
#if defined(ARDUINO_ARCH_RP2040)
  } else if (line.startsWith("wifi ")) {  // wifi <ssid> [password] (no spaces in the SSID)
    const String rest = line.substring(5);
    const int sp = rest.indexOf(' ');
    WifiCreds w;
    w.ssid = sp > 0 ? rest.substring(0, sp) : rest;
    w.pass = sp > 0 ? rest.substring(sp + 1) : String();
    settings::saveWifi(w);
    settings::flush();
    Serial.printf("saved Wi-Fi '%s', rebooting\n", w.ssid.c_str());
    delay(100);
    leds::off();
    plat::restart();
#endif
  } else if (line == "net") {
    Serial.printf("Wi-Fi %s ssid=%s ip=%s rssi=%d portal=%d\n", net::connected() ? "up" : "down", net::ssid().c_str(),
                  net::ip().c_str(), net::rssi(), net::portalActive());
#endif
  } else if (line == "reboot") {
    leds::off();
    plat::restart();
  } else if (line.length()) {
    Serial.println(
        "commands: state | on | off | bri <0-255> | k <kelvin> | hs <hue> <sat> | fx <effect> | speed <0-100> |"
        " int <0-100> | flicker <hz> [amp%] | flicker off | solo <led> [pct] | lapse <x> [sunrise|sunset|noon] |"
        " info |"
#if GLOW_HAS_NET
        " mqtt | net |"
#endif
#if defined(ARDUINO_ARCH_RP2040)
        " wifi <ssid> [pass] |"
#endif
        " reboot");
    return;
  } else {
    return;
  }
  delay(30);  // let the render loop pick it up
  printState();
}

}  // namespace

void setup() {
  Serial.begin(115200);
  leds::begin();  // LEDs off before anything else
  delay(50);
  Serial.printf("\n[glowstick] v%s (%s, max duty %.0f%%) built %s\n", GLOW_FW_VERSION, GLOW_VARIANT,
                leds::kMaxDuty * 100, GLOW_FW_BUILT);
#if GLOW_HAS_NET && defined(ESP32)
  configTzTime("UTC0", "pool.ntp.org", "time.nist.gov");  // the sun needs UTC only (Pico: NTP in net)
#endif
  color::prepare();  // before any task mixes colours
  settings::begin();
  engine::begin(settings::loadLight(), settings::loadConfig());
#if GLOW_HAS_NET
  net::begin();
  mqtt_ha::begin();
#endif
  Serial.printf("[glowstick] %s\n", plat::info().c_str());
}

void loop() {
  static uint32_t savedRev = engine::revision(), changedAt = 0, lastRev = savedRev;
#if GLOW_HAS_NET
  net::loop();
  mqtt_ha::loop();
  const bool flashFree = !web::uploading();  // the Pico stages an upload in the same filesystem
#else
  const bool flashFree = true;
#endif
  console();
  if (flashFree) settings::flush();  // changes made by the web API
  // Save the light state once it has been still for 5 s (flash wear).
  const uint32_t rev = engine::revision();
  if (rev != lastRev) {
    lastRev = rev;
    changedAt = millis();
  }
  if (flashFree && rev != savedRev && millis() - changedAt > 5000) {
    settings::saveLight(engine::light());
    savedRev = rev;
  }
  delay(5);
}
