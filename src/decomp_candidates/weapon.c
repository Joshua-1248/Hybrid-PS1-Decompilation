#include "game/weapon.h"

#define WEAPON_TABLE ((HybridWeaponState *)HYBRID_WEAPON_TABLE_ADDR)

/* JP retail globals; descriptive names until their wider callers are lifted. */
#define CURRENT_WEAPON      (*(volatile s32 *)0x80156DBCu)
#define WEAPON_SWITCH_LOCK  (*(volatile s32 *)0x80156D78u)
#define SELECTED_WEAPON     (*(volatile s32 *)0x80156D74u)

/*
 * Source-oriented reconstruction of JP 0x8001E018.
 * This candidate is not counted as matching C until the historical compiler
 * has been reproduced instruction-for-instruction.
 */
s32 weapon_unlock_slot(s16 slot)
{
    HybridWeaponState *weapon = &WEAPON_TABLE[slot];

    if (weapon->owned != 0) {
        return 0;
    }

    weapon->owned = 1;

    if (weapon->clip_capacity > 0) {
        weapon->current_clip = weapon->clip_capacity;
    }

    if (CURRENT_WEAPON < slot && WEAPON_SWITCH_LOCK == 0 && SELECTED_WEAPON < 0) {
        SELECTED_WEAPON = slot;
    }

    return 1;
}
