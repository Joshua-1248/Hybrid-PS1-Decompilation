/* Unverified M2C draft; not matching C. */
? SetDrawMode(u32, ?, ?, s32, s32);                 /* extern */
? xbuild_8004790c(?, u16, s16, s16);                /* extern */

void render_overlay_geometry_8002e88c(s32 arg0, void *arg1, s16 arg2, s16 arg3) {
    s16 sp18;
    s16 sp1A;
    s16 sp1C;
    s16 sp20;
    s16 sp22;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s32 sp40;
    s32 sp48;
    s16 temp_t1;
    s16 var_a2;
    s16 var_a3;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a1;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s8 var_s0;
    s8 var_s1;
    u32 temp_a1_2;
    u32 temp_s0;
    u32 temp_t1_2;
    u32 temp_t1_3;
    u32 temp_t1_4;
    u32 temp_t1_5;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_v1;

    var_a2 = arg2;
    var_a3 = arg3;
    var_s0 = 0x30;
    var_s1 = 0x70;
    temp_t1 = (*(void **)0x8009E78C)->unk94 - 1;
    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        if ((arg1 != NULL) && (arg1->unk4 != 0)) {
            var_a2 = arg1->unk14;
            var_a3 = arg1->unk16;
            sp18 = var_a2 - *(u16 *)0x8009E8C4;
            var_a1 = arg1->unk18 - ((s32) (arg1->unk56 << 0x10) >> 0x11);
            sp1C = var_a3 - *(u16 *)0x8009E8CA;
            saved_reg_gp->unk1528 = (s32) var_a2;
            saved_reg_gp->unk152C = (s32) var_a3;
            saved_reg_gp->unk1530 = var_a1;
            sp1A = var_a1 - *(u16 *)0x8009E8C6;
            *(s32 *)0x8009E8D0 = 1;
            if (arg1->unk48 > 0) {
                var_s1 = 0x90;
                var_s0 = 0x3C;
            }
        } else {
            var_a1 = (s32) *(void *)0x8009E8C6;
            sp18 = saved_reg_gp->unk1528 - *(void *)0x8009E8C4;
            sp1C = saved_reg_gp->unk152C - *(void *)0x8009E8CA;
            sp1A = saved_reg_gp->unk1530 - var_a1;
        }
        if (*(void *)0x8009E8D0 >= 9) {
            *(void *)0x8009E8D0 = 0;
        }
        temp_v0 = *(void *)0x8009E8D0;
        if (temp_v0 != 0) {
            *(void *)0x8009E8D0 = (s32) (temp_v0 + 1);
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($v0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v0) */);
            M2C_ERROR(/* unknown instruction: swc2 $14, ($v0) */);
            M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
            if (sp28 >= 0x51) {
                var_v0 = sp20 < 0x140;
                if (sp20 < 0) {
                    sp20 = 0;
                    var_v0 = sp20 < 0x140;
                }
                if (var_v0 == 0) {
                    sp20 = 0x13F;
                }
                var_v0_2 = temp_t1 < sp22;
                if (sp22 < 0) {
                    sp22 = 0;
                    var_v0_2 = temp_t1 < sp22;
                }
                if (var_v0_2 != 0) {
                    sp22 = temp_t1;
                }
                if (arg0 < 0x20) {
                    if (arg0 < 0x10) {
                        var_s7 = arg0 - 1;
                    } else {
                        var_s7 = 0xF;
                    }
                    var_v1 = sp20 << 0x10;
                    if (sp20 & 0x8000) {
                        var_v1 += 0xF;
                    }
                    temp_v0_2 = 0x13F - sp20;
                    var_v0_3 = temp_v0_2 << 0x10;
                    sp30 = var_v1 >> 4;
                    if (temp_v0_2 & 0x8000) {
                        var_v0_3 += 0xF;
                    }
                    var_v1_2 = sp22 << 0x10;
                    sp38 = var_v0_3 >> 4;
                    if (sp22 & 0x8000) {
                        var_v1_2 += 0xF;
                    }
                    temp_v0_3 = temp_t1 - sp22;
                    var_v0_4 = temp_v0_3 << 0x10;
                    sp40 = var_v1_2 >> 4;
                    if (temp_v0_3 & 0x8000) {
                        var_v0_4 += 0xF;
                    }
                    var_s6 = 0;
                    var_s5 = 0x013F0000;
                    var_s4 = 0;
                    var_s3 = temp_t1 << 0x10;
                    sp48 = var_v0_4 >> 4;
                    xbuild_8004790c(0, (u16) var_a1, var_a2, var_a3);
                    var_t4 = 0;
                    if (var_s7 > 0) {
                        do {
                            temp_t0 = var_s6 >> 0x10;
                            if (var_t4 >= (arg0 - 9)) {
                                temp_t1_2 = *(void *)0x8009E888;
                                *(void *)0x8009E888 = (u32) (temp_t1_2 + 0x10);
                                temp_t1_2->unk3 = 3;
                                temp_a2 = var_s4 >> 0x10;
                                temp_t1_2->unk7 = 0x42;
                                temp_t1_2->unk4 = var_s0;
                                temp_t1_2->unk5 = var_s1;
                                temp_t1_2->unk6 = 0;
                                temp_a0 = *(void *)0x8009E78C;
                                temp_a3 = var_s3 >> 0x10;
                                temp_t1_2->unk8 = (s16) temp_t0;
                                temp_t1_2->unkA = (s16) temp_a2;
                                temp_t1_2->unkC = (s16) temp_t0;
                                temp_t1_2->unkE = (u16) temp_a3;
                                temp_t1_2->unk0 = (s32) ((temp_t1_2->unk0 & 0xFF000000) | (temp_a0->unk7C & 0xFFFFFF));
                                temp_t1_3 = *(void *)0x8009E888;
                                temp_a0->unk7C = (s32) ((temp_a0->unk7C & 0xFF000000) | (temp_t1_2 & 0xFFFFFF));
                                *(void *)0x8009E888 = (u32) (temp_t1_3 + 0x10);
                                temp_t1_3->unk3 = 3;
                                temp_t1_3->unk7 = 0x42;
                                temp_t1_3->unk4 = var_s0;
                                temp_t1_3->unk5 = var_s1;
                                temp_t1_3->unk6 = 0;
                                temp_a0_2 = *(void *)0x8009E78C;
                                temp_a1 = var_s5 >> 0x10;
                                temp_t1_3->unk8 = (s16) temp_a1;
                                temp_t1_3->unkA = (s16) temp_a2;
                                temp_t1_3->unkC = (s16) temp_a1;
                                temp_t1_3->unkE = (u16) temp_a3;
                                temp_t1_3->unk0 = (s32) ((temp_t1_3->unk0 & 0xFF000000) | (temp_a0_2->unk7C & 0xFFFFFF));
                                temp_a0_2->unk7C = (s32) ((temp_a0_2->unk7C & 0xFF000000) | (temp_t1_3 & 0xFFFFFF));
                                temp_t1_4 = *(void *)0x8009E888;
                                *(void *)0x8009E888 = (u32) (temp_t1_4 + 0x10);
                                temp_t1_4->unk3 = 3;
                                temp_t1_4->unk7 = 0x42;
                                temp_t1_4->unk4 = var_s0;
                                temp_t1_4->unk5 = var_s1;
                                temp_t1_4->unk6 = 0;
                                temp_a0_3 = *(void *)0x8009E78C;
                                temp_t1_4->unk8 = (s16) temp_t0;
                                temp_t1_4->unkA = (s16) temp_a2;
                                temp_t1_4->unkC = (s16) temp_a1;
                                temp_t1_4->unkE = (u16) temp_a2;
                                temp_t1_4->unk0 = (s32) ((temp_t1_4->unk0 & 0xFF000000) | (temp_a0_3->unk7C & 0xFFFFFF));
                                temp_t1_5 = *(void *)0x8009E888;
                                temp_a0_3->unk7C = (s32) ((temp_a0_3->unk7C & 0xFF000000) | (temp_t1_4 & 0xFFFFFF));
                                *(void *)0x8009E888 = (u32) (temp_t1_5 + 0x10);
                                temp_t1_5->unk3 = 3;
                                temp_t1_5->unk7 = 0x42;
                                temp_t1_5->unk4 = var_s0;
                                temp_t1_5->unk5 = var_s1;
                                temp_t1_5->unk6 = 0;
                                temp_a0_4 = *(void *)0x8009E78C;
                                temp_t1_5->unk8 = (s16) temp_t0;
                                temp_t1_5->unkA = (s16) temp_a3;
                                temp_t1_5->unkC = (s16) temp_a1;
                                temp_t1_5->unkE = (u16) temp_a3;
                                temp_t1_5->unk0 = (s32) ((temp_t1_5->unk0 & 0xFF000000) | (temp_a0_4->unk7C & 0xFFFFFF));
                                temp_a0_4->unk7C = (s32) ((temp_a0_4->unk7C & 0xFF000000) | (temp_t1_5 & 0xFFFFFF));
                            }
                            var_s6 += sp30;
                            var_s5 -= sp38;
                            var_t4 += 1;
                            var_s4 += sp40;
                            var_s3 -= sp48;
                        } while (var_t4 < var_s7);
                    }
                }
                xbuild_8004790c(1);
                if (*(void *)0x8009E8D0 < 3) {
                    if ((arg1 != NULL) && (arg1->unk4 != 0) && (arg1->unk48 > 0)) {
                        var_s1 += 0x40;
                        var_s0 += 0xC;
                    }
                    temp_a1_2 = *(void *)0x8009E888;
                    *(void *)0x8009E888 = (u32) (temp_a1_2 + 0x14);
                    temp_a1_2->unk3 = 4;
                    temp_a1_2->unk7 = 0x66;
                    temp_a1_2->unk4 = var_s0;
                    temp_a1_2->unk5 = var_s1;
                    temp_a1_2->unk6 = 0;
                    temp_a1_2->unk8 = (s16) (((u16) sp20 - ((u16) *(u16 *)0x8010526E >> 1)) + 1);
                    temp_a1_2->unkA = (s16) ((u16) sp22 - ((u16) *(u16 *)0x80105270 >> 1));
                    temp_a1_2->unk10 = (u16) *(u16 *)0x8010526E;
                    temp_a1_2->unk12 = (u16) *(void *)0x80105270;
                    temp_a1_2->unkC = (s8) *(u16 *)0x8010526A;
                    temp_a1_2->unkD = (s8) *(u16 *)0x8010526C;
                    temp_v1 = *(void *)0x8009E78C;
                    temp_a1_2->unkE = (u16) *(u16 *)0x80105266;
                    temp_s0 = *(void *)0x8009E888;
                    temp_a1_2->unk0 = (s32) ((temp_a1_2->unk0 & 0xFF000000) | (temp_v1->unk7C & 0xFFFFFF));
                    temp_v1->unk7C = (s32) ((temp_v1->unk7C & 0xFF000000) | (temp_a1_2 & 0xFFFFFF));
                    *(void *)0x8009E888 = (u32) (temp_s0 + 0xC);
                    SetDrawMode(temp_s0, 0, 1, (*(u16 *)0x80105268 & 0xFF9F) | 0x20, 0);
                    temp_a0_5 = *(void *)0x8009E78C;
                    temp_s0->unk0 = (s32) ((temp_s0->unk0 & 0xFF000000) | (temp_a0_5->unk7C & 0xFFFFFF));
                    temp_a0_5->unk7C = (s32) ((temp_a0_5->unk7C & 0xFF000000) | (temp_s0 & 0xFFFFFF));
                }
            }
        }
    }
}
