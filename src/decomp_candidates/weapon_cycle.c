#include "game/weapon.h"

#define WEAPON_TABLE ((HybridWeaponState *)HYBRID_WEAPON_TABLE_ADDR)
#define WEAPON_CYCLE_SLOT (*(volatile s32 *)0x80156F04u)

/* Source-oriented reconstruction of JP 0x80024AC4. */
s32 weapon_cycle_owned_slot_candidate(s32 direction)
{
    s32 slot = WEAPON_CYCLE_SLOT;
    u16 owned;

    do {
        slot += direction;
        if (slot < 0)
            slot = 23;
        if (slot == 24)
            slot = 0;
        owned = WEAPON_TABLE[slot].owned;
    } while (owned == 0);

    WEAPON_CYCLE_SLOT = slot;
    return owned;
}
