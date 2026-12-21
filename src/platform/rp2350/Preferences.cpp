#if defined(ARDUINO_ARCH_RP2040)
#include "Preferences.h"

#include <LittleFS.h>

namespace {
bool mounted = false;
bool mount() {
  if (!mounted) mounted = LittleFS.begin();  // formats an empty filesystem on first use
  return mounted;
}
}  // namespace

bool Preferences::begin(const char* name, bool readOnly) {
  end();
  path_ = String("/prefs/") + name + ".json";
  readOnly_ = readOnly;
  doc_.clear();
  dirty_ = false;
  open_ = true;
  if (!mount()) return false;
  if (File f = LittleFS.open(path_, "r")) {
    if (deserializeJson(doc_, f)) doc_.clear();  // corrupt: start from defaults
    f.close();
  }
  return true;
}

void Preferences::end() {
  if (open_ && dirty_ && mount()) {
    LittleFS.mkdir("/prefs");
    if (File f = LittleFS.open(path_, "w")) {
      serializeJson(doc_, f);
      f.close();
    }
  }
  open_ = dirty_ = false;
}

bool Preferences::isKey(const char* key) { return !doc_[key].isNull(); }
#endif
