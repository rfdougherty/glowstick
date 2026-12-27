// Wi-Fi on the Pico 2 W. Station mode with saved credentials; if there are none, or the saved
// network can't be joined within a minute, an open access point (net::kSetupAp) with a setup page
// at http://192.168.4.1. The CYW43 driver can't keep retrying the station while the access point
// runs, so with saved credentials the portal reboots after 5 idle minutes to try again. While the
// portal is up, a DNS server answers every name with 192.168.4.1, so phones see a captive portal
// and open the setup page themselves.
#if defined(ARDUINO_ARCH_RP2040)
#include <ArduinoOTA.h>
#include <DNSServer.h>
#include <SimpleMDNS.h>
#include <WiFi.h>

#include <algorithm>

#include "leds.h"
#include "platform.h"
#include "settings.h"
#include "web.h"
#include "wifi_net.h"

namespace {

enum class Mode { Connecting, Up, Portal };
Mode mode = Mode::Connecting;
uint32_t startedAt = 0, downSince = 0, lastRetry = 0;
std::vector<String> scanned;  // written before the portal starts, read-only after
char host[24] = "glowstick";  // set in net::begin() from the MAC
DNSServer dns;
const IPAddress kPortalIp(192, 168, 4, 1);
constexpr uint32_t kPortalAfterMs = 60000;
constexpr uint32_t kPortalRetryMs = 5 * 60000;
constexpr uint32_t kReconnectMs = 15000;

void startPortal() {
  mode = Mode::Portal;
  startedAt = millis();
  // Scan first (blocking, a few seconds): the station can't scan once the AP is up.
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  const int n = WiFi.scanNetworks();
  scanned.clear();
  for (int i = 0; i < n; i++) {
    const String s = WiFi.SSID(i);
    if (s.length() && std::find(scanned.begin(), scanned.end(), s) == scanned.end()) scanned.push_back(s);
  }
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(kPortalIp, kPortalIp, IPAddress(255, 255, 255, 0));
  WiFi.softAP(net::kSetupAp);
  dns.start(53, "*", kPortalIp);
  web::beginSetup();
  Serial.printf("[net] setup portal: join Wi-Fi '%s' and open http://192.168.4.1 (%d networks seen)\n", net::kSetupAp,
                (int)scanned.size());
}

void startServices() {
  mode = Mode::Up;
  NTP.begin("pool.ntp.org", "time.nist.gov");

  ArduinoOTA.setHostname(host);
  const String adminPass = settings::loadAdminPass();
  if (adminPass.length()) ArduinoOTA.setPassword(adminPass.c_str());
  ArduinoOTA.onStart([]() { Serial.println("[ota] espota upload started"); });
  ArduinoOTA.onEnd([]() {
    leds::off();
    Serial.println("[ota] espota upload done, rebooting");
  });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("[ota] espota error %d\n", (int)e); });
  ArduinoOTA.begin(true);  // also starts mDNS: <hostname>.local
  MDNS.addService("http", "tcp", 80);

  web::begin();
  Serial.printf("[net] connected: http://%s.local  (%s)\n", host, WiFi.localIP().toString().c_str());
}

void connect(const WifiCreds& w) {
  WiFi.beginNoBlock(w.ssid.c_str(), w.pass.length() ? w.pass.c_str() : nullptr);
  lastRetry = millis();
}

}  // namespace

namespace net {

void begin() {
  WiFi.mode(WIFI_STA);
  uint8_t mac[6];
  WiFi.macAddress(mac);
  snprintf(host, sizeof host, "glowstick-%02x%02x%02x", mac[3], mac[4], mac[5]);
  WiFi.setHostname(host);
  WiFi.noLowPowerMode();
  startedAt = millis();
  const WifiCreds w = settings::loadWifi();
  if (w.ssid.length()) {
    Serial.printf("[net] connecting to '%s'...\n", w.ssid.c_str());
    connect(w);
  } else {
    startPortal();
  }
}

void loop() {
  switch (mode) {
    case Mode::Up:
      ArduinoOTA.handle();
      web::loop();
      if (WiFi.status() == WL_CONNECTED) {
        downSince = 0;
      } else {
        if (!downSince) {
          downSince = millis();
          Serial.println("[net] Wi-Fi lost, reconnecting");
        }
        if (millis() - lastRetry > kReconnectMs) connect(settings::loadWifi());
      }
      break;
    case Mode::Connecting:
      if (WiFi.status() == WL_CONNECTED) startServices();
      else if (millis() - startedAt > kPortalAfterMs) startPortal();  // saved network unreachable
      break;
    case Mode::Portal:
      dns.processNextRequest();
      web::loop();
      if (settings::loadWifi().ssid.length() && WiFi.softAPgetStationNum() == 0 &&
          millis() - startedAt > kPortalRetryMs) {
        Serial.println("[net] portal idle: rebooting to retry the saved network");
        leds::off();
        plat::restart();
      }
      if (WiFi.softAPgetStationNum()) startedAt = millis();
      break;
  }
}

bool connected() { return mode == Mode::Up && WiFi.status() == WL_CONNECTED; }
bool portalActive() { return mode == Mode::Portal; }
String ip() { return mode == Mode::Portal ? WiFi.softAPIP().toString() : WiFi.localIP().toString(); }
String ssid() { return mode == Mode::Portal ? String(kSetupAp) : WiFi.SSID(); }
int rssi() { return mode == Mode::Up ? WiFi.RSSI() : 0; }
std::vector<String> scannedNetworks() { return scanned; }
const char* hostname() { return host; }

// Forgets the network; the caller (the web API) reboots once its reply has gone out, and the
// main loop writes the change to flash first.
void resetWifi() { settings::saveWifi({}); }

}  // namespace net
#endif
