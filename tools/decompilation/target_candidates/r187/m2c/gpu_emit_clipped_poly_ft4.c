/* Unverified M2C draft; not matching C. */
void gpu_emit_clipped_poly_ft4(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    s16 temp_v0;
    s16 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_4;
    u8 temp_v0_5;
    u8 temp_v0_6;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_v1;

    temp_v0 = arg1->unk0;
    if (temp_v0 < 0) {
        if ((arg2->unk0 < 0) && (arg3->unk0 < 0)) {
            if (arg4->unk0 >= 0) {
                goto block_9;
            }
        } else {
            goto block_9;
        }
    } else if ((temp_v0 < 0x140) || (arg2->unk0 < 0x140) || (arg3->unk0 < 0x140) || (arg4->unk0 < 0x140)) {
block_9:
        temp_v0_2 = arg1->unk2;
        if (temp_v0_2 < 0) {
            if ((arg2->unk2 < 0) && (arg3->unk2 < 0)) {
                if (arg4->unk2 >= 0) {
                    goto block_18;
                }
            } else {
                goto block_18;
            }
        } else if ((temp_v0_2 < 0xF0) || (arg2->unk2 < 0xF0) || (arg3->unk2 < 0xF0) || (arg4->unk2 < 0xF0)) {
block_18:
            temp_v1 = *(void **)0x8009E888;
            *(void *)0x8009E888 = (void *) (temp_v1 + 0x28);
            temp_v1->unk3 = 9;
            temp_v1->unk7 = 0x2E;
            temp_v1->unk8 = (u16) arg1->unk0;
            temp_v1->unkA = (u16) arg1->unk2;
            temp_v1->unk10 = (u16) arg2->unk0;
            temp_v1->unk12 = (u16) arg2->unk2;
            temp_v1->unk18 = (u16) arg3->unk0;
            temp_v1->unk1A = (u16) arg3->unk2;
            temp_v1->unk20 = (u16) arg4->unk0;
            temp_v1->unk22 = (u16) arg4->unk2;
            temp_v1->unk4 = (u8) saved_reg_gp->unk17F8;
            temp_v1->unk5 = (u8) *(u8 *)0x8009E84D;
            temp_v1->unk6 = (u8) *(u8 *)0x8009E84E;
            temp_a0 = arg0 + 2;
            temp_v1->unk16 = (u16) arg0->unk0;
            temp_a0_2 = temp_a0 + 2;
            temp_v1->unkE = (u16) arg0->unk2;
            temp_v0_3 = temp_a0->unk2;
            temp_a0_3 = temp_a0_2 + 2;
            temp_v1->unk1C = temp_v0_3;
            temp_v1->unkC = temp_v0_3;
            temp_v0_4 = temp_a0_2->unk2;
            temp_v1->unk24 = temp_v0_4;
            temp_v1->unk14 = temp_v0_4;
            temp_v0_5 = temp_a0_3->unk2;
            temp_v1->unk15 = temp_v0_5;
            temp_v1->unkD = temp_v0_5;
            temp_v0_6 = (temp_a0_3 + 2)->unk2;
            temp_v1->unk25 = temp_v0_6;
            temp_v1->unk1D = temp_v0_6;
            temp_a0_4 = *(void **)0x8009E78C;
            temp_v1->unk0 = (s32) ((temp_v1->unk0 & 0xFF000000) | (temp_a0_4->unk80 & 0xFFFFFF));
            temp_a0_4->unk80 = (s32) ((temp_a0_4->unk80 & 0xFF000000) | ((s32) temp_v1 & 0xFFFFFF));
        }
    }
}
