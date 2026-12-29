#include "stats.h"
#include <Arduino.h>

#include "../../data/player.h"
#include "../../icons/body parts/face_00.h"
#include "../../icons/body parts/face_01.h"
#include "../../icons/body parts/face_02.h"
#include "../../icons/body parts/face_03.h"
#include "../../icons/body parts/face_04.h"
#include "../../icons/body parts/face_10.h"
#include "../../icons/body parts/head.h"
#include "../../icons/body parts/head_broken.h"
#include "../../icons/body parts/left_arm.h"
#include "../../icons/body parts/left_arm_broken.h"
#include "../../icons/body parts/left_leg.h"
#include "../../icons/body parts/left_leg_broken.h"
#include "../../icons/body parts/right_arm.h"
#include "../../icons/body parts/right_arm_broken.h"
#include "../../icons/body parts/right_leg.h"
#include "../../icons/body parts/right_leg_broken.h"
#include "../../icons/body parts/torso.h"
#include "../../icons/body parts/torso_broken.h"
#include "../../icons/icon.h"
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
#define INJURY_Y 199
#define BAR_W 31
#define BAR_H 7
#define BAR_PAD 2 // 1px frame + 1px gap around the bar

// RAD
#define SCALE_LEFT 12
#define SCALE_RIGHT 306
#define SCALE_Y 147
#define SCALE_SPLIT 112
#define SCALE_X0 158
#define SCALE_X1 301
#define RAD_MAX 1000
#define RAD_SICKNESS 200 // first stage of radiation sickness
#define RAD_TEXT_Y 157

// EFF
#define EFF_NAME_X 48
#define EFF_DESC_X 169
#define EFF_Y 102
#define EFF_STEP 18
#define EFF_LAST_Y 192

enum StatusPage { PAGE_CND, PAGE_RAD, PAGE_EFF, PAGE_COUNT };

static byte page = PAGE_CND;

struct Point {
  int16_t x, y;
};

// Left and right are the character's own, so left limbs are on the right side
// of the screen.
static const Point barPos[LIMB_COUNT] = {
  { 145, 27 }, // head
  { 234, 56 }, // left arm
  { 55, 66 }, // right arm
  { 145, 100 }, // torso
  { 234, 145 }, // left leg
  { 55, 146 }, // right leg
};

struct BodyPart {
  Icon icon;
  int16_t x, y; // offset from the figure's top left corner
};

// Both tables are in Limb order.
static const BodyPart wholeParts[LIMB_COUNT] = {
  { { head_width, head_height, head }, 52, 0 },
  { { left_arm_width, left_arm_height, left_arm }, 88, 42 },
  { { right_arm_width, right_arm_height, right_arm }, 0, 43 },
  { { torso_width, torso_height, torso }, 45, 43 },
  { { left_leg_width, left_leg_height, left_leg }, 69, 88 },
  { { right_leg_width, right_leg_height, right_leg }, 24, 87 },
};

static const BodyPart brokenParts[LIMB_COUNT] = {
  { { head_broken_width, head_broken_height, head_broken }, 52, 0 },
  { { left_arm_broken_width, left_arm_broken_height, left_arm_broken }, 90, 43 },
  { { right_arm_broken_width, right_arm_broken_height, right_arm_broken }, 0, 43 },
  { { torso_broken_width, torso_broken_height, torso_broken }, 47, 43 },
  { { left_leg_broken_width, left_leg_broken_height, left_leg_broken }, 69, 89 },
  { { right_leg_broken_width, right_leg_broken_height, right_leg_broken }, 26, 88 },
};

enum Face { FACE_00, FACE_01, FACE_02, FACE_03, FACE_04, FACE_10, FACE_COUNT };

static const BodyPart faces[FACE_COUNT] = {
  { { face_00_width, face_00_height, face_00 }, 59, 15 },
  { { face_01_width, face_01_height, face_01 }, 60, 14 },
  { { face_02_width, face_02_height, face_02 }, 59, 15 },
  { { face_03_width, face_03_height, face_03 }, 61, 17 },
  { { face_04_width, face_04_height, face_04 }, 60, 15 },
  { { face_10_width, face_10_height, face_10 }, 61, 15 },
};


static int16_t textWidth(const char *text) {
  size_t len = strlen(text);
  return len ? len * 6 - 1 : 0;
}

