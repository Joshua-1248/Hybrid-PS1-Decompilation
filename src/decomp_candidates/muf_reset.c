#include "game/material.h"

/* Source-oriented reconstruction only; not yet part of the matching build. */
extern u8 g_MufClutTypes[HYBRID_CLUT_SLOT_COUNT];
extern HybridMaterial g_Materials[HYBRID_MATERIAL_COUNT_RETAIL];

void muf_reset_candidate(void)
{
    s32 i;

    for (i = 0; i < HYBRID_CLUT_SLOT_COUNT; i++)
        g_MufClutTypes[i] = 0;

    /* Retail reset only clears the first word; parsing overwrites other fields. */
    for (i = 0; i < HYBRID_MATERIAL_COUNT_RETAIL; i++)
        g_Materials[i].pixel_data = 0;
}
