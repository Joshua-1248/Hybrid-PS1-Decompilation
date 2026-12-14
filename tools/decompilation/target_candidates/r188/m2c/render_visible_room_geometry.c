/* Unverified M2C draft; not matching C. */
? SetDrawMode(u32, ?, ?, ?, s32);                   /* extern */
? func_8006E8AC(s16 *, ? *);                        /* extern */
s16 room_compute_render_light(s16, void *);         /* extern */
? room_emit_subdivided_flat_quad(?, ?, void *, s32 *); /* extern */
? room_emit_subdivided_textured_quad(void *, ?, ?, u32); /* extern */
? xbuild_8002f748(?, s32, void *);                  /* extern */

void render_visible_room_geometry(void) {
    s16 sp18;
    s16 sp1A;
    s16 sp1C;
    ? sp20;
    s32 sp40;
    s32 sp48;
    s16 *sp50;
    s8 *sp58;
    s16 temp_a0;
    s16 temp_a0_11;
    s16 temp_a0_13;
    s16 temp_a0_16;
    s16 temp_a0_18;
    s16 temp_t1_2;
    s16 temp_t2;
    s16 temp_v1_13;
    s16 temp_v1_16;
    s16 temp_v1_19;
    s16 temp_v1_22;
    s16 temp_v1_26;
    s16 temp_v1_2;
    s16 temp_v1_6;
    s16 var_v0;
    s16 var_v0_4;
    s16 var_v1_2;
    s16 var_v1_5;
    s16 var_v1_6;
    s16 var_v1_8;
    s16 var_v1_9;
    s32 *var_a3;
    s32 *var_s1_5;
    s32 *var_s3_2;
    s32 *var_s4;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_8;
    s32 temp_a1;
    s32 temp_a1_11;
    s32 temp_a1_2;
    s32 temp_a1_4;
    s32 temp_a1_9;
    s32 temp_a2_4;
    s32 temp_t1;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_17;
    s32 temp_v0_20;
    s32 temp_v0_21;
    s32 temp_v0_22;
    s32 temp_v0_23;
    s32 temp_v0_28;
    s32 temp_v0_29;
    s32 temp_v0_2;
    s32 temp_v0_32;
    s32 temp_v0_37;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v1_21;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0_4;
    s32 var_a2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_6;
    s32 var_t0;
    s32 var_t2;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v1_4;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_v0;
    s8 var_v1_3;
    s8 var_v1_7;
    u16 temp_a0_14;
    u16 temp_a0_7;
    u16 temp_a0_9;
    u16 temp_a1_6;
    u16 temp_v0_27;
    u16 temp_v0_36;
    u16 temp_v0_7;
    u16 temp_v0_8;
    u16 temp_v1_15;
    u16 temp_v1_17;
    u16 temp_v1_18;
    u16 temp_v1_23;
    u16 temp_v1_24;
    u16 temp_v1_7;
    u16 var_a0;
    u32 temp_a0_10;
    u32 temp_a0_12;
    u32 temp_a0_15;
    u32 temp_a0_17;
    u32 temp_a0_6;
    u32 temp_a1_10;
    u32 temp_a1_12;
    u32 temp_a1_3;
    u32 temp_a1_5;
    u32 temp_a1_7;
    u32 temp_a1_8;
    u32 temp_a2_2;
    u32 temp_a2_3;
    u32 temp_a2_5;
    u32 temp_a2_6;
    u32 temp_a2_7;
    u32 temp_a2_8;
    u32 temp_a3_2;
    u32 temp_s0;
    u32 temp_t0;
    u32 temp_v0_18;
    u32 temp_v0_19;
    u32 temp_v0_24;
    u32 temp_v0_25;
    u32 temp_v0_26;
    u32 temp_v0_30;
    u32 temp_v0_31;
    u32 temp_v0_33;
    u32 temp_v0_34;
    u32 temp_v0_35;
    u32 temp_v0_38;
    u32 temp_v0_39;
    u32 temp_v0_9;
    u32 temp_v1_10;
    u32 temp_v1_11;
    u32 temp_v1_12;
    u32 temp_v1_5;
    u8 temp_v1;
    u8 temp_v1_25;
    void *temp_a0_19;
    void *temp_a2;
    void *temp_a3;
    void *temp_s2;
    void *temp_v0_5;
    void *temp_v1_14;
    void *temp_v1_20;
    void *temp_v1_8;
    void *temp_v1_9;
    void *var_a0_2;
    void *var_a0_3;
    void *var_a1;
    void *var_a1_2;
    void *var_a1_3;
    void *var_a2_2;
    void *var_a2_3;
    void *var_s3;
    void *var_t4;
    void *var_v1;

    sp48 = 0;
    saved_reg_gp->unk1728 = 0;
    saved_reg_gp->unk181C = 0;
    if ((*(s32 *)0x80156D9C != 0) && ((*(s32 *)0x80156DA4 >= 0x1E1) || (*(s32 *)0x8009E980 & 0x10))) {
        sp48 = 0x20;
    }
    sp58 = (s8 *)0x80151348;
    sp50 = (s16 *)0x801010C8;
    var_a0 = (u16) *(s16 *)0x801010C8;
    if (*(s16 *)0x801010C8 >= 0) {
loop_6:
        if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
            M2C_ERROR(/* unknown instruction: ctc2 $t4, $0 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t5, $1 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t4, $2 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t5, $3 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t6, $4 */);
            temp_s2 = ((s16) var_a0 * 0x68) + 0x801575A0;
            sp50 += 2;
            if (temp_s2->unk46 & 0x1000) {
                var_v0 = room_compute_render_light((s16) var_a0, temp_s2);
            } else {
                var_v0 = (s16) temp_s2->unk38;
            }
            saved_reg_gp->unk16F4 = var_v0;
            temp_v0 = temp_s2->unk2F;
            if (temp_v0 != 0) {
                temp_v1 = temp_s2->unk2E;
                temp_s2->unk2F = (s8) (temp_v0 - 1);
                var_a0_2 = temp_s2 + 0x3C;
                if (saved_reg_gp->unk16F4 < (s32) temp_v1) {
                    saved_reg_gp->unk16F4 = (s16) temp_v1;
                    var_a0_2 = (void *)0x8009D0DC;
                }
            } else {
                var_a0_2 = temp_s2 + 0x3C;
                temp_s2->unk2E = (u8) (u16) saved_reg_gp->unk16F4;
            }
            temp_v1_2 = (u16) saved_reg_gp->unk16F4 + sp48;
            saved_reg_gp->unk16F4 = temp_v1_2;
            saved_reg_gp->unk17F8 = (s8) ((s32) (temp_v1_2 * var_a0_2->unk0) >> 8);
            *(s8 *)0x8009E84D = (s8) ((s32) (temp_v1_2 * var_a0_2->unk1) >> 8);
            temp_v0_2 = (s32) (temp_v1_2 * var_a0_2->unk2) >> 8;
            *(s8 *)0x8009E84E = (s8) temp_v0_2;
            if ((u32) (temp_v0_2 & 0xFF) < 0x18U) {
                *(void *)0x8009E84E = 0x10;
            }
            if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                var_t4 = NULL;
                if (*sp58 == 0) {
                    var_v1 = temp_s2->unk64;
                    var_t2 = 0;
                    if (var_v1 != NULL) {
                        var_a0_3 = (void *)0x800A05C0;
loop_21:
                        temp_v0_3 = var_v1->unk14 - *(s16 *)0x8009E8C4;
                        temp_v0_4 = var_v1->unk16 - *(s16 *)0x8009E8CA;
                        var_t2 += 1;
                        var_a0_3->unk0 = var_v1;
                        var_a0_3->unk4 = (s32) ((temp_v0_3 * temp_v0_3) + (temp_v0_4 * temp_v0_4));
                        var_a0_3 += 8;
                        if (var_t2 != 0x80) {
                            var_v1 = var_v1->unk0;
                            if (var_v1 == NULL) {
                                goto block_23;
                            }
                            goto loop_21;
                        }
                        var_t4 = var_v1->unk0;
                        var_s1 = var_t2 - 1;
                    } else {
block_23:
                        var_s1 = var_t2 - 1;
                    }
                    var_a0_4 = -1;
                    if (var_s1 >= 0) {
                        do {
                            var_t0 = 0;
                            if (var_s1 > 0) {
                                var_a2 = 0 * 8;
                                do {
                                    temp_a3 = var_a2 + 0x800A05C0;
                                    temp_t1 = var_t0 + 1;
                                    if (((temp_t1 * 8) + 0x800A05C0)->unk4 < temp_a3->unk4) {
                                        saved_reg_gp->unk1544 = (s32) *(0x800A05C0 + var_a2);
                                        saved_reg_gp->unk1548 = (s32) temp_a3->unk4;
                                        temp_v0_5 = var_a2 + 0x800A05C8;
                                        *(0x800A05C0 + var_a2) = (s32) *(0x800A05C8 + var_a2);
                                        temp_a3->unk4 = (s32) temp_v0_5->unk4;
                                        *(0x800A05C8 + var_a2) = (s32) saved_reg_gp->unk1544;
                                        temp_v0_5->unk4 = (s32) saved_reg_gp->unk1548;
                                        var_a0_4 = var_t0;
                                    }
                                    var_t0 = temp_t1;
                                    var_a2 = var_t0 * 8;
                                } while (temp_t1 < var_s1);
                            }
                            var_s1 = var_a0_4;
                            var_a0_4 = -1;
                        } while (var_s1 >= 0);
                    }
                    xbuild_8002f748(0x800A05C0, var_t2, var_t4);
                }
                *(s32 *)0x1F800140 = ((*(s16 *)0x8009E824 * 4) + 0x80090000)->unk-5C3C;
                *(s32 *)0x1F800134 = (s32) temp_s2->unk39;
                sp1A = 0;
                sp1C = 0;
                sp18 = (s16) *(s32 *)0x8009E7B8;
                *(s32 *)0x1F800138 = (s32) temp_s2->unk3A;
                var_s1_2 = 0;
                func_8006E8AC(&sp18, &sp20);
                var_a2_2 = (void *)0x1F8000B4;
                var_a1 = (void *)0x1F800094;
                temp_a0 = *(s16 *)0x8009E8C6;
                temp_v1_3 = temp_s2->unk20 - temp_a0;
                temp_v0_6 = temp_s2->unk22 - temp_a0;
                saved_reg_gp->unk1550 = temp_v1_3;
                saved_reg_gp->unk1554 = temp_v0_6;
                do {
                    var_a1->unk2 = (s16) temp_v1_3;
                    var_a2_2->unk2 = (s16) temp_v0_6;
                    var_a2_2 += 8;
                    var_s1_2 += 1;
                    var_a1 += 8;
                } while (var_s1_2 < 4);
                M2C_ERROR(/* unknown instruction: ctc2 $t4, $0 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t5, $1 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t4, $2 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t5, $3 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t6, $4 */);
                var_s1_3 = 0;
                var_a3 = (s32 *)0x1F8000F4;
                var_a2_3 = (void *)0x1F800000;
                var_a1_2 = temp_s2;
                do {
                    (void *)0x1F80008C->unk0 = (u16) (var_a1_2->unk0 - (u16) *(void *)0x8009E8C4);
                    *(s16 *)0x1F80008E = 0;
                    temp_v1_4 = var_s1_3 * 8;
                    *(u16 *)0x1F800090 = var_a1_2->unk4 - (u16) *(void *)0x8009E8CA;
                    M2C_ERROR(/* unknown instruction: lwc2 $0, ($t0) */);
                    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($t0) */);
                    (void *)0x1F80008C->unk0 = (u16) M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
                    (void *)0x1F80008C->unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
                    (void *)0x1F80008C->unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
                    var_a1_2 += 8;
                    temp_v0_7 = (void *)0x1F80008C->unk0;
                    *(0x1F8000B4 + temp_v1_4) = temp_v0_7;
                    *(0x1F800094 + temp_v1_4) = temp_v0_7;
                    var_a2_3->unk0 = (s32) (temp_v0_7 << 0x10);
                    temp_v0_8 = *(void *)0x1F800090;
                    var_s1_3 += 1;
                    (temp_v1_4 + 0x1F8000B4)->unk4 = temp_v0_8;
                    (temp_v1_4 + 0x1F800094)->unk4 = temp_v0_8;
                    var_a2_3->unk4 = (s32) (temp_v0_8 << 0x10);
                    var_a2_3 += 8;
                    *var_a3 = (void *)0x1F80008C->unk0 | ((s16) *(void *)0x1F800090 << 0x10);
                    var_a3 += 4;
                } while (var_s1_3 < 4);
                M2C_ERROR(/* unknown instruction: ctc2 $t4, $0 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t5, $1 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t4, $2 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t5, $3 */);
                M2C_ERROR(/* unknown instruction: ctc2 $t6, $4 */);
                var_s1_4 = 1;
                var_a1_3 = (void *)0x1F80009C;
                temp_v1_5 = ((u32) temp_s2->unk40 >> 0xC) & 0xFF;
                temp_v0_9 = ((u32) temp_s2->unk40 >> 8) & 0xF;
                *(u32 *)0x1F800130 = temp_v0_9;
                *(u32 *)0x1F80012C = temp_v1_5;
                *(void *)0x1F80012C = (u32) (temp_v1_5 & ((temp_v0_9 * 0x10) | 0xF));
                saved_reg_gp->unk154C = (s32) ((var_s1_3 * 8) + 0x1F800094)->unk4;
                do {
                    temp_v1_6 = var_a1_3->unk4;
                    if (temp_v1_6 < saved_reg_gp->unk154C) {
                        saved_reg_gp->unk154C = (s32) temp_v1_6;
                    }
                    var_s1_4 += 1;
                    var_a1_3 += 8;
                } while (var_s1_4 < 4);
                if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                    if (*sp58 != 0) {
                        if (saved_reg_gp->unk1550 >= 0) {
                            room_emit_subdivided_flat_quad(0x1F800094, 0, var_a2_3, var_a3);
                        }
                        if ((saved_reg_gp->unk1554 <= 0) && (temp_s2->unk25 != *(void *)0x1F800140)) {
                            room_emit_subdivided_flat_quad(0x1F8000B4, 0);
                        }
                        if (*(void *)0x1F80012C != 0) {
                            var_s3 = temp_s2;
                            var_s1_5 = (s32 *)0x8008A3F4;
                            do {
                                if (*(void *)0x1F80012C & 0x11) {
                                    M2C_ERROR(/* unknown instruction: mtc2 $v0, $12 */);
                                    M2C_ERROR(/* unknown instruction: mtc2 $t7, $14 */);
                                    M2C_ERROR(/* unknown instruction: mtc2 $v1, $13 */);
                                    M2C_ERROR(/* unknown instruction: swc2 $24, ($s7) */);
                                    if (sp40 < 0) {
                                        if (*(void *)0x1F80012C & 1) {
                                            (void *)0x1F8000D4->unk3 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk7 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unkB = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unkF = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            if (*(void *)0x1F800130 & 1) {
                                                temp_v1_7 = var_s3->unk2 - (u16) *(void *)0x8009E8C6;
                                                (void *)0x1F8000D4->unkA = temp_v1_7;
                                                (void *)0x1F8000D4->unk2 = temp_v1_7;
                                            }
                                            (void *)0x1F8000D4->unk13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            temp_a2 = M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk1F = (unaligned s32) temp_a2;
                                            room_emit_subdivided_flat_quad(0x1F8000D4, 0, temp_a2);
                                        }
                                        if (*(void *)0x1F80012C & 0x10) {
                                            (void *)0x1F8000D4->unk3 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk7 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unkB = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unkF = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            (void *)0x1F8000D4->unk1F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            temp_v0_10 = var_s3->unk6 - *(void *)0x8009E8C6;
                                            saved_reg_gp->unk1558 = temp_v0_10;
                                            (void *)0x1F8000D4->unk12 = (u16) temp_v0_10;
                                            (void *)0x1F8000D4->unk1A = (u16) temp_v0_10;
                                            room_emit_subdivided_flat_quad(0x1F8000D4, 0);
                                        }
                                    }
                                }
                                var_s3 += 8;
                                var_s1_5 += 4;
                                *(void *)0x1F80012C = (u32) ((u32) *(void *)0x1F80012C >> 1);
                                *(void *)0x1F800130 = (u32) ((u32) *(void *)0x1F800130 >> 1);
                            } while ((s32) var_s1_5 < 0x8008A404);
                        } else {
                            goto block_163;
                        }
                        goto block_164;
                    }
                    temp_a0_2 = temp_s2->unk24;
                    if (temp_a0_2 < 0) {
                        var_v0_2 = (*(0x80101038 - (temp_a0_2 * 2)) * 0x14) + 0x80101D90;
                    } else {
                        var_v0_2 = (temp_a0_2 * 0x14) + 0x80101D90;
                    }
                    *(s32 *)0x8009E5B8 = var_v0_2;
                    temp_v1_8 = saved_reg_gp->unk1564;
                    *(u16 *)0x1F800110 = temp_v1_8->unk8;
                    *(u16 *)0x1F800112 = temp_v1_8->unk6;
                    *(s8 *)0x1F80010C = (s8) temp_v1_8->unkA;
                    *(s8 *)0x1F80010E = 0x3F;
                    *(s8 *)0x1F80010F = 0x3F;
                    *(s8 *)0x1F80010D = (s8) temp_v1_8->unkC;
                    temp_a0_3 = temp_s2->unk25;
                    if (temp_a0_3 < 0) {
                        var_v0_3 = (*(0x80101038 - (temp_a0_3 * 2)) * 0x14) + 0x80101D90;
                    } else {
                        var_v0_3 = (temp_a0_3 * 0x14) + 0x80101D90;
                    }
                    *(void *)0x8009E5B8 = var_v0_3;
                    temp_v1_9 = saved_reg_gp->unk1564;
                    *(u16 *)0x1F800118 = temp_v1_9->unk8;
                    *(u16 *)0x1F80011A = temp_v1_9->unk6;
                    *(s8 *)0x1F800114 = (s8) temp_v1_9->unkA;
                    *(u32 *)0x1F800028 = *(u32 *)0x1F800000;
                    *(u32 *)0x1F80002C = *(u32 *)0x1F800004;
                    *(s8 *)0x1F800116 = 0x3F;
                    *(s8 *)0x1F800117 = 0x3F;
                    temp_v0_11 = *(s32 *)0x1F800010 - *(void *)0x1F800028;
                    *(s8 *)0x1F800115 = (s8) temp_v1_9->unkC;
                    *(s32 *)0x1F800040 = temp_v0_11;
                    if (temp_v0_11 > 0) {
                        *(void *)0x1F800040 = (s32) (temp_v0_11 - 1 + *(void *)0x1F800138);
                    }
                    temp_a1 = *(void *)0x1F800138;
                    temp_v0_12 = *(s32 *)0x1F800014 - *(void *)0x1F80002C;
                    *(s32 *)0x1F800044 = temp_v0_12;
                    *(void *)0x1F800040 = (s32) ((s32) *(void *)0x1F800040 / temp_a1);
                    if (temp_v0_12 > 0) {
                        *(void *)0x1F800044 = (s32) (temp_v0_12 - 1 + temp_a1);
                    }
                    *(u32 *)0x1F800038 = *(u32 *)0x1F800008;
                    *(u32 *)0x1F80003C = *(u32 *)0x1F80000C;
                    temp_v0_13 = *(s32 *)0x1F800018 - *(void *)0x1F800038;
                    *(s32 *)0x1F800048 = temp_v0_13;
                    *(void *)0x1F800044 = (s32) ((s32) *(void *)0x1F800044 / temp_a1);
                    if (temp_v0_13 > 0) {
                        *(void *)0x1F800048 = (s32) (temp_v0_13 - 1 + *(void *)0x1F800138);
                    }
                    temp_a1_2 = *(void *)0x1F800138;
                    temp_v0_14 = *(s32 *)0x1F80001C - *(void *)0x1F80003C;
                    *(s32 *)0x1F80004C = temp_v0_14;
                    *(void *)0x1F800048 = (s32) ((s32) *(void *)0x1F800048 / temp_a1_2);
                    if (temp_v0_14 > 0) {
                        *(void *)0x1F80004C = (s32) (temp_v0_14 - 1 + temp_a1_2);
                    }
                    *(u32 *)0x1F800124 = 0;
                    *(void *)0x1F80004C = (s32) ((s32) *(void *)0x1F80004C / temp_a1_2);
                    if (temp_a1_2 != 0) {
loop_76:
                        *(u32 *)0x1F800020 = *(void *)0x1F800028;
                        *(u32 *)0x1F800024 = *(void *)0x1F80002C;
                        *(u32 *)0x1F800030 = *(void *)0x1F800038;
                        *(u32 *)0x1F800034 = *(void *)0x1F80003C;
                        temp_a1_3 = *(void *)0x1F800030;
                        temp_a2_2 = *(void *)0x1F800034;
                        *(void *)0x1F800028 = (u32) (*(void *)0x1F800028 + *(void *)0x1F800040);
                        *(void *)0x1F800038 = (u32) (temp_a1_3 + *(void *)0x1F800048);
                        *(void *)0x1F80002C = (u32) (*(void *)0x1F80002C + *(void *)0x1F800044);
                        *(void *)0x1F80003C = (u32) (temp_a2_2 + *(void *)0x1F80004C);
                        temp_v0_15 = temp_a1_3 - *(void *)0x1F800020;
                        *(s32 *)0x1F800070 = temp_v0_15;
                        if (temp_v0_15 > 0) {
                            *(void *)0x1F800070 = (s32) (temp_v0_15 - 1 + *(void *)0x1F800134);
                        }
                        temp_a0_4 = *(void *)0x1F800134;
                        temp_v0_16 = temp_a2_2 - *(void *)0x1F800024;
                        *(s32 *)0x1F800074 = temp_v0_16;
                        *(void *)0x1F800070 = (s32) ((s32) *(void *)0x1F800070 / temp_a0_4);
                        if (temp_v0_16 > 0) {
                            *(void *)0x1F800074 = (s32) (temp_v0_16 - 1 + temp_a0_4);
                        }
                        *(u32 *)0x1F800058 = *(void *)0x1F800020;
                        *(u32 *)0x1F80005C = *(void *)0x1F800024;
                        temp_a0_5 = *(void *)0x1F800038 - *(void *)0x1F800028;
                        *(s32 *)0x1F800078 = temp_a0_5;
                        *(void *)0x1F800074 = (s32) ((s32) *(void *)0x1F800074 / temp_a0_4);
                        if (temp_a0_5 > 0) {
                            *(void *)0x1F800078 = (s32) (temp_a0_5 - 1 + *(void *)0x1F800134);
                        }
                        temp_a1_4 = *(void *)0x1F800134;
                        temp_v0_17 = *(void *)0x1F80003C - *(void *)0x1F80002C;
                        *(s32 *)0x1F80007C = temp_v0_17;
                        *(void *)0x1F800078 = (s32) ((s32) *(void *)0x1F800078 / temp_a1_4);
                        if (temp_v0_17 > 0) {
                            *(void *)0x1F80007C = (s32) (temp_v0_17 - 1 + temp_a1_4);
                        }
                        *(u32 *)0x1F800068 = *(void *)0x1F800028;
                        *(u32 *)0x1F80006C = *(void *)0x1F80002C;
                        *(void *)0x1F80007C = (s32) ((s32) *(void *)0x1F80007C / temp_a1_4);
                        if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                            *(u32 *)0x1F800120 = 0;
                            if (*(void *)0x1F800134 != 0) {
                                do {
                                    *(u32 *)0x1F800050 = *(void *)0x1F800058;
                                    *(u32 *)0x1F800054 = *(void *)0x1F80005C;
                                    *(u32 *)0x1F800060 = *(void *)0x1F800068;
                                    *(u32 *)0x1F800064 = *(void *)0x1F80006C;
                                    temp_a1_5 = *(void *)0x1F800058 + *(void *)0x1F800070;
                                    temp_t2 = *(s16 *)0x1F800052;
                                    temp_a0_6 = *(void *)0x1F80005C + *(void *)0x1F800074;
                                    temp_a3_2 = temp_a1_5 >> 0x10;
                                    *(void *)0x1F800058 = temp_a1_5;
                                    temp_v1_10 = *(void *)0x1F800068 + *(void *)0x1F800078;
                                    temp_t0 = temp_v1_10 >> 0x10;
                                    *(void *)0x1F800068 = temp_v1_10;
                                    temp_a2_3 = temp_a0_6 >> 0x10;
                                    *(void *)0x1F80005C = temp_a0_6;
                                    temp_v1_11 = *(void *)0x1F80006C + *(void *)0x1F80007C;
                                    *(void *)0x1F80006C = temp_v1_11;
                                    (void *)0x1F800094->unk0 = temp_t2;
                                    (void *)0x1F8000B4->unk0 = temp_t2;
                                    temp_t1_2 = *(s16 *)0x1F800056;
                                    temp_a0_7 = *(u16 *)0x1F800062;
                                    temp_a1_6 = *(u16 *)0x1F800066;
                                    (void *)0x1F800094->unk4 = temp_t1_2;
                                    (void *)0x1F8000B4->unk4 = temp_t1_2;
                                    (void *)0x1F800094->unk8 = (s16) temp_a3_2;
                                    (void *)0x1F8000B4->unk8 = (s16) temp_a3_2;
                                    (void *)0x1F800094->unkC = (s16) temp_a2_3;
                                    (void *)0x1F8000B4->unkC = (s16) temp_a2_3;
                                    (void *)0x1F800094->unk10 = temp_a0_7;
                                    (void *)0x1F8000B4->unk10 = temp_a0_7;
                                    (void *)0x1F800094->unk14 = temp_a1_6;
                                    (void *)0x1F8000B4->unk14 = temp_a1_6;
                                    (void *)0x1F800094->unk18 = (s16) temp_t0;
                                    (void *)0x1F8000B4->unk18 = (s16) temp_t0;
                                    temp_v1_12 = temp_v1_11 >> 0x10;
                                    (void *)0x1F800094->unk1C = (s16) temp_v1_12;
                                    (void *)0x1F8000B4->unk1C = (s16) temp_v1_12;
                                    if (saved_reg_gp->unk1550 >= 0) {
                                        if (temp_t1_2 > 0) {
                                            var_v1_2 = temp_t2;
                                            if (temp_t2 < 0) {
                                                var_v1_2 = 0 - var_v1_2;
                                            }
                                            if (var_v1_2 < (temp_t1_2 + 0x2D0)) {
                                                goto block_91;
                                            }
                                        } else {
block_91:
                                            *(? *)0x8009E973 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            room_emit_subdivided_textured_quad((void *)0x1F800094, 0, 0x1F80010C, temp_a3_2);
                                        }
                                    }
                                    if (temp_s2->unk25 != *(void *)0x1F800140) {
                                        temp_v1_13 = (void *)0x1F8000B8->unk0;
                                        if (temp_v1_13 > 0) {
                                            var_v0_4 = (void *)0x1F8000B8->unk-4;
                                            if (var_v0_4 < 0) {
                                                var_v0_4 = 0 - var_v0_4;
                                            }
                                            if (var_v0_4 < (temp_v1_13 + 0x2D0)) {
                                                goto block_97;
                                            }
                                        } else {
block_97:
                                            *(void *)0x8009E973 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                                            room_emit_subdivided_textured_quad((void *)0x1F8000B8 - 4, 0, 0x1F800114);
                                        }
                                    }
                                    temp_v0_18 = *(void *)0x1F800120 + 1;
                                    *(void *)0x1F800120 = temp_v0_18;
                                } while (temp_v0_18 < (u32) *(void *)0x1F800134);
                            }
                            temp_v0_19 = *(void *)0x1F800124 + 1;
                            *(void *)0x1F800124 = temp_v0_19;
                            if (temp_v0_19 >= (u32) *(void *)0x1F800138) {
                                goto block_100;
                            }
                            goto loop_76;
                        }
                    } else {
block_100:
                        if (*(void *)0x1F80012C != 0) {
                            var_s1_6 = 0;
                            var_s3_2 = (s32 *)0x8008A3F0;
                            var_s4 = (s32 *)0x8008A3F4;
loop_102:
                            if ((*(void *)0x1F80012C & 0x11) && (M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $t7, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($a0) */), (sp40 < 0))) {
                                if (var_s1_6 & 1) {
                                    var_v0_5 = *(void *)0x1F800138;
                                } else {
                                    var_v0_5 = *(void *)0x1F800134;
                                }
                                *(s32 *)0x1F800108 = var_v0_5;
                                temp_v0_20 = *(0x1F800000 + (*var_s4 * 8)) - *(0x1F800000 + (*var_s3_2 * 8));
                                *(void *)0x1F800040 = temp_v0_20;
                                if (temp_v0_20 > 0) {
                                    *(void *)0x1F800040 = (s32) (temp_v0_20 - 1 + *(void *)0x1F800108);
                                }
                                temp_a0_8 = *(void *)0x1F800108;
                                *(void *)0x1F800040 = (s32) ((s32) *(void *)0x1F800040 / temp_a0_8);
                                temp_v0_21 = ((*var_s4 * 8) + 0x1F800000)->unk4 - ((*var_s3_2 * 8) + 0x1F800000)->unk4;
                                *(void *)0x1F800044 = temp_v0_21;
                                if (temp_v0_21 > 0) {
                                    *(void *)0x1F800044 = (s32) (temp_v0_21 - 1 + temp_a0_8);
                                }
                                *(void *)0x1F800044 = (s32) ((s32) *(void *)0x1F800044 / temp_a0_8);
                                temp_v0_22 = *var_s3_2 * 8;
                                *(void *)0x1F800030 = (u32) *(0x1F800000 + temp_v0_22);
                                *(void *)0x1F800034 = (u32) (temp_v0_22 + 0x1F800000)->unk4;
                                if (*(void *)0x1F80012C & 1) {
                                    var_v1_3 = (temp_s2 + var_s1_6)->unk26;
                                    var_v0_6 = var_v1_3 * 4;
                                    if (var_v1_3 < 0) {
                                        var_v1_3 = (s8) *(0x80101038 - (var_v1_3 * 2));
                                        var_v0_6 = var_v1_3 * 4;
                                    }
                                    *(void *)0x8009E5B8 = (s32) (((var_v0_6 + var_v1_3) * 4) + 0x80101D90);
                                    temp_v1_14 = saved_reg_gp->unk1564;
                                    saved_reg_gp->unk191C = (u16) temp_v1_14->unk8;
                                    *(u16 *)0x8009E972 = temp_v1_14->unk6;
                                    *(s8 *)0x1F80011C = (s8) temp_v1_14->unkA;
                                    *(s8 *)0x1F80011E = 0x3F;
                                    *(s8 *)0x1F80011F = 0x3F;
                                    *(u8 *)0x1F80011D = (u8) temp_v1_14->unkC;
                                    if (*(void *)0x1F800130 & 1) {
                                        var_v1_4 = (temp_s2 + (var_s1_6 * 8))->unk2 - *(void *)0x8009E8C6;
                                    } else {
                                        var_v1_4 = saved_reg_gp->unk1554;
                                    }
                                    saved_reg_gp->unk155C = (s32) (saved_reg_gp->unk1550 - var_v1_4);
                                    temp_v0_23 = saved_reg_gp->unk155C;
                                    temp_v1_15 = saved_reg_gp->unk1550 - temp_v0_23;
                                    temp_a0_9 = temp_v1_15 + 0x100;
                                    temp_a2_4 = temp_v0_23 >> 8;
                                    saved_reg_gp->unk1560 = (s32) (temp_v0_23 & 0xFF);
                                    *(s32 *)0x1F800104 = temp_a2_4;
                                    (void *)0x1F8000D4->unkA = temp_v1_15;
                                    (void *)0x1F8000D4->unk2 = temp_v1_15;
                                    (void *)0x1F8000D4->unk1A = temp_a0_9;
                                    (void *)0x1F8000D4->unk12 = temp_a0_9;
                                    if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                                        *(u32 *)0x1F800128 = 0;
                                        if (temp_a2_4 != 0) {
                                            do {
                                                *(void *)0x1F800028 = (u32) *(void *)0x1F800030;
                                                *(void *)0x1F80002C = (u32) *(void *)0x1F800034;
                                                *(void *)0x1F800120 = 0U;
                                                if (*(void *)0x1F800108 != 0) {
                                                    do {
                                                        *(void *)0x1F800020 = (u32) *(void *)0x1F800028;
                                                        *(void *)0x1F800024 = (u32) *(void *)0x1F80002C;
                                                        temp_a0_10 = *(void *)0x1F800028 + *(void *)0x1F800040;
                                                        temp_a1_7 = temp_a0_10 >> 0x10;
                                                        *(void *)0x1F800028 = temp_a0_10;
                                                        temp_a0_11 = *(s16 *)0x1F800022;
                                                        temp_v0_26 = *(void *)0x1F80002C + *(void *)0x1F800044;
                                                        temp_v1_16 = *(s16 *)0x1F800026;
                                                        temp_a2_5 = temp_v0_26 >> 0x10;
                                                        *(void *)0x1F80002C = temp_v0_26;
                                                        (void *)0x1F8000D4->unk0 = temp_a0_11;
                                                        (void *)0x1F8000D4->unk10 = temp_a0_11;
                                                        (void *)0x1F8000D4->unk8 = (s16) temp_a1_7;
                                                        (void *)0x1F8000D4->unk18 = (s16) temp_a1_7;
                                                        (void *)0x1F8000D4->unkC = (s16) temp_a2_5;
                                                        (void *)0x1F8000D4->unk1C = (s16) temp_a2_5;
                                                        (void *)0x1F8000D4->unk4 = temp_v1_16;
                                                        (void *)0x1F8000D4->unk14 = temp_v1_16;
                                                        if (temp_v1_16 > 0) {
                                                            var_v1_5 = temp_a0_11;
                                                            if (temp_a0_11 < 0) {
                                                                var_v1_5 = 0 - var_v1_5;
                                                            }
                                                            if (var_v1_5 < (temp_v1_16 + 0x2D0)) {
                                                                goto block_124;
                                                            }
                                                        } else {
block_124:
                                                            room_emit_subdivided_textured_quad((void *)0x1F8000D4, 0, 0x1F80011C);
                                                        }
                                                        temp_v0_25 = *(void *)0x1F800120 + 1;
                                                        *(void *)0x1F800120 = temp_v0_25;
                                                    } while (temp_v0_25 < (u32) *(void *)0x1F800108);
                                                }
                                                temp_v0_27 = (void *)0x1F8000D4->unkA + 0x100;
                                                (void *)0x1F8000D4->unkA = temp_v0_27;
                                                (void *)0x1F8000D4->unk2 = temp_v0_27;
                                                temp_v1_17 = (void *)0x1F8000D4->unk1A + 0x100;
                                                (void *)0x1F8000D4->unk1A = temp_v1_17;
                                                (void *)0x1F8000D4->unk12 = temp_v1_17;
                                                temp_v0_24 = *(void *)0x1F800128 + 1;
                                                *(void *)0x1F800128 = temp_v0_24;
                                            } while (temp_v0_24 < (u32) *(void *)0x1F800104);
                                        }
                                        if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                                            temp_v0_28 = saved_reg_gp->unk1560;
                                            temp_v0_29 = temp_v0_28 >> 2;
                                            if (temp_v0_28 != 0) {
                                                temp_v1_18 = (u16) saved_reg_gp->unk1550;
                                                *(void *)0x1F80011F = (s8) temp_v0_29;
                                                (void *)0x1F8000D4->unk1A = temp_v1_18;
                                                (void *)0x1F8000D4->unk12 = temp_v1_18;
                                                if (!(temp_v0_29 & 0xFF)) {
                                                    *(void *)0x1F80011F = 1;
                                                }
                                                *(void *)0x1F800028 = (u32) *(void *)0x1F800030;
                                                *(void *)0x1F80002C = (u32) *(void *)0x1F800034;
                                                *(void *)0x1F800120 = 0U;
                                                if (*(void *)0x1F800108 != 0) {
                                                    do {
                                                        *(void *)0x1F800020 = (u32) *(void *)0x1F800028;
                                                        *(void *)0x1F800024 = (u32) *(void *)0x1F80002C;
                                                        temp_a0_12 = *(void *)0x1F800028 + *(void *)0x1F800040;
                                                        temp_a1_8 = temp_a0_12 >> 0x10;
                                                        *(void *)0x1F800028 = temp_a0_12;
                                                        temp_a0_13 = *(void *)0x1F800022;
                                                        temp_v0_31 = *(void *)0x1F80002C + *(void *)0x1F800044;
                                                        temp_v1_19 = *(void *)0x1F800026;
                                                        temp_a2_6 = temp_v0_31 >> 0x10;
                                                        *(void *)0x1F80002C = temp_v0_31;
                                                        (void *)0x1F8000D4->unk0 = temp_a0_13;
                                                        (void *)0x1F8000D4->unk10 = temp_a0_13;
                                                        (void *)0x1F8000D4->unk8 = (s16) temp_a1_8;
                                                        (void *)0x1F8000D4->unk18 = (s16) temp_a1_8;
                                                        (void *)0x1F8000D4->unkC = (s16) temp_a2_6;
                                                        (void *)0x1F8000D4->unk1C = (s16) temp_a2_6;
                                                        (void *)0x1F8000D4->unk4 = temp_v1_19;
                                                        (void *)0x1F8000D4->unk14 = temp_v1_19;
                                                        if (temp_v1_19 > 0) {
                                                            var_v1_6 = temp_a0_13;
                                                            if (temp_a0_13 < 0) {
                                                                var_v1_6 = 0 - var_v1_6;
                                                            }
                                                            if (var_v1_6 < (temp_v1_19 + 0x2D0)) {
                                                                goto block_136;
                                                            }
                                                        } else {
block_136:
                                                            room_emit_subdivided_textured_quad((void *)0x1F8000D4, 0, 0x1F80011C);
                                                        }
                                                        temp_v0_30 = *(void *)0x1F800120 + 1;
                                                        *(void *)0x1F800120 = temp_v0_30;
                                                    } while (temp_v0_30 < (u32) *(void *)0x1F800108);
                                                }
                                            }
                                            goto block_138;
                                        }
                                    }
                                } else {
block_138:
                                    if (*(void *)0x1F80012C & 0x10) {
                                        var_v1_7 = (temp_s2 + var_s1_6)->unk2A;
                                        var_v0_7 = var_v1_7 * 4;
                                        if (var_v1_7 < 0) {
                                            var_v1_7 = (s8) *(0x80101038 - (var_v1_7 * 2));
                                            var_v0_7 = var_v1_7 * 4;
                                        }
                                        *(void *)0x8009E5B8 = (s32) (((var_v0_7 + var_v1_7) * 4) + 0x80101D90);
                                        temp_v1_20 = saved_reg_gp->unk1564;
                                        saved_reg_gp->unk191C = (u16) temp_v1_20->unk8;
                                        *(void *)0x8009E972 = (u16) temp_v1_20->unk6;
                                        *(void *)0x1F80011C = (s8) temp_v1_20->unkA;
                                        *(void *)0x1F80011E = 0x3F;
                                        *(void *)0x1F80011F = 0x3F;
                                        *(void *)0x1F80011D = (u8) temp_v1_20->unkC;
                                        temp_v1_21 = (temp_s2 + (var_s1_6 * 8))->unk6 - *(void *)0x8009E8C6;
                                        temp_a0_14 = temp_v1_21 - 0x100;
                                        (void *)0x1F8000D4->unkA = temp_a0_14;
                                        (void *)0x1F8000D4->unk2 = temp_a0_14;
                                        saved_reg_gp->unk1558 = temp_v1_21;
                                        temp_v0_32 = temp_v1_21 - saved_reg_gp->unk1554;
                                        temp_a1_9 = temp_v0_32 >> 8;
                                        saved_reg_gp->unk155C = temp_v0_32;
                                        saved_reg_gp->unk1560 = (s32) (temp_v0_32 & 0xFF);
                                        *(void *)0x1F800104 = temp_a1_9;
                                        (void *)0x1F8000D4->unk1A = (u16) temp_v1_21;
                                        (void *)0x1F8000D4->unk12 = (u16) temp_v1_21;
                                        if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                                            *(void *)0x1F800128 = 0U;
                                            if (temp_a1_9 != 0) {
                                                do {
                                                    *(void *)0x1F800028 = (u32) *(void *)0x1F800030;
                                                    *(void *)0x1F80002C = (u32) *(void *)0x1F800034;
                                                    *(void *)0x1F800120 = 0U;
                                                    if (*(void *)0x1F800108 != 0) {
                                                        do {
                                                            *(void *)0x1F800020 = (u32) *(void *)0x1F800028;
                                                            *(void *)0x1F800024 = (u32) *(void *)0x1F80002C;
                                                            temp_a0_15 = *(void *)0x1F800028 + *(void *)0x1F800040;
                                                            temp_a1_10 = temp_a0_15 >> 0x10;
                                                            *(void *)0x1F800028 = temp_a0_15;
                                                            temp_a0_16 = *(void *)0x1F800022;
                                                            temp_v0_35 = *(void *)0x1F80002C + *(void *)0x1F800044;
                                                            temp_v1_22 = *(void *)0x1F800026;
                                                            temp_a2_7 = temp_v0_35 >> 0x10;
                                                            *(void *)0x1F80002C = temp_v0_35;
                                                            (void *)0x1F8000D4->unk0 = temp_a0_16;
                                                            (void *)0x1F8000D4->unk10 = temp_a0_16;
                                                            (void *)0x1F8000D4->unk8 = (s16) temp_a1_10;
                                                            (void *)0x1F8000D4->unk18 = (s16) temp_a1_10;
                                                            (void *)0x1F8000D4->unkC = (s16) temp_a2_7;
                                                            (void *)0x1F8000D4->unk1C = (s16) temp_a2_7;
                                                            (void *)0x1F8000D4->unk4 = temp_v1_22;
                                                            (void *)0x1F8000D4->unk14 = temp_v1_22;
                                                            if (temp_v1_22 > 0) {
                                                                var_v1_8 = temp_a0_16;
                                                                if (temp_a0_16 < 0) {
                                                                    var_v1_8 = 0 - var_v1_8;
                                                                }
                                                                if (var_v1_8 < (temp_v1_22 + 0x2D0)) {
                                                                    goto block_148;
                                                                }
                                                            } else {
block_148:
                                                                room_emit_subdivided_textured_quad((void *)0x1F8000D4, 0, 0x1F80011C);
                                                            }
                                                            temp_v0_34 = *(void *)0x1F800120 + 1;
                                                            *(void *)0x1F800120 = temp_v0_34;
                                                        } while (temp_v0_34 < (u32) *(void *)0x1F800108);
                                                    }
                                                    temp_v0_36 = (void *)0x1F8000D4->unkA - 0x100;
                                                    (void *)0x1F8000D4->unkA = temp_v0_36;
                                                    (void *)0x1F8000D4->unk2 = temp_v0_36;
                                                    temp_v1_23 = (void *)0x1F8000D4->unk1A - 0x100;
                                                    (void *)0x1F8000D4->unk1A = temp_v1_23;
                                                    (void *)0x1F8000D4->unk12 = temp_v1_23;
                                                    temp_v0_33 = *(void *)0x1F800128 + 1;
                                                    *(void *)0x1F800128 = temp_v0_33;
                                                } while (temp_v0_33 < (u32) *(void *)0x1F800104);
                                            }
                                            if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                                                temp_a1_11 = saved_reg_gp->unk1560;
                                                temp_v0_37 = temp_a1_11 >> 2;
                                                if (temp_a1_11 != 0) {
                                                    *(void *)0x1F80011F = (s8) temp_v0_37;
                                                    temp_v1_24 = (void *)0x1F8000D4->unk1A - temp_a1_11;
                                                    (void *)0x1F8000D4->unkA = temp_v1_24;
                                                    (void *)0x1F8000D4->unk2 = temp_v1_24;
                                                    temp_v1_25 = (*(void *)0x1F80011D + 0x3F) - temp_v0_37;
                                                    *(void *)0x1F80011D = temp_v1_25;
                                                    if (!(temp_v0_37 & 0xFF)) {
                                                        *(void *)0x1F80011F = 1;
                                                        *(void *)0x1F80011D = (u8) (temp_v1_25 - 1);
                                                    }
                                                    *(void *)0x1F800028 = (u32) *(void *)0x1F800030;
                                                    *(void *)0x1F80002C = (u32) *(void *)0x1F800034;
                                                    *(void *)0x1F800120 = 0U;
                                                    if (*(void *)0x1F800108 != 0) {
                                                        do {
                                                            *(void *)0x1F800020 = (u32) *(void *)0x1F800028;
                                                            *(void *)0x1F800024 = (u32) *(void *)0x1F80002C;
                                                            temp_a0_17 = *(void *)0x1F800028 + *(void *)0x1F800040;
                                                            temp_a1_12 = temp_a0_17 >> 0x10;
                                                            *(void *)0x1F800028 = temp_a0_17;
                                                            temp_a0_18 = *(void *)0x1F800022;
                                                            temp_v0_39 = *(void *)0x1F80002C + *(void *)0x1F800044;
                                                            temp_v1_26 = *(void *)0x1F800026;
                                                            temp_a2_8 = temp_v0_39 >> 0x10;
                                                            *(void *)0x1F80002C = temp_v0_39;
                                                            (void *)0x1F8000D4->unk0 = temp_a0_18;
                                                            (void *)0x1F8000D4->unk10 = temp_a0_18;
                                                            (void *)0x1F8000D4->unk8 = (s16) temp_a1_12;
                                                            (void *)0x1F8000D4->unk18 = (s16) temp_a1_12;
                                                            (void *)0x1F8000D4->unkC = (s16) temp_a2_8;
                                                            (void *)0x1F8000D4->unk1C = (s16) temp_a2_8;
                                                            (void *)0x1F8000D4->unk4 = temp_v1_26;
                                                            (void *)0x1F8000D4->unk14 = temp_v1_26;
                                                            if (temp_v1_26 > 0) {
                                                                var_v1_9 = temp_a0_18;
                                                                if (temp_a0_18 < 0) {
                                                                    var_v1_9 = 0 - var_v1_9;
                                                                }
                                                                if (var_v1_9 < (temp_v1_26 + 0x2D0)) {
                                                                    goto block_160;
                                                                }
                                                            } else {
block_160:
                                                                room_emit_subdivided_textured_quad((void *)0x1F8000D4, 0, 0x1F80011C);
                                                            }
                                                            temp_v0_38 = *(void *)0x1F800120 + 1;
                                                            *(void *)0x1F800120 = temp_v0_38;
                                                        } while (temp_v0_38 < (u32) *(void *)0x1F800108);
                                                    }
                                                }
                                                goto block_162;
                                            }
                                        }
                                    } else {
                                        goto block_162;
                                    }
                                }
                            } else {
block_162:
                                var_s3_2 += 4;
                                var_s1_6 += 1;
                                *(void *)0x1F80012C = (u32) ((u32) *(void *)0x1F80012C >> 1);
                                *(void *)0x1F800130 = (u32) ((u32) *(void *)0x1F800130 >> 1);
                                var_s4 += 4;
                                if (var_s1_6 >= 4) {
block_163:
                                    temp_s0 = *(void *)0x8009E888;
                                    *(void *)0x8009E888 = (u32) (temp_s0 + 0xC);
                                    SetDrawMode(temp_s0, 1, 1, 0, 0);
                                    temp_a0_19 = *(void **)0x8009E78C;
                                    *temp_s0 = (s32) ((*temp_s0 & 0xFF000000) | (temp_a0_19->unk80 & 0xFFFFFF));
                                    temp_a0_19->unk80 = (s32) ((temp_a0_19->unk80 & 0xFF000000) | (temp_s0 & 0xFFFFFF));
                                    goto block_164;
                                }
                                goto loop_102;
                            }
                        } else {
block_164:
                            sp58 += 1;
                            var_a0 = (u16) *sp50;
                            if (*sp50 >= 0) {
                                goto loop_6;
                            }
                        }
                    }
                }
            }
        }
    }
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $0 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $1 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $2 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $3 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $4 */);
}
