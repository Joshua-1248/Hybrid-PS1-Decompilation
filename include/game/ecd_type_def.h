#ifndef HYBRID_GAME_ECD_TYPE_DEF_H
#define HYBRID_GAME_ECD_TYPE_DEF_H

#include "hybrid_types.h"
#include "game/animation.h"

/*
 * Retail Japanese 5.877 entity-type definition record.
 * Table: 0x800878F4, 210 entries, 0x24 bytes each.
 */
typedef struct HybridECDTypeDef {
    u32 flags;          /* 0x00 -> ECD.flags (+0x04), runtime active bit added */
    u32 scale;          /* 0x04 -> ECD.scale (+0x08) */
    const HybridEntityScriptEntry *default_anim_script; /* 0x08 -> ECD +0x0c/+0x28 */
    s16 default_anim_value; /* 0x0c fallback -> ECD.anim_arg when script == NULL */
    u16 unk_0e;         /* 0x0e -> ECD +0x46 */
    u16 armor;          /* 0x10 -> ECD.armor (+0x4a) */
    u16 hits;           /* 0x12 -> ECD.hits (+0x48) */
    u16 speed;          /* 0x14 -> ECD.speed (+0x50) for flagged types */
    s16 y_vel;          /* 0x16 -> ECD.y_vel (+0x4e) for flagged types */
    s16 ht_step;        /* 0x18 -> ECD.ht_step (+0x54) */
    s16 ht;             /* 0x1a absolute value -> ECD.ht (+0x56) */
    u16 col;            /* 0x1c -> ECD.col (+0x1c) */
    u16 unk_1e;         /* 0x1e */
    u16 unk_20;         /* 0x20 */
    u16 unk_22;         /* 0x22 */
} HybridECDTypeDef;

typedef char HybridECDTypeDefSizeCheck[(sizeof(HybridECDTypeDef) == 0x24) ? 1 : -1];

#define HYBRID_ECD_TYPE_DEF_COUNT 210
#define HYBRID_ECD_TYPE_DEF_ADDR  0x800878F4u

#endif
