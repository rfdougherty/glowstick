// Last stage before the LED driver: brightness, safety limits, board channel order. Pure C++.
#pragma once
#include "color.h"

namespace output {

struct Limits {
  // Per-LED ceiling (logical order). Defaults follow the README thermal tests: amber and deep
  // red (Vf 2.1 V, so their MOSFETs drop the most voltage) at 75%, lime at 90%.
  color::Chan chanMax = {1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 0.75f, 0.75f};
  // Sum of all duties. 3.5 = all seven at 50% (~1.6 A measured).
  float totalMax = 3.5f;
};

// Perceptual brightness (0..1, e.g. HA's slider) -> linear light, via CIE L*.
float brightnessToLinear(float b);

// duty -> limited duty (logical order): per-LED ceilings and the total budget, applied as one
// scale factor so the colour is kept.
color::Chan limit(const color::Chan& duty, const Limits& l);

// Logical order -> driver-board channel order.
void toBoard(const color::Chan& logical, float board[color::kN]);
void fromBoard(const float board[color::kN], color::Chan& logical);

}  // namespace output
