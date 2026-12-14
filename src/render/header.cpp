#include "header.h"

#include <Arduino.h>

#include "theme.h"

#define HEADER_TITLE_X 15
#define HEADER_TEXT_Y 11
#define HEADER_LINE_Y 12
#define HEADER_TOP 5
#define HEADER_H 15
#define HEADER_RIGHT 308
#define HEADER_PAD 5

static int16_t textWidth(const char *text) {
  size_t len = strlen(text);
  return len ? len * 6 - 1 : 0;
}

void drawHeader(
  Adafruit_GFX &gfx,
  const char *title,
  const HeaderCell *cells,
  uint8_t count
) {
  int16_t left = HEADER_RIGHT;
  for (uint8_t i = 0; i < count; i++) left -= cells[i].width;

  gfx.setTextSize(1);

  gfx.setTextColor(LINE_COLOR, BG_COLOR);
  gfx.setCursor(HEADER_TITLE_X, HEADER_TEXT_Y);
  gfx.print(title);

  int16_t titleEnd = HEADER_TITLE_X + textWidth(title) + 4;
  if (titleEnd < left) {
    gfx.drawFastHLine(titleEnd, HEADER_LINE_Y, left - titleEnd, LINE_COLOR);
  }

  gfx.drawFastHLine(left, HEADER_TOP, HEADER_RIGHT - left + 1, LINE_COLOR);

  int16_t x = left;
  for (uint8_t i = 0; i < count; i++) {
    const HeaderCell &cell = cells[i];
    int16_t right = x + cell.width;

    gfx.fillRect(x + 1, HEADER_TOP + 1, cell.width - 1, HEADER_H - 1, BG_COLOR);
    gfx.drawFastVLine(x, HEADER_TOP, HEADER_H, LINE_COLOR);

    gfx.setCursor(x + HEADER_PAD, HEADER_TEXT_Y);
    gfx.print(cell.label);

    gfx.setCursor(
      right - HEADER_PAD - textWidth(cell.value) + 1,
      HEADER_TEXT_Y
    );
    gfx.print(cell.value);

    x = right;
  }
  gfx.drawFastVLine(x, HEADER_TOP, HEADER_H, LINE_COLOR);
}

void drawStatusHeader(
  Adafruit_GFX &gfx,
  const char *title,
  const PlayerStatus &player
) {
  char level[8], hp[16], ap[16], xp[16];
  snprintf(level, sizeof(level), "%d", player.level);
  snprintf(hp, sizeof(hp), "%d/%d", player.hp, player.hpMax);
  snprintf(ap, sizeof(ap), "%d/%d", player.ap, player.apMax);
  snprintf(xp, sizeof(xp), "%d/%d", player.xp, player.xpMax);

  const HeaderCell cells[] = {
    { "LVL", level, 42 },
    { "HP", hp, 68 },
    { "AP", ap, 56 },
    { "XP", xp, 84 },
  };
  drawHeader(gfx, title, cells, sizeof(cells) / sizeof(cells[0]));
}
