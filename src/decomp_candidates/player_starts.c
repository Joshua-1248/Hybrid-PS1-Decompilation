#include "game/trigger.h"

/*
 * Source-oriented reconstructions of the simple player-start helpers.
 * Symbol addresses for these globals still need to be wired into the matching
 * linker, so this file is intentionally candidate-only.
 */
extern s32 gPlayerStartCount;
extern HybridPlayerStart gPlayerStarts[HYBRID_PLAYER_START_MAX];
extern void hybrid_debug_printf(const char *fmt, ...);

void player_starts_reset_candidate(void)
{
    gPlayerStartCount = 0;
}

void player_starts_mark_free_candidate(void)
{
    s32 i;
    for (i = 0; i < gPlayerStartCount; i++) {
        gPlayerStarts[i].available = 1;
    }
}

void player_start_add_candidate(s16 x, s16 z, s16 y, s16 auto_start)
{
    HybridPlayerStart *start;

    if (gPlayerStartCount >= HYBRID_PLAYER_START_MAX) {
        hybrid_debug_printf("TOO MANY PLAYER START OBJECTS");
        return;
    }

    start = &gPlayerStarts[gPlayerStartCount++];
    start->x = x;
    start->z = z;
    start->y = y;
    start->available = 0;
    start->auto_start = auto_start;
}
