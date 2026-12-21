// LED PWM on the RP2350 (Pico 2 W): every LED pin on a hardware PWM slice, one integer clock
// divider, all slices started together so every channel switches in phase (hardware.md §2.1).
#if defined(ARDUINO_ARCH_RP2040)
#include <Arduino.h>
#include <hardware/clocks.h>
#include <hardware/pwm.h>

#include <cmath>

#include "board_pins.h"
#include "leds.h"

namespace {

// The PAM2804's recommended dimming frequency. At 150 MHz: divider 5, TOP 59,999 = exactly
// 500 Hz with 60,000 steps.
constexpr uint32_t kFreq = 500;
uint32_t fullScale = 0;  // TOP + 1: a compare level of fullScale is 100% duty
uint32_t divider = 1;
float last[leds::kChannels] = {};
bool ok = false;

}  // namespace

namespace leds {

bool begin() {
  // Drive low first so nothing flashes while PWM comes up (the board has pull-downs too).
  for (uint8_t p : pins::kLed) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }
  // An integer divider (a fractional one jitters the PWM clock): the smallest that fits TOP in
  // 16 bits.
  const uint64_t clk = clock_get_hz(clk_sys);
  divider = (uint32_t)((clk + kFreq * 65536ull - 1) / (kFreq * 65536ull));
  if (divider < 1) divider = 1;
  if (divider > 255) divider = 255;
  fullScale = (uint32_t)(clk / ((uint64_t)divider * kFreq));
  if (fullScale > 65536) fullScale = 65536;

  uint32_t mask = 0;
  for (uint8_t p : pins::kLed) mask |= 1u << pwm_gpio_to_slice_num(p);
  for (uint32_t s = 0; s < 32; s++) {
    if (!(mask & (1u << s))) continue;
    pwm_config c = pwm_get_default_config();
    pwm_config_set_clkdiv_int(&c, divider);
    pwm_config_set_wrap(&c, fullScale - 1);
    pwm_init(s, &c, false);  // compare levels start at 0
    pwm_set_counter(s, 0);
  }
  for (uint8_t p : pins::kLed) {
    pwm_set_gpio_level(p, 0);
    gpio_set_function(p, GPIO_FUNC_PWM);
  }
  pwm_set_mask_enabled(mask);  // one register write: every slice starts on the same clock edge
  ok = true;
  off();
  return ok;
}

void write(const float duty[kChannels]) {
  if (!ok) return;
  for (int i = 0; i < kChannels; i++) {
    float d = duty[i];
    if (!(d > 0.0f)) d = 0.0f;  // also catches NaN
    if (d > kMaxDuty) d = kMaxDuty;
    last[i] = d;
    // Double-buffered in hardware: takes effect at the next wrap, never a partial pulse.
    pwm_set_gpio_level(pins::kLed[i], (uint16_t)std::min<long>(lroundf(d * fullScale), fullScale));
  }
}

void off() {
  const float z[kChannels] = {};
  write(z);
}

void applied(float out[kChannels]) {
  for (int i = 0; i < kChannels; i++) out[i] = last[i];
}

uint32_t pwmMax() { return fullScale; }
uint32_t pwmFreq() { return fullScale ? (uint32_t)lroundf((float)clock_get_hz(clk_sys) / divider / fullScale) : 0; }

}  // namespace leds
#endif
