#include "stats.h"
#include <Arduino.h>

#include "../../data/player.h"
#include "../../icons/vault_boy.h"
#include "../../render/footer.h"
#include "../../render/frame.h"
#include "../../render/header.h"
#include "../../render/render.h"
#include "../../render/theme.h"

// Area between the header and the footer, redrawn on page change.
#define BODY_X 6
#define BODY_Y 21
#define BODY_W 308
#define BODY_H 186

#define MENU_X 19
#define MENU_Y 31
#define MENU_STEP 18

#define INFO_RIGHT 306

// CND
#define FIGURE_X 89
#define FIGURE_Y 38
#define BAR_W 31
#define BAR_H 7

// RAD
#define SCALE_LEFT 12
#define SCALE_RIGHT 306
#define SCALE_Y 147
#define SCALE_SPLIT 112
#define SCALE_X0 158
#define SCALE_X1 301
#define RAD_MAX 1000
#define RAD_TEXT_Y 157

// EFF
#define EFF_NAME_X 48
#define EFF_DESC_X 169
#define EFF_Y 102
#define EFF_STEP 18

enum StatusPage { PAGE_CND, PAGE_RAD, PAGE_EFF, PAGE_COUNT };

static byte page = PAGE_CND;

struct Point {
  int16_t x, y;
};

// Indexed by Limb.
static const Point barPos[LIMB_COUNT] = {
  { 145, 27 },   // head
  { 55, 66 },    // left arm
  { 234, 56 },   // right arm
  { 145, 100 },  // torso
  { 55, 146 },   // left leg
  { 234, 145 },  // right leg
};

static int16_t textWidth(const char *text) {
  size_t len = strlen(text);
  return len ? len * 6 - 1 : 0;
}

static void printAt(Adafruit_GFX &gfx, int16_t x, int16_t y, const char *text) {
  gfx.setCursor(x, y);
  gfx.print(text);
}

static void printRight(
  Adafruit_GFX &gfx,
  int16_t right,
  int16_t y,
  const char *text
) {
  printAt(gfx, right - textWidth(text) + 1, y, text);
}

static void drawMenu(Adafruit_GFX &gfx, byte active) {
  static const char *const items[] = { "CND", "RAD", "EFF" };

  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  for (byte i = 0; i < PAGE_COUNT; i++) {
    printAt(gfx, MENU_X, MENU_Y + i * MENU_STEP, items[i]);
  }

  gfx.drawRect(12, MENU_Y - 4 + active * MENU_STEP, 29, 18, LINE_COLOR);
}

// ---- CND ----

// Horizontal stripes, every other row dimmer; length shows the condition.
static void drawBar(Adafruit_GFX &gfx, const Point &p, uint8_t percent) {
  int16_t w = BAR_W * min(percent, (uint8_t)100) / 100;

  gfx.fillRect(p.x, p.y, BAR_W, BAR_H, BG_COLOR);
  for (int16_t row = 0; row < BAR_H; row++) {
    int16_t y = p.y + row;
    gfx.drawFastHLine(p.x, y, w, (y & 1) ? STRIPE_COLOR : LINE_COLOR);
  }
}

static void drawPageCnd(Adafruit_GFX &gfx, const PlayerStatus &p) {
  char buf[32];

  drawPageBitmap(
    gfx,
    FIGURE_X,
    FIGURE_Y,
    vault_boy,
    vault_boy_width,
    vault_boy_height,
    LINE_COLOR,
    false
  );
  for (byte i = 0; i < LIMB_COUNT; i++) {
    drawBar(gfx, barPos[i], p.limbs[i]);
  }

  gfx.setTextColor(SOFT_COLOR, BG_COLOR);
  snprintf(buf, sizeof(buf), "(%d) Stimpak S)", p.stimpaks);
  printRight(gfx, INFO_RIGHT, 32, buf);
  snprintf(buf, sizeof(buf), "(%d) Doctor's", p.doctorsBags);
  printRight(gfx, INFO_RIGHT, 71, buf);
  printRight(gfx, INFO_RIGHT, 81, "Bag E)");

  snprintf(buf, sizeof(buf), "%s - Lvl. %d", p.name, p.level);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);
  printAt(gfx, 160 - textWidth(buf) / 2, 190, buf);
}

