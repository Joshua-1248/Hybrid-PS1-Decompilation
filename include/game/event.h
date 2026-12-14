#ifndef HYBRID_GAME_EVENT_H
#define HYBRID_GAME_EVENT_H
#include "hybrid_types.h"
#include "game/items.h"

typedef struct HybridEvent {
    u8  flags_00;          /* 0x00 */
    u8  packed_01;
    u8  packed_02;
    u8  unk_03;
    s16 unk_04;
    s16 param_06;
    s16 param_08;
    s16 param_0a;
    u8  param_0c;
    u8  param_0d;
    s8  remapped_0e;
    s8  remapped_0f;
    u8  paired_params_10[0x10];
    u32 handler_addr;      /* 0x20 */
    s16 room;              /* 0x24 */
    s16 action;            /* 0x26 */
    u32 data;              /* 0x28 */
} HybridEvent;

#define HYBRID_EVENT_SIZE          0x2c
#define HYBRID_EVENT_MAX           360
#define HYBRID_EVENT_HANDLER_COUNT 104
#define HYBRID_EVENT_FILE_MAGIC    0x5001

enum HybridDifficulty {
    HYBRID_DIFFICULTY_EASY   = 0,
    HYBRID_DIFFICULTY_NORMAL = 1,
    HYBRID_DIFFICULTY_HARD   = 2
};

enum HybridEventHandlerKnown {
    EVT_ROOM_DEFAULT_ACTION = 0,
    EVT_ROOM_EXPLICIT_ACTION = 1,
    EVT_RED_KEY_DEFAULT_STATE60 = 3,
    EVT_GREEN_KEY_DEFAULT_STATE61 = 4,
    EVT_BLUE_KEY_DEFAULT_STATE62 = 5,
    EVT_YELLOW_KEY_DEFAULT_STATE63 = 6,
    EVT_COMPUTER_AND_PASSCARD = 7,
    EVT_VAR_SET = 8,
    EVT_VAR_ADD = 9,
    EVT_VAR_INC_THRESHOLD = 10,
    EVT_VAR_THRESHOLD = 11,
    EVT_RED_KEY_DEFAULT = 18,
    EVT_GREEN_KEY_DEFAULT = 19,
    EVT_BLUE_KEY_DEFAULT = 20,
    EVT_YELLOW_KEY_DEFAULT = 21,
    EVT_RED_GREEN_BLUE_KEYS_DEFAULT = 22,
    EVT_FLAG_TEST_DEFAULT = 60,
    EVT_FLAG_TEST_EXPLICIT = 61,
    EVT_FLAG_SET = 62,
    EVT_FLAG_CLEAR = 63,
    EVT_NOP = 82,
    EVT_UNCONDITIONAL_EXPLICIT_ACTION = 83,
    EVT_DELAY_BY_DIFFICULTY = 84,
    EVT_COMPUTER_REQUIRED = 93,
    EVT_IF_EASY = 94,
    EVT_IF_NORMAL = 95,
    EVT_IF_HARD = 96,
    EVT_IF_NOT_HARD = 97,
    EVT_IF_NOT_EASY = 98,
    EVT_FLAG_COPY_IF_SET = 100
};

void room_action_dispatch(s32 room, s32 action, u32 data);
void evt_common_side_effect(HybridEvent *event);
void evt_room_default_action(HybridEvent *event);
void evt_room_explicit_action(HybridEvent *event);

#endif
