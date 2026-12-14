#include "game/iq.h"

/* Source-oriented reconstruction only; not yet part of the matching build. */
extern HybridIQSlot g_IQSlots[HYBRID_IQ_SLOT_COUNT];
extern s16 g_IQSlotSeed[2];
extern s32 g_IQAllocCalls;

void iq_reset_slots_candidate(void)
{
    s32 i;
    for (i = 0; i < HYBRID_IQ_SLOT_COUNT; i++) {
        g_IQSlots[i].flags_03 = 0;
    }
}

s32 iq_alloc_slot_candidate(void)
{
    s32 i;
    g_IQAllocCalls++;
    for (i = 0; i < HYBRID_IQ_SLOT_COUNT; i++) {
        HybridIQSlot *slot = &g_IQSlots[i];
        if (slot->flags_03 == 0) {
            slot->flags_03 |= HYBRID_IQ_FLAG_ALLOCATED;
            slot->unk_02 = 0;
            slot->counter_01 = 0;
            slot->unk_00 = 0;
            slot->seed_04 = g_IQSlotSeed[0];
            slot->seed_06 = g_IQSlotSeed[1];
            return i;
        }
    }
    return -1;
}

void iq_free_slot_candidate(s32 index)
{
    g_IQSlots[index].flags_03 = 0;
}
