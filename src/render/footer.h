#pragma once

#include <Adafruit_GFX.h>

enum StatsTab {
  TAB_STATUS,
  TAB_SPECIAL,
  TAB_SKILLS,
  TAB_PERKS,
  TAB_GENERAL,
};

void drawFooter(Adafruit_GFX &gfx, StatsTab active);
