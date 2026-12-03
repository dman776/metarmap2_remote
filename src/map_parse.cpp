#include "map_parse.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>

namespace {

double numberOrNan(JsonVariantConst v) { return v.isNull() ? NAN : v.as<double>(); }

}  // namespace

uint32_t parseColor(const char* css) {
  if (!css || css[0] != '#' || strlen(css) != 7) return 0;
  char* end = nullptr;
  unsigned long v = strtoul(css + 1, &end, 16);
  return *end == '\0' ? (uint32_t)v : 0;
}

void liveFilter(JsonDocument& filter) {
  filter.clear();
  filter["now"] = true;
  filter["brightness"] = true;
  JsonObject v = filter["visualizer"].to<JsonObject>();
  v["active"] = true;
  v["name"] = true;
  v["exclusive"] = true;
  v["autoRotate"] = true;
  v["legendInUse"] = true;
  v["step"] = true;
  JsonObject led = filter["leds"].add<JsonObject>();
  led["code"] = true;
  led["pixel"] = true;
  led["virtual"] = true;
  led["flightCategory"] = true;
  led["lightning"] = true;
  led["atis"] = true;
  led["look"]["effect"] = true;
  led["look"]["colors"] = true;
  filter["locate"] = true;
  filter["strip"] = true;
  filter["speech"] = true;
  filter["quiet"] = true;
}

void statusFilter(JsonDocument& filter) {
  filter.clear();
  filter["version"] = true;
  JsonObject build = filter["build"].to<JsonObject>();
  build["describe"] = true;
  build["ahead"] = true;
  build["commit"] = true;
  build["modified"] = true;
  filter["ip"] = true;
  filter["name"] = true;
  JsonObject v = filter["visualizer"].to<JsonObject>();
  v["active"] = true;
  JsonObject item = v["legend"].add<JsonObject>();
  item["key"] = true;
  item["label"] = true;
  item["detail"] = true;
  item["effect"] = true;
  item["colors"] = true;
  item["period"] = true;
  item["low"] = true;
  JsonObject vis = filter["visualizers"].add<JsonObject>();
  vis["id"] = true;
  vis["name"] = true;
  vis["shortName"] = true;
  vis["icon"] = true;
  vis["iconRev"] = true;
  vis["exclusive"] = true;
  vis["skipped"] = true;
  JsonObject airport = filter["airports"].add<JsonObject>();
  airport["code"] = true;
  airport["text"] = true;
  airport["raw"] = true;
}

MapLive parseLive(JsonVariantConst doc) {
  MapLive live;
  live.valid = true;
  live.now = doc["now"] | 0.0;
  live.brightness = doc["brightness"] | 0.0f;
  JsonVariantConst v = doc["visualizer"];
  live.activeIndex = v["active"] | -1;
  live.activeName = v["name"] | "";
  live.exclusive = v["exclusive"] | false;
  live.autoRotate = v["autoRotate"]["enabled"] | false;
  live.autoSeconds = v["autoRotate"]["seconds"] | 0;
  live.autoNext = numberOrNan(v["autoRotate"]["next"]);
  if (v["autoRotate"]["skip"].is<JsonArrayConst>()) {  // a Chart before it doesn't say
    live.hasSkip = true;
    for (JsonVariantConst id : v["autoRotate"]["skip"].as<JsonArrayConst>()) live.skip.push_back(id | "");
  }
  live.strip = !doc["strip"].isNull();
  live.speech = doc["speech"] | false;
  live.quiet = doc["quiet"] | false;
  if (v["legendInUse"].is<JsonArrayConst>()) {
    live.hasLegendInUse = true;
    for (JsonVariantConst key : v["legendInUse"].as<JsonArrayConst>()) live.legendInUse.push_back(key | "");
  }
  if (v["step"]["labels"].is<JsonArrayConst>()) {
    for (JsonVariantConst label : v["step"]["labels"].as<JsonArrayConst>()) live.stepLabels.push_back(label | "");
    live.stepIndex = v["step"]["index"] | -1;
    // A Chart before the forecast time picker leaves pinned out: nothing held, and nothing to tap
    JsonVariantConst pinned = v["step"]["pinned"];
    live.hasStepPin = pinned.is<bool>();
    live.stepPinned = pinned | false;
    if (live.stepPinned) {
      // the held step, one of the labels: pinnedIndex, else index (the same, as the API has it); neither is a step
      // the chips have: not held
      auto isStep = [&](int i) { return i >= 0 && i < (int)live.stepLabels.size(); };
      int held = v["step"]["pinnedIndex"] | -1;
      if (!isStep(held)) held = isStep(live.stepIndex) ? live.stepIndex : -1;
      if (held < 0) {
        live.stepPinned = false;
      } else {
        live.stepPinnedIndex = live.stepIndex = held;
        int secs = v["step"]["pinSecondsLeft"] | -1;  // null: not known
        live.stepPinSeconds = secs < 0 ? -1 : secs;
      }
    }
  }
  for (JsonVariantConst led : doc["leds"].as<JsonArrayConst>()) {
    Station s;
    s.code = led["code"] | "";
    s.pixel = led["pixel"] | -1;
    s.isVirtual = led["virtual"] | false;
    s.category = led["flightCategory"] | "";
    s.lightning = led["lightning"] | false;
    s.atis = led["atis"] | false;
    s.effect = led["look"]["effect"] | "off";
    for (JsonVariantConst c : led["look"]["colors"].as<JsonArrayConst>()) {
      uint32_t color = parseColor(c | "");  // a cycle repeats its colors
      if (std::find(s.colors.begin(), s.colors.end(), color) == s.colors.end()) s.colors.push_back(color);
    }
    live.stations.push_back(s);
  }
  if (!doc["locate"].isNull()) {
    live.locatePixel = doc["locate"]["pixel"] | -1;
    live.locateAt = numberOrNan(doc["locate"]["at"]);
  }
  return live;
}

