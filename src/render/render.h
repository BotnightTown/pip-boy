#pragma once

#include <Adafruit_GFX.h>

#include "../icons/icon.h"

void drawPageBitmap(
  Adafruit_GFX &gfx,
  int16_t x,
  int16_t y,
  const unsigned char *bitmap,
  int16_t w,
  int16_t h,
  uint16_t color,
  bool inkBit = true
);

// Scales the icon down to the box height and centers it; the rest of the box
// is cleared. A null icon just clears the box.
void drawIconFit(
  Adafruit_GFX &gfx,
  const Icon *icon,
  int16_t x,
  int16_t y,
  int16_t w,
  int16_t h
);

// Clears the block and prints text into it, wrapping on spaces and "\n".
void drawTextBlock(
  Adafruit_GFX &gfx,
  const char *text,
  int16_t x,
  int16_t y,
  byte chars,
  byte lines,
  byte lineH
);
