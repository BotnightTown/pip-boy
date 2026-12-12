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

#define BG_COLOR 0x0080
#define LINE_COLOR 0x2FEB
#define DIM_COLOR 0x0B65

// Місце під іконку характеристики (над описом): x 157..310, y 22..117
#define ICON_X 157
#define ICON_Y 22
#define ICON_W 154
#define ICON_H 96

// Опис характеристики: 26 символів у рядку, крок рядків 12 px
#define DESC_X 157
#define DESC_Y 120
#define DESC_CHARS 26
#define DESC_LINES 7
#define DESC_LINE_H 12

#define MAX_STATS 7 // стільки рядків вміщається у список

// src/data/special.json, вшитий у прошивку (див. platformio.ini)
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

static void drawHeader(
  Adafruit_GFX &gfx,
  int hp,
  int hpMax,
  byte ap,
  byte apMax,
  int xp,
  int xpMax
) {
  char buf[24];

  // Лінія після "STATS"
  gfx.drawFastHLine(52, 12, 45, LINE_COLOR); // x 52..96

  // Вертикальні роздільники
  gfx.drawFastVLine(96, 5, 14, LINE_COLOR); // y 5..18
  gfx.drawFastVLine(166, 5, 14, LINE_COLOR);
  gfx.drawFastVLine(210, 5, 14, LINE_COLOR);

  // Лінія справа
  gfx.drawFastHLine(300, 12, 11, LINE_COLOR); // x 300..310

  gfx.setTextSize(1);
  gfx.setTextColor(
    LINE_COLOR,
    BG_COLOR
  ); // з фоном, щоб значення можна було перемальовувати

  snprintf(buf, sizeof(buf), "HP %d/%d", hp, hpMax);
  gfx.setCursor(101, 11);
  gfx.print(buf);

  snprintf(buf, sizeof(buf), "AP %d/%d", ap, apMax);
  gfx.setCursor(171, 11);
  gfx.print(buf);

  snprintf(buf, sizeof(buf), "XP %d/%d", xp, xpMax);
  gfx.setCursor(215, 11);
  gfx.print(buf);
}

// Список S.P.E.C.I.A.L.: назва зліва, значення справа, крок рядків 18 px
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

// Рамка вибраного рядка: x 12..140, 5 px над текстом
static void drawSelection(Adafruit_GFX &gfx, uint16_t color) {
  gfx.drawRect(12, 36 + selectedStat * 18 - 5, 129, 16, color);
}

// Малює іконку по центру відведеного місця, зменшивши до висоти ICON_H.
// Все місце перемальовується за один прохід, тому попередня іконка зникає.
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

// Все, що залежить від вибраної характеристики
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

// Футер: вкладки "Status [S.P.E.C.I.A.L.] Skills Perks General" і лінія під ними
// active: номер вибраної вкладки (0..4)
static void drawFooter(Adafruit_GFX &gfx, byte active) {
  static const char *const tabs[] = { "Status",
                                      "S.P.E.C.I.A.L.",
                                      "Skills",
                                      "Perks",
                                      "General" };
  static const int tabX[] = { 15, 67, 161, 209, 255 };

  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  for (byte i = 0; i < 5; i++) {
    gfx.setCursor(tabX[i], 215);
    gfx.print(tabs[i]);
  }

  // Рамка малюється після тексту, щоб фон літер її не затер.
  // Відступи: 5 px зліва, ширина тексту без останнього проміжку + 4 px
  int width = strlen(tabs[active]) * 6 + 3;
  gfx.drawRect(tabX[active] - 5, 209, width, 17, LINE_COLOR); // y 209..225

  // Нижня лінія
  gfx.drawFastHLine(14, 228, 293, DIM_COLOR); // x 14..306
}

void drawScreen(Adafruit_GFX &gfx) {
  gfx.fillScreen(BG_COLOR);

  // Top left
  gfx.drawLine(5, 5, 15, 5, LINE_COLOR);
  gfx.drawLine(5, 5, 5, 15, LINE_COLOR);
  // Top right
  gfx.drawLine(314, 5, 304, 5, LINE_COLOR);
  gfx.drawLine(314, 5, 314, 15, LINE_COLOR);
  // Bottom left
  gfx.drawLine(5, 234, 15, 234, LINE_COLOR);
  gfx.drawLine(5, 234, 5, 224, LINE_COLOR);
  // Bottom right
  gfx.drawLine(314, 234, 304, 234, LINE_COLOR);
  gfx.drawLine(314, 234, 314, 224, LINE_COLOR);

  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);
  gfx.setCursor(16, 11);
  gfx.print("STATS");

  drawHeader(gfx, 170, 170, 8, 8, 10, 1000);

  loadStats();
  if (statCount > 0) {
    drawStats(gfx);
    drawSelected(gfx);
  }

  drawFooter(gfx, 1);
}
