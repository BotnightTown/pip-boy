#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Arduino.h>
#include "render/render.h"
#include "screens/skills/skills.h"
#include "screens/special/special.h"
#include "screens/stats/stats.h"

#define TFT_CS 10
#define TFT_DC 15
#define TFT_RST 14

#define ENC_CLK 40
#define ENC_DT 41
#define ENC_SW 42

#define BTN_NEXT 16
#define BTN_PREV 17
#define BTN_1 18
#define BTN_2 19
#define BTN_3 20

enum Screen {
  SCREEN_STATUS,
  SCREEN_SPECIAL,
  SCREEN_SKILLS,
  SCREEN_PERKS,
  SCREEN_GENERAL,
  SCREEN_COUNT
};

Screen currentScreen = SCREEN_STATUS;

bool lastClk = HIGH;
bool lastNext = HIGH;
bool lastPrev = HIGH;

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void showScreen(Screen screen) {
  currentScreen = screen;
  switch (screen) {
    case SCREEN_STATUS:
      drawScreenStats(tft);
      break;
    case SCREEN_SPECIAL:
      drawScreenSpecial(tft);
      break;
    case SCREEN_SKILLS:
      drawScreenSkills(tft);
      break;
    default:
      break;
  }
}

void switchScreen(int step) {
  int next = (currentScreen + step + SCREEN_COUNT) % SCREEN_COUNT;
  showScreen((Screen)next);
}

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1);
  tft.invertDisplay(true);
  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  pinMode(BTN_NEXT, INPUT_PULLUP);
  pinMode(BTN_PREV, INPUT_PULLUP);
  lastClk = digitalRead(ENC_CLK);
  lastNext = digitalRead(BTN_NEXT);
  lastPrev = digitalRead(BTN_PREV);
  showScreen(currentScreen);
}

void loop() {
  bool clk = digitalRead(ENC_CLK);

  if (lastClk == HIGH && clk == LOW) {
    int step = digitalRead(ENC_DT) == HIGH ? 1 : -1;
    if (currentScreen == SCREEN_SPECIAL) selectStat(tft, step);
    if (currentScreen == SCREEN_SKILLS) selectSkill(tft, step);
    if (currentScreen == SCREEN_STATUS) selectStatusPage(tft, step);
  }
  lastClk = clk;

  bool next = digitalRead(BTN_NEXT);
  bool prev = digitalRead(BTN_PREV);
  if (lastNext == HIGH && next == LOW) switchScreen(1);
  if (lastPrev == HIGH && prev == LOW) switchScreen(-1);
  lastNext = next;
  lastPrev = prev;

  delay(1);
}
