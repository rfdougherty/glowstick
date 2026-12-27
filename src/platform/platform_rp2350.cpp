#if defined(ARDUINO_ARCH_RP2040)
#include <hardware/clocks.h>
#include <pico/critical_section.h>
#include <pico/platform.h>
#include <pico/time.h>

#include "platform.h"

namespace plat {

uint32_t random32() { return rp2040.hwrand32(); }
void restart() {
  rp2040.reboot();
  for (;;) {
  }
}

String info() {
  String s;
#if defined(PICO_RP2350)
  s = String("RP2350 stepping A") + (int)rp2350_chip_version();
#else
  s = "RP2040";
#endif
  s += String(", ") + (clock_get_hz(clk_sys) / 1000000) + " MHz, heap free " + rp2040.getFreeHeap();
#if defined(PICO_CYW43_SUPPORTED)
  s += ", Wi-Fi build";
#endif
  return s;
}

// No thermistor on the v2 board: temperature comes from the TMP117 on I2C (not ported yet).
uint32_t boardTempMv() { return 0; }
uint32_t freeHeap() { return rp2040.getFreeHeap(); }
const char* firmwareSlot() { return "pico"; }

static_assert(sizeof(critical_section_t) <= 32, "Mutex storage");
void Mutex::init() { critical_section_init(reinterpret_cast<critical_section_t*>(storage_)); }
void Mutex::lock() { critical_section_enter_blocking(reinterpret_cast<critical_section_t*>(storage_)); }
void Mutex::unlock() { critical_section_exit(reinterpret_cast<critical_section_t*>(storage_)); }

void (*volatile renderFn)() = nullptr;  // set by startRender, run by loop1

void startRender(void (*fn)()) { renderFn = fn; }

// Core 1 belongs to the render loop. Flash writes (settings, OTA) pause it: arduino-pico idles the
// other core while flash is busy (docs/design/hardware.md §3.2).
Periodic::Periodic(uint32_t periodUs) : periodUs_(periodUs) { next_ = time_us_64() + periodUs_; }
void Periodic::wait() {
  const uint64_t now = time_us_64();
  if (now > next_ + periodUs_) next_ = now;  // overran (core paused): resync, don't burst
  busy_wait_until(from_us_since_boot(next_));
  next_ += periodUs_;
}

}  // namespace plat

// arduino-pico starts core 1 when these exist.
void setup1() {}
void loop1() {
  if (auto fn = plat::renderFn) fn();  // never returns
}
#endif
