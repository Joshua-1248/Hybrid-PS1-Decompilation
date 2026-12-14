#ifndef HYBRID_GAME_ATTACK_H
#define HYBRID_GAME_ATTACK_H

#include "hybrid_types.h"

/*
 * Partial 0x2c-byte attack/weapon definition used by JP retail.  The direct-hit
 * damage, projectile ECD type, and blast fields below are named because their
 * behavior is directly demonstrated by weapon/attack code.  Other fields remain
 * intentionally opaque.
 */
typedef struct HybridAttackDef {
    s16 impact_damage;      /* +0x00: base/direct-hit damage */
    u8  unk_02[0x0c];
    s16 projectile_type;    /* +0x0e: ECD type allocated for projectile weapons */
    u8  unk_10[0x08];
    s32 blast_radius;      /* +0x18: maximum radius used by distance falloff */
    s16 blast_damage;      /* +0x1c: maximum damage at/near the origin */
    s16 unk_1e;
    u8  unk_20[0x0c];
} HybridAttackDef;

typedef char HybridAttackDefSizeCheck[(sizeof(HybridAttackDef) == 0x2c) ? 1 : -1];

#define HYBRID_ATTACK_DEF_TABLE_ADDR 0x8008968Cu
#define HYBRID_ATTACK_DEF_SIZE       0x2cu
#define HYBRID_ATTACK_DEF_COUNT      32

#endif
