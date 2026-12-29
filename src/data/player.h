#pragma once

#include <stdint.h>

enum Limb {
  LIMB_HEAD,
  LIMB_LEFT_ARM,
  LIMB_RIGHT_ARM,
  LIMB_TORSO,
  LIMB_LEFT_LEG,
  LIMB_RIGHT_LEG,
  LIMB_COUNT,
};

struct Effect {
  const char *name;
  const char *description;
};

struct PlayerStatus {
  const char *name;
  int level;
  int hp, hpMax;
  int ap, apMax;
  int xp, xpMax;
  int stimpaks;
  int doctorsBags;
  uint8_t limbs[LIMB_COUNT];  // condition, 0..100 %
  int rads;                   // 0..1000
  int radResist;              // %
  bool addicted;              // chems or alcohol
  const Effect *effects;
  uint8_t effectCount;
};

// What a limb does to the player once its condition drops to 0.
struct LimbInjury {
  const char *shortName;
  Effect effect;
  const char *stat;  // S.P.E.C.I.A.L. id from special.json, or nullptr
  int penalty;
};

extern const LimbInjury limbInjuries[LIMB_COUNT];

extern PlayerStatus player;

bool isCrippled(const PlayerStatus &p, uint8_t limb);
uint8_t crippledCount(const PlayerStatus &p);

// Total amount the crippled limbs take away from a S.P.E.C.I.A.L. stat.
int statPenalty(const PlayerStatus &p, const char *stat);