// ---- RAD ----

static int16_t radX(int rads) {
  long r = constrain(rads, 0, RAD_MAX);
  return SCALE_X0 + r * (SCALE_X1 - SCALE_X0) / RAD_MAX;
}

// Downward triangle on the scale line with a stem.
static void drawMarker(Adafruit_GFX &gfx, int16_t x) {
  gfx.fillRect(x - 2, SCALE_Y + 1, 5, 2, LINE_COLOR);
  gfx.fillRect(x - 1, SCALE_Y + 3, 3, 2, LINE_COLOR);
  gfx.drawFastVLine(x, SCALE_Y, 10, LINE_COLOR);
}

static void drawPageRad(Adafruit_GFX &gfx, const PlayerStatus &p) {
  char buf[8];

  gfx.setTextColor(SOFT_COLOR, BG_COLOR);
  printRight(gfx, INFO_RIGHT, 32, "RadAway A)");
  printRight(gfx, INFO_RIGHT, 50, "Rad-X X)");

  gfx.setTextColor(LINE_COLOR, BG_COLOR);
  printAt(gfx, radX(500) - textWidth("500") / 2, 135, "500");
  printRight(gfx, 304, 135, "1000");

  gfx.drawFastHLine(SCALE_LEFT, SCALE_Y, SCALE_RIGHT - SCALE_LEFT + 1, LINE_COLOR);
  gfx.drawFastVLine(SCALE_SPLIT, SCALE_Y, 19, LINE_COLOR);

  for (int rads = 100; rads < RAD_MAX; rads += 100) {
    gfx.drawFastVLine(radX(rads), SCALE_Y, rads == 500 ? 10 : 6, LINE_COLOR);
  }
  drawMarker(gfx, radX(0));
  drawMarker(gfx, radX(RAD_MAX));

  // Arrow pointing up at the current rads.
  int16_t ax = radX(p.rads);
  gfx.drawFastVLine(ax, 159, 18, LINE_COLOR);
  gfx.drawLine(ax, 159, ax - 4, 164, LINE_COLOR);
  gfx.drawLine(ax, 159, ax + 4, 164, LINE_COLOR);

  printAt(gfx, 15, RAD_TEXT_Y, "RAD RESIST");
  snprintf(buf, sizeof(buf), "%d%%", p.radResist);
  printRight(gfx, SCALE_SPLIT - 5, RAD_TEXT_Y, buf);
  printAt(gfx, SCALE_SPLIT + 3, RAD_TEXT_Y, "rads");
}

// ---- EFF ----

static void drawPageEff(Adafruit_GFX &gfx, const PlayerStatus &p) {
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  for (byte i = 0; i < p.effectCount; i++) {
    int16_t y = EFF_Y + i * EFF_STEP;
    printAt(gfx, EFF_NAME_X, y, p.effects[i].name);
    printAt(gfx, EFF_DESC_X, y, p.effects[i].description);
  }
}

static void drawBody(Adafruit_GFX &gfx) {
  gfx.fillRect(BODY_X, BODY_Y, BODY_W, BODY_H, BG_COLOR);
  gfx.setTextSize(1);

  drawMenu(gfx, page);

  switch (page) {
    case PAGE_CND:
      drawPageCnd(gfx, player);
      break;
    case PAGE_RAD:
      drawPageRad(gfx, player);
      break;
    case PAGE_EFF:
      drawPageEff(gfx, player);
      break;
  }
}

void selectStatusPage(Adafruit_GFX &gfx, int step) {
  page = (page + step + PAGE_COUNT) % PAGE_COUNT;
  drawBody(gfx);
}

void drawScreenStats(Adafruit_GFX &gfx) {
  drawFrame(gfx);
  drawStatusHeader(gfx, "STATS", player);
  drawBody(gfx);
  drawFooter(gfx, TAB_STATUS);
};
