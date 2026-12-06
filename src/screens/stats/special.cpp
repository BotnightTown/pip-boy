#include "special.h"
#include <Arduino.h>

#define BG_COLOR 0x0080
#define LINE_COLOR 0x2FEB

// Шапка: "STATS ───|HP 170/170|AP 8/8|XP 10/1000   ▔▔▔"
// Текст 5x7 (size 1), верхній рядок літер на y=11, крок 6 px на символ.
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
}
