#ifndef HYBRID_GAME_IQ_H
#define HYBRID_GAME_IQ_H

#include "hybrid_types.h"

/*
 * Retail JP AI/IQ working slot. The pool contains 80 records at 0x80 bytes
 * each. Names stay conservative: only allocation flag/counter behavior is
 * currently demonstrated by code.
 */
typedef struct HybridIQSlot {
    u8 unk_00;          /* 0x00: cleared on allocation */
    u8 counter_01;      /* 0x01: manipulated by ECD actions 26/27 */
    u8 unk_02;          /* 0x02: cleared on allocation */
    u8 flags_03;        /* 0x03: bit 0 marks allocated */
    s16 seed_04;        /* 0x04: initialized from global defaults */
    s16 seed_06;        /* 0x06: initialized from global defaults */
    u8 unk_08[0x78];    /* 0x08 */
} HybridIQSlot;

#define HYBRID_IQ_SLOT_SIZE  0x80
#define HYBRID_IQ_SLOT_COUNT 80
#define HYBRID_IQ_FLAG_ALLOCATED 0x01

void iq_reset_slots(void);
s32 iq_alloc_slot(void);
void iq_free_slot(s32 index);

#endif
