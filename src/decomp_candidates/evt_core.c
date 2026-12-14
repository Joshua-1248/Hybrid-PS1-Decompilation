/*
 * Source-oriented candidates for simple retail EVT handlers.
 * These are not part of the matching build until the historical compiler
 * pipeline is proven.  Assembly remains authoritative.
 */
#include "game/event.h"
#include "game/room.h"

extern HybridRoom g_rooms[];
extern s16 g_event_vars[];
extern u8 g_event_flags[];
extern u32 g_used_item_mask;
extern s32 g_difficulty;

void evt_room_default_action_candidate(HybridEvent *event)
{
    HybridRoom *room = &g_rooms[event->room];
    room_action_dispatch(event->room, (u8)room->action_flags_46, event->data);
}

void evt_room_explicit_action_candidate(HybridEvent *event)
{
    room_action_dispatch(event->room, event->action, event->data);
}

void evt_var_set_candidate(HybridEvent *event)
{
    g_event_vars[event->action] = (s16)event->data;
}

void evt_var_add_candidate(HybridEvent *event)
{
    g_event_vars[event->action] += (s16)event->data;
}

void evt_flag_set_candidate(HybridEvent *event)
{
    g_event_flags[event->data] = 1;
}

void evt_flag_clear_candidate(HybridEvent *event)
{
    g_event_flags[event->data] = 0;
}

void evt_nop_candidate(HybridEvent *event)
{
    (void)event;
}

void evt_unconditional_explicit_action_candidate(HybridEvent *event)
{
    evt_common_side_effect(event);
    evt_room_explicit_action(event);
}

void evt_if_easy_candidate(HybridEvent *event)
{
    if (g_difficulty == HYBRID_DIFFICULTY_EASY)
        evt_room_explicit_action(event);
}

void evt_if_normal_candidate(HybridEvent *event)
{
    if (g_difficulty == HYBRID_DIFFICULTY_NORMAL)
        evt_room_explicit_action(event);
}

void evt_if_hard_candidate(HybridEvent *event)
{
    if (g_difficulty == HYBRID_DIFFICULTY_HARD)
        evt_room_explicit_action(event);
}

void evt_if_not_hard_candidate(HybridEvent *event)
{
    if (g_difficulty < HYBRID_DIFFICULTY_HARD)
        evt_room_explicit_action(event);
}

void evt_if_not_easy_candidate(HybridEvent *event)
{
    if (g_difficulty > HYBRID_DIFFICULTY_EASY)
        evt_room_explicit_action(event);
}
