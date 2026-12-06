#include "render.h"

#include <Arduino.h>

void drawPageBitmap(
  Adafruit_GFX &gfx,
  int16_t x,
  int16_t y,
  const unsigned char *bitmap,
  int16_t w,
  int16_t h,
  uint16_t color,
  bool inkBit
) {
  gfx.startWrite();
  for (int16_t j = 0; j < h; j++) {
    for (int16_t i = 0; i < w; i++) {
      unsigned char b = pgm_read_byte(&bitmap[(j / 8) * w + i]);
      bool bit = b & (1 << (j & 7));
      if (bit == inkBit) {
        gfx.writePixel(x + i, y + j, color);
      }
    }
  }
  gfx.endWrite();
}