static void printAt(Adafruit_GFX &gfx, int16_t x, int16_t y, const char *text) {
  gfx.setCursor(x, y);
  gfx.print(text);
}

static void
printRight(Adafruit_GFX &gfx, int16_t right, int16_t y, const char *text) {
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
// The frame keeps the full bar size visible when the limb is damaged.
static void drawBar(Adafruit_GFX &gfx, const Point &p, uint8_t percent) {
  int16_t w = BAR_W * min(percent, (uint8_t)100) / 100;

  int16_t fx = p.x - BAR_PAD;
  int16_t fy = p.y - BAR_PAD;
  int16_t fw = BAR_W + BAR_PAD * 2;
  int16_t fh = BAR_H + BAR_PAD * 2;

  gfx.fillRect(fx, fy, fw, fh, BG_COLOR);
  gfx.drawRect(fx, fy, fw, fh, LINE_COLOR);
  for (int16_t row = 0; row < BAR_H; row++) {
    int16_t y = p.y + row;
    gfx.drawFastHLine(p.x, y, w, (y & 1) ? STRIPE_COLOR : LINE_COLOR);
  }
}

static void drawBodyPart(Adafruit_GFX &gfx, const BodyPart &part) {
  drawPageBitmap(
    gfx,
    FIGURE_X + part.x,
    FIGURE_Y + part.y,
    part.icon.data,
    part.icon.w,
    part.icon.h,
    LINE_COLOR,
    false
  );
}

// The most serious condition wins.
static Face pickFace(const PlayerStatus &p) {
  byte crippled = crippledCount(p);

  if (isCrippled(p, LIMB_HEAD)) return FACE_04; // dazed, crossed eyes
  if (crippled > 1) return FACE_02; // clenched teeth
  if (p.addicted) return FACE_10; // tongue out
  if (p.rads >= RAD_SICKNESS) return FACE_01; // sad
  if (crippled == 1) return FACE_03; // in pain
  return FACE_00; // smile
}

// A limb with no condition left is drawn broken.
static void drawFigure(Adafruit_GFX &gfx, const PlayerStatus &p) {
  for (byte i = 0; i < LIMB_COUNT; i++) {
    drawBodyPart(gfx, isCrippled(p, i) ? brokenParts[i] : wholeParts[i]);
  }
  drawBodyPart(gfx, faces[pickFace(p)]);
}

// Lists the crippled limbs; all six fit on one line.
static void drawInjuryNotice(Adafruit_GFX &gfx, const PlayerStatus &p) {
  if (crippledCount(p) == 0) return;

  char buf[56] = "CRIPPLED:";
  const char *separator = " ";
  for (byte i = 0; i < LIMB_COUNT; i++) {
    if (!isCrippled(p, i)) continue;
    strlcat(buf, separator, sizeof(buf));
    strlcat(buf, limbInjuries[i].shortName, sizeof(buf));
    separator = ", ";
  }

  gfx.setTextColor(LINE_COLOR, BG_COLOR);
  printAt(gfx, 160 - textWidth(buf) / 2, INJURY_Y, buf);
}

static void drawPageCnd(Adafruit_GFX &gfx, const PlayerStatus &p) {
  char buf[32];

  drawFigure(gfx, p);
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
  printAt(gfx, 160 - textWidth(buf) / 2, 188, buf);

  drawInjuryNotice(gfx, p);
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

  gfx.drawFastHLine(
    SCALE_LEFT,
    SCALE_Y,
    SCALE_RIGHT - SCALE_LEFT + 1,
    LINE_COLOR
  );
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

static void drawEffect(Adafruit_GFX &gfx, int16_t y, const Effect &effect) {
  printAt(gfx, EFF_NAME_X, y, effect.name);
  printAt(gfx, EFF_DESC_X, y, effect.description);
}

static void drawPageEff(Adafruit_GFX &gfx, const PlayerStatus &p) {
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  // A long list starts higher so that its last row stays above the footer.
  int16_t rows = p.effectCount + crippledCount(p);
  int16_t y = min(EFF_Y, EFF_LAST_Y - (rows - 1) * EFF_STEP);

  for (byte i = 0; i < p.effectCount; i++, y += EFF_STEP) {
    drawEffect(gfx, y, p.effects[i]);
  }
  for (byte i = 0; i < LIMB_COUNT; i++) {
    if (!isCrippled(p, i)) continue;
    drawEffect(gfx, y, limbInjuries[i].effect);
    y += EFF_STEP;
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
