/* Unverified M2C draft; not matching C. */
void gpu_emit_world_line(void *arg0, void *arg1, s8 arg2, s8 arg3, u8 arg4) {
    s16 sp0;
    s16 sp2;
    s16 sp4;
    s16 sp8;
    s16 spA;
    s16 spC;
    u16 sp10;
    u16 sp18;
    s32 sp20;
    u16 temp_a0;
    u16 temp_a1;
    u16 temp_v1;
    u32 temp_v1_2;
    void *temp_a0_2;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        temp_a1 = *(u16 *)0x8009E8C4;
        temp_a0 = *(u16 *)0x8009E8CA;
        sp0 = arg0->unk0 - temp_a1;
        temp_v1 = *(u16 *)0x8009E8C6;
        sp4 = arg0->unk4 - temp_a0;
        sp2 = arg0->unk2 - temp_v1;
        sp8 = arg1->unk0 - temp_a1;
        spC = arg1->unk4 - temp_a0;
        spA = arg1->unk2 - temp_v1;
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($v0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v0) */);
        M2C_ERROR(/* unknown instruction: swc2 $14, ($v0) */);
        M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
        if (sp20 >= 0x51) {
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($sp) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($sp) */);
            M2C_ERROR(/* unknown instruction: swc2 $14, ($v0) */);
            temp_v1_2 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_v1_2 + 0x10);
            temp_v1_2->unk3 = 3;
            temp_v1_2->unk7 = 0x40;
            temp_v1_2->unk8 = sp10;
            temp_v1_2->unkA = sp12;
            temp_v1_2->unkC = sp18;
            temp_v1_2->unk4 = arg2;
            temp_v1_2->unk5 = arg3;
            temp_v1_2->unk6 = arg4;
            temp_a0_2 = *(void **)0x8009E78C;
            temp_v1_2->unkE = sp1A;
            temp_v1_2->unk0 = (s32) ((temp_v1_2->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
            temp_a0_2->unk80 = (s32) ((temp_a0_2->unk80 & 0xFF000000) | (temp_v1_2 & 0xFFFFFF));
        }
    }
}
