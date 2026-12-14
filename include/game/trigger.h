#ifndef HYBRID_GAME_TRIGGER_H
#define HYBRID_GAME_TRIGGER_H

#include "hybrid_types.h"

/*
 * Live room-trigger record used after EVT loading.
 *
 * The 1,300-entry pool is chained per room through HybridRoom.trigger_head.
 * Neutral names are retained for the two flag fields until their individual
 * bits are fully decoded.
 */
typedef struct HybridTriggerRuntime {
    u8  type;          /* 0x00: matched against ECD.type_id */
    u8  mode;          /* 0x01: source argument stored >> 5 */
    s16 x;             /* 0x02 */
    s16 z;             /* 0x04 */
    s16 y;             /* 0x06 */
    u16 flags;         /* 0x08: includes runtime bits 0x0200/0x0400 */
    s16 next;          /* 0x0a: next trigger index in room chain, -1=end */
} HybridTriggerRuntime;

typedef char HybridTriggerRuntimeSizeCheck[(sizeof(HybridTriggerRuntime) == 0x0c) ? 1 : -1];

#define HYBRID_TRIGGER_RUNTIME_COUNT 1300
#define HYBRID_TRIGGER_RUNTIME_ADDR  0x800A0B94u

/*
 * Compact player-start record populated by the EVT player-start records.
 * +0x06 is reset to 1 before choosing a free start and cleared when consumed.
 * +0x08 selects the automatic/player-one start path.
 */
typedef struct HybridPlayerStart {
    s16 x;             /* 0x00 */
    s16 z;             /* 0x02 */
    s16 y;             /* 0x04 */
    s16 available;     /* 0x06 */
    s16 auto_start;    /* 0x08 */
    s16 unk_0a;        /* 0x0a */
} HybridPlayerStart;

typedef char HybridPlayerStartSizeCheck[(sizeof(HybridPlayerStart) == 0x0c) ? 1 : -1];

#define HYBRID_PLAYER_START_MAX  8
#define HYBRID_PLAYER_START_ADDR 0x800A4884u

void player_starts_reset(void);
void player_starts_mark_free(void);
void player_start_choose_free(s16 *x, s16 *z, s16 *y, s16 *room);
void player_start_choose_auto(s16 *x, s16 *z, s16 *y, s16 *room);
void player_start_add(s16 x, s16 z, s16 y, s16 auto_start);

#endif
