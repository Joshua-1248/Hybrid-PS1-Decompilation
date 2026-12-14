#ifndef HYBRID_GAME_ECD_H
#define HYBRID_GAME_ECD_H

#include "hybrid_types.h"
#include "game/animation.h"

/*
 * Final-retail ECD/entity record.
 *
 * Important correction from allocation/type-dispatch RE:
 *   +0x04 is the runtime flags word copied from HybridECDTypeDef.flags.
 *   +0x1a is the actual ECD type ID used by the 210-entry type dispatchers.
 *
 * Unknown fields intentionally retain neutral names.
 */
typedef struct HybridECD {
    void *next_render;                   /* 0x00: next object in room render chain */
    u32 flags;                          /* 0x04: runtime flags / active bit */
    u32 scale;                          /* 0x08 */
    const HybridEntityScriptEntry *anim_cursor; /* 0x0c: current script command */
    s16 anim_timer;                    /* 0x10: current animation duration/countdown */
    s16 room;                           /* 0x12: retail debug "rnum" */
    s16 x;                              /* 0x14 */
    s16 z;                              /* 0x16 */
    s16 y;                              /* 0x18 */
    s16 type_id;                        /* 0x1a: entity type ID */
    s16 col;                            /* 0x1c */
    s16 facing;                         /* 0x1e */
    struct HybridECD *next_in_room;     /* 0x20: linked-list next pointer */
    struct HybridECD *self;             /* 0x24: ecd_alloc stores self pointer */
    const HybridEntityScriptEntry *anim_start; /* 0x28: script start/base */
    u8  unk_2c[0x18];                   /* 0x2c */
    s16 timer;                          /* 0x44 */
    s16 unk_46;                         /* 0x46 */
    s16 hits;                           /* 0x48 */
    s16 armor;                          /* 0x4a */
    s16 anim_value;                       /* 0x4c: current animation/frame value */
    s16 y_vel;                          /* 0x4e */
    s16 speed;                          /* 0x50 */
    s16 md_ang;                         /* 0x52 */
    s16 ht_step;                        /* 0x54 */
    s16 ht;                             /* 0x56 */
    s16 fall_ht;                        /* 0x58 */
    s16 roof_ht;                        /* 0x5a */
    s16 ev_room;                        /* 0x5c */
    s16 iq;                             /* 0x5e: index into 80-entry IQ pool */
    s8  action;                         /* 0x60 */
    s8  mode;                           /* 0x61 */
    u8  act_flags;                      /* 0x62 */
    u8  last_visi;                      /* 0x63 */
    u8  unk_64[6];                      /* 0x64 */
    s16 var2;                           /* 0x6a */
    s16 turn_targ;                      /* 0x6c */
    s16 turn_rate;                      /* 0x6e */
    s16 guard_node;                     /* 0x70 */
    s16 seen_timer;                     /* 0x72 */
    s8  anim;                           /* 0x74: current animation slot */
    s8  next_anim;                      /* 0x75: pending animation slot */
    s8  var6;                           /* 0x76 */
    s8  peturb;                         /* 0x77: spelling preserved from retail debug text */
    u8  unk_78[4];                      /* 0x78 */
} HybridECD;

typedef char HybridECDSizeCheck[(sizeof(HybridECD) == 0x7c) ? 1 : -1];

#define HYBRID_ECD_SIZE          0x7c
#define HYBRID_ECD_POOL_COUNT    234
#define HYBRID_ECD_ACTION_MIN    (-3)
#define HYBRID_ECD_ACTION_MAX    33
#define HYBRID_ECD_ACTION_COUNT  37

enum HybridECDActionEvidence {
    HYBRID_ECD_ACTION_NAV_FIRST      = 18,
    HYBRID_ECD_ACTION_NAV_LAST       = 22,
    HYBRID_ECD_ACTION_RETRY_IQ_SLOT = 28,
    HYBRID_ECD_ACTION_VERTICAL_32    = 32,
    HYBRID_ECD_ACTION_VERTICAL_33    = 33
};

void ecd_set_action(HybridECD *ecd, s32 action);
void ecd_free(s32 index);
void ecd_relink_room(HybridECD *ecd, s16 old_room);
void ecd_set_anim_script(HybridECD *ecd, const HybridEntityScriptEntry *script);

#endif
