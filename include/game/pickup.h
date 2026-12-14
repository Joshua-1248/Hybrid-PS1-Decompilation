#ifndef HYBRID_GAME_PICKUP_H
#define HYBRID_GAME_PICKUP_H

#include "hybrid_types.h"
#include "game/ecd.h"

/* Descriptive name for the type-2..79 pickup/object dispatcher at JP 0x8001E0C4. */
s32 player_collect_pickup_ecd(HybridECD *pickup);
void player_collect_nearby_pickups(HybridECD *player);

#endif
