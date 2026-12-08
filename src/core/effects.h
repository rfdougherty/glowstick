// Light effects. Pure C++, unit-tested: every effect is a function of (clock, params, seed),
// with no Arduino calls, so it runs the same on the lamp and in `pio test -e native`.
//
// An effect renders channel duties 0..1 (logical LED order, see color.h) before the user's
// brightness, limits and the board channel map are applied by the engine.
//
// The lamp is seven single-colour LEDs under one crystal, so "pixels" don't exist. Effects
// work with what we have: colour over time, and the fact that each LED sits in a slightly
// different spot, so channels that flicker independently make light move inside the crystal.
#pragma once
#include <cstdint>
#include <memory>

#include "color.h"
#include "sky.h"

namespace fx {

enum class Id : uint8_t { Solid, Sun, Sunrise, Sunset, Fire, Candle, Breathe, Spectrum, Aurora, Ocean, Storm, Prism, Count };
constexpr int kCount = (int)Id::Count;

const char* name(Id id);                    // Home Assistant effect name, e.g. "Fire"
bool fromName(const char* s, Id& out);      // case-insensitive

struct Params {
  color::Chan color = {};       // colour for Solid/Breathe (duties, max 1)
  float speed = 0.5f;           // 0..1
  float intensity = 0.5f;       // 0..1
  float durationMin = 30;       // Sunrise / Sunset ramp length
  float lat = 37.7749f;         // Sun: location (default San Francisco)
  float lon = -122.4194f;
  float nightLevel = 0;         // Sun: luminance kept when the sun is down (0 = dark)
};

struct Clock {
  double utc = 0;      // seconds since 1970 (UTC). For Sun this may be simulated (time-lapse).
  bool valid = false;  // wall clock is set (SNTP)
  double t = 0;        // seconds since this effect started (monotonic)
  float dt = 0.01f;    // seconds since the last frame
};

// Live details for the UI / Home Assistant.
struct Info {
  float elevation = 0;     // sun elevation, degrees (sun effects)
  bool morning = false;
  sky::Event event;        // today's sunrise/sunset character
  float progress = 0;      // 0..1 for Sunrise / Sunset
  bool finished = false;   // Sunset has ended (the engine turns the light off)
};

class Effect {
 public:
  virtual ~Effect() = default;
  virtual void start(uint32_t seed) { (void)seed; }
  virtual color::Chan render(const Clock& c, const Params& p, Info& info) = 0;
};

std::unique_ptr<Effect> create(Id id);

// Helpers shared with the engine/UI.
int monthOf(double unixUtc, float lonDeg);  // 1..12, local solar date
// The Sun effect's light at a given moment (no noise drift), for previews.
color::Chan sunAt(double unixUtc, const Params& p, Info* info = nullptr);

}  // namespace fx
