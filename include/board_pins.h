// WEMOS LOLIN S3 Mini on the glowstick driver board.
#pragma once
#include <cstdint>

namespace pins {

// LED driver gates, one per channel (the driver board's channel order, not colour order).
// Colour per channel: see kChannelColors in src/core/spectral.h (measured on the lamp).
constexpr uint8_t kLed[7] = {37, 5, 6, 7, 8, 9, 33};

// Thermistor divider near the MOSFETs (3.3 V reference). ADC1 only: ADC2 is used by Wi-Fi.
constexpr uint8_t kTempSense = 10;

}  // namespace pins
