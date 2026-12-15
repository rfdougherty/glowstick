// Sinusoidal flicker overlay (e.g. for 40 Hz flicker-light experiments). Pure C++, unit-tested.
//
// The engine multiplies every LED's final duty (after brightness, limits and the build's
// ceiling) by gain(). The gain never exceeds 1, so flicker can't push any LED past the USB cap
// or the power budget:
//
//   gain = (1 + m·sin φ) / (1 + m)        m = Michelson contrast, 0..1
//
// Peak = the light as the effect renders it, trough = (1-m)/(1+m) of it, mean = 1/(1+m) of it
// (so 100% contrast halves the mean light). It is a sinusoid in PWM duty, not in perceived
// brightness. Whether the light follows the duty is unmeasured at very low duties: short pulses
// round off in the driver (see leds.cpp), so check the waveform with a photodiode.
#pragma once

namespace flicker {

constexpr float kMinHz = 0.5f;
// The LED PWM runs at 500 Hz and the engine updates the duty every 1 ms, so the sinusoid is a
// staircase of 2 ms steps: 60 Hz is ~8 steps per cycle. Above that it stops looking like a sine.
constexpr float kMaxHz = 60.0f;
// Contrast changes (including on/off) ease at this rate, per second, instead of jumping.
constexpr float kEasePerS = 2.0f;

float clampHz(float hz);
float clampContrast(float m);

// The instantaneous gain for contrast m (0..1) at phase 'cycles' (any real number; 1 = a cycle).
float gain(float m, double cycles);

class Modulator {
 public:
  // Target settings. Frequency changes keep the phase continuous; contrast eases to the target.
  void set(bool on, float hz, float contrast);
  // Advance by dt seconds and return the gain for this moment.
  float step(float dt);
  // On, or still easing back to no flicker. When false, step() returns exactly 1.
  bool active() const { return on_ || m_ > 0; }
  float contrast() const { return m_; }  // the current (eased) contrast

 private:
  bool on_ = false;
  float hz_ = 40, target_ = 0, m_ = 0;
  double phase_ = 0;  // cycles, kept in [0, 1)
};

}  // namespace flicker
