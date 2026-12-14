#include "game/model.h"
#include "game/material.h"

/* Source-oriented reconstruction only; not yet part of the matching build. */
extern HybridPodHeader *g_ModelSlots[];
extern HybridMaterial g_Materials[HYBRID_MATERIAL_COUNT_RETAIL];

void model_set_material_candidate(s32 slot, s32 material_id)
{
    HybridPodHeader *model = g_ModelSlots[slot];
    HybridMaterial *new_material;
    HybridMaterial *old_material;
    HybridPodFace *face;
    s32 du;
    s32 dv;
    s32 i;

    if (material_id == 0)
        material_id = (s32)model->default_material;

    if ((s32)model->current_material == material_id)
        return;

    old_material = &g_Materials[model->current_material];
    new_material = &g_Materials[material_id];
    model->current_material = (u32)material_id;
    model->material_clut = new_material->clut;
    model->material_tpage = new_material->tpage;

    du = (s32)new_material->u_offset - (s32)old_material->u_offset;
    dv = (s32)new_material->v_offset - (s32)old_material->v_offset;

    if (model->faces == 0)
        return;

    /* Retail starts at the first relocated face and walks contiguous 0x1c records. */
    face = *(HybridPodFace **)(u32)model->face_table;
    for (i = 0; i < model->faces; i++, face++) {
        face->uv[0] = (u8)(face->uv[0] + du);
        face->uv[1] = (u8)(face->uv[1] + dv);
        face->uv[2] = (u8)(face->uv[2] + du);
        face->uv[3] = (u8)(face->uv[3] + dv);
        face->uv[4] = (u8)(face->uv[4] + du);
        face->uv[5] = (u8)(face->uv[5] + dv);
        face->uv[6] = (u8)(face->uv[6] + du);
        face->uv[7] = (u8)(face->uv[7] + dv);
    }
}
