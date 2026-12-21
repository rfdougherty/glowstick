#if defined(ESP32)
#include "leds.h"

#include <Arduino.h>

#include "board_pins.h"

namespace {

// The driver was validated at 500 Hz (README measurements); the constant-current stage has a
// 1 kΩ gate resistor, so very short pulses round off. 14 bits gives smooth low-end dimming.
constexpr uint32_t kFreq = 500;
uint8_t bits = 14;
uint32_t maxCount = (1u << 14) - 1;
float last[leds::kChannels] = {};
bool ok = false;

}  // namespace

namespace leds {

bool begin() {
  // Drive low first so nothing flashes while the timers come up (the board has pull-downs too).
  for (uint8_t p : pins::kLed) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }
  ok = true;
  for (uint8_t p : pins::kLed) {
    if (!ledcAttach(p, kFreq, bits)) {
      Serial.printf("[leds] ledcAttach(%u, %lu Hz, %u bits) failed\n", p, (unsigned long)kFreq, bits);
      ok = false;
    }
  }
  off();
  return ok;
}

void write(const float duty[kChannels]) {
  if (!ok) return;
  for (int i = 0; i < kChannels; i++) {
    float d = duty[i];
    if (!(d > 0.0f)) d = 0.0f;   // also catches NaN
    if (d > kMaxDuty) d = kMaxDuty;
    last[i] = d;
    ledcWrite(pins::kLed[i], (uint32_t)lroundf(d * maxCount));
  }
}

void off() {
  const float z[kChannels] = {};
  write(z);
}

void applied(float out[kChannels]) {
  for (int i = 0; i < kChannels; i++) out[i] = last[i];
}

uint32_t pwmMax() { return maxCount; }
uint32_t pwmFreq() { return kFreq; }

}  // namespace leds
#endif
