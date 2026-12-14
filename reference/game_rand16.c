#include "hybrid_types.h"
#include "game/ammo.h"
#include "game/animation.h"
#include "game/attack.h"
#include "game/ecd.h"
#include "game/ecd_type_def.h"
#include "game/ecd_types.h"
#include "game/ent_settle.h"
#include "game/entity_script.h"
#include "game/event.h"
#include "game/fx.h"
#include "game/iq.h"
#include "game/items.h"
#include "game/material.h"
#include "game/model.h"
#include "game/pickup.h"
#include "game/random.h"
#include "game/room.h"
#include "game/trigger.h"
#include "game/weapon.h"
#include "psyq_libsnd.h"
typedef long long s64;
typedef unsigned long long u64;
#include "m2c_macros.h"
#define NULL 0
extern s32 D_8009D5A8;
extern s32 D_8009D5AC;
s16 game_rand16(void) {
    s32 r;
    D_8009D5A8 = (D_8009D5A8 * 219) % 32749;
    D_8009D5AC = (D_8009D5AC * 160) % 32143;
    r = D_8009D5A8 - D_8009D5AC;
    if (r < 1) r += 32748;
    return r;
}
