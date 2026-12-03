#include "legend.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace legend {

namespace {

float channel(uint32_t c, int shift) { return (float)(c >> shift & 0xff); }

float dist2(float r, float g, float b, uint32_t c) {
  float dr = r - channel(c, 16), dg = g - channel(c, 8), db = b - channel(c, 0);
  return dr * dr + dg * dg + db * db;
}

// The legend's name for what an LED is doing: a blink between two colors is
// the legend's "alternate".
std::string legendEffect(const Station& s) {
  if (s.colors.empty() || s.effect == "off") return "off";
  if (s.effect == "blink" && s.colors.size() > 1) return "alternate";
  return s.effect;
}

void markStation(const std::vector<LegendItem>& legend, const Station& s, std::vector<bool>& used) {
  if (s.lightning) {  // its own color is hidden under the flashes
    for (size_t i = 0; i < legend.size(); i++) {
      if (legend[i].effect == "flash") used[i] = true;
    }
    return;
  }
  std::string effect = legendEffect(s);
  uint32_t color = s.colors.empty() ? 0 : s.colors[0];
  int nearest = -1;
  float nearestDist = INFINITY;
  bool hit = false;
  for (size_t i = 0; i < legend.size(); i++) {
    const LegendItem& item = legend[i];
    if (item.effect != effect) continue;
    float d = INFINITY;
    if (effect == "off") {
      used[i] = hit = true;
    } else if (isGradient(item)) {
      d = gradientDist2(color, item.colors);
      if (d <= kNearGradient * kNearGradient) used[i] = hit = true;
    } else if (!item.colors.empty()) {
      if (item.colors[0] == color) used[i] = hit = true;
      d = dist2(channel(item.colors[0], 16), channel(item.colors[0], 8), channel(item.colors[0], 0), color);
    }
    if (d < nearestDist) {
      nearestDist = d;
      nearest = (int)i;
    }
  }
  // No exact match (e.g. an estimated category breathes in its category's
  // color, but the legend shows it in green): the nearest entry with that
  // effect.
  if (!hit && nearest >= 0) used[nearest] = true;
}

}  // namespace

bool fromMap(const MapStatus& status, const MapLive& live) {
  if (!live.hasLegendInUse || status.legend.empty()) return false;
  return std::all_of(status.legend.begin(), status.legend.end(),
                     [](const LegendItem& item) { return !item.key.empty(); });
}

bool isGradient(const LegendItem& item) {
  return item.colors.size() > 1 && item.effect != "flash" && item.effect != "alternate";
}

float gradientDist2(uint32_t color, const std::vector<uint32_t>& stops) {
  float best = INFINITY;
  float cr = channel(color, 16), cg = channel(color, 8), cb = channel(color, 0);
  for (size_t i = 0; i + 1 < stops.size(); i++) {
    float ar = channel(stops[i], 16), ag = channel(stops[i], 8), ab = channel(stops[i], 0);
    float vr = channel(stops[i + 1], 16) - ar, vg = channel(stops[i + 1], 8) - ag, vb = channel(stops[i + 1], 0) - ab;
    float len2 = vr * vr + vg * vg + vb * vb;
    float t = len2 > 0 ? ((cr - ar) * vr + (cg - ag) * vg + (cb - ab) * vb) / len2 : 0;
    t = std::max(0.0f, std::min(1.0f, t));
    best = std::min(best, dist2(ar + t * vr, ag + t * vg, ab + t * vb, color));
  }
  return best;
}

bool animated(const LegendItem& item) {
  if (item.colors.empty()) return false;
  const std::string& e = item.effect;
  return e == "blink" || e == "chase" || e == "pulse" || e == "flash" || e == "alternate";
}

float easeInOut(float x) {
  if (x <= 0) return 0;
  if (x >= 1) return 1;
  // x(t) = 3(1-t)^2 t .42 + 3(1-t) t^2 .58 + t^3 rises with t: find t by bisection, then y(t)
  auto bx = [](float t) { return 3 * (1 - t) * (1 - t) * t * 0.42f + 3 * (1 - t) * t * t * 0.58f + t * t * t; };
  float lo = 0, hi = 1, t = x;
  for (int i = 0; i < 20; i++) {
    t = (lo + hi) / 2;
    if (bx(t) < x) {
      lo = t;
    } else {
      hi = t;
    }
  }
  return 3 * (1 - t) * t * t + t * t * t;
}

Swatch swatchAt(const LegendItem& item, uint32_t ms) {
  uint32_t first = item.colors.empty() ? 0 : item.colors.front();
  if (!animated(item)) return {first, 1};
  uint32_t second = item.colors.back();
  float period = item.period > 0 ? item.period : kDefaultPeriod;
  if (item.effect == "chase") period /= 2;
  uint32_t periodMs = std::max<uint32_t>(1, (uint32_t)lroundf(period * 1000));
  float p = (float)(ms % periodMs) / (float)periodMs;  // 0 to 1 through the period
  if (item.effect == "blink" || item.effect == "chase") return {first, p < 0.5f ? 1 : kBlinkOffOpacity};
  if (item.effect == "alternate") return {p < 0.5f ? first : second, 1};
  if (item.effect == "flash") {
    bool flashing = p < 0.075f || (p >= 0.125f && p < 0.2f);
    return {flashing ? second : first, 1};
  }
  // pulse
  float low = item.low >= 0 ? std::min(1.0f, item.low) : kDefaultLow;
  float rise = p < 0.5f ? easeInOut(p * 2) : 1 - easeInOut(p * 2 - 1);
  return {first, low + (1 - low) * rise};
}

std::vector<bool> inUse(const MapStatus& status, const MapLive& live, int shownIndex) {
  size_t n = status.legend.size();
  bool ready = live.valid && live.activeIndex == status.activeIndex && status.activeIndex == shownIndex;
  if (!ready) return std::vector<bool>(n, false);
  if (live.strip) return std::vector<bool>(n, true);
  std::vector<bool> used(n, false);
  if (fromMap(status, live)) {
    for (size_t i = 0; i < n; i++) {
      const std::vector<std::string>& keys = live.legendInUse;
      used[i] = std::find(keys.begin(), keys.end(), status.legend[i].key) != keys.end();
    }
  } else {
    for (const Station& s : live.stations) markStation(status.legend, s, used);
  }
  if (std::find(used.begin(), used.end(), true) == used.end()) return std::vector<bool>(n, true);
  return used;
}

}  // namespace legend
