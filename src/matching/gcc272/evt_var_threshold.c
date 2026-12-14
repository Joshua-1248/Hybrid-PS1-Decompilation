#include "game/event.h"

extern s16 g_event_vars[];

void evt_var_threshold(HybridEvent *event)
{
    if ((s32)event->data < (s32)g_event_vars[event->action]) {
        evt_common_side_effect(event);
        evt_room_default_action(event);
    } else if (event->flags_00 & 0x20) {
        event->flags_00 &= 0xef;
    }
}
