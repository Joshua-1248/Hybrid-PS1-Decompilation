#include "game/ecd.h"
#include "game/room.h"

/*
 * Source-oriented reconstruction of JP 0x80034D54.
 * Descriptive globals/names; not yet part of the matching build.
 */
extern HybridRoom g_Rooms[HYBRID_ROOM_MAX];

void ecd_relink_room_candidate(HybridECD *ecd, s16 old_room)
{
    HybridECD *cur;
    HybridECD *prev;

    cur = g_Rooms[old_room].entity_head;
    if (cur == ecd) {
        g_Rooms[old_room].entity_head = ecd->next_in_room;
    } else {
        prev = cur;
        while (cur != 0) {
            cur = cur->next_in_room;
            if (cur == ecd) {
                prev->next_in_room = ecd->next_in_room;
                break;
            }
            prev = cur;
        }
    }

    ecd->next_in_room = g_Rooms[ecd->room].entity_head;
    g_Rooms[ecd->room].entity_head = ecd;
}
