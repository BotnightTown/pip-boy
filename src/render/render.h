#pragma once

#include <Adafruit_GFX.h>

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
