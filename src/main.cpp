#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Arduino.h>
#include "render/render.h"
#include "screens/stats/special.h"

#define TFT_CS 10
#define TFT_DC 15
#define TFT_RST 14

#define BTN_1 16
#define BTN_2 17
#define BTN_3 18
#define BTN_3 19

bool lastBtn1 = HIGH;
bool lastBtn2 = HIGH;

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1);
  tft.invertDisplay(true);
  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  drawScreen(tft);
}

void loop() {
  bool btn1 = digitalRead(BTN_1);
  bool btn2 = digitalRead(BTN_2);

  if (lastBtn1 == HIGH && btn1 == LOW) selectStat(tft, 1);
  if (lastBtn2 == HIGH && btn2 == LOW) selectStat(tft, -1);

  lastBtn1 = btn1;
  lastBtn2 = btn2;
  delay(10);
}
