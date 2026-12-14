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
  const Effect *effects;
  uint8_t effectCount;
};

extern PlayerStatus player;
