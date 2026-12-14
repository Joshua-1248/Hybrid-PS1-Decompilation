/* Unverified M2C draft; not matching C. */
? auto_func_800448cc(s16, s16, ?, ?, s32, s32, s32); /* extern */

void auto_trap_80049714(s32 arg0, s16 arg1, s16 arg2, s32 arg3, u8 arg4, u8 arg5, u8 arg6) {
    s16 temp_a2;
    s16 temp_s0;
    s16 temp_s2;
    s16 temp_s3;
    s16 temp_t0;
    void *temp_a0;
    void *temp_t3;
    void *temp_t3_2;
    void *temp_v1;

    auto_func_800448cc(arg2, (s16) (arg3 + 1), 0x44, 7, (s32) arg4, (s32) arg5, (s32) arg6);
    temp_t0 = arg2 + 2;
    temp_t3 = *(void **)0x8009E888;
    temp_a2 = arg3 + 3;
    *(void *)0x8009E888 = (void *) (temp_t3 + 0x18);
    temp_t3->unk3 = 5;
    temp_s2 = arg3 + 7;
    temp_t3->unk7 = 0x28;
    temp_t3->unk4 = arg4;
    temp_t3->unk5 = arg5;
    temp_t3->unk6 = arg6;
    temp_v1 = *(void **)0x8009E78C;
    temp_t3->unk8 = temp_t0;
    temp_t3->unkA = temp_a2;
    temp_t3->unkE = temp_a2;
    temp_t3->unk10 = temp_t0;
    temp_t3->unk12 = temp_s2;
    temp_t3->unk16 = temp_s2;
    temp_s0 = arg2 + (((s32) ((s32) (arg0 << 0x10) >> 0xA) / arg1) + 2);
    temp_t3->unkC = temp_s0;
    temp_t3->unk14 = temp_s0;
    temp_s3 = arg2 + 0x42;
    temp_t3->unk0 = (s32) ((temp_t3->unk0 & 0xFF000000) | (temp_v1->unk80 & 0xFFFFFF));
    temp_t3_2 = *(void *)0x8009E888;
    temp_v1->unk80 = (s32) ((temp_v1->unk80 & 0xFF000000) | ((s32) temp_t3 & 0xFFFFFF));
    *(void *)0x8009E888 = (void *) (temp_t3_2 + 0x18);
    temp_t3_2->unk3 = 5;
    temp_t3_2->unk7 = 0x28;
    temp_t3_2->unk8 = temp_t0;
    temp_t3_2->unkA = temp_a2;
    temp_t3_2->unkC = temp_s3;
    temp_t3_2->unkE = temp_a2;
    temp_t3_2->unk10 = temp_t0;
    temp_t3_2->unk12 = temp_s2;
    temp_t3_2->unk14 = temp_s3;
    temp_t3_2->unk16 = temp_s2;
    temp_t3_2->unk4 = 0U;
    temp_t3_2->unk5 = 0U;
    temp_t3_2->unk6 = 0U;
    temp_a0 = *(void *)0x8009E78C;
    temp_t3_2->unk0 = (s32) ((temp_t3_2->unk0 & 0xFF000000) | (temp_a0->unk80 & 0xFFFFFF));
    temp_a0->unk80 = (s32) ((temp_a0->unk80 & 0xFF000000) | ((s32) temp_t3_2 & 0xFFFFFF));
}
