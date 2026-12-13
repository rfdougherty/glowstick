#include "flicker.h"

#include <algorithm>
#include <cmath>

namespace flicker {

float clampHz(float hz) { return std::isfinite(hz) ? std::clamp(hz, kMinHz, kMaxHz) : 40.0f; }
float clampContrast(float m) { return std::isfinite(m) ? std::clamp(m, 0.0f, 1.0f) : 0.0f; }

float gain(float m, double cycles) {
  m = clampContrast(m);
  if (m == 0) return 1;
  const double s = std::sin(2 * M_PI * (cycles - std::floor(cycles)));
  return (float)((1 + m * s) / (1 + m));
}

void Modulator::set(bool on, float hz, float contrast) {
  if (on && !active()) phase_ = 0;  // start each session at the mean, easing in
  on_ = on;
  hz_ = clampHz(hz);
  target_ = clampContrast(contrast);
}

float Modulator::step(float dt) {
  if (!(dt > 0)) dt = 0;
  const float want = on_ ? target_ : 0;
  const float ease = kEasePerS * std::min(dt, 0.05f);  // a stalled frame doesn't jump
  m_ = m_ < want ? std::min(want, m_ + ease) : std::max(want, m_ - ease);
  if (m_ <= 0) {
    m_ = 0;
    if (!on_) return 1;
  }
  phase_ += (double)hz_ * dt;
  phase_ -= std::floor(phase_);
  return gain(m_, phase_);
}

}  // namespace flicker
