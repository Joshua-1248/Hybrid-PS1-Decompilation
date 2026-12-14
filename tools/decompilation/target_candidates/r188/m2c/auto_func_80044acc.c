/* Unverified M2C draft; not matching C. */
? xbuild_8004790c(s32, void *, ?, s16);             /* extern */

void auto_func_80044acc(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u8 sp10;
    u8 sp18;
    u8 sp20;
    u8 sp28;
    s32 sp30;
    s16 temp_a3_2;
    s16 temp_t0;
    u8 temp_a3;
    u8 temp_t3;
    u8 temp_t3_2;
    u8 temp_t4;
    u8 temp_t4_2;
    u8 temp_t5;
    u8 var_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a1;
    void *temp_t1;
    void *temp_t6;
    void *temp_t6_2;
    void *temp_t6_3;
    void *temp_t6_4;
    void *temp_v1;

    sp28 = (u8) arg7;
    sp10 = (u8) arg4;
    sp18 = (u8) arg5;
    sp20 = (u8) arg6;
    sp30 = (s32) sp28;
    if (sp28 != 0) {
        xbuild_8004790c(arg7 & 3);
    }
    temp_t0 = arg0 + arg2;
    temp_t4 = arg4 + 0x20;
    temp_t6 = *(void **)0x8009E888;
    temp_t3 = arg5 + 0x20;
    *(void *)0x8009E888 = (void *) (temp_t6 + 0x10);
    temp_t6->unk3 = 3;
    temp_a3 = arg6 + 0x20;
    temp_t6->unk7 = 0x40U;
    temp_t6->unk4 = temp_t4;
    temp_t6->unk5 = temp_t3;
    temp_t6->unk6 = temp_a3;
    temp_v1 = *(void **)0x8009E78C;
    temp_t6->unk8 = arg0;
    temp_t6->unkA = arg1;
    temp_t6->unkC = temp_t0;
    temp_t6->unkE = arg1;
    temp_t6->unk0 = (s32) ((temp_t6->unk0 & 0xFF000000) | (temp_v1->unk80 & 0xFFFFFF));
    temp_t6_2 = *(void *)0x8009E888;
    temp_v1->unk80 = (s32) ((temp_v1->unk80 & 0xFF000000) | ((s32) temp_t6 & 0xFFFFFF));
    *(void *)0x8009E888 = (void *) (temp_t6_2 + 0x10);
    temp_t6_2->unk3 = 3;
    temp_t5 = arg4 - 0x18;
    temp_t6_2->unk7 = 0x40U;
    temp_t6_2->unk4 = temp_t4;
    temp_t6_2->unk5 = temp_t3;
    temp_t6_2->unk6 = temp_a3;
    temp_a0 = *(void *)0x8009E78C;
    temp_a3_2 = arg1 + arg3;
    temp_t6_2->unk8 = temp_t0;
    temp_t6_2->unkA = arg1;
    temp_t6_2->unkC = temp_t0;
    temp_t6_2->unkE = temp_a3_2;
    temp_t6_2->unk0 = (s32) ((temp_t6_2->unk0 & 0xFF000000) | (temp_a0->unk80 & 0xFFFFFF));
    temp_a0->unk80 = (s32) ((temp_a0->unk80 & 0xFF000000) | ((s32) temp_t6_2 & 0xFFFFFF));
    temp_t6_3 = *(void *)0x8009E888;
    temp_t4_2 = arg5 - 0x18;
    *(void *)0x8009E888 = (void *) (temp_t6_3 + 0x10);
    temp_t6_3->unk3 = 3;
    temp_t3_2 = arg6 - 0x18;
    temp_t6_3->unk7 = 0x40U;
    temp_t6_3->unk4 = temp_t5;
    temp_t6_3->unk5 = temp_t4_2;
    temp_t6_3->unk6 = temp_t3_2;
    temp_a0_2 = *(void *)0x8009E78C;
    temp_t6_3->unk8 = arg0;
    temp_t6_3->unkA = temp_a3_2;
    temp_t6_3->unkC = temp_t0;
    temp_t6_3->unkE = temp_a3_2;
    temp_t6_3->unk0 = (s32) ((temp_t6_3->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
    temp_t6_4 = *(void *)0x8009E888;
    temp_a0_2->unk80 = (s32) ((temp_a0_2->unk80 & 0xFF000000) | ((s32) temp_t6_3 & 0xFFFFFF));
    *(void *)0x8009E888 = (void *) (temp_t6_4 + 0x10);
    temp_t6_4->unk3 = 3;
    temp_t6_4->unk7 = 0x40U;
    temp_t6_4->unk4 = temp_t5;
    temp_t6_4->unk5 = temp_t4_2;
    temp_t6_4->unk6 = temp_t3_2;
    temp_a0_3 = *(void *)0x8009E78C;
    temp_t6_4->unk8 = arg0;
    temp_t6_4->unkA = arg1;
    temp_t6_4->unkC = arg0;
    temp_t6_4->unkE = temp_a3_2;
    temp_t6_4->unk0 = (s32) ((temp_t6_4->unk0 & 0xFF000000) | (temp_a0_3->unk80 & 0xFFFFFF));
    temp_a0_3->unk80 = (s32) ((temp_a0_3->unk80 & 0xFF000000) | ((s32) temp_t6_4 & 0xFFFFFF));
    temp_t1 = *(void *)0x8009E888;
    *(void *)0x8009E888 = (void *) (temp_t1 + 0x18);
    temp_t1->unk3 = 5;
    temp_t1->unk7 = 0x28U;
    temp_t1->unk8 = arg0;
    temp_t1->unkA = arg1;
    temp_t1->unkC = temp_t0;
    temp_t1->unkE = arg1;
    temp_t1->unk10 = arg0;
    temp_t1->unk12 = temp_a3_2;
    temp_t1->unk14 = temp_t0;
    temp_t1->unk16 = temp_a3_2;
    temp_t1->unk4 = sp10;
    temp_t1->unk5 = sp18;
    temp_t1->unk6 = sp20;
    if (sp30 != 0) {
        var_v0 = temp_t1->unk7 | 2;
    } else {
        var_v0 = temp_t1->unk7 & 0xFD;
    }
    temp_t1->unk7 = var_v0;
    temp_a1 = *(void *)0x8009E78C;
    temp_t1->unk0 = (s32) ((temp_t1->unk0 & 0xFF000000) | (temp_a1->unk80 & 0xFFFFFF));
    temp_a1->unk80 = (s32) ((temp_a1->unk80 & 0xFF000000) | ((s32) temp_t1 & 0xFFFFFF));
    if (sp28 != 0) {
        xbuild_8004790c(0, temp_a1, 0xFF000000, temp_a3_2);
    }
}
