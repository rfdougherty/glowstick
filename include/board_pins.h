#pragma once
#include <cstdint>

#if defined(ARDUINO_ARCH_RP2040)
// Raspberry Pi Pico 2 W on the v2 controller board (docs/design/hardware.md §2.2).
namespace pins {

// LED driver EN pins: LED n on GPIO n-1, i.e. PWM slice n/2, channel A (even) or B (odd). All 16
// are set up as PWM and held at 0; the first leds::kChannels are driven.
constexpr uint8_t kLed[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

constexpr uint8_t kI2cSda = 20, kI2cScl = 21;  // INA228, TMP117 (not ported yet)
constexpr uint8_t kInaAlert = 16, kTmpAlert = 17;
constexpr uint8_t kLedRailEnable = 18;

}  // namespace pins

#else
// WEMOS LOLIN S3 Mini on the glowstick driver board.
namespace pins {

// LED driver gates, one per channel (the driver board's channel order, not colour order).
// Colour per channel: see kChannelColors in src/core/spectral.h (measured on the lamp).
constexpr uint8_t kLed[7] = {37, 5, 6, 7, 8, 9, 33};

// Thermistor divider near the MOSFETs (3.3 V reference). ADC1 only: ADC2 is used by Wi-Fi.
constexpr uint8_t kTempSense = 10;

}  // namespace pins
#endif
