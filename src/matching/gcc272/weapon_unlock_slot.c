#include "game/weapon.h"

extern HybridWeaponState g_weapon_table[];
extern s32 g_current_weapon;
extern s32 g_weapon_switch_lock;
extern s32 g_selected_weapon;

s32 weapon_unlock_slot(s16 slot)
{
    HybridWeaponState *weapon = &g_weapon_table[slot];

    if (weapon->owned != 0) {
        return 0;
    }

    weapon->owned = 1;

    if (weapon->clip_capacity > 0) {
        weapon->current_clip = weapon->clip_capacity;
    }

    if (g_current_weapon < slot && g_weapon_switch_lock == 0 && g_selected_weapon < 0) {
        g_selected_weapon = slot;
    }

    return 1;
}
