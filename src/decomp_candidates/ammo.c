#include "game/ammo.h"

#define AMMO_COUNTS ((volatile s16 *)HYBRID_AMMO_COUNTS_ADDR)
#define AMMO_MAX    ((const s16 *)HYBRID_AMMO_MAX_ADDR)

/* Wider weapon-selection state used by the original helper. */
#define CURRENT_WEAPON      (*(volatile s32 *)0x80156DBCu)
#define WEAPON_SWITCH_LOCK  (*(volatile s32 *)0x80156D78u)
#define SELECTED_WEAPON     (*(volatile s32 *)0x80156D74u)

extern s32 weapon_find_auto_select_candidate(void); /* JP 0x80024B30. */

/* Source-oriented reconstruction of JP 0x8001DF24. */
s32 player_add_ammo(s16 ammo_class, s16 amount)
{
    s16 old_count = AMMO_COUNTS[ammo_class];
    s16 max_count = AMMO_MAX[ammo_class];
    s32 was_empty = 0;
    s32 selected;

    if (old_count >= max_count) {
        return 0;
    }

    if (old_count == 0) {
        was_empty = (CURRENT_WEAPON < 4);
    }

    AMMO_COUNTS[ammo_class] = old_count + amount;
    if (AMMO_COUNTS[ammo_class] > max_count) {
        AMMO_COUNTS[ammo_class] = max_count;
    }

    if (was_empty) {
        selected = weapon_find_auto_select_candidate();
        if (CURRENT_WEAPON < selected && WEAPON_SWITCH_LOCK == 0 && SELECTED_WEAPON < 0) {
            SELECTED_WEAPON = selected;
        }
    }

    return 1;
}
