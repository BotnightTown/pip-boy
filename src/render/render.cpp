#include "render.h"

#include <Arduino.h>

#include "theme.h"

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

void drawIconFit(
  Adafruit_GFX &gfx,
  const Icon *icon,
  int16_t x,
  int16_t y,
  int16_t w,
  int16_t h
) {
  if (!icon) {
    gfx.fillRect(x, y, w, h, BG_COLOR);
    return;
  }

  int iw = min(icon->w * h / icon->h, (int)w);
  int left = (w - iw) / 2;

  gfx.startWrite();
  for (int row = 0; row < h; row++) {
    int runStart = 0;
    uint16_t runColor = BG_COLOR;

    for (int col = 0; col < w; col++) {
      uint16_t color = BG_COLOR;
      int ix = col - left;

      if (ix >= 0 && ix < iw) {
        int ink = 0, total = 0;
        for (int sy = row * icon->h / h; sy < (row + 1) * icon->h / h; sy++) {
          for (int sx = ix * icon->w / iw; sx < (ix + 1) * icon->w / iw; sx++) {
            byte b = pgm_read_byte(&icon->data[(sy / 8) * icon->w + sx]);
            if (!(b & (1 << (sy & 7)))) ink++;
            total++;
          }
        }
        if (ink * 100 >= total * 35) color = LINE_COLOR;
      }

      if (color != runColor) {
        gfx.writeFastHLine(x + runStart, y + row, col - runStart, runColor);
        runStart = col;
        runColor = color;
      }
    }

    gfx.writeFastHLine(x + runStart, y + row, w - runStart, runColor);
  }
  gfx.endWrite();
}

void drawTextBlock(
  Adafruit_GFX &gfx,
  const char *text,
  int16_t x,
  int16_t y,
  byte chars,
  byte lines,
  byte lineH
) {
  gfx.fillRect(x, y, chars * 6, lines * lineH, BG_COLOR);

  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  for (byte line = 0; line < lines && *text; line++) {
    size_t len = strcspn(text, "\n");

    if (len > chars) {
      len = chars;
      while (len > 0 && text[len] != ' ') len--;
      if (len == 0) len = chars;
    }

    gfx.setCursor(x, y + line * lineH);
    for (size_t i = 0; i < len; i++) gfx.write(text[i]);

    text += len;
    while (*text == ' ') text++;
    if (*text == '\n') text++;
  }
}
