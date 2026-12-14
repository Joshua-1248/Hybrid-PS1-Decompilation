#ifndef HYBRID_GAME_MATERIAL_H
#define HYBRID_GAME_MATERIAL_H

#include "hybrid_types.h"

/*
 * Retail MUF material/texture descriptor, 0x14 bytes.
 *
 * parse_muf(), parse_muf_fragment(), muf_postprocess(), model_relocate() and
 * model_set_material() jointly prove the fields below. The serialized CLUT
 * slot at +0x06 is replaced by a PS1 CLUT handle during post-processing, and
 * +0x08 receives the PS1 texture-page word used by relocated POD models.
 */
typedef struct HybridMaterial {
    u32 pixel_data;         /* 0x00: pointer to image pixels in the MUF stream */
    u8 pixel_mode;          /* 0x04: 0=4bpp, 1=8bpp, 2=16bpp */
    u8 fragment_count;      /* 0x05: retail parser expects one fragment */
    u16 clut;               /* 0x06: serialized CLUT slot -> runtime GetClut handle */
    u16 tpage;              /* 0x08: computed PS1 texture-page/ABR word */
    u16 u_offset;           /* 0x0a: U origin; low byte applied to POD face UVs */
    u16 v_offset;           /* 0x0c: V origin; low byte applied to POD face UVs */
    u16 width;              /* 0x0e: image width in pixels */
    u16 height;             /* 0x10: image height in pixels */
    u16 unk_12;             /* 0x12: not written by the recovered retail parser */
} HybridMaterial;

enum HybridMufPixelMode {
    HYBRID_MUF_4BPP = 0,
    HYBRID_MUF_8BPP = 1,
    HYBRID_MUF_16BPP = 2
};

#define HYBRID_MATERIAL_SIZE 0x14
#define HYBRID_MATERIAL_COUNT_RETAIL 750
#define HYBRID_CLUT_SLOT_COUNT 416

typedef char HybridMaterialSizeCheck[(sizeof(HybridMaterial) == HYBRID_MATERIAL_SIZE) ? 1 : -1];

void muf_reset(void);
s32 load_muf(void);
s32 parse_muf_fragment(void *stream);
s32 parse_muf(void *stream, s32 mode);
void muf_postprocess(s32 mode);
u16 material_compute_tpage(s32 pixel_mode, s32 material_id, s32 vram_x, s32 vram_y);
void *gpu_upload_image_aligned(s32 unused0, s32 unused1, void *rect, void *pixels);

#endif
