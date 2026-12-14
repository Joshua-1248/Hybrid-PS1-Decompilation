#include "game/ecd.h"

/*
 * Source-oriented reconstruction of JP 0x8003A148.
 * This is a particularly strong compiler probe because the retail routine is
 * only eight instructions plus the return delay slot.
 */
void ecd_set_anim_script_candidate(HybridECD *ecd,
                                   const HybridEntityScriptEntry *script)
{
    ecd->anim_start = script;
    ecd->anim_cursor = script;
    ecd->anim_value = script->value;
    ecd->anim_timer = script->param;
}
