#include "game/model.h"
#include "game/material.h"

/* Source-oriented reconstruction only; not yet part of the matching build. */
extern HybridMaterial g_Materials[HYBRID_MATERIAL_COUNT_RETAIL];

void model_relocate_candidate(HybridPodHeader *model)
{
    u32 base = (u32)model;
    u32 *table;
    HybridMaterial *material;
    u16 material_id;
    s32 i;
    s32 j;

    model->frame_table += base;
    model->face_table += base;
    model->aux_table += base;

    table = (u32 *)model->frame_table;
    for (i = 0; i < model->frames; i++)
        table[i] += base;

    table = (u32 *)model->face_table;
    for (i = 0; i < model->faces; i++)
        table[i] += base;

    table = (u32 *)model->aux_table;
    for (i = 0; i < (s32)model->frames * 8; i++)
        table[i] += base;

    material_id = model->material_tpage;
    material = &g_Materials[material_id];

    table = (u32 *)model->face_table;
    for (i = 0; i < model->faces; i++) {
        HybridPodFace *face = (HybridPodFace *)table[i];
        for (j = 0; j < 4; j++) {
            face->uv[j * 2 + 0] += material->u_offset;
            face->uv[j * 2 + 1] += material->v_offset;
        }
    }

    model->current_material = material_id;
    model->default_material = material_id;
    model->material_clut = material->clut;
    model->material_tpage = material->tpage;
}
