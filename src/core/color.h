// Colour for a 7-primary LED lamp. Pure C++, unit-tested (pio test -e native).
//
// The lamp has seven narrow-band LEDs, so "a colour" can be made many ways. This module maps a
// target chromaticity (CIE 1931 xy) to a channel mix that hits it exactly:
//
//   * The gamut is the convex polygon of the LED primaries in xy (they're nearly on the spectral
//     locus, so it's much bigger than sRGB: deep red, cyan and royal blue are all well outside).
//   * A target P is expressed as hue angle and saturation around a reference white W. The ray
//     from W through P hits the gamut edge at E, between two adjacent primaries; E is that pair's
//     mix. P is then a mix of E and the lamp's white, a mix of the LEDs chosen for colour
//     rendering (tools/spectral/gen_white_table.py, white_table.h).
//   * Mixing is linear in "S" = X+Y+Z, so all of that is exact, cheap and has no iteration.
//
// Everything here uses the LOGICAL order (spectral, short to long wavelength). The driver
// board's channel order is different; see kHwChannel.
#pragma once
#include <array>
#include <cstdint>

namespace color {

constexpr int kN = 7;
using Chan = std::array<float, kN>;  // per-LED value, logical order

enum Led : uint8_t { RoyalBlue, Blue, Cyan, Green, Lime, Amber, Red };

// Logical LED -> driver-board channel (0..6, = index into pins::kLed). Measured on the lamp:
// board channels 0..6 are Cyan, Deep Red, Royal Blue, Blue, Lime, Green, Amber.
constexpr uint8_t kHwChannel[kN] = {2, 3, 0, 5, 4, 6, 1};

struct Primary {
  const char* name;
  float x, y;  // CIE 1931 chromaticity
  float lm;    // relative luminous output at 100% duty (Y units)
};
const Primary& primary(int i);
void setPrimary(int i, const Primary& p);  // calibration override (call before prepare())
// Builds the gamut and white tables. Call once at startup, before other tasks use colour
// (they're also built lazily, but that isn't thread-safe).
void prepare();

struct Xy {
  float x, y;
};
struct Xyz {
  float X, Y, Z;
};

constexpr Xy kD65{0.3127f, 0.3290f};

// Exact mix for a chromaticity. Returns linear duties normalised so the largest is 1 (i.e. the
// brightest this colour can be made). Out-of-gamut targets are clipped to the gamut edge along
// the line to white.
Chan mixXy(Xy target);
// Saturation-based mix: hue direction as an xy point (any point on the desired hue ray), and
// saturation 0 (white) .. 1 (gamut edge). Lets "100% saturation" mean the LEDs' full gamut.
Chan mixHueSat(Xy hueDir, float sat);
// The lamp's white at W (D65; duties, max = 1), optimized for colour rendering.
Chan white();

// Home Assistant colour inputs.
Chan mixHs(float hueDeg, float satPct);  // HA hs: sat 100% = this lamp's gamut edge
// Black body, 1000..20000 K. From 1500 to 10000 K: the generated whites, which maximize colour
// rendering (TM-30 Rf ~94 on the current LEDs); outside that, a geometric mix.
Chan mixKelvin(float k);
Xy planckXy(float kelvin);
Xy srgbToXy(float r, float g, float b);  // gamma-encoded sRGB 0..1

// What a channel mix (duties, logical order) looks like: CIE XYZ (Y relative to the lamp's
// full white), and an sRGB approximation for screens (gamma-encoded 0..255, clipped).
Xyz toXyz(const Chan& duty);
void toSrgb8(const Chan& duty, float exposure, uint8_t rgb[3]);

// Utilities
Chan scaled(const Chan& c, float k);
float maxOf(const Chan& c);
Chan lerp(const Chan& a, const Chan& b, float t);
Chan normalized(const Chan& c);  // max = 1 (all-zero stays zero)

}  // namespace color
