#include "game/model.h"

/* Source-oriented reconstruction only; not yet part of the matching build. */
extern HybridPodHeader *g_ModelSlots[HYBRID_MODEL_SLOT_COUNT];
extern u32 g_ModelBufferRemaining;
extern u16 g_LoadedModelCount;
extern u8 *g_ModelBufferCursor;
extern u8 *g_ModelArenaStart;

void model_reset_slots_candidate(void)
{
    s32 i;

    g_ModelBufferRemaining = 0x7f000;
    g_LoadedModelCount = 0;
    g_ModelBufferCursor = g_ModelArenaStart;
    g_ModelSlots[0] = 0;

    /* Retail clears two adjacent pointers per iteration, covering slots 1..94. */
    for (i = 1; i < HYBRID_MODEL_SLOT_COUNT; i += 2) {
        g_ModelSlots[i] = 0;
        g_ModelSlots[i + 1] = 0;
    }
}
