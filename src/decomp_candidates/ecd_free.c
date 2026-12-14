#include "game/ecd.h"
#include "game/iq.h"
#include "game/room.h"

/*
 * Source-oriented reconstruction of JP 0x80033B90. The exact global names are
 * descriptive and this candidate is not yet linked into the matching build.
 */
extern HybridECD g_ECDPool[HYBRID_ECD_POOL_COUNT];
extern HybridRoom g_Rooms[1024];
extern s16 g_ECDFreeIndices[HYBRID_ECD_POOL_COUNT];
extern s32 g_ECDFreeCount;

void ecd_free_candidate(s32 index)
{
    HybridECD *ecd = &g_ECDPool[(s16)index];
    HybridECD *cur;
    HybridECD *prev;

    if (ecd->iq >= 0) {
        iq_free_slot(ecd->iq);
        ecd->iq = -1;
    }

    cur = g_Rooms[ecd->room].entity_head;
    prev = 0;
    while (cur != 0 && cur != ecd) {
        prev = cur;
        cur = cur->next_in_room;
    }
    if (cur != 0) {
        if (prev != 0)
            prev->next_in_room = cur->next_in_room;
        else
            g_Rooms[ecd->room].entity_head = cur->next_in_room;
    }

    ecd->flags = 0;
    ecd->type_id = 0xff;
    ecd->next_in_room = 0;
    g_ECDFreeIndices[g_ECDFreeCount++] = (s16)index;
}
