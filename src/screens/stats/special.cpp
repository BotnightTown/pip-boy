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
    gfx.print(stats[i]["value"] | 0);
  }
}

static void drawSelection(Adafruit_GFX &gfx, uint16_t color) {
  gfx.drawRect(12, 36 + selectedStat * 18 - 5, 129, 16, color);
}

static void drawIcon(Adafruit_GFX &gfx, const char *name) {
  const Icon *icon = nullptr;
  for (const NamedIcon &entry : icons) {
    if (strcmp(entry.name, name) == 0) icon = &entry.icon;
  }

  if (!icon) {
    gfx.fillRect(ICON_X, ICON_Y, ICON_W, ICON_H, BG_COLOR);
    return;
  }

  int h = ICON_H;
  int w = min(icon->w * ICON_H / icon->h, ICON_W);
  int left = (ICON_W - w) / 2;

  gfx.startWrite();
  for (int y = 0; y < h; y++) {
    int runStart = 0;
    uint16_t runColor = BG_COLOR;

    for (int x = 0; x < ICON_W; x++) {
      uint16_t color = BG_COLOR;
      int ix = x - left;

      if (ix >= 0 && ix < w) {
        int ink = 0, total = 0;
        for (int sy = y * icon->h / h; sy < (y + 1) * icon->h / h; sy++) {
          for (int sx = ix * icon->w / w; sx < (ix + 1) * icon->w / w; sx++) {
            byte b = pgm_read_byte(&icon->data[(sy / 8) * icon->w + sx]);
            if (!(b & (1 << (sy & 7)))) ink++;
            total++;
          }
        }
        if (ink * 100 >= total * 35) color = LINE_COLOR;
      }

      if (color != runColor) {
        gfx.writeFastHLine(
          ICON_X + runStart,
          ICON_Y + y,
          x - runStart,
          runColor
        );
        runStart = x;
        runColor = color;
      }
    }

    gfx.writeFastHLine(
      ICON_X + runStart,
      ICON_Y + y,
      ICON_W - runStart,
      runColor
    );
  }
  gfx.endWrite();
}

static void drawDescription(Adafruit_GFX &gfx, const char *text) {
  gfx.fillRect(
    DESC_X,
    DESC_Y,
    DESC_CHARS * 6,
    DESC_LINES * DESC_LINE_H,
    BG_COLOR
  );

  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  for (byte line = 0; line < DESC_LINES && *text; line++) {
    size_t len = strcspn(text, "\n");

    if (len > DESC_CHARS) {
      len = DESC_CHARS;
      while (len > 0 && text[len] != ' ') len--;
      if (len == 0) len = DESC_CHARS;
    }

    gfx.setCursor(DESC_X, DESC_Y + line * DESC_LINE_H);
    for (size_t i = 0; i < len; i++) gfx.write(text[i]);

    text += len;
    while (*text == ' ') text++;
    if (*text == '\n') text++;
  }
}

static void drawSelected(Adafruit_GFX &gfx) {
  drawSelection(gfx, LINE_COLOR);
  drawIcon(gfx, stats[selectedStat]["icon"] | "");
  drawDescription(gfx, stats[selectedStat]["description"] | "");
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
