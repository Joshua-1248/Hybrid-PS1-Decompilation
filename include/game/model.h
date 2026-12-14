#ifndef HYBRID_GAME_MODEL_H
#define HYBRID_GAME_MODEL_H

#include "hybrid_types.h"

/*
 * Relocatable POD model header used by retail Hybrid. Alpha 2.1 debug strings
 * name frames/vertices/faces/draw_offset. Pointer fields are stored as offsets
 * in the file and converted in-place to absolute addresses by model_relocate().
 */
typedef struct HybridPodHeader {
    u8 frames;              /* 0x00 */
    u8 vertices;            /* 0x01 */
    u8 faces;               /* 0x02 */
    u8 unk_03;              /* 0x03 */
    u16 material_tpage;     /* 0x04: serialized material ID -> runtime PS1 tpage */
    u16 material_clut;      /* 0x06: runtime PS1 CLUT handle from MUF descriptor */
    s32 draw_offset;        /* 0x08 */
    u32 frame_table;        /* 0x0c: relative offset -> pointer */
    u32 face_table;         /* 0x10: relative offset -> pointer */
    u32 aux_table;          /* 0x14: relative offset -> pointer */
    u32 current_material;   /* 0x18 */
    u32 default_material;   /* 0x1c */
} HybridPodHeader;

/* Renderer-proven 12-byte vertex: position XYZ followed by normal XYZ. */
typedef struct HybridPodVertex {
    s16 x;                  /* 0x00 */
    s16 y;                  /* 0x02 */
    s16 z;                  /* 0x04 */
    s16 nx;                 /* 0x06 */
    s16 ny;                 /* 0x08 */
    s16 nz;                 /* 0x0a */
} HybridPodVertex;

/* Renderer/remapper-proven 0x1c-byte face record. */
typedef struct HybridPodFace {
    u8 vertex[4];           /* 0x00: four vertex indices; byte 3 used by quads */
    u8 uv[8];               /* 0x04: four raw per-corner U/V pairs */
    u32 color_ctrl[4];      /* 0x0c: RGBC/control words; see selector macros below */
} HybridPodFace;

enum HybridPodPrimitiveType {
    HYBRID_POD_PRIM_FLAT_TRI = 0,
    HYBRID_POD_PRIM_FLAT_QUAD = 1,
    HYBRID_POD_PRIM_FLAT_TEXTURED_TRI = 2,
    HYBRID_POD_PRIM_FLAT_TEXTURED_QUAD = 3,
    HYBRID_POD_PRIM_GOURAUD_TRI = 4,
    HYBRID_POD_PRIM_GOURAUD_QUAD = 5,
    HYBRID_POD_PRIM_GOURAUD_TEXTURED_TRI = 6,
    HYBRID_POD_PRIM_GOURAUD_TEXTURED_QUAD = 7
};

/* Little-endian byte 0x13 is the 3-bit primitive selector. */
#define HYBRID_POD_FACE_PRIM_TYPE(face) \
    ((u8)(((face)->color_ctrl[1] >> 24) & 0x07u))
/* Byte 0x17 participates in the renderer's LOD/distance test. */
#define HYBRID_POD_FACE_LOD_BYTE(face) \
    ((u8)(((face)->color_ctrl[2] >> 24) & 0xffu))
/* Byte 0x1b participates in the renderer's final draw-skip control. */
#define HYBRID_POD_FACE_SKIP_BYTE(face) \
    ((u8)(((face)->color_ctrl[3] >> 24) & 0xffu))

#define HYBRID_POD_HEADER_SIZE 0x20
#define HYBRID_POD_VERTEX_SIZE 0x0c
#define HYBRID_POD_FACE_SIZE   0x1c
#define HYBRID_MODEL_SLOT_COUNT 95

typedef char HybridPodHeaderSizeCheck[(sizeof(HybridPodHeader) == 0x20) ? 1 : -1];
typedef char HybridPodVertexSizeCheck[(sizeof(HybridPodVertex) == 0x0c) ? 1 : -1];
typedef char HybridPodFaceSizeCheck[(sizeof(HybridPodFace) == 0x1c) ? 1 : -1];

void model_reset_slots(void);
s32 gte_nclip_positive(u32 sxy0, u32 sxy1, u32 sxy2);
void model_relocate(HybridPodHeader *model);
s32 load_model(const char *path, s32 slot);
void model_set_material(s32 slot, s32 material_id);

#endif
