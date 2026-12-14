#ifndef HYBRID_GAME_FX_H
#define HYBRID_GAME_FX_H

#include "hybrid_types.h"
#include "game/entity_script.h"

struct HybridECD;

/*
 * Compact scripted-effect record.
 * Pool: 0x800EBD20, 140 entries, 0x24 bytes each.
 * Type 0 marks an unused slot.
 */
typedef struct HybridFX {
    void *next_render;                       /* 0x00 */
    u8 type;                                 /* 0x04: 0 = free */
    u8 parent_type;                          /* 0x05: snapshot of parent ECD type */
    u16 type_param;                          /* 0x06: from FX type definition */
    u32 scale;                               /* 0x08 */
    const HybridEntityScriptEntry *script_cursor; /* 0x0c */
    s16 script_timer;                        /* 0x10 */
    s16 room;                                /* 0x12 */
    s16 x;                                   /* 0x14 */
    s16 z;                                   /* 0x16 */
    s16 y;                                   /* 0x18 */
    s16 parent_ecd_index;                    /* 0x1a */
    s16 timer;                               /* 0x1c */
    s16 unk_1e;                              /* 0x1e */
    u32 aux_state;                           /* 0x20: caller-supplied per-effect auxiliary state */
} HybridFX;

typedef char HybridFXSizeCheck[(sizeof(HybridFX) == 0x24) ? 1 : -1];

typedef struct HybridFXTypeDef {
    u32 scale;                               /* 0x00 -> FX.scale */
    u16 type_param;                          /* 0x04 -> FX.type_param */
    u16 unk_06;                              /* 0x06 */
    const HybridEntityScriptEntry *script;   /* 0x08 */
    s32 (*update)(HybridFX *fx);              /* 0x0c, nullable */
} HybridFXTypeDef;

typedef char HybridFXTypeDefSizeCheck[(sizeof(HybridFXTypeDef) == 0x10) ? 1 : -1];

#define HYBRID_FX_POOL_ADDR       0x800EBD20u
#define HYBRID_FX_POOL_COUNT      140
#define HYBRID_FX_TYPE_DEF_ADDR   0x800874F4u
#define HYBRID_FX_TYPE_DEF_COUNT  64

HybridFX *fx_alloc(s32 type, s16 x, s16 z, s16 y,
                   s16 parent_ecd_index, s16 room,
                   u32 aux_state);
void fx_deactivate(HybridFX *fx);
void fx_update_all(void);

#endif
