// Which legend entries the map is showing now.
//
// A map that says (/api/live's visualizer.legendInUse, with a key on each
// legend entry in /api/status) is taken at its word: it knows exactly which
// entries each LED shows. An older map doesn't, so there each LED's look from
// /api/live is matched against the legend: effect and color, a color along a
// gradient entry, the lightning flag for the flash entry.
// Plain C++, unit tested on the host (test/test_legend).
#pragma once

#include <cstdint>
#include <vector>

#include "map_state.h"

namespace legend {

// An RGB distance that counts as on a gradient entry's colors.
constexpr float kNearGradient = 40;

// One flag per status.legend entry: is the map showing it? None until the
// legend, the LEDs and the visualizer on screen (shownIndex) are all the
// same visualizer, so a legend never shows unfiltered. All of them while one
// effect drives the whole strip (Rainbow, Chase), or when nothing matched.
std::vector<bool> inUse(const MapStatus& status, const MapLive& live, int shownIndex);

// Whether the map says which entries are in use (and every entry has a key
// to match), so its list is used instead of matching the LEDs' looks.
bool fromMap(const MapStatus& status, const MapLive& live);

// Drawn as a gradient: two or more colors that aren't a flash or alternation.
bool isGradient(const LegendItem& item);

// ---- how a swatch looks at a moment: the Cockpit's legend animations (the Chart's web/static/style.css) ----

constexpr float kDefaultPeriod = 2;       // s, a swatch's period when the Chart's is null (.led's --period)
constexpr float kDefaultLow = 0.15f;      // a pulse's dimmest point when the Chart's is null (led-pulse's --low)
constexpr float kBlinkOffOpacity = 0.1f;  // a blink's off half (led-blink)

// A swatch at one moment: its color (a gradient's bar keeps its own colors and takes only the opacity) and how
// opaque it is, 0 to 1.
struct Swatch {
  uint32_t color;
  float opacity;
};

// Whether the swatch changes with time: blink, chase, pulse, flash or alternate, with a color.
bool animated(const LegendItem& item);

// The swatch at `ms` milliseconds on any steady clock (the UI uses millis()), as the Cockpit shows it:
// - blink: on for the first half of the period, at .1 opacity for the second (steps(1));
// - chase: the same blink at half the period;
// - pulse: ease-in-out from `low` up to fully on at half the period and back down;
// - alternate: the first color for the first half, the last for the second (steps(1));
// - flash (lightning, a double flicker; steps(1) holds each keyframe's value till the next one): the last color
//   for 0-7.5% and 12.5-20% of the period, else the first;
// - anything else: the first color, fully on.
Swatch swatchAt(const LegendItem& item, uint32_t ms);

// CSS's ease-in-out, cubic-bezier(.42, 0, .58, 1): the eased progress for x in 0..1.
float easeInOut(float x);

// The squared RGB distance from color to the nearest point of the gradient
// through stops.
float gradientDist2(uint32_t color, const std::vector<uint32_t>& stops);

}  // namespace legend
