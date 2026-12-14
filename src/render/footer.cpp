#include "footer.h"

#include <Arduino.h>

#include "theme.h"

#define FOOTER_TEXT_Y 215
#define FOOTER_BOX_Y 209
#define FOOTER_BOX_H 17
#define FOOTER_BOX_PAD 5

static const char *const tabs[] = { "Status",
                                    "S.P.E.C.I.A.L.",
                                    "Skills",
                                    "Perks",
                                    "General" };
static const int16_t tabX[] = { 15, 67, 161, 209, 255 };

void drawFooter(Adafruit_GFX &gfx, StatsTab active) {
  gfx.setTextSize(1);
  gfx.setTextColor(LINE_COLOR, BG_COLOR);

  for (byte i = 0; i < 5; i++) {
    gfx.setCursor(tabX[i], FOOTER_TEXT_Y);
    gfx.print(tabs[i]);
  }

  // Text is len * 6 - 1 px wide; equal padding on both sides.
  int16_t width = strlen(tabs[active]) * 6 - 1 + FOOTER_BOX_PAD * 2;
  gfx.drawRect(
    tabX[active] - FOOTER_BOX_PAD,
    FOOTER_BOX_Y,
    width,
    FOOTER_BOX_H,
    LINE_COLOR
  );

  gfx.drawFastHLine(14, 228, 293, DIM_COLOR);
}
