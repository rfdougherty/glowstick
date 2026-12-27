// The few things the app layer needs from the chip: a cross-core mutex, the render loop's
// core and tick, a hardware random number, restart. One implementation per target:
// platform_esp32.cpp (Arduino-ESP32, FreeRTOS) and platform_rp2350.cpp (arduino-pico, Pico 2 W).
#pragma once
#include <Arduino.h>

#include <cstdint>

namespace plat {

uint32_t random32();
[[noreturn]] void restart();

// A short human-readable description of the chip, clock and board (console 'info').
String info();

// Millivolts on the board temperature sense input, or 0 if the board has none.
uint32_t boardTempMv();

uint32_t freeHeap();
const char* firmwareSlot();  // ESP32: the running OTA partition; Pico: "pico" (single image)

// Lock usable from both cores. init() before first use. Hold it briefly (copying state): on the
// RP2350 it is a critical section (interrupts off on this core plus a hardware spinlock), because
// the network stack runs in an interrupt on core 0 and a sleeping mutex would deadlock it there.
class Mutex {
 public:
  void init();
  void lock();
  void unlock();

 private:
  alignas(8) uint8_t storage_[32] = {};
};

// Runs fn() on the real-time core (core 1). fn never returns.
void startRender(void (*fn)());

// A fixed-rate tick for the render loop. Construct it on the render core; wait() blocks until
// the next period boundary (skipping missed ones, never bursting to catch up).
class Periodic {
 public:
  explicit Periodic(uint32_t periodUs);
  void wait();

 private:
  uint32_t periodUs_;
  uint64_t next_ = 0;
};

}  // namespace plat
