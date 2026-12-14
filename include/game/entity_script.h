#ifndef HYBRID_GAME_ENTITY_SCRIPT_H
#define HYBRID_GAME_ENTITY_SCRIPT_H

#include "hybrid_types.h"

/*
 * Shared 4-byte animation/entity-script entry.
 *
 * value >= 0 : ordinary animation/frame value, param = duration in ticks.
 * value == -1: loop/restart script.
 * value == -2: command marker, param = command opcode.
 * value == -3: terminate/deactivate scripted object.
 * value == -4: rewind one entry.
 */
typedef struct HybridEntityScriptEntry {
    s16 value;
    s16 param;
} HybridEntityScriptEntry;

typedef char HybridEntityScriptEntrySizeCheck[(sizeof(HybridEntityScriptEntry) == 4) ? 1 : -1];

enum HybridEntityScriptControl {
    HYBRID_SCRIPT_LOOP      = -1,
    HYBRID_SCRIPT_COMMAND   = -2,
    HYBRID_SCRIPT_TERMINATE = -3,
    HYBRID_SCRIPT_REWIND    = -4
};

#define HYBRID_ENTITY_SCRIPT_OPCODE_COUNT 45
#define HYBRID_FX_SCRIPT_OPCODE_GATE_COUNT 60
#define HYBRID_FX_SCRIPT_OPCODE_GATE_ADDR 0x8008A424u

/*
 * Descriptive command names proven from JP retail behavior.  Numeric gaps are
 * intentionally left unnamed until their semantics are demonstrated.  These
 * are preservation/decomp names, not claimed original MotiveTime identifiers.
 */
enum HybridEntityScriptCommand {
    HYBRID_SCRIPT_CMD_SCALE_1_0             = 0,
    HYBRID_SCRIPT_CMD_SCALE_1_375           = 1,
    HYBRID_SCRIPT_CMD_SCALE_2_0             = 2,
    HYBRID_SCRIPT_CMD_APPLY_EXPLOSION_GLECK_FZ320_SLOT16 = 3,
    HYBRID_SCRIPT_CMD_APPLY_EXPLOSION_DYNACORP_PYTHON_SLOT22 = 4,
    HYBRID_SCRIPT_CMD_APPLY_EXPLOSION_MAKENHOFF_PLASMA_SLOT19 = 9,
    HYBRID_SCRIPT_CMD_APPLY_EXPLOSION_GLECK_FZ425_SLOT20 = 10,
    HYBRID_SCRIPT_CMD_SELECT_FEMALE_DEATH_SCRIPT = 17,
    HYBRID_SCRIPT_CMD_EMIT_RANDOM_FX_BURST  = 22,
    HYBRID_SCRIPT_CMD_SELECT_MALE_DEATH_SCRIPT = 23,
    HYBRID_SCRIPT_CMD_APPLY_EXPLOSION_DRAGONFIRE_SLOT23 = 26,
    HYBRID_SCRIPT_CMD_SET_ACT_FLAG_08       = 29,
    HYBRID_SCRIPT_CMD_ADD_TURN_RATE         = 30,
    HYBRID_SCRIPT_CMD_SNAP_TURN_TARGET      = 31,
    HYBRID_SCRIPT_CMD_RETYPE_BOSS           = 32,
    HYBRID_SCRIPT_CMD_SELECT_FEMALEX_DEATH_SCRIPT = 33,
    HYBRID_SCRIPT_CMD_INCREMENT_COUNTER_A   = 36,
    HYBRID_SCRIPT_CMD_INCREMENT_COUNTER_B   = 37,
    HYBRID_SCRIPT_CMD_SPAWN_ECD_TYPE_55     = 38,
    HYBRID_SCRIPT_CMD_CLEAR_RUNTIME_FLAG_10 = 41,
    HYBRID_SCRIPT_CMD_SELECT_MALEX_DEATH_SCRIPT = 44
};

void entity_script_vm_exec_command(void *entity);

#endif
