#pragma once

#include <Adafruit_GFX.h>

#include "../data/player.h"

struct HeaderCell {
  const char *label;
  const char *value;
  int16_t width;
};

void drawHeader(
  Adafruit_GFX &gfx,
  const char *title,
  const HeaderCell *cells,
  uint8_t count
);

void drawStatusHeader(
  Adafruit_GFX &gfx,
  const char *title,
  const PlayerStatus &player
);
