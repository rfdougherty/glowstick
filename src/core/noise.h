// Small deterministic random and noise helpers for effects. Pure C++.
#pragma once
#include <cmath>
#include <cstdint>

namespace noise {

inline uint32_t hash(uint32_t x) {  // lowbias32
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}
inline uint32_t hash2(uint32_t a, uint32_t b) { return hash(a ^ hash(b + 0x9e3779b9U)); }
inline float unit(uint32_t h) { return (h >> 8) * (1.0f / 16777216.0f); }  // [0,1)

struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed = 1) : s(seed ? seed : 1) {}
  uint32_t next() {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return s;
  }
  float uniform() { return unit(next()); }                        // [0,1)
  float range(float a, float b) { return a + (b - a) * uniform(); }
  bool chance(float p) { return uniform() < p; }
};

// Smooth 1-D value noise in [0,1], period-free; 'seed' picks an independent stream.
inline float value(double t, uint32_t seed) {
  const double f = std::floor(t);
  const float u = (float)(t - f);
  const uint32_t i = (uint32_t)(int64_t)f;
  const float a = unit(hash2(i, seed)), b = unit(hash2(i + 1, seed));
  const float s = u * u * (3 - 2 * u);
  return a + (b - a) * s;
}

// Fractal value noise (3 octaves), [0,1].
inline float fbm(double t, uint32_t seed) {
  return (value(t, seed) * 0.57f + value(t * 2.03, seed + 101) * 0.29f + value(t * 4.11, seed + 202) * 0.14f);
}

}  // namespace noise
