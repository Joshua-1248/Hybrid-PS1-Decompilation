/* Unverified M2C draft; not matching C. */
? SetDrawMode(u32, ?, ?, u16, s32);                 /* extern */
? auto_func_800448cc(?, s32, s16, ?, s32, s32, s32); /* extern */
? auto_func_80044acc(?, ?, ?, s16, s32, s32, s32, s32); /* extern */
? auto_func_80057a8c(?, ?, ?, s16);                 /* extern */
? auto_leaf_80045064(?, ?, ?);                      /* extern */
? auto_switch_80045968(?);                          /* extern */
? sprintf(? *, ?, s32, s32);                        /* extern */
? xbuild_80044e74(?, ?);                            /* extern */
? xbuild_80044fa8(? *);                             /* extern */
? xbuild_80047638(s32, s32, s16);                   /* extern */

void recovered_func_80057bd0(void) {
    ? sp20;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 var_a2_2;
    s16 var_a2_3;
    s16 var_a3;
    s16 var_s5;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 temp_lo_4;
    s32 temp_lo_5;
    s32 temp_lo_6;
    s32 temp_v0;
    s32 var_a2;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    s32 var_v1;
    s8 temp_a0;
    s8 temp_a3_8;
    s8 temp_s0_4;
    s8 temp_t1;
    s8 temp_t5;
    s8 temp_v1;
    u16 temp_a0_6;
    u16 temp_t2;
    u32 temp_a1_7;
    u32 temp_a1_8;
    u32 temp_a3;
    u32 temp_a3_2;
    u32 temp_a3_3;
    u32 temp_a3_4;
    u32 temp_a3_5;
    u32 temp_a3_6;
    u32 temp_a3_7;
    u32 temp_s0_2;
    u32 temp_s0_3;
    u32 temp_t8;
    u32 temp_t8_2;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_a0_7;
    void *temp_a0_8;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_a1_4;
    void *temp_a1_5;
    void *temp_a1_6;
    void *temp_a1_9;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v1_2;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        var_s5 = *(s16 *)0x800EE318;
        if (var_s5 < 0) {
            var_s5 = 0;
        }
        if (*(s32 *)0x800ED10C != 0) {
            xbuild_80047638(0x118, 0xD2, 0x121);
        }
        if ((void *)0x80156ED8->unk0 != 0) {
            auto_leaf_80045064(0xFF, 0x40, 0x40);
            xbuild_80044e74(0x118, 0x14);
            sprintf(&sp20, 0x80015010, (void *)0x80156ED8->unk-1C, (void *)0x80156ED8->unk-18);
            xbuild_80044fa8(&sp20);
            auto_switch_80045968(1);
        }
        var_s2 = 0x28;
        var_s1 = 1;
        var_a2 = 1 * 2;
        do {
            if (*(0x800DBED0 + var_a2) == 0) {
                temp_a2 = (var_a2 + 0x80090000)->unk-3350;
                temp_s0 = (temp_a2 * 0x14) + 0x80101D90;
                xbuild_80047638(0x11C - ((u16) temp_s0->unkE >> 1), var_s2, temp_a2);
                var_s2 = var_s2 + 3 + temp_s0->unk10;
            }
            var_s1 += 1;
            var_a2 = var_s1 * 2;
        } while (var_s1 < 0xF);
        if (var_s2 != 0x28) {
            auto_func_80044acc(0x10F, 0x25, 0x1A, (s16) (var_s2 - 0x25), 0x20, 0x20, 0x20, 0x80);
        }
        if (*(s32 *)0x80156E40 & 1) {
            xbuild_80047638(0x10, 0xB4, 0x127);
        }
        if (*(void *)0x80156E40 & 2) {
            xbuild_80047638(0x10, 0xBF, 0x12B);
        }
        if (*(void *)0x80156E40 & 4) {
            xbuild_80047638(0x10, 0xCA, 0x129);
        }
        if (*(void *)0x80156E40 & 8) {
            xbuild_80047638(0x10, 0xD5, 0x152);
        }
        if (*(s32 *)0x80156EAC != 0) {
            xbuild_80047638(0xF, 0xAD, 0x140);
        }
        if (*(s32 *)0x80156EB0 != 0) {
            xbuild_80047638(0x22, 0xAD, 0x13E);
        }
        if (*(s32 *)0x80156EB4 != 0) {
            xbuild_80047638(0x2A, 0xAD, 0x13F);
        }
        if ((void *)0x80156E80->unk0 > 0) {
            temp_v0 = (void *)0x80156E80->unk4;
            if (temp_v0 != 0) {
                temp_a2_2 = ((temp_v0 * 2) + 0x80090000)->unk-3350;
                temp_v0_2 = (temp_a2_2 * 0x14) + 0x80101D90;
                xbuild_80047638(((s32) (0x10 - temp_v0_2->unkE) >> 1) + 0x40, ((s32) (0x10 - temp_v0_2->unk10) >> 1) + 0xA3, temp_a2_2);
                auto_func_80044acc(0x3E, 0xA2, 0x13, 0x13, 0x20, 0x20, 0x20, 0x80);
            }
        }
        if ((void *)0x80156D80->unk0 != 0) {
            var_v1 = (void *)0x80156D80->unk184;
            var_v0 = var_v1 * 2;
        } else {
            var_v1 = *(s32 *)0x80156DBC;
            var_v0 = var_v1 * 2;
        }
        temp_v1 = (((((var_v0 + var_v1) * 4) - var_v1) * 4) + 0x80090000)->unk-6964;
        if ((temp_v1 != -1) && (*(s32 *)0x80156D78 == 0)) {
            auto_func_800448cc(0x1A, (temp_v1 * 5) + 0xC1, 0x2B, 3, 0xB4, 0xB4, 0xB4);
        }
        temp_v1_2 = (*(void *)0x80156DBC * 0x2C) + 0x8008968C;
        temp_a0 = temp_v1_2->unk10;
        if (temp_a0 != -1) {
            if (temp_v1_2->unkB <= 0) {
                var_a3 = ((temp_a0 * 2) + 0x800E0000)->unk-49C8;
            } else {
                var_a3 = (s16) ((*(void *)0x80156DBC * 0x2C) + 0x80090000)->unk-696B;
            }
            auto_func_80057a8c(0x1E, 0xB4, 3, var_a3);
        }
        auto_func_80057a8c(0x3C, 0xB4, 2, *(s16 *)0x800DB644);
        if (*(s16 *)0x800DB644 != 0) {
            xbuild_80047638(0x2E, 0xB3, 0x11B);
        }
        temp_lo = (s32) (*(s16 *)0x800DB638 * 0x2A) / (s16) *(s16 *)0x80089C0C;
        if (temp_lo != 0) {
            temp_a3 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a3 + 0x18);
            temp_a3->unk3 = 5;
            temp_a3->unk7 = 0x28;
            temp_a3->unk8 = 0x1BU;
            temp_a3->unkA = 0xC2;
            temp_v1_3 = temp_lo + 0x1B;
            temp_a3->unkC = temp_v1_3;
            temp_a3->unkE = 0xC2U;
            temp_a3->unk10 = 0x1BU;
            temp_a3->unk12 = 0xC4U;
            temp_a3->unk14 = temp_v1_3;
            temp_a3->unk16 = 0xC4;
            temp_a3->unk4 = 0x80;
            temp_a3->unk5 = 0x80;
            temp_a3->unk6 = 0x80;
            temp_a1 = *(void **)0x8009E78C;
            temp_a3->unk0 = (s32) ((temp_a3->unk0 & 0xFF000000) | (temp_a1->unk80 & 0xFFFFFF));
            temp_a1->unk80 = (s32) ((temp_a1->unk80 & 0xFF000000) | (temp_a3 & 0xFFFFFF));
        }
        temp_lo_2 = (s32) (*(s16 *)0x800DB63A * 0x2A) / (s16) *(s16 *)0x80089C0E;
        if (temp_lo_2 != 0) {
            temp_a3_2 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a3_2 + 0x18);
            temp_a3_2->unk3 = 5;
            temp_a3_2->unk7 = 0x28;
            temp_a3_2->unk8 = 0x1BU;
            temp_a3_2->unkA = 0xC7;
            temp_v1_4 = temp_lo_2 + 0x1B;
            temp_a3_2->unkC = temp_v1_4;
            temp_a3_2->unkE = 0xC7U;
            temp_a3_2->unk10 = 0x1BU;
            temp_a3_2->unk12 = 0xC9U;
            temp_a3_2->unk14 = temp_v1_4;
            temp_a3_2->unk16 = 0xC9;
            temp_a3_2->unk4 = 0xA2;
            temp_a3_2->unk5 = 0x5A;
            temp_a3_2->unk6 = 0x30;
            temp_a1_2 = *(void *)0x8009E78C;
            temp_a3_2->unk0 = (s32) ((temp_a3_2->unk0 & 0xFF000000) | (temp_a1_2->unk80 & 0xFFFFFF));
            temp_a1_2->unk80 = (s32) ((temp_a1_2->unk80 & 0xFF000000) | (temp_a3_2 & 0xFFFFFF));
        }
        temp_lo_3 = (s32) (*(s16 *)0x800DB63C * 0x2A) / (s16) *(s16 *)0x80089C10;
        if (temp_lo_3 != 0) {
            temp_a3_3 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a3_3 + 0x18);
            temp_a3_3->unk3 = 5;
            temp_a3_3->unk7 = 0x28;
            temp_a3_3->unk8 = 0x1BU;
            temp_a3_3->unkA = 0xCC;
            temp_v1_5 = temp_lo_3 + 0x1B;
            temp_a3_3->unkC = temp_v1_5;
            temp_a3_3->unkE = 0xCCU;
            temp_a3_3->unk10 = 0x1BU;
            temp_a3_3->unk12 = 0xCEU;
            temp_a3_3->unk14 = temp_v1_5;
            temp_a3_3->unk16 = 0xCE;
            temp_a3_3->unk4 = 0xA2;
            temp_a3_3->unk5 = 0xA8;
            temp_a3_3->unk6 = 0x20;
            temp_a1_3 = *(void *)0x8009E78C;
            temp_a3_3->unk0 = (s32) ((temp_a3_3->unk0 & 0xFF000000) | (temp_a1_3->unk80 & 0xFFFFFF));
            temp_a1_3->unk80 = (s32) ((temp_a1_3->unk80 & 0xFF000000) | (temp_a3_3 & 0xFFFFFF));
        }
        temp_lo_4 = (s32) (*(s16 *)0x800DB63E * 0x2A) / (s16) *(s16 *)0x80089C12;
        if (temp_lo_4 != 0) {
            temp_a3_4 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a3_4 + 0x18);
            temp_a3_4->unk3 = 5;
            temp_a3_4->unk7 = 0x28;
            temp_a3_4->unk8 = 0x1BU;
            temp_a3_4->unkA = 0xD1;
            temp_v1_6 = temp_lo_4 + 0x1B;
            temp_a3_4->unkC = temp_v1_6;
            temp_a3_4->unkE = 0xD1U;
            temp_a3_4->unk10 = 0x1BU;
            temp_a3_4->unk12 = 0xD3U;
            temp_a3_4->unk14 = temp_v1_6;
            temp_a3_4->unk16 = 0xD3;
            temp_a3_4->unk4 = 0x40;
            temp_a3_4->unk5 = 0x10;
            temp_a3_4->unk6 = 0xC4;
            temp_a1_4 = *(void *)0x8009E78C;
            temp_a3_4->unk0 = (s32) ((temp_a3_4->unk0 & 0xFF000000) | (temp_a1_4->unk80 & 0xFFFFFF));
            temp_a1_4->unk80 = (s32) ((temp_a1_4->unk80 & 0xFF000000) | (temp_a3_4 & 0xFFFFFF));
        }
        temp_lo_5 = (s32) (*(s16 *)0x800DB640 * 0x2A) / (s16) *(s16 *)0x80089C14;
        if (temp_lo_5 != 0) {
            temp_a3_5 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a3_5 + 0x18);
            temp_a3_5->unk3 = 5;
            temp_a3_5->unk7 = 0x28;
            temp_a3_5->unk8 = 0x1BU;
            temp_a3_5->unkA = 0xD6;
            temp_v1_7 = temp_lo_5 + 0x1B;
            temp_a3_5->unkC = temp_v1_7;
            temp_a3_5->unkE = 0xD6U;
            temp_a3_5->unk10 = 0x1BU;
            temp_a3_5->unk12 = 0xD8U;
            temp_a3_5->unk14 = temp_v1_7;
            temp_a3_5->unk16 = 0xD8;
            temp_a3_5->unk4 = 0x40;
            temp_a3_5->unk5 = 0x94;
            temp_a3_5->unk6 = 0x94;
            temp_a1_5 = *(void *)0x8009E78C;
            temp_a3_5->unk0 = (s32) ((temp_a3_5->unk0 & 0xFF000000) | (temp_a1_5->unk80 & 0xFFFFFF));
            temp_a1_5->unk80 = (s32) ((temp_a1_5->unk80 & 0xFF000000) | (temp_a3_5 & 0xFFFFFF));
        }
        temp_lo_6 = (s32) (*(s16 *)0x800DB642 * 0x2A) / (s16) *(s16 *)0x80089C16;
        if (temp_lo_6 != 0) {
            temp_a3_6 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a3_6 + 0x18);
            temp_a3_6->unk3 = 5;
            temp_a3_6->unk7 = 0x28;
            temp_a3_6->unk8 = 0x1BU;
            temp_a3_6->unkA = 0xDB;
            temp_v1_8 = temp_lo_6 + 0x1B;
            temp_a3_6->unkC = temp_v1_8;
            temp_a3_6->unkE = 0xDBU;
            temp_a3_6->unk10 = 0x1BU;
            temp_a3_6->unk12 = 0xDDU;
            temp_a3_6->unk14 = temp_v1_8;
            temp_a3_6->unk16 = 0xDD;
            temp_a3_6->unk4 = 0x20;
            temp_a3_6->unk5 = 0x80;
            temp_a3_6->unk6 = 8;
            temp_a1_6 = *(void *)0x8009E78C;
            temp_a3_6->unk0 = (s32) ((temp_a3_6->unk0 & 0xFF000000) | (temp_a1_6->unk80 & 0xFFFFFF));
            temp_a1_6->unk80 = (s32) ((temp_a1_6->unk80 & 0xFF000000) | (temp_a3_6 & 0xFFFFFF));
        }
        if (*(s16 *)0x800EE31A != 0) {
            temp_a1_7 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a1_7 + 0x14);
            temp_a1_7->unk3 = 4;
            temp_a1_7->unk7 = 0x65;
            temp_a1_7->unk8 = 0xBU;
            temp_a1_7->unkA = 0x1A;
            temp_a1_7->unk10 = (u16) *(s16 *)0x800EE31A;
            temp_a1_7->unk12 = (u16) (void *)0x80103574->unk0;
            temp_a1_7->unkC = (s8) (void *)0x80103574->unk-6;
            temp_a1_7->unkD = (s8) (void *)0x80103574->unk-4;
            temp_a1_7->unkE = (u16) (void *)0x80103574->unk-A;
            temp_a0_2 = *(void *)0x8009E78C;
            temp_a1_7->unk0 = (s32) ((temp_a1_7->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
            temp_a0_2->unk80 = (s32) ((temp_a0_2->unk80 & 0xFF000000) | (temp_a1_7 & 0xFFFFFF));
            temp_s0_2 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_s0_2 + 0xC);
            SetDrawMode(temp_s0_2, 0, 1, (void *)0x80103574->unk-8, 0);
            temp_a0_3 = *(void *)0x8009E78C;
            temp_s0_2->unk0 = (s32) ((temp_s0_2->unk0 & 0xFF000000) | (temp_a0_3->unk80 & 0xFFFFFF));
            temp_a0_3->unk80 = (s32) ((temp_a0_3->unk80 & 0xFF000000) | (temp_s0_2 & 0xFFFFFF));
            if (*(s16 *)0x800EE31A < 0xC8) {
                temp_a1_8 = *(void *)0x8009E888;
                *(void *)0x8009E888 = (u32) (temp_a1_8 + 0x14);
                temp_a1_8->unk3 = 4;
                temp_a1_8->unk7 = 0x64;
                temp_a1_8->unk4 = 0x60;
                temp_a1_8->unk5 = 0x60;
                temp_a1_8->unk6 = 0x60;
                temp_a1_8->unk8 = (u16) ((u16) *(s16 *)0x800EE31A + 0xB);
                temp_a1_8->unkA = 0x1A;
                temp_a1_8->unk10 = (u16) (0xC8 - (u16) *(s16 *)0x800EE31A);
                temp_a1_8->unk12 = (u16) (void *)0x80103574->unk-1CC;
                temp_a1_8->unkC = (s8) ((void *)0x80103574->unk-1D2 + (u8) *(s16 *)0x800EE31A);
                temp_a1_8->unkD = (s8) (void *)0x80103574->unk-1D0;
                temp_a1_8->unkE = (u16) (void *)0x80103574->unk-1D6;
                temp_a0_4 = *(void *)0x8009E78C;
                temp_a1_8->unk0 = (s32) ((temp_a1_8->unk0 & 0xFF000000) | (temp_a0_4->unk80 & 0xFFFFFF));
                temp_a0_4->unk80 = (s32) ((temp_a0_4->unk80 & 0xFF000000) | (temp_a1_8 & 0xFFFFFF));
                temp_s0_3 = *(void *)0x8009E888;
                *(void *)0x8009E888 = (u32) (temp_s0_3 + 0xC);
                SetDrawMode(temp_s0_3, 0, 1, (void *)0x80103574->unk-1D4, 0);
                temp_a0_5 = *(void *)0x8009E78C;
                temp_s0_3->unk0 = (s32) ((temp_s0_3->unk0 & 0xFF000000) | (temp_a0_5->unk80 & 0xFFFFFF));
                temp_a0_5->unk80 = (s32) ((temp_a0_5->unk80 & 0xFF000000) | (temp_s0_3 & 0xFFFFFF));
            }
            auto_func_800448cc(0xA, 0x19, 0xC9, 6, 0x80, 0x80, 0x80);
        }
        temp_a0_6 = var_s5 + 0xB;
        if (*(void *)0x800EE318 < *(s32 *)0x80156DDC) {
            temp_a3_7 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_a3_7 + 0x18);
            temp_a3_7->unk3 = 5;
            temp_a3_7->unk7 = 0x28;
            temp_a3_7->unk8 = temp_a0_6;
            temp_a3_7->unkA = 0x14;
            temp_a3_7->unkC = (s16) (*(s32 *)0x80156DDC + 0xB);
            temp_a3_7->unkE = 0x14U;
            temp_a3_7->unk10 = temp_a0_6;
            temp_a3_7->unk12 = 0x19U;
            temp_a3_7->unk14 = (s16) (*(s32 *)0x80156DDC + 0xB);
            temp_a3_7->unk16 = 0x19;
            temp_a3_7->unk4 = 0;
            temp_a3_7->unk5 = 0;
            temp_a3_7->unk6 = 0;
            temp_a1_9 = *(void *)0x8009E78C;
            temp_a3_7->unk0 = (s32) ((temp_a3_7->unk0 & 0xFF000000) | (temp_a1_9->unk80 & 0xFFFFFF));
            temp_a1_9->unk80 = (s32) ((temp_a1_9->unk80 & 0xFF000000) | (temp_a3_7 & 0xFFFFFF));
            var_a2_2 = *(s32 *)0x80156DDC + 1;
        } else {
            var_a2_2 = var_s5 + 1;
        }
        auto_func_800448cc(0xA, 0x13, var_a2_2, 6, 0x80, 0x80, 0x80);
        if (var_s5 > 0) {
            temp_t8 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_t8 + 0x24);
            temp_t8->unk3 = 8;
            temp_t8->unk7 = 0x38;
            temp_t8->unk8 = 0xBU;
            temp_t8->unkA = 0x14;
            temp_t2 = var_s5 + 0xB;
            temp_t8->unk10 = temp_t2;
            temp_t8->unk12 = 0x14U;
            temp_t8->unk18 = 0xB;
            temp_t8->unk1A = 0x17;
            temp_t8->unk20 = temp_t2;
            temp_t8->unk22 = 0x17;
            temp_t8->unk4 = 0x6E;
            temp_t8->unk5 = 0x10;
            temp_t8->unk6 = 0x10;
            temp_t1 = -0x38 - var_s5;
            temp_t8->unkC = temp_t1;
            temp_s0_4 = var_s5 + 0x14;
            temp_t8->unkD = temp_s0_4;
            temp_t8->unkE = 0x14;
            temp_t8->unk14 = 0xA0;
            temp_t8->unk15 = 0x60;
            temp_t8->unk16 = 0x60;
            temp_a3_8 = -0x1A - var_s5;
            temp_t8->unk1C = temp_a3_8;
            temp_t5 = var_s5 + 0x32;
            temp_t8->unk1D = temp_t5;
            temp_t8->unk1E = 0x60;
            temp_a0_7 = *(void *)0x8009E78C;
            temp_t8->unk0 = (s32) ((temp_t8->unk0 & 0xFF000000) | (temp_a0_7->unk80 & 0xFFFFFF));
            temp_a0_7->unk80 = (s32) ((temp_a0_7->unk80 & 0xFF000000) | (temp_t8 & 0xFFFFFF));
            temp_t8_2 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_t8_2 + 0x24);
            temp_t8_2->unk3 = 8;
            temp_t8_2->unk7 = 0x38;
            temp_t8_2->unk8 = 0xBU;
            temp_t8_2->unkA = 0x16;
            temp_t8_2->unk10 = temp_t2;
            temp_t8_2->unk12 = 0x16U;
            temp_t8_2->unk18 = 0xB;
            temp_t8_2->unk1A = 0x19;
            temp_t8_2->unk20 = temp_t2;
            temp_t8_2->unk22 = 0x19;
            temp_t8_2->unk4 = 0xA0;
            temp_t8_2->unk5 = 0x60;
            temp_t8_2->unk6 = 0x60;
            temp_t8_2->unkC = temp_a3_8;
            temp_t8_2->unkD = temp_t5;
            temp_t8_2->unkE = 0x60;
            temp_t8_2->unk14 = 0x6E;
            temp_t8_2->unk15 = 0x10;
            temp_t8_2->unk16 = 0x10;
            temp_t8_2->unk1C = temp_t1;
            temp_t8_2->unk1D = temp_s0_4;
            temp_t8_2->unk1E = 0x14;
            temp_a0_8 = *(void *)0x8009E78C;
            temp_t8_2->unk0 = (s32) ((temp_t8_2->unk0 & 0xFF000000) | (temp_a0_8->unk80 & 0xFFFFFF));
            temp_a0_8->unk80 = (s32) ((temp_a0_8->unk80 & 0xFF000000) | (temp_t8_2 & 0xFFFFFF));
        }
        if (*(s32 *)0x80156D90 >= 0x1E1) {
            var_a2_3 = 0x10E;
        } else if (*(void *)0x80156D90 > 0) {
            if (*(s32 *)0x8009E8DC & 8) {
                var_a2_3 = 0x10E;
            } else {
                goto block_70;
            }
        } else {
block_70:
            var_a2_3 = 0x10F;
        }
        xbuild_80047638(0x48, 0xC2, var_a2_3);
        xbuild_80047638(0xB, 0xAC, 0x11D);
    }
}
