#include "output.h"

#include <algorithm>
#include <cmath>

namespace output {

float brightnessToLinear(float b) {
  b = std::clamp(b, 0.0f, 1.0f);
  const float L = b * 100.0f;
  return L > 8.0f ? std::pow((L + 16.0f) / 116.0f, 3.0f) : L / 903.3f;
}

color::Chan limit(const color::Chan& duty, const Limits& l) {
  // One common scale factor, so limiting dims a colour but never shifts its hue.
  color::Chan o;
  float k = 1, sum = 0;
  for (int i = 0; i < color::kN; i++) {
    float v = duty[i];
    if (!(v > 0)) v = 0;  // negatives and NaN
    o[i] = v;
    sum += v;
    const float cap = std::clamp(l.chanMax[i], 0.0f, 1.0f);
    if (v > cap) k = std::min(k, cap / v);
  }
  if (l.totalMax > 0 && sum * k > l.totalMax) k = l.totalMax / sum;
  if (k < 1) {
    for (float& v : o) v *= k;
  }
  return o;
}

void toBoard(const color::Chan& logical, float board[color::kN]) {
  for (int i = 0; i < color::kN; i++) board[color::kHwChannel[i]] = logical[i];
}

void fromBoard(const float board[color::kN], color::Chan& logical) {
  for (int i = 0; i < color::kN; i++) logical[i] = board[color::kHwChannel[i]];
}

}  // namespace output
