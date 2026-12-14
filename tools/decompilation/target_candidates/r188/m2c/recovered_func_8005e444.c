/* Unverified M2C draft; not matching C. */
s32 auto_leaf_80044584(s32, s16, s32, s32 *);       /* extern */
s32 auto_trap_800638d0(s32, s32, s32, s32);         /* extern */
s32 room_draw_order_contains(s32, s16);             /* extern */
s32 xbuild_8004446c(s32, s32, s32);                 /* extern */
s32 xbuild_8005defc(s32, void *);                   /* extern */
s32 xbuild_8009d5b4(s16, s32);                      /* extern */

s32 recovered_func_8005e444(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, void *arg7, s32 *arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 *arg13, s32 *arg14, void *arg15, void *arg16, void **arg17) {
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s32 sp40;
    s32 sp48;
    s32 sp50;
    s32 sp58;
    s16 *sp60;
    s32 sp68;
    s32 sp70;
    s32 sp78;
    s32 sp80;
    s32 *sp88;
    s32 sp90;
    s32 sp98;
    s32 spB0;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_s1;
    s16 temp_t3;
    s16 var_a2;
    s16 var_a3;
    s16 var_t0;
    s16 var_t1;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 temp_s0;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_t2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s4;
    s32 var_s7;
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
    s32 var_v1_5;
    void *temp_s5;
    void *var_s2;
    void *var_s6;

    sp28 = arg1;
    sp30 = arg2;
    sp38 = arg3;
    if ((arg2 != arg0) || (arg3 != arg1)) {
        if ((arg11 == 0) || (arg16 == NULL) || (var_v0 = 3, (room_draw_order_contains(arg6, arg16->unk12) != 0))) {
            temp_v0 = auto_trap_800638d0(arg0, sp28, sp30, sp38);
            var_v0 = 4;
            if (temp_v0 > 0) {
                sp58 = 0;
                sp48 = xbuild_8009d5b4(sp30 - arg0, sp38 - sp28);
                if (arg5 == arg4) {
                    sp50 = 0;
                    sp68 = 0;
                } else {
                    sp68 = 1;
                    sp50 = *arg8;
                    sp58 = (s32) (arg9 << 0x10) / (s32) (arg5 - arg4);
                }
                sp60 = (s16 *)0x80106138;
                sp70 = temp_v0;
                saved_reg_gp->unk1620 = -1;
                saved_reg_gp->unk1628 = -1;
                saved_reg_gp->unk1624 = -1;
                saved_reg_gp->unk1630 = 0;
                saved_reg_gp->unk1634 = 0;
                saved_reg_gp->unk162C = 0;
                saved_reg_gp->unk1638 = NULL;
                arg9 -= 4;
                var_s7 = arg9;
                temp_v1 = sp38 - sp28;
                sp78 = arg0 - temp_v1;
                temp_v0_2 = sp30 - arg0;
                sp80 = sp28 + temp_v0_2;
                if (sp70 != 0) {
                    sp90 = temp_v0_2;
                    sp98 = temp_v1;
                    spB0 = 0x1FFFF;
loop_11:
                    temp_t3 = *sp60;
                    temp_v0_3 = temp_t3 * 0x68;
                    temp_s5 = temp_v0_3 + 0x801575A0;
                    sp40 = (s32) temp_t3;
                    if (arg10 != 0) {
                        var_s4 = var_s7;
                        var_s6 = NULL;
                        var_s2 = temp_s5->unk60;
                        sp10 = var_s7;
                        sp88 = &sp10;
                        if (var_s2 != NULL) {
                            do {
                                temp_v1_2 = var_s2->unk4;
                                if (!(temp_v1_2 & 0x800000) && (temp_v1_2 & arg12) && (var_s2 != arg7) && (var_s2 != arg7->unk24)) {
                                    temp_s1 = var_s2->unk14 - arg0;
                                    temp_s0 = var_s2->unk16 - sp28;
                                    temp_v0_4 = xbuild_8009d5b4(temp_s1, temp_s0);
                                    temp_v0_5 = auto_leaf_80044584(temp_v0_4, temp_s1, temp_s0);
                                    temp_a0 = var_s2->unk1C;
                                    temp_s1_2 = temp_v0_5 - temp_a0;
                                    if (temp_s1_2 < var_s4) {
                                        var_v0_2 = xbuild_8009d5b4(temp_a0, temp_v0_5);
                                        var_a0 = temp_v0_4 - var_v0_2;
                                        if (var_v0_2 <= 0) {
                                            var_v0_2 = 1;
                                            var_a0 = temp_v0_4 - 1;
                                        }
                                        if (xbuild_8004446c(var_a0, temp_v0_4 + var_v0_2, sp48) != 0) {
                                            temp_a0_2 = var_s2->unk18;
                                            temp_v1_3 = arg4 + ((s32) (sp50 * temp_v0_5) >> 0x10);
                                            if ((temp_a0_2 >= temp_v1_3) && (temp_v1_3 >= (temp_a0_2 - var_s2->unk56))) {
                                                var_s4 = temp_s1_2;
                                                var_s6 = var_s2;
                                            }
                                        }
                                    }
                                }
                                var_s2 = var_s2->unk20;
                            } while (var_s2 != NULL);
                        }
                        *sp88 = var_s4;
                        if (var_s6 != NULL) {
                            var_s7 = sp10;
                            saved_reg_gp->unk1620 = 1;
                            saved_reg_gp->unk1638 = var_s6;
                            saved_reg_gp->unk1628 = sp40;
                        }
                    }
                    var_s0 = 0;
                    var_s1 = 0;
                    do {
                        var_s0 *= 2;
                        if (var_s1 != 1) {
                            if (var_s1 < 2) {
                                var_v0_3 = var_s0 & 1;
                                if (var_s1 != 0) {

                                } else {
                                    var_a3 = temp_s5->unk4;
                                    var_a2 = *(0x801575A0 + temp_v0_3);
                                    var_t1 = temp_s5->unk8;
                                    var_t0 = temp_s5->unkC;
                                    var_a1 = (sp90 * (var_a3 - sp28)) + (sp98 * (arg0 - var_a2));
                                    var_a0_2 = (sp98 * (var_t1 - var_a2)) - (sp90 * (var_t0 - var_a3));
                                    var_v1 = 0;
                                    if (var_a0_2 != 0) {
                                        var_v1_2 = var_a1;
                                        if (var_a1 < 0) {
                                            var_v1_2 = 0 - var_v1_2;
                                        }
                                        var_v0_4 = var_a0_2;
                                        if (var_a0_2 < 0) {
                                            var_v0_4 = 0 - var_v0_4;
                                        }
                                        if (var_v0_4 >= var_v1_2) {
                                            if (((var_a1 >= 0) || (var_v1 = 0, (var_a0_2 <= 0))) && ((var_a1 <= 0) || (var_v1 = 0, (var_a0_2 >= 0)))) {
                                                var_v0_5 = var_a1;
                                                if (var_a1 < 0) {
                                                    var_v0_5 = 0 - var_v0_5;
                                                }
                                                if (spB0 < var_v0_5) {
                                                    do {
                                                        var_a1 = var_a1 >> 1;
                                                        var_v0_6 = var_a1;
                                                        if (var_a1 < 0) {
                                                            var_v0_6 = 0 - var_v0_6;
                                                        }
                                                        var_a0_2 = var_a0_2 >> 1;
                                                    } while (var_v0_6 > 0x1FFFF);
                                                }
                                                goto block_52;
                                            }
                                        } else {
                                            goto block_108;
                                        }
                                    }
                                    goto block_110;
                                }
                            } else if (var_s1 != 2) {
                                var_v0_3 = var_s0 & 1;
                                if (var_s1 != 3) {

                                } else {
                                    var_a3 = temp_s5->unk14;
                                    var_a2 = temp_s5->unk10;
                                    var_t1 = *(0x801575A0 + temp_v0_3);
                                    var_t0 = temp_s5->unk4;
                                    var_a1_2 = (sp90 * (var_a3 - sp28)) + (sp98 * (arg0 - var_a2));
                                    var_a0_2 = (sp98 * (var_t1 - var_a2)) - (sp90 * (var_t0 - var_a3));
                                    var_v1 = 0;
                                    if (var_a0_2 != 0) {
                                        var_v1_3 = var_a1_2;
                                        if (var_a1_2 < 0) {
                                            var_v1_3 = 0 - var_v1_3;
                                        }
                                        var_v0_7 = var_a0_2;
                                        if (var_a0_2 < 0) {
                                            var_v0_7 = 0 - var_v0_7;
                                        }
                                        if (var_v0_7 >= var_v1_3) {
                                            if (((var_a1_2 >= 0) || (var_v1 = 0, (var_a0_2 <= 0))) && ((var_a1_2 <= 0) || (var_v1 = 0, (var_a0_2 >= 0)))) {
                                                var_v0_8 = var_a1_2;
                                                if (var_a1_2 < 0) {
                                                    var_v0_8 = 0 - var_v0_8;
                                                }
                                                if (spB0 < var_v0_8) {
                                                    do {
                                                        var_a1_2 = var_a1_2 >> 1;
                                                        var_v0_9 = var_a1_2;
                                                        if (var_a1_2 < 0) {
                                                            var_v0_9 = 0 - var_v0_9;
                                                        }
                                                        var_a0_2 = var_a0_2 >> 1;
                                                    } while (var_v0_9 > 0x1FFFF);
                                                }
                                                var_v0_10 = var_a1_2 << 0xD;
                                                if (var_a0_2 == 0) {
                                                    goto block_108;
                                                }
                                                goto block_109;
                                            }
                                        } else {
                                            goto block_108;
                                        }
                                    }
                                    goto block_110;
                                }
                            } else {
                                var_a3 = temp_s5->unk1C;
                                var_a2 = temp_s5->unk18;
                                var_t1 = temp_s5->unk10;
                                var_t0 = temp_s5->unk14;
                                var_a1 = (sp90 * (var_a3 - sp28)) + (sp98 * (arg0 - var_a2));
                                var_a0_2 = (sp98 * (var_t1 - var_a2)) - (sp90 * (var_t0 - var_a3));
                                var_v1 = 0;
                                if (var_a0_2 != 0) {
                                    var_v1_4 = var_a1;
                                    if (var_a1 < 0) {
                                        var_v1_4 = 0 - var_v1_4;
                                    }
                                    var_v0_11 = var_a0_2;
                                    if (var_a0_2 < 0) {
                                        var_v0_11 = 0 - var_v0_11;
                                    }
                                    if (var_v0_11 >= var_v1_4) {
                                        if (((var_a1 >= 0) || (var_v1 = 0, (var_a0_2 <= 0))) && ((var_a1 <= 0) || (var_v1 = 0, (var_a0_2 >= 0)))) {
                                            var_v0_12 = var_a1;
                                            if (var_a1 < 0) {
                                                var_v0_12 = 0 - var_v0_12;
                                            }
                                            if (spB0 < var_v0_12) {
                                                do {
                                                    var_a1 = var_a1 >> 1;
                                                    var_v0_13 = var_a1;
                                                    if (var_a1 < 0) {
                                                        var_v0_13 = 0 - var_v0_13;
                                                    }
                                                    var_a0_2 = var_a0_2 >> 1;
                                                } while (var_v0_13 > 0x1FFFF);
                                            }
                                            goto block_52;
                                        }
                                    } else {
                                        goto block_108;
                                    }
                                }
                                goto block_110;
                            }
                        } else {
                            var_a3 = temp_s5->unkC;
                            var_a2 = temp_s5->unk8;
                            var_t1 = temp_s5->unk18;
                            var_t0 = temp_s5->unk1C;
                            var_a1 = (sp90 * (var_a3 - sp28)) + (sp98 * (arg0 - var_a2));
                            var_a0_2 = (sp98 * (var_t1 - var_a2)) - (sp90 * (var_t0 - var_a3));
                            var_v1 = 0;
                            if (var_a0_2 != 0) {
                                var_v1_5 = var_a1;
                                if (var_a1 < 0) {
                                    var_v1_5 = 0 - var_v1_5;
                                }
                                var_v0_14 = var_a0_2;
                                if (var_a0_2 < 0) {
                                    var_v0_14 = 0 - var_v0_14;
                                }
                                if (var_v0_14 >= var_v1_5) {
                                    if (((var_a1 >= 0) || (var_v1 = 0, (var_a0_2 <= 0))) && ((var_a1 <= 0) || (var_v1 = 0, (var_a0_2 >= 0)))) {
                                        var_v0_15 = var_a1;
                                        if (var_a1 < 0) {
                                            var_v0_15 = 0 - var_v0_15;
                                        }
                                        if (spB0 < var_v0_15) {
                                            do {
                                                var_a1 = var_a1 >> 1;
                                                var_v0_16 = var_a1;
                                                if (var_a1 < 0) {
                                                    var_v0_16 = 0 - var_v0_16;
                                                }
                                                var_a0_2 = var_a0_2 >> 1;
                                            } while (var_v0_16 > 0x1FFFF);
                                        }
block_52:
                                        var_v1 = 0;
                                        if (var_a0_2 != 0) {
                                            var_v0_10 = var_a1 << 0xD;
block_109:
                                            temp_lo = var_v0_10 / var_a0_2;
                                            var_v1 = 1;
                                            sp14 = var_a2 + ((s32) ((var_t1 - var_a2) * temp_lo) >> 0xD);
                                            sp18 = var_a3 + ((s32) ((var_t0 - var_a3) * temp_lo) >> 0xD);
                                        }
                                    }
                                } else {
block_108:
                                    var_v1 = 0;
                                }
                            }
block_110:
                            var_s0 |= var_v1;
                            var_v0_3 = var_s0 & 1;
                        }
                        if (var_v0_3 != 0) {
                            M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */);
                            M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
                            M2C_ERROR(/* unknown instruction: mtc2 $a0, $13 */);
                            M2C_ERROR(/* unknown instruction: swc2 $24, ($a3) */);
                            if (sp20 <= 0) {
                                if (((var_s1 * 2) + temp_s5)->unk30 == -1) {
                                    temp_v0_6 = auto_leaf_80044584(sp48, sp14 - arg0, sp18 - sp28, &sp20);
                                    if (temp_v0_6 < var_s7) {
                                        saved_reg_gp->unk1620 = 0;
                                        saved_reg_gp->unk1624 = var_s1;
                                        saved_reg_gp->unk1634 = 0x7FFFFFFF;
                                        saved_reg_gp->unk1628 = sp40;
                                        saved_reg_gp->unk162C = sp14;
                                        saved_reg_gp->unk1630 = sp18;
                                        var_s7 = temp_v0_6;
                                    }
                                } else {
                                    temp_v0_7 = auto_leaf_80044584(sp48, sp14 - arg0, sp18 - sp28, &sp20);
                                    temp_a0_3 = arg4 + ((s32) (sp50 * temp_v0_7) >> 0x10);
                                    if ((temp_v0_7 < var_s7) && ((temp_a0_3 >= temp_s5->unk20) || (temp_s5->unk22 >= temp_a0_3))) {
                                        var_s7 = temp_v0_7;
                                        saved_reg_gp->unk1620 = 0;
                                        saved_reg_gp->unk1624 = var_s1;
                                        saved_reg_gp->unk1634 = temp_a0_3;
                                        saved_reg_gp->unk1628 = sp40;
                                        saved_reg_gp->unk162C = sp14;
                                        saved_reg_gp->unk1630 = sp18;
                                    }
                                }
                            }
                        }
                        var_s1 += 1;
                    } while (var_s1 < 4);
                    if ((var_s0 != 0) && (sp68 != 0)) {
                        temp_lo_2 = (temp_s5->unk20 - arg4) * sp58;
                        temp_s1_3 = temp_lo_2 >> 0x1F;
                        if (((temp_s1_3 > 0) || ((temp_s1_3 == 0) && (temp_lo_2 != 0))) && ((temp_a1 = var_s7 >> 0x1F, ((temp_s1_3 < temp_a1) != 0)) || ((temp_a1 == temp_s1_3) && ((u32) temp_lo_2 < (u32) var_s7)))) {
                            temp_s2 = temp_lo_2 & 0xFFFF;
                            temp_s4 = ((s32) (temp_s2 * ((sp48 * 4) + 0x80090000)->unk-6E4) >> 0x10) + arg0;
                            temp_s3 = ((s32) (temp_s2 * ((((0x400 - sp48) & 0xFFF) * 4) + 0x80090000)->unk-6E4) >> 0x10) + sp28;
                            if (xbuild_8005defc((temp_s4 & 0xFFFF) | (temp_s3 << 0x10), temp_s5) != 0) {
                                var_s7 = temp_s2;
                                saved_reg_gp->unk1620 = 0;
                                saved_reg_gp->unk1624 = 4;
                                saved_reg_gp->unk162C = temp_s4;
                                saved_reg_gp->unk1630 = temp_s3;
                                saved_reg_gp->unk1628 = sp40;
                                saved_reg_gp->unk1634 = (s32) temp_s5->unk20;
                            }
                        }
                        temp_lo_3 = (temp_s5->unk22 - arg4) * sp58;
                        temp_s1_4 = temp_lo_3 >> 0x1F;
                        if (((temp_s1_4 > 0) || ((temp_s1_4 == 0) && (temp_lo_3 != 0))) && ((temp_a1_2 = var_s7 >> 0x1F, ((temp_s1_4 < temp_a1_2) != 0)) || ((temp_a1_2 == temp_s1_4) && ((u32) temp_lo_3 < (u32) var_s7)))) {
                            temp_s2_2 = temp_lo_3 & 0xFFFF;
                            temp_s4_2 = ((s32) (temp_s2_2 * ((sp48 * 4) + 0x80090000)->unk-6E4) >> 0x10) + arg0;
                            temp_s3_2 = ((s32) (temp_s2_2 * ((((0x400 - sp48) & 0xFFF) * 4) + 0x80090000)->unk-6E4) >> 0x10) + sp28;
                            if (xbuild_8005defc((temp_s4_2 & 0xFFFF) | (temp_s3_2 << 0x10), temp_s5) != 0) {
                                var_s7 = temp_lo_3;
                                saved_reg_gp->unk1620 = 0;
                                saved_reg_gp->unk1624 = 5;
                                saved_reg_gp->unk162C = temp_s4_2;
                                saved_reg_gp->unk1630 = temp_s3_2;
                                saved_reg_gp->unk1628 = sp40;
                                saved_reg_gp->unk1634 = (s32) temp_s5->unk22;
                            }
                        }
                    }
                    if ((arg11 == 0) || (var_s7 >= arg9)) {
                        temp_t2 = sp70 - 1;
                        sp70 = temp_t2;
                        sp60 += 2;
                        if (temp_t2 == 0) {
                            goto block_142;
                        }
                        goto loop_11;
                    }
                    *arg14 = -1;
                    return 3;
                }
block_142:
                temp_v1_4 = saved_reg_gp->unk1620;
                if (temp_v1_4 == -1) {
                    goto block_143;
                }
                if (temp_v1_4 != 0) {
                    *arg14 = (s32) saved_reg_gp->unk1638->unk12;
                    *arg17 = saved_reg_gp->unk1638;
                    return 2;
                }
                *arg13 = saved_reg_gp->unk1624;
                *arg14 = saved_reg_gp->unk1628;
                temp_a1_3 = saved_reg_gp->unk1634;
                arg15->unk0 = (u16) saved_reg_gp->unk162C;
                arg15->unk4 = (u16) saved_reg_gp->unk1630;
                if (temp_a1_3 != 0x7FFFFFFF) {
                    arg15->unk2 = (u16) temp_a1_3;
                } else {
                    arg15->unk2 = (u16) (arg4 + ((s32) (var_s7 * sp50) >> 0x10));
                }
                var_v0 = 1;
                /* Duplicate return node #155. Try simplifying control flow for better match */
                return var_v0;
            }
        }
        return var_v0;
    }
block_143:
    if (arg10 != 0) {
        if (arg16 != NULL) {
            *arg14 = (s32) arg16->unk12;
            *arg17 = arg16;
            return 2;
        }
        goto block_147;
    }
block_147:
    arg15->unk0 = (u16) sp30;
    arg15->unk4 = (u16) sp38;
    arg15->unk2 = (u16) arg5;
    *arg14 = -1;
    return 0;
}
