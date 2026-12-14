#ifndef HYBRID_GAME_ANIMATION_H
#define HYBRID_GAME_ANIMATION_H

#include "hybrid_types.h"
#include "game/entity_script.h"

/*
 * JP retail contains a static 12 x 16 actor-animation script-pointer table at
 * 0x8008B204.  The twelve rows cover the actor archetype family recovered in
 * Pass 9/18; each row selects one of 16 entity-script pointers.
 *
 * 0x80089B04 is a separate runtime/script-selection state region and must not
 * be used as the address of this serialized actor table.
 */
#define HYBRID_ECD_ANIM_SLOT_COUNT 16
#define HYBRID_ACTOR_ANIM_ROW_COUNT 12
#define HYBRID_ACTOR_ANIM_TABLE_ADDR 0x8008B204u
#define HYBRID_ECD_RUNTIME_ANIM_STATE_ADDR 0x80089B04u

#endif
