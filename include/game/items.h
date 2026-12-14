#ifndef HYBRID_GAME_ITEMS_H
#define HYBRID_GAME_ITEMS_H
#include "hybrid_types.h"

/* Proven from the retail use-item switch + item-name table. */
enum HybridObjectIdKnown {
    HYBRID_OBJECT_RED_KEY           = 35,
    HYBRID_OBJECT_BLUE_KEY          = 36,
    HYBRID_OBJECT_GREEN_KEY         = 37,
    HYBRID_OBJECT_YELLOW_KEY        = 38,
    HYBRID_OBJECT_COMPUTER_PASSCARD = 39,
    HYBRID_OBJECT_SHIELD_GENERATOR  = 40,
    HYBRID_OBJECT_COMPUTER          = 44
};

enum HybridUsedItemMask {
    HYBRID_USED_RED_KEY    = 0x01,
    HYBRID_USED_GREEN_KEY  = 0x02,
    HYBRID_USED_BLUE_KEY   = 0x04,
    HYBRID_USED_YELLOW_KEY = 0x08,
    HYBRID_USED_RGB_KEYS   = 0x07
};

#endif
