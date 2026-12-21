// LED PWM driver. The only code that touches the PWM hardware: leds_esp32.cpp (LEDC) or
// leds_rp2350.cpp (Pico 2 W slices).
//
// write() takes linear duty cycles 0..1 (gamma, limits and effects are applied upstream in
// src/core). Every value passes through a final hard clamp to GLOW_MAX_DUTY here, so nothing
// above it (effects, raw API, MQTT, restored state) can exceed it. The default "usb" build sets
// it to 0.35 to protect a USB port; the "lamp" build sets 1.0. On v2 the LEDs never run from
// USB, so the Pico build uses 1.0.
#pragma once
#include <cstdint>

#ifndef GLOW_MAX_DUTY
#define GLOW_MAX_DUTY 0.35f
#endif

namespace leds {

constexpr int kChannels = 7;  // LEDs driven (= color::kN); the RP2350 build holds its other pins at 0
constexpr float kMaxDuty = GLOW_MAX_DUTY;

bool begin();                           // false if a channel could not be attached
void write(const float duty[kChannels]);
void off();
void applied(float out[kChannels]);     // what was last written (after the clamp)
uint32_t pwmMax();                      // full-scale PWM count
uint32_t pwmFreq();

}  // namespace leds
