/* Unverified M2C draft; not matching C. */
s32 auto_leaf_80044584(s32, s32, s32, s32 *);       /* extern */
s32 auto_trap_800638d0(s32, s32);                   /* extern */

s32 auto_trap_80062484(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s32 sp40;
    s32 sp48;
    s16 *sp50;
    s32 sp68;
    s32 sp6C;
    s32 sp70;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a1;
    s16 temp_a3_2;
    s16 temp_fp;
    s16 temp_v1_3;
    s16 var_a2;
    s16 var_a3;
    s16 var_t0;
    s16 var_t1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_lo;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s7;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_t4;
    s32 var_t5;
    s32 var_v0;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_13;
    s32 var_v0_14;
    s32 var_v0_15;
    s32 var_v0_16;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    void *temp_s1_2;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_4;
    void *var_a1_4;

    sp20 = arg2;
    temp_a2 = ((s32) (((arg2 * 4) + 0x80090000)->unk-6E4 * arg3) >> 0x10) + arg0;
    temp_s0 = temp_a2 - arg0;
    temp_a3 = ((s32) (((((0x400 - arg2) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * arg3) >> 0x10) + arg1;
    temp_s1 = temp_a3 - arg1;
    temp_v0 = auto_trap_800638d0(temp_a2, temp_a3);
    sp28 = arg0 - temp_s1;
    sp30 = arg1 + temp_s0;
    sp48 = temp_v0;
    if (temp_v0 <= 0) {
        return 0;
    }
    var_t4 = 0x7FFFFFFF;
    var_s7 = 0;
    sp38 = -1;
    var_t5 = 0x801575A0;
    var_t3 = sp48;
    sp40 = 0;
    sp50 = (s16 *)0x80106138;
loop_3:
    var_s0 = 0;
    temp_fp = *sp50;
    var_s2 = 0;
    temp_s1_2 = (temp_fp * 0x68) + var_t5;
loop_4:
    if (temp_s1_2->unk40 & (0x10 << var_s2)) {
        switch (var_s2) {                           /* irregular */
        case 0:
            var_a3 = temp_s1_2->unk4;
            var_a2 = temp_s1_2->unk0;
            var_t1 = temp_s1_2->unk8;
            var_t0 = temp_s1_2->unkC;
            var_a1 = (temp_s0 * (var_a3 - arg1)) + (temp_s1 * (arg0 - var_a2));
            var_a0 = (temp_s1 * (var_t1 - var_a2)) - (temp_s0 * (var_t0 - var_a3));
            if (var_a0 != 0) {
                var_v1 = var_a1;
                if (var_a1 < 0) {
                    var_v1 = 0 - var_v1;
                }
                var_v0 = var_a0;
                if (var_a0 < 0) {
                    var_v0 = 0 - var_v0;
                }
                var_s0 = 0;
                if ((var_v0 >= var_v1) && ((var_a1 >= 0) || (var_a0 <= 0))) {
                    if ((var_a1 <= 0) || (var_a0 >= 0)) {
                        var_v0_2 = var_a1;
                        if (var_a1 < 0) {
                            var_v0_2 = 0 - var_v0_2;
                        }
                        if (var_v0_2 > 0x1FFFF) {
                            do {
                                var_a1 = var_a1 >> 1;
                                var_v0_3 = var_a1;
                                if (var_a1 < 0) {
                                    var_v0_3 = 0 - var_v0_3;
                                }
                                var_a0 = var_a0 >> 1;
                            } while (var_v0_3 > 0x1FFFF);
                        }
block_29:
                        var_s0 = 0;
                        if (var_a0 != 0) {
                            var_v0_4 = var_a1 << 0xD;
block_86:
                            temp_lo = var_v0_4 / var_a0;
                            var_s0 = 1;
                            sp10 = (s32) (var_a2 + ((s32) ((var_t1 - var_a2) * temp_lo) >> 0xD));
                            sp14 = var_a3 + ((s32) ((var_t0 - var_a3) * temp_lo) >> 0xD);
                        }
                    } else {
                        goto block_85;
                    }
                }
            } else {
block_85:
                var_s0 = 0;
            }
            break;
        case 1:
            var_a3 = temp_s1_2->unkC;
            var_a2 = temp_s1_2->unk8;
            var_t1 = temp_s1_2->unk18;
            var_t0 = temp_s1_2->unk1C;
            var_a1 = (temp_s0 * (var_a3 - arg1)) + (temp_s1 * (arg0 - var_a2));
            var_a0 = (temp_s1 * (var_t1 - var_a2)) - (temp_s0 * (var_t0 - var_a3));
            if (var_a0 != 0) {
                var_v1_2 = var_a1;
                if (var_a1 < 0) {
                    var_v1_2 = 0 - var_v1_2;
                }
                var_v0_5 = var_a0;
                if (var_a0 < 0) {
                    var_v0_5 = 0 - var_v0_5;
                }
                var_s0 = 0;
                if ((var_v0_5 >= var_v1_2) && ((var_a1 >= 0) || (var_a0 <= 0))) {
                    if ((var_a1 <= 0) || (var_a0 >= 0)) {
                        var_v0_6 = var_a1;
                        if (var_a1 < 0) {
                            var_v0_6 = 0 - var_v0_6;
                        }
                        if (var_v0_6 > 0x1FFFF) {
                            do {
                                var_a1 = var_a1 >> 1;
                                var_v0_7 = var_a1;
                                if (var_a1 < 0) {
                                    var_v0_7 = 0 - var_v0_7;
                                }
                                var_a0 = var_a0 >> 1;
                            } while (var_v0_7 > 0x1FFFF);
                        }
                        goto block_29;
                    }
                    goto block_85;
                }
            } else {
                goto block_85;
            }
            break;
        case 2:
            var_a3 = temp_s1_2->unk1C;
            var_a2 = temp_s1_2->unk18;
            var_t1 = temp_s1_2->unk10;
            var_t0 = temp_s1_2->unk14;
            var_a1 = (temp_s0 * (var_a3 - arg1)) + (temp_s1 * (arg0 - var_a2));
            var_a0 = (temp_s1 * (var_t1 - var_a2)) - (temp_s0 * (var_t0 - var_a3));
            if (var_a0 != 0) {
                var_v1_3 = var_a1;
                if (var_a1 < 0) {
                    var_v1_3 = 0 - var_v1_3;
                }
                var_v0_8 = var_a0;
                if (var_a0 < 0) {
                    var_v0_8 = 0 - var_v0_8;
                }
                var_s0 = 0;
                if ((var_v0_8 >= var_v1_3) && ((var_a1 >= 0) || (var_a0 <= 0))) {
                    if ((var_a1 <= 0) || (var_a0 >= 0)) {
                        var_v0_9 = var_a1;
                        if (var_a1 < 0) {
                            var_v0_9 = 0 - var_v0_9;
                        }
                        if (var_v0_9 > 0x1FFFF) {
                            do {
                                var_a1 = var_a1 >> 1;
                                var_v0_10 = var_a1;
                                if (var_a1 < 0) {
                                    var_v0_10 = 0 - var_v0_10;
                                }
                                var_a0 = var_a0 >> 1;
                            } while (var_v0_10 > 0x1FFFF);
                        }
                        goto block_29;
                    }
                    goto block_85;
                }
            } else {
                goto block_85;
            }
            break;
        case 3:
            var_a3 = temp_s1_2->unk14;
            var_a2 = temp_s1_2->unk10;
            var_t1 = temp_s1_2->unk0;
            var_t0 = temp_s1_2->unk4;
            var_a1_2 = (temp_s0 * (var_a3 - arg1)) + (temp_s1 * (arg0 - var_a2));
            var_a0 = (temp_s1 * (var_t1 - var_a2)) - (temp_s0 * (var_t0 - var_a3));
            if (var_a0 != 0) {
                var_v1_4 = var_a1_2;
                if (var_a1_2 < 0) {
                    var_v1_4 = 0 - var_v1_4;
                }
                var_v0_11 = var_a0;
                if (var_a0 < 0) {
                    var_v0_11 = 0 - var_v0_11;
                }
                var_s0 = 0;
                if ((var_v0_11 >= var_v1_4) && ((var_a1_2 >= 0) || (var_a0 <= 0))) {
                    if ((var_a1_2 <= 0) || (var_a0 >= 0)) {
                        var_v0_12 = var_a1_2;
                        if (var_a1_2 < 0) {
                            var_v0_12 = 0 - var_v0_12;
                        }
                        if (var_v0_12 > 0x1FFFF) {
                            do {
                                var_a1_2 = var_a1_2 >> 1;
                                var_v0_13 = var_a1_2;
                                if (var_a1_2 < 0) {
                                    var_v0_13 = 0 - var_v0_13;
                                }
                                var_a0 = var_a0 >> 1;
                            } while (var_v0_13 > 0x1FFFF);
                        }
                        var_v0_4 = var_a1_2 << 0xD;
                        if (var_a0 == 0) {
                            goto block_85;
                        }
                        goto block_86;
                    }
                    goto block_85;
                }
            } else {
                goto block_85;
            }
            break;
        }
        if ((var_s0 != 0) && (M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $a0, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($a3) */), (sp18 <= 0))) {
            temp_a0 = ((var_s2 * 2) + temp_s1_2)->unk30;
            var_a1_3 = 0;
            if ((temp_a0 == -1) || ((temp_s1_2->unk22 - temp_s1_2->unk20) >= -0x20) || (temp_v1 = (temp_a0 * 0x68) + var_t5, (((temp_v1->unk22 - temp_v1->unk20) < -0x20) == 0))) {
                var_a1_3 = 1;
            }
            if (var_a1_3 != 0) {
                sp68 = var_t3;
                sp6C = var_t4;
                sp70 = var_t5;
                temp_v0_2 = auto_leaf_80044584(sp20, (s32) sp10 - arg0, sp14 - arg1, &sp18);
                var_t4 = sp6C;
                var_t3 = sp68;
                var_t5 = sp70;
                if (temp_v0_2 < var_t4) {
                    var_t4 = temp_v0_2;
                    sp38 = (s32) temp_fp;
                    sp40 = var_s2;
                }
                goto block_107;
            }
            sp68 = var_t3;
            sp6C = var_t4;
            sp70 = var_t5;
            temp_v0_3 = auto_leaf_80044584(sp20, (s32) sp10 - arg0, sp14 - arg1, &sp18);
            var_t4 = sp6C;
            var_t3 = sp68;
            var_t5 = sp70;
            if (temp_v0_3 < var_t4) {
                temp_a1 = temp_s1_2->unk20;
                temp_v1_2 = (((var_s2 * 2) + temp_s1_2)->unk30 * 0x68) + var_t5;
                temp_a3_2 = temp_v1_2->unk20;
                var_v0_14 = temp_a1 - temp_a3_2;
                if (var_v0_14 < 0) {
                    var_v0_14 = 0 - var_v0_14;
                }
                var_v0_15 = var_s7 * 8;
                if (var_v0_14 < 0x42) {
                    temp_a0_2 = temp_s1_2->unk22;
                    temp_v1_3 = temp_v1_2->unk22;
                    var_v0_16 = temp_a0_2 - temp_v1_3;
                    if (var_v0_16 < 0) {
                        var_v0_16 = 0 - var_v0_16;
                    }
                    if ((var_v0_16 >= 0x22) && (((temp_a0_2 - temp_a1) >= -0xC0) || ((temp_v1_3 - temp_a3_2) >= -0xC0))) {
                        var_v0_15 = var_s7 * 8;
                        goto block_106;
                    }
                    goto block_107;
                }
block_106:
                var_s7 += 1;
                temp_v0_4 = var_v0_15 + 0x800A5E88;
                temp_v0_4->unk4 = temp_v0_3;
                *(0x800A5E88 + var_v0_15) = temp_fp;
                temp_v0_4->unk2 = (s16) var_s2;
                if (var_s7 != 0x40) {
                    goto block_107;
                }
            } else {
                goto block_107;
            }
        } else {
            goto block_107;
        }
    } else {
block_107:
        var_s2 += 1;
        if (var_s2 >= 4) {
            var_t3 -= 1;
            sp50 += 2;
            if (var_t3 != 0) {
                goto loop_3;
            }
        } else {
            goto loop_4;
        }
    }
    if (sp38 != -1) {
        var_t3_2 = 0;
        temp_v1_4 = (sp38 * 0x68) + 0x801575A0;
        temp_v1_4->unk40 = (s32) (temp_v1_4->unk40 | 0x200000 | (1 << (sp40 + 0x17)));
        if (var_s7 > 0) {
            var_a1_4 = (void *)0x800A5E88;
            do {
                if (var_a1_4->unk4 < var_t4) {
                    temp_v0_5 = (var_a1_4->unk0 * 0x68) + 0x801575A0;
                    temp_v0_5->unk40 = (s32) (temp_v0_5->unk40 | 0x200000);
                    temp_v0_6 = (var_a1_4->unk0 * 0x68) + 0x801575A0;
                    temp_v0_6->unk40 = (s32) (temp_v0_6->unk40 | (1 << (var_a1_4->unk2 + 0x17)));
                }
                var_t3_2 += 1;
                var_a1_4 += 8;
            } while (var_t3_2 < var_s7);
        }
    }
    return sp48;
}
