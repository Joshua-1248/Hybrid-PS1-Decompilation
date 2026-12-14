#include "game/event.h"

extern u32 g_used_item_mask;

/* Common control-flow skeleton proven by handlers 18..22 and 27..31. */
static int has_used_mask(u32 mask)
{
    return (g_used_item_mask & mask) == mask;
}

void evt_if_red_key_default_candidate(HybridEvent *event)
{
    if (has_used_mask(HYBRID_USED_RED_KEY)) {
        evt_common_side_effect(event);
        evt_room_default_action(event);
    }
}

void evt_if_green_key_default_candidate(HybridEvent *event)
{
    if (has_used_mask(HYBRID_USED_GREEN_KEY)) {
        evt_common_side_effect(event);
        evt_room_default_action(event);
    }
}

void evt_if_blue_key_default_candidate(HybridEvent *event)
{
    if (has_used_mask(HYBRID_USED_BLUE_KEY)) {
        evt_common_side_effect(event);
        evt_room_default_action(event);
    }
}

void evt_if_yellow_key_default_candidate(HybridEvent *event)
{
    if (has_used_mask(HYBRID_USED_YELLOW_KEY)) {
        evt_common_side_effect(event);
        evt_room_default_action(event);
    }
}

void evt_if_rgb_keys_default_candidate(HybridEvent *event)
{
    if (has_used_mask(HYBRID_USED_RGB_KEYS)) {
        evt_common_side_effect(event);
        evt_room_default_action(event);
    }
}
