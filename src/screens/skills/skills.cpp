#include "skills.h"
#include <Arduino.h>
#include <ArduinoJson.h>

#include "../../data/player.h"
#include "../../icons/icon.h"
#include "../../icons/skills/Barter.h"
#include "../../icons/skills/EnergyWeapons.h"
#include "../../icons/skills/Explosives.h"
#include "../../icons/skills/Lockpick.h"
#include "../../icons/skills/Guns.h"
#include "../../icons/skills/Medicine.h"
#include "../../icons/skills/MeleeWeapons.h"
#include "../../icons/skills/Repair.h"
#include "../../icons/skills/Science.h"
#include "../../icons/skills/Sneak.h"
#include "../../icons/skills/Speech.h"
#include "../../icons/skills/Survival.h"
#include "../../icons/skills/Unarmed.h"
#include "../../render/footer.h"
#include "../../render/frame.h"
#include "../../render/header.h"
#include "../../render/render.h"
#include "../../render/theme.h"

#define VISIBLE_ROWS 9
#define ROW_Y 32
#define ROW_STEP 18

#define NAME_X 29
#define VALUE_RIGHT 130
#define BONUS_X 133

#define SELECT_X 22
#define SELECT_W 131
#define SELECT_H 17

// Scroll bar: arrows at both ends, a thumb between them
#define SCROLL_X 14
#define SCROLL_TOP 29
#define SCROLL_BOTTOM 192
#define THUMB_TOP 38
#define THUMB_BOTTOM 183
#define THUMB_H 26

#define ICON_X 157
#define ICON_Y 24
#define ICON_W 150
#define ICON_H 100

#define DIVIDER_Y 129
#define DIVIDER_LEFT 156
#define DIVIDER_RIGHT 306

#define DESC_X 157
#define DESC_Y 136
#define DESC_CHARS 25
#define DESC_LINES 7
#define DESC_LINE_H 10

extern const char skillsJson[] asm("_binary_src_data_skills_json_start");

struct NamedIcon {
  const char *name;
  Icon icon;
};

#define SKILL_ICON(name, id) \
  { \
    name, { \
      id##_width, id##_height, id \
    } \
  }

// Barter and Lockpick have no icon yet, their box stays empty.
static const NamedIcon icons[] = {
  SKILL_ICON("barter", Barter),
  SKILL_ICON("energy_weapons", EnergyWeapons),
  SKILL_ICON("explosives", Explosives),
  SKILL_ICON("lockpick", Lockpick),
  SKILL_ICON("guns", Guns),
  SKILL_ICON("medicine", Medicine),
  SKILL_ICON("melee_weapons", MeleeWeapons),
  SKILL_ICON("repair", Repair),
  SKILL_ICON("science", Science),
  SKILL_ICON("sneak", Sneak),
  SKILL_ICON("speech", Speech),
  SKILL_ICON("survival", Survival),
  SKILL_ICON("unarmed", Unarmed),
};

static JsonDocument skills;
static byte skillCount = 0;
static byte selectedSkill = 0;
static byte topSkill = 0; // first visible row

static void loadSkills() {
  if (skillCount > 0) return;

  DeserializationError error = deserializeJson(skills, skillsJson);
  if (error) {
    Serial.printf("skills.json: %s\n", error.c_str());
    return;
  }

  skillCount = skills.as<JsonArray>().size();
}

static const Icon *findIcon(const char *name) {
  for (const NamedIcon &entry : icons) {
    if (strcmp(entry.name, name) == 0) return &entry.icon;
  }
  return nullptr;
}

// Padded to full width, so a row can be printed over the previous one.
static void drawRow(Adafruit_GFX &gfx, byte row) {
  JsonObject skill = skills[topSkill + row];
  int bonus = skill["bonus"] | 0;
  int value = (skill["value"] | 0) + bonus;
  int16_t y = ROW_Y + row * ROW_STEP;
  char buf[16];

  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  snprintf(buf, sizeof(buf), "%-14s", skill["name"] | "?");
  gfx.setCursor(NAME_X, y);
  gfx.print(buf);

  snprintf(buf, sizeof(buf), "%2d", value);
  gfx.setCursor(VALUE_RIGHT - (int16_t)strlen(buf) * 6 + 1, y);
  gfx.print(buf);

  // Raised or lowered by an active effect
  gfx.setCursor(BONUS_X, y);
  gfx.print(bonus > 0 ? "(+)" : bonus < 0 ? "(-)" : "   ");
}

