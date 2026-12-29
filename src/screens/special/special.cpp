#include "special.h"
#include <Arduino.h>
#include <ArduinoJson.h>

#include "../../icons/icon.h"
#include "../../icons/Special_agility.h"
#include "../../icons/Special_charisma.h"
#include "../../icons/Special_endurance.h"
#include "../../icons/Special_intelligence.h"
#include "../../icons/Special_luck.h"
#include "../../icons/Special_perception.h"
#include "../../icons/Special_strength.h"
#include "../../data/player.h"
#include "../../render/footer.h"
#include "../../render/frame.h"
#include "../../render/header.h"
#include "../../render/render.h"
#include "../../render/theme.h"

#define ICON_X 157
#define ICON_Y 22
#define ICON_W 154
#define ICON_H 96

#define DESC_X 157
#define DESC_Y 120
#define DESC_CHARS 26
#define DESC_LINES 7
#define DESC_LINE_H 12

#define MAX_STATS 7

extern const char specialJson[] asm("_binary_src_data_special_json_start");

struct NamedIcon {
  const char *name;
  Icon icon;
};

#define STAT_ICON(id) \
  { \
    #id, { \
      Special_##id##_width, Special_##id##_height, Special_##id \
    } \
  }

static const NamedIcon icons[] = {
  STAT_ICON(strength), STAT_ICON(perception),   STAT_ICON(endurance),
  STAT_ICON(charisma), STAT_ICON(intelligence), STAT_ICON(agility),
  STAT_ICON(luck)
};

static JsonDocument stats;
static byte statCount = 0;
static byte selectedStat = 0;

static void loadStats() {
  if (statCount > 0) return;

  DeserializationError error = deserializeJson(stats, specialJson);
  if (error) {
    Serial.printf("special.json: %s\n", error.c_str());
    return;
  }

  statCount = min(stats.as<JsonArray>().size(), (size_t)MAX_STATS);
}

static void drawStats(Adafruit_GFX &gfx) {
  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  for (byte i = 0; i < statCount; i++) {
    int y = 36 + i * 18;

    gfx.setCursor(21, y);
    gfx.print(stats[i]["name"] | "?");

    gfx.setCursor(123, y);
    int value = stats[i]["value"] | 0;
    int penalty = statPenalty(player, stats[i]["icon"] | "");
    if (penalty > 0) value = max(1, value - penalty);
    gfx.print(value);
  }
}

static void drawSelection(Adafruit_GFX &gfx, uint16_t color) {
  gfx.drawRect(12, 36 + selectedStat * 18 - 5, 129, 16, color);
}

static const Icon *findIcon(const char *name) {
  for (const NamedIcon &entry : icons) {
    if (strcmp(entry.name, name) == 0) return &entry.icon;
  }
  return nullptr;
}

static void drawSelected(Adafruit_GFX &gfx) {
  drawSelection(gfx, LINE_COLOR);
  drawIconFit(
    gfx,
    findIcon(stats[selectedStat]["icon"] | ""),
    ICON_X,
    ICON_Y,
    ICON_W,
    ICON_H
  );
  drawTextBlock(
    gfx,
    stats[selectedStat]["description"] | "",
    DESC_X,
    DESC_Y,
    DESC_CHARS,
    DESC_LINES,
    DESC_LINE_H
  );
}

void selectStat(Adafruit_GFX &gfx, int step) {
  if (statCount == 0) return;

  drawSelection(gfx, BG_COLOR);
  selectedStat = (selectedStat + step + statCount) % statCount;
  drawSelected(gfx);
}

void drawScreenSpecial(Adafruit_GFX &gfx) {
  drawFrame(gfx);
  drawStatusHeader(gfx, "STATS", player);

  loadStats();
  if (statCount > 0) {
    drawStats(gfx);
    drawSelected(gfx);
  }

  drawFooter(gfx, TAB_SPECIAL);
}