// As the remote shows its own version (tools/version.py): v26.11.04 at a
// release, v26.11.04+16 f86daa4 after one, "... modified" with local changes.
// A map without build (not a git checkout, or older) gives just its version.
std::string versionText(JsonVariantConst doc) {
  JsonVariantConst build = doc["build"];
  std::string text = build["describe"] | "";
  if (text.empty()) {
    std::string version = doc["version"] | "";
    return !version.empty() && isdigit((unsigned char)version[0]) ? "v" + version : version;
  }
  std::string commit = build["commit"] | "";
  if ((build["ahead"] | 0) > 0 && !commit.empty()) text += " " + commit;
  if (build["modified"] | false) text += " modified";
  return text;
}

MapStatus parseStatus(JsonVariantConst doc) {
  MapStatus status;
  status.valid = true;
  status.version = doc["version"] | "";
  status.versionText = versionText(doc);
  status.ip = doc["ip"] | "";
  status.name = doc["name"] | "";
  status.activeIndex = doc["visualizer"]["active"] | -1;
  for (JsonVariantConst item : doc["visualizer"]["legend"].as<JsonArrayConst>()) {
    LegendItem li;
    li.key = item["key"] | "";
    li.label = item["label"] | "";
    li.detail = item["detail"] | "";
    li.effect = item["effect"] | "solid";
    li.period = item["period"] | 0.0f;  // null: 0
    li.low = item["low"] | -1.0f;       // null: -1
    for (JsonVariantConst c : item["colors"].as<JsonArrayConst>()) li.colors.push_back(parseColor(c | ""));
    status.legend.push_back(li);
  }
  for (JsonVariantConst vis : doc["visualizers"].as<JsonArrayConst>()) {
    Visualizer v;
    v.id = vis["id"] | "";
    v.name = vis["name"] | "";
    v.shortName = vis["shortName"] | v.name.c_str();
    v.icon = vis["icon"] | "";
    v.iconRev = vis["iconRev"] | "";
    // a Chart with /api/icon sends iconRev for each, null for an icon it has no mask for; an older one leaves it out
    for (JsonPairConst kv : vis.as<JsonObjectConst>()) {
      if (kv.key() == "iconRev") status.hasIconRev = true;
    }
    v.exclusive = vis["exclusive"] | false;
    if (vis["skipped"].is<bool>()) status.hasSkip = true;  // a Chart before it doesn't say
    v.skipped = vis["skipped"] | false;
    status.visualizers.push_back(v);
  }
  for (JsonVariantConst a : doc["airports"].as<JsonArrayConst>()) {
    AirportInfo info;
    info.code = a["code"] | "";
    info.name = a["text"] | "";
    info.raw = a["raw"] | "";
    if (!info.code.empty()) status.airports.push_back(info);
  }
  return status;
}

SkipAnswer parseSkip(JsonVariantConst doc, int httpCode) {
  SkipAnswer a;
  a.httpCode = httpCode;
  a.id = doc["id"] | "";
  a.reason = doc["reason"] | "";
  if (httpCode == 200 && doc["skip"].is<JsonArrayConst>()) {
    a.ok = true;
    a.skipped = doc["skipped"] | false;
    for (JsonVariantConst id : doc["skip"].as<JsonArrayConst>()) a.skip.push_back(id | "");
  }
  return a;
}

StepAnswer parseStepAnswer(JsonVariantConst doc, int httpCode) {
  StepAnswer a;
  a.httpCode = httpCode;
  a.reason = doc["reason"] | "";
  a.ok = httpCode == 200 && (doc["ok"] | false);
  return a;
}

std::string stepBody(int index) { return "{\"index\": " + std::to_string(index) + "}"; }

void atisFilter(JsonDocument& filter) {
  filter.clear();
  filter["code"] = true;
  JsonObject line = filter["lines"].add<JsonObject>();
  line["raw"] = true;
  line["said"] = true;
}

AtisTranscript parseAtis(JsonVariantConst doc) {
  AtisTranscript t;
  t.code = doc["code"] | "";
  t.valid = doc["lines"].is<JsonArrayConst>();
  for (JsonVariantConst line : doc["lines"].as<JsonArrayConst>()) {
    AtisLine l;
    l.raw = line["raw"] | "";
    l.said = line["said"] | "";
    t.lines.push_back(l);
  }
  return t;
}

int atisLineAt(const std::vector<AtisLine>& lines, uint32_t playedMs, uint32_t totalMs) {
  if (!totalMs || lines.empty()) return -1;
  // each line's share of the time: its words, and a pause after it (as the web page reckons it)
  uint64_t total = 0;
  for (const AtisLine& l : lines) total += l.said.size() + 12;
  uint64_t at = (uint64_t)std::min(playedMs, totalMs) * total / totalMs;
  uint64_t sum = 0;
  for (size_t i = 0; i < lines.size(); i++) {
    sum += lines[i].said.size() + 12;
    if (at < sum) return (int)i;
  }
  return (int)lines.size() - 1;
}
