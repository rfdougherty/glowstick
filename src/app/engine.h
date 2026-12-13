// The light engine: owns the LEDs. A render task (100 Hz, core 1) runs the current effect,
// applies brightness, cross-fades every change, enforces the limits and writes the driver; with
// flicker on it also rewrites the driver every 1 ms with the flicker gain applied.
// Every function here is safe to call from any task.
#pragma once
#include <Arduino.h>

#include "color.h"
#include "effects.h"
#include "ha_mqtt.h"
#include "output.h"

namespace engine {

// What Home Assistant and the web page control (persisted).
struct LightState {
  bool on = true;
  uint8_t brightness = 90;  // 0..255
  ha::ColorMode mode = ha::ColorMode::ColorTemp;
  float hue = 30, sat = 60;  // when mode == Hs
  int kelvin = 2700;         // when mode == ColorTemp
  fx::Id effect = fx::Id::Solid;
  uint8_t speed = 50, intensity = 50;  // 0..100
  uint16_t durationMin = 30;           // Sunrise / Sunset
  // Sinusoidal flicker over whatever is showing (see flicker.h). Never restored as on.
  bool flicker = false;
  float flickerHz = 40;     // flicker::kMinHz..kMaxHz
  uint8_t flickerAmp = 50;  // Michelson contrast, percent
};

// Device configuration (persisted).
struct Config {
  float lat = 37.7749f, lon = -122.4194f;  // San Francisco
  float nightLevel = 0;                    // Sun effect: moonlight level when the sun is down
  output::Limits limits;
  float defaultTransitionS = 0.7f;         // used when a command gives no transition
};

struct Snapshot {
  LightState light;
  bool raw = false;          // low-level channel control is active
  color::Chan out{};         // duties being driven (logical order, after limits)
  fx::Info info;
  bool timeValid = false;
  double utc = 0;            // wall clock
  double sunUtc = 0;         // the Sun effect's clock (differs during a time-lapse)
  float sunSpeed = 1;
  uint32_t tempMv = 0;
  float fps = 0;
};

void begin(const LightState& s, const Config& c);

LightState light();
// Apply a command (from HA or the web API). Fields not present are unchanged.
void apply(const ha::Command& c);
// Low-level control: exact duties per LED (logical order, 0..1). Bypasses colour, effects and
// brightness; still limited. Any colour/effect command leaves raw mode.
void setRaw(const color::Chan& duty);

// Flicker overlay: on/off, frequency (Hz, clamped) and amplitude (contrast %, 0..100).
void setFlicker(bool on, float hz, uint8_t amplitude);

Config config();
void setConfig(const Config& c);

// Sun effect clock: speed 1 = real time. A time-lapse starts from 'startUtc' (0 = now) and
// plays 'speed' times faster, e.g. 720 = a whole day in two minutes. Not persisted.
void setSunClock(float speed, double startUtc);

Snapshot snapshot();
uint32_t revision();  // bumps whenever LightState changes (publish/save triggers)

// Wall clock helpers.
bool timeValid();
double nowUtc();

}  // namespace engine
