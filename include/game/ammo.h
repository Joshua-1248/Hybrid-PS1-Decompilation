#ifndef HYBRID_GAME_AMMO_H
#define HYBRID_GAME_AMMO_H

#include "hybrid_types.h"

#define HYBRID_AMMO_COUNTS_ADDR 0x800EB638u
#define HYBRID_AMMO_MAX_ADDR    0x80089C0Cu
#define HYBRID_AMMO_CLASS_COUNT  7

enum HybridAmmoClass {
    HYBRID_AMMO_CLIP = 0,
    HYBRID_AMMO_ARMOR_PIERCING = 1,
    HYBRID_AMMO_FLECHETTE_CLIP = 2,
    HYBRID_AMMO_ENERGY_UNIT = 3,
    HYBRID_AMMO_MICRO_MISSILES = 4,
    HYBRID_AMMO_DRAGONFIRE_MISSILE = 5,
    HYBRID_AMMO_MINE = 6
};

/* Descriptive name for JP 0x8001DF24. */
s32 player_add_ammo(s16 ammo_class, s16 amount);

#endif
