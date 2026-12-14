/* Unverified M2C draft; not matching C. */
? SetDrawMode(u32, ?, ?, u16, s32);                 /* extern */
? auto_func_80044acc(s16, s16, s16, s16, s32, s32, s32, s32); /* extern */

void auto_func_800453ac(s32 arg0) {
    s16 temp_a2_2;
    s16 temp_v0_2;
    s32 temp_a1;
    s32 temp_s7;
    s32 temp_t3;
    s32 var_s3;
    s8 temp_v0;
    s8 temp_v1_2;
    u16 temp_a2;
    u16 temp_t0;
    u16 temp_t1;
    u16 temp_v1;
    u32 temp_a0;
    u32 temp_a3_2;
    u32 temp_s0;
    u32 temp_s1;
    u32 var_s1;
    u32 var_s4;
    u32 var_s6;
    void *temp_a0_2;
    void *temp_a1_2;
    void *temp_a3;
    void *temp_t0_2;
    void *temp_v1_3;

    temp_s7 = (*(void **)0x8009E78C)->unk98 == 0x280;
    if ((u32) *(u32 *)0x8009E860 >= (u32) *(u32 *)0x8009E888) {
        var_s4 = 0;
        var_s6 = 0;
        if (saved_reg_gp->unk15BC != 0) {
            var_s3 = 0x35D4;
            do {
                temp_a1 = var_s4 * 4;
                temp_t3 = *(0x800A5570 + temp_a1);
                if (temp_t3 != 0) {
                    if (temp_s7 != 0) {
                        temp_a3 = var_s3 + 0x80101D90;
                        temp_a0 = *(void *)0x8009E888;
                        temp_t0 = temp_a3->unkA;
                        temp_v1 = temp_a3->unkC;
                        *(void *)0x8009E888 = (u32) (temp_a0 + 0x28);
                        temp_t1 = *(0x800A55B8 + temp_a1);
                        temp_a2 = (temp_a1 + 0x800A55B8)->unk2;
                        temp_a0->unk3 = 9;
                        temp_a0->unk7 = 0x2C;
                        temp_a0->unk4 = (u8) saved_reg_gp->unk15B8;
                        temp_a0->unk5 = (u8) saved_reg_gp->unk15B9;
                        temp_s1 = temp_t3 << 5;
                        temp_v0 = (temp_t0 + (temp_t3 * 0x10)) - 1;
                        temp_a0->unkD = (s8) temp_v1;
                        temp_a0->unk15 = (s8) temp_v1;
                        temp_v1_2 = temp_v1 + 0x10;
                        temp_a0->unk14 = temp_v0;
                        temp_a0->unk24 = temp_v0;
                        temp_v0_2 = (temp_t1 + temp_s1) - 1;
                        temp_a0->unkA = temp_a2;
                        temp_a0->unk12 = temp_a2;
                        temp_a2_2 = temp_a2 + 0x10;
                        temp_a0->unkC = (s8) temp_t0;
                        temp_a0->unk1C = (s8) temp_t0;
                        temp_a0->unk1D = temp_v1_2;
                        temp_a0->unk25 = temp_v1_2;
                        temp_a0->unk8 = temp_t1;
                        temp_a0->unk10 = temp_v0_2;
                        temp_a0->unk18 = temp_t1;
                        temp_a0->unk1A = temp_a2_2;
                        temp_a0->unk20 = temp_v0_2;
                        temp_a0->unk22 = temp_a2_2;
                        temp_a0->unk6 = (u8) saved_reg_gp->unk15BA;
                        temp_a0->unk16 = (u16) temp_a3->unk8;
                        var_s1 = temp_s1 >> 1;
                        temp_a0->unkE = (u16) temp_a3->unk6;
                        temp_a1_2 = *(void *)0x8009E78C;
                        temp_a0->unk0 = (s32) ((temp_a0->unk0 & 0xFF000000) | (temp_a1_2->unk80 & 0xFFFFFF));
                        temp_a1_2->unk80 = (s32) ((temp_a1_2->unk80 & 0xFF000000) | (temp_a0 & 0xFFFFFF));
                    } else {
                        temp_a3_2 = *(void *)0x8009E888;
                        *(void *)0x8009E888 = (u32) (temp_a3_2 + 0x14);
                        temp_a3_2->unk3 = 4;
                        temp_a3_2->unk7 = 0x64;
                        temp_a3_2->unk4 = (u8) saved_reg_gp->unk15B8;
                        temp_a3_2->unk5 = (u8) saved_reg_gp->unk15B9;
                        temp_a3_2->unk6 = (u8) saved_reg_gp->unk15BA;
                        temp_a3_2->unk8 = (u16) *(0x800A55B8 + temp_a1);
                        temp_a3_2->unkA = (u16) (temp_a1 + 0x800A55B8)->unk2;
                        temp_a3_2->unk12 = 0x10U;
                        var_s1 = *(0x800A5570 + temp_a1) * 0x10;
                        temp_v1_3 = var_s3 + 0x80101D90;
                        temp_a3_2->unk10 = (s16) var_s1;
                        temp_a3_2->unkC = (s8) temp_v1_3->unkA;
                        temp_a3_2->unkD = (s8) temp_v1_3->unkC;
                        temp_t0_2 = *(void *)0x8009E78C;
                        temp_a3_2->unkE = (u16) temp_v1_3->unk6;
                        temp_s0 = *(void *)0x8009E888;
                        temp_a3_2->unk0 = (s32) ((temp_a3_2->unk0 & 0xFF000000) | (temp_t0_2->unk80 & 0xFFFFFF));
                        temp_t0_2->unk80 = (s32) ((temp_t0_2->unk80 & 0xFF000000) | (temp_a3_2 & 0xFFFFFF));
                        *(void *)0x8009E888 = (u32) (temp_s0 + 0xC);
                        SetDrawMode(temp_s0, 0, 1, temp_v1_3->unk8, 0);
                        temp_a0_2 = *(void *)0x8009E78C;
                        temp_s0->unk0 = (s32) ((temp_s0->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
                        temp_a0_2->unk80 = (s32) ((temp_a0_2->unk80 & 0xFF000000) | (temp_s0 & 0xFFFFFF));
                    }
                    if (var_s6 < var_s1) {
                        var_s6 = var_s1;
                    }
                }
                var_s4 += 1;
                var_s3 += 0x14;
            } while (var_s4 < (u32) saved_reg_gp->unk15BC);
        }
        if (arg0 != 0) {
            auto_func_80044acc((s16) (*(u16 *)0x800A55B8 - 3), (s16) (*(u16 *)0x800A55BA - 3), (s16) (var_s6 + 5), (s16) ((saved_reg_gp->unk15BC * 0x10) + 5), 0x18, 0x18, 0x18, 0);
        }
    }
}
