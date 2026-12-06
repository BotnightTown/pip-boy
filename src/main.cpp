#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Arduino.h>
#include "render/render.h"
#include "screens/pipboy_stats.h"
#include "screens/pipboy_special.h"
#include "screens/pipboy_map.h"
#include <SPI.h>
#include "screens/stats/special.h"

#define TFT_CS 10
#define TFT_DC 15
#define TFT_RST 14

#define BTN_1 16
#define BTN_2 17

const uint16_t *screens[] = { pipboy_stats, pipboy_special, pipboy_map };
uint8_t current = 0;
bool lastBtn = HIGH;

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  tft.begin();
  tft.setRotation(1);
  tft.invertDisplay(true);
  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  drawScreen(tft);
  // tft.fillScreen(ILI9341_RED);
}

void loop() {
  bool btn = digitalRead(BTN_1);
  if (lastBtn == HIGH && btn == LOW) {
    current = (current + 1) % 3;
    drawScreen(tft);
    // tft.drawRGBBitmap(0, 0, screens[current], 320, 240);
  }
  lastBtn = btn;
  delay(10);
}
