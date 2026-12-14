#include "game/ecd.h"

/*
 * Source-oriented reconstruction placeholder for JP 0x8004DD78.
 * This is intentionally NOT in the matching build yet. The exact routine
 * coordinates action changes with visibility/mode flags, an IQ/AI descriptor,
 * and the 37-way init dispatcher. Keep the assembly authoritative until the
 * historical compiler and all helper prototypes are established.
 */
extern s32 ecd_action_init_dispatch(HybridECD *ecd, s32 action);

void ecd_set_action_candidate(HybridECD *ecd, s32 action)
{
    s32 next;

    /* The retail routine can chain init-time redirects until the dispatcher
     * stops returning the internal sentinel -2. This captures only that
     * proven control-flow property; flag/AI bookkeeping remains to be lifted. */
    do {
        ecd->action = (s8)action;
        next = ecd_action_init_dispatch(ecd, action);
        action = next;
    } while (next != -2);
}
