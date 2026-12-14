#ifndef HYBRID_GAME_WEAPON_H
#define HYBRID_GAME_WEAPON_H

#include "hybrid_types.h"

/*
 * JP retail weapon/attack state table.
 *
 * The first 26 records at 0x8008968C are weapon-state slots.  They are the
 * leading subset of a 32 x 0x2C attack-definition family that ends at
 * 0x80089C0C; records 26..31 are attack-only tail definitions.  The serialized 12 x 16
 * actor-animation script-pointer table is separately located at 0x8008B204.
 * The same record is used by player weapon ownership /
 * selection code and by scripted blast attacks.
 *
 * Names below are descriptive preservation names.  Unknown fields remain
 * deliberately generic until their use is demonstrated in code.
 */
typedef struct HybridWeaponState {
    s16 impact_damage;        /* 0x00: base/direct-hit damage passed into attack/hit handling */
    s16 param_02;             /* 0x02 */
    s16 param_04;             /* 0x04 */
    s16 param_06;             /* 0x06 */
    u8  param_08;             /* 0x08 */
    s8  current_clip;         /* 0x09: initialized from clip_capacity on unlock */
    u8  ammo_cost;            /* 0x0a: minimum reserve ammo required by no-clip path */
    s8  clip_capacity;        /* 0x0b: positive for clip-fed weapons; -1 on several others */
    s16 param_0c;             /* 0x0c */
    s16 projectile_type;      /* 0x0e: ECD type allocated for projectile weapons */
    s8  ammo_class;           /* 0x10: signed ammo-pool/category index */
    u8  param_11;             /* 0x11 */
    u16 owned;                /* 0x12: zero until acquired/unlocked */
    u32 param_14;             /* 0x14 */
    s32 blast_radius;         /* 0x18: distance limit used by blast falloff */
    s16 max_blast_damage;     /* 0x1c */
    s16 param_1e;             /* 0x1e */
    s16 param_20;             /* 0x20 */
    s16 param_22;             /* 0x22 */
    s16 param_24;             /* 0x24 */
    s16 param_26;             /* 0x26 */
    s16 param_28;             /* 0x28 */
    s16 param_2a;             /* 0x2a */
} HybridWeaponState;

typedef char HybridWeaponStateSizeCheck[(sizeof(HybridWeaponState) == 0x2c) ? 1 : -1];

#define HYBRID_WEAPON_TABLE_ADDR  0x8008968Cu
#define HYBRID_WEAPON_TABLE_COUNT 26

/*
 * The 16 named weapon pickup types (64..79) map to slots 8..23 through the
 * retail pickup switch.  The mapping is not purely sequential: the weapon
 * families are reordered in the runtime table.  See docs/re_pass11/
 * weapon_slot_names_jp.csv for the exact proven type -> slot mapping.
 */
enum HybridWeaponSlot {
    HYBRID_WEAPON_MAKENHOFF_MP6 = 8,
    HYBRID_WEAPON_DYNACORP_VIPER = 9,
    HYBRID_WEAPON_ARASAKO_VRFM = 10,
    HYBRID_WEAPON_ARASAKO_SHURNIN = 11,
    HYBRID_WEAPON_MAKENHOFF_C1_FLECHETTE = 12,
    HYBRID_WEAPON_ARASAKO_DF2_FLECHETTE = 13,
    HYBRID_WEAPON_DYNACORP_COBRA_FLECHETTE = 14,
    HYBRID_WEAPON_GLECK_FZK_FLECHETTE = 15,
    HYBRID_WEAPON_GLECK_FZ320_FUSION_PISTOL = 16,
    HYBRID_WEAPON_ED_PF1_PLASMA_RIFLE = 17,
    HYBRID_WEAPON_ED_FF3_FUSION_RIFLE = 18,
    HYBRID_WEAPON_MAKENHOFF_PLASMA_CANNON = 19,
    HYBRID_WEAPON_GLECK_FZ425_FUSION_CANNON = 20,
    HYBRID_WEAPON_ARASAKO_RP2_MICROMISSILE = 21,
    HYBRID_WEAPON_DYNACORP_PYTHON_MICROMISSILE = 22,
    HYBRID_WEAPON_DRAGONFIRE_LAUNCHER = 23
};

s32 weapon_unlock_slot(s16 slot);
/* JP 0x80024AC4: wraps over slots 0..23 and skips unowned records. */
s32 weapon_cycle_owned_slot(s32 direction);
void weapon_reload(s16 slot);
void weapon_fire(s16 slot);

#endif
