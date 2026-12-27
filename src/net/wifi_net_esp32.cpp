#if defined(ESP32)
#include "wifi_net.h"

#include <ArduinoOTA.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include <WiFiManager.h>

#include "leds.h"
#include "settings.h"
#include "web.h"

namespace {
WiFiManager wm;
bool servicesUp = false;
bool portalUp = false;
uint32_t startedAt = 0;
constexpr uint32_t kPortalAfterMs = 60000;

void startPortal() {
  portalUp = true;
  WiFi.mode(WIFI_AP_STA);  // keep retrying the saved network while the portal runs
  wm.startConfigPortal(net::kSetupAp);
  Serial.printf("[net] setup portal: join Wi-Fi '%s' and open http://192.168.4.1\n", net::kSetupAp);
}

void startServices() {
  servicesUp = true;
  MDNS.begin(net::hostname());
  MDNS.addService("http", "tcp", 80);

  ArduinoOTA.setHostname(net::hostname());
  ArduinoOTA.setMdnsEnabled(false);  // we already run mDNS
  const String adminPass = settings::loadAdminPass();
  if (adminPass.length()) ArduinoOTA.setPassword(adminPass.c_str());
  ArduinoOTA.onStart([]() { Serial.println("[ota] espota upload started"); });
  ArduinoOTA.onEnd([]() {
    leds::off();
    Serial.println("[ota] espota upload done, rebooting");
  });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("[ota] espota error %d\n", (int)e); });
  ArduinoOTA.begin();

  web::begin();
  Serial.printf("[net] connected: http://%s.local  (%s)\n", net::hostname(), WiFi.localIP().toString().c_str());
}
}  // namespace

namespace net {

void begin() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(hostname());
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);
  wm.setConfigPortalBlocking(false);  // the lamp keeps running while the portal is up
  wm.setConfigPortalTimeout(0);
  wm.setTitle("Glowstick");
  startedAt = millis();
  if (wm.getWiFiIsSaved()) {
    WiFi.begin();  // connect in the background with saved credentials
    Serial.printf("[net] connecting to '%s'...\n", wm.getWiFiSSID().c_str());
  } else {
    startPortal();
  }
}

void loop() {
  if (servicesUp) {
    ArduinoOTA.handle();
    web::loop();
    return;
  }
  if (WiFi.status() == WL_CONNECTED) {
    if (portalUp) wm.stopConfigPortal();
    portalUp = false;
    startServices();
    return;
  }
  if (portalUp) wm.process();
  else if (millis() - startedAt > kPortalAfterMs) startPortal();  // saved network unreachable
}

bool connected() { return WiFi.status() == WL_CONNECTED; }
bool portalActive() { return portalUp; }
String ip() { return WiFi.localIP().toString(); }
String ssid() { return WiFi.SSID(); }
int rssi() { return WiFi.RSSI(); }

const char* hostname() { return kHostname; }
void resetWifi() {
  leds::off();
  wm.resetSettings();
  delay(200);
  ESP.restart();
}

}  // namespace net
#endif
