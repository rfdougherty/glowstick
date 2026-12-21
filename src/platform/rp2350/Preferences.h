// A small stand-in for Arduino-ESP32's Preferences (NVS) on arduino-pico, so settings.cpp is the
// same on both chips. Each namespace is one JSON file in LittleFS (/prefs/<namespace>.json),
// written by end() if anything changed. Not thread-safe: use from one core.
#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

class Preferences {
 public:
  bool begin(const char* name, bool readOnly = false);
  void end();
  bool isKey(const char* key);

  bool getBool(const char* key, bool dflt = false) { return get<bool>(key, dflt); }
  uint8_t getUChar(const char* key, uint8_t dflt = 0) { return get<uint8_t>(key, dflt); }
  uint16_t getUShort(const char* key, uint16_t dflt = 0) { return get<uint16_t>(key, dflt); }
  float getFloat(const char* key, float dflt = NAN) { return get<float>(key, dflt); }
  String getString(const char* key, const String& dflt = String()) {
    return doc_[key].is<const char*>() ? String(doc_[key].as<const char*>()) : dflt;
  }

  size_t putBool(const char* key, bool v) { return put(key, v); }
  size_t putUChar(const char* key, uint8_t v) { return put(key, v); }
  size_t putUShort(const char* key, uint16_t v) { return put(key, v); }
  size_t putFloat(const char* key, float v) { return put(key, v); }
  size_t putString(const char* key, const String& v) { return put(key, v.c_str()); }

 private:
  template <typename T>
  T get(const char* key, T dflt) {
    return doc_[key].is<T>() ? doc_[key].as<T>() : dflt;
  }
  template <typename T>
  size_t put(const char* key, T v) {
    if (readOnly_) return 0;
    if (!(doc_[key].is<T>() && doc_[key].as<T>() == v)) {
      doc_[key] = v;
      dirty_ = true;
    }
    return 1;
  }

  String path_;
  JsonDocument doc_;
  bool open_ = false, dirty_ = false, readOnly_ = false;
};
