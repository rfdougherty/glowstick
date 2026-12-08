// The sky model behind the "Sun" effects: sun elevation -> the colour and brightness of the
// light it casts, with a different, randomly drawn sunrise and sunset every day.
//
// Each sunrise/sunset is one "event". Its character is drawn from a seeded random generator
// keyed on the date and am/pm, so it's stable while it plays out and every lamp agrees:
//   * vividness: how saturated the twilight is (most days moderate, ~1 in 6 spectacular);
//   * flavour:   rose/magenta skies vs fiery red-orange skies;
//   * fog:       San Francisco's marine layer (likely in summer), which mutes and greys
//                everything and dims the day.
// Slow noise on top (clouds drifting through the light) keeps it alive minute to minute.
#pragma once
#include <cstdint>

#include "color.h"

namespace sky {

struct Event {
  float vividness = 0.5f;  // 0..1
  float flavour = 0.5f;    // 0 = rose/magenta, 1 = fire
  float fog = 0.0f;        // 0..1
};

// Draw the character of an event. 'month' (1..12) sets the fog odds.
Event drawEvent(long solarDay, bool morning, int month, uint32_t salt = 0);

struct Out {
  color::Xy xy;   // chromaticity of the light
  float level;    // relative luminance, 0 (night) .. 1 (full daylight)
};

// The light for a sun elevation (degrees) and event character. 'drift' in [-1,1] is the slow
// cloud noise.
Out light(double elevationDeg, bool morning, const Event& ev, float drift = 0);

// Light -> channel duties (0..1). Matches luminance across hues: level 1 is the lamp's full
// white; saturated colours that can't reach the level are as bright as they can be.
color::Chan toDuty(const Out& o);

}  // namespace sky
