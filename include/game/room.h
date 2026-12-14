#ifndef HYBRID_GAME_ROOM_H
#define HYBRID_GAME_ROOM_H
#include "hybrid_types.h"

struct HybridECD;

/*
 * Final-retail serialized .LEV room record.
 *
 * The retail loader reads this as a 65-byte stream rather than memcpying the
 * runtime 0x68-byte Room object.  The layout below is independently validated
 * by byte-exact decode/re-encode of all eleven supplied EU 6.03 P69_XX.LEV
 * files.  Some semantic names remain deliberately conservative.
 */
typedef struct __attribute__((packed)) HybridRoomSerialized {
    s16 corner_raw[4][4];       /* 0x00: four 8-byte corner records */
    s16 floor_raw;              /* 0x20 -> runtime Room+0x20 */
    s16 roof_raw;               /* 0x22 -> runtime Room+0x22 */
    s8  byte_flags[7];          /* 0x24: loader scatters/mirrors these */
    s8  texture_indices[10];    /* 0x2b: signed texture-cache references */
    s16 direct_neighbors[4];    /* 0x35: direct room references */
    u32 state_flags;            /* 0x3d: final serialized 32-bit room word */
} HybridRoomSerialized;

typedef char HybridRoomSerializedSizeCheck[(sizeof(HybridRoomSerialized) == 0x41) ? 1 : -1];

typedef struct HybridRoom {
    s16 raw_geom[16];          /* 0x00: four 8-byte corner records */
    s16 floor;                 /* 0x20: retail debug label */
    s16 roof;                  /* 0x22: retail debug label */
    s8  texture_indices[10];   /* 0x24: signed loaded-texture-cache references */
    u8  raw_u8_2e;             /* 0x2e: mirrors serialized byte_flags[3] */
    u8  runtime_2f;            /* 0x2f: cleared by level loader */
    s16 direct_neighbors[4];   /* 0x30: direct room references */
    u8  raw_u8_38;             /* 0x38: serialized byte_flags[3] */
    u8  raw_u8_39;             /* 0x39: serialized byte_flags[0] */
    u8  raw_u8_3a;             /* 0x3a: serialized byte_flags[2] */
    u8  raw_u8_3b;             /* 0x3b: serialized byte_flags[1] */
    u8  raw_u8_3c;             /* 0x3c: serialized byte_flags[4] */
    u8  raw_u8_3d;             /* 0x3d: serialized byte_flags[5] */
    u8  raw_u8_3e;             /* 0x3e: serialized byte_flags[6] */
    u8  unk_3f;
    u32 state_flags_40;        /* 0x40: final serialized u32; semantics still partial */
    u16 runtime_flags_44;      /* 0x44 */
    u16 action_flags_46;       /* 0x46: low byte = default room action */
    s16 evt_param_48;
    s16 evt_param_4a;
    s16 evt_param_4c;
    s16 trigger_head;
    u32 event_list_0;
    u32 event_list_1;
    u32 event_list_2;
    u32 event_list_3;
    struct HybridECD *entity_head; /* 0x60: head of ECD ownership/room chain */
    void *render_head;            /* 0x64: heterogeneous ECD/FX render chain */
} HybridRoom;

typedef char HybridRoomSizeCheck[(sizeof(HybridRoom) == 0x68) ? 1 : -1];

#define HYBRID_ROOM_SIZE            0x68
#define HYBRID_ROOM_SERIALIZED_SIZE 0x41
#define HYBRID_ROOM_MAX             1024

#define HYBRID_DRAW_ORDER_MAX_ENTRIES 0xDC00
#define HYBRID_SECTOR_GRID_WIDTH      128
#define HYBRID_SECTOR_GRID_HEIGHT     128
#define HYBRID_SECTOR_POOL_MAX        30720

s32 room_draw_order_contains(s32 room, s32 other_room);
s16 *room_get_draw_order_list(s32 room);
void render_room_draw_order(s32 room);

#endif
