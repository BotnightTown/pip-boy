#include "frame.h"

#include "theme.h"

void drawFrame(Adafruit_GFX &gfx) {
  gfx.fillScreen(BG_COLOR);

  // Top left
  gfx.drawLine(5, 5, 15, 5, LINE_COLOR);
  gfx.drawLine(5, 5, 5, 15, LINE_COLOR);
  // Top right
  gfx.drawLine(314, 5, 304, 5, LINE_COLOR);
  gfx.drawLine(314, 5, 314, 15, LINE_COLOR);
  // Bottom left
  gfx.drawLine(5, 234, 15, 234, LINE_COLOR);
  gfx.drawLine(5, 234, 5, 224, LINE_COLOR);
  // Bottom right
  gfx.drawLine(314, 234, 304, 234, LINE_COLOR);
  gfx.drawLine(314, 234, 314, 224, LINE_COLOR);
}
