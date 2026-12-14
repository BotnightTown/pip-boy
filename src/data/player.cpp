#include "player.h"

static const Effect effects[] = {
  { "Vault Suit", "Melee +2, Speech +2" },
};

PlayerStatus player = {
  .name = "Courier",
  .level = 1,
  .hp = 200,
  .hpMax = 200,
  .ap = 83,
  .apMax = 83,
  .xp = 0,
  .xpMax = 200,
  .stimpaks = 9,
  .doctorsBags = 3,
  .limbs = { 100, 100, 100, 100, 100, 100 },
  .rads = 30,
  .radResist = 8,
  .effects = effects,
  .effectCount = sizeof(effects) / sizeof(effects[0]),
};