static void drawScrollBar(Adafruit_GFX &gfx) {
  if (skillCount <= VISIBLE_ROWS) return;

  gfx.drawLine(SCROLL_X, SCROLL_TOP, SCROLL_X - 3, SCROLL_TOP + 4, LINE_COLOR);
  gfx.drawLine(SCROLL_X, SCROLL_TOP, SCROLL_X + 3, SCROLL_TOP + 4, LINE_COLOR);
  gfx.drawLine(
    SCROLL_X,
    SCROLL_BOTTOM,
    SCROLL_X - 3,
    SCROLL_BOTTOM - 4,
    LINE_COLOR
  );
  gfx.drawLine(
    SCROLL_X,
    SCROLL_BOTTOM,
    SCROLL_X + 3,
    SCROLL_BOTTOM - 4,
    LINE_COLOR
  );

  int16_t track = THUMB_BOTTOM - THUMB_TOP + 1;
  int16_t offset = topSkill * (track - THUMB_H) / (skillCount - VISIBLE_ROWS);
  gfx.drawFastVLine(SCROLL_X, THUMB_TOP, track, BG_COLOR);
  gfx.drawFastVLine(SCROLL_X, THUMB_TOP + offset, THUMB_H, LINE_COLOR);
}

static void drawList(Adafruit_GFX &gfx) {
  for (byte row = 0; row < VISIBLE_ROWS && topSkill + row < skillCount; row++) {
    drawRow(gfx, row);
  }
  drawScrollBar(gfx);
}

static void drawSelection(Adafruit_GFX &gfx, uint16_t color) {
  int16_t y = ROW_Y + (selectedSkill - topSkill) * ROW_STEP - 5;
  gfx.drawRect(SELECT_X, y, SELECT_W, SELECT_H, color);
}

static void drawSelected(Adafruit_GFX &gfx) {
  JsonObject skill = skills[selectedSkill];

  drawSelection(gfx, LINE_COLOR);
  drawIconFit(
    gfx,
    findIcon(skill["icon"] | ""),
    ICON_X,
    ICON_Y,
    ICON_W,
    ICON_H
  );
  drawTextBlock(
    gfx,
    skill["description"] | "",
    DESC_X,
    DESC_Y,
    DESC_CHARS,
    DESC_LINES,
    DESC_LINE_H
  );
}

void selectSkill(Adafruit_GFX &gfx, int step) {
  if (skillCount == 0) return;

  drawSelection(gfx, BG_COLOR);
  selectedSkill = (selectedSkill + step + skillCount) % skillCount;

  byte oldTop = topSkill;
  if (selectedSkill < topSkill) topSkill = selectedSkill;
  if (selectedSkill >= topSkill + VISIBLE_ROWS) {
    topSkill = selectedSkill - VISIBLE_ROWS + 1;
  }
  if (topSkill != oldTop) drawList(gfx);

  drawSelected(gfx);
}

void drawScreenSkills(Adafruit_GFX &gfx) {
  drawFrame(gfx);
  drawStatusHeader(gfx, "STATS", player);

  gfx.drawFastHLine(
    DIVIDER_LEFT,
    DIVIDER_Y,
    DIVIDER_RIGHT - DIVIDER_LEFT + 1,
    LINE_COLOR
  );
  gfx.drawFastVLine(DIVIDER_RIGHT, DIVIDER_Y, 7, LINE_COLOR);

  loadSkills();
  if (skillCount > 0) {
    drawList(gfx);
    drawSelected(gfx);
  }

  drawFooter(gfx, TAB_SKILLS);
}
