#include "player.h"

#include <string.h>

// In Limb order.
const LimbInjury limbInjuries[LIMB_COUNT] = {
  { "Head", { "Crippled Head", "Perception -4" }, "perception", 4 },
  { "L.Arm", { "Crippled Left Arm", "Unsteady aim" }, nullptr, 0 },
  { "R.Arm", { "Crippled Right Arm", "Unsteady aim" }, nullptr, 0 },
  { "Torso", { "Crippled Torso", "Endurance -2" }, "endurance", 2 },
  { "L.Leg", { "Crippled Left Leg", "Slower movement" }, nullptr, 0 },
  { "R.Leg", { "Crippled Right Leg", "Slower movement" }, nullptr, 0 },
};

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
  .rads = 0,
  .radResist = 0,
  .addicted = false,
  .effects = effects,
  .effectCount = sizeof(effects) / sizeof(effects[0]),
};

bool isCrippled(const PlayerStatus &p, uint8_t limb) {
  return p.limbs[limb] == 0;
}

uint8_t crippledCount(const PlayerStatus &p) {
  uint8_t count = 0;
  for (uint8_t i = 0; i < LIMB_COUNT; i++) {
    if (isCrippled(p, i)) count++;
  }
  return count;
}

int statPenalty(const PlayerStatus &p, const char *stat) {
  int total = 0;
  for (uint8_t i = 0; i < LIMB_COUNT; i++) {
    const LimbInjury &injury = limbInjuries[i];
    if (isCrippled(p, i) && injury.stat && strcmp(injury.stat, stat) == 0) {
      total += injury.penalty;
    }
  }
  return total;
}
