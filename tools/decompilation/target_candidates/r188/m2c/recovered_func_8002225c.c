/* Unverified M2C draft; not matching C. */
s32 auto_func_8001fda4(void *, ?, ?, s16);          /* extern */
s32 auto_func_80021e98(void *, ?, s32);             /* extern */
s32 auto_leaf_80044584(s32, s32, s32);              /* extern */
? auto_trap_80021fdc(void *, void *, s16, s32, s32, s32 *, s32 *); /* extern */
s32 xbuild_8001fac0(void *, ?, ?);                  /* extern */
s16 xbuild_800202f8(void *, ?, void *);             /* extern */
s32 xbuild_80044560(s32, s32, s32, s32);            /* extern */
? xbuild_80063f44(s32, s32, s32, s32, s32, s32 *);  /* extern */
s16 xbuild_800642a8(s32, s32, ?, s32);              /* extern */
s32 xbuild_8009d5b4(s32, s32, s32);                 /* extern */

s32 recovered_func_8002225c(void *arg0, s32 arg1) {
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp40;
    s32 sp48;
    s32 sp50;
    s32 sp58;
    s32 sp60;
    s32 sp68;
    s32 sp70;
    s16 *var_s2;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a0_4;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_a1_3;
    s16 temp_a1_4;
    s16 temp_a1_5;
    s16 temp_a1_6;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_a2_3;
    s16 temp_a2_4;
    s16 temp_a2_5;
    s16 temp_a2_6;
    s16 temp_a3;
    s16 temp_fp;
    s16 temp_s3;
    s16 temp_t4;
    s16 temp_v0;
    s16 temp_v1;
    s16 temp_v1_10;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 var_a0;
    s16 var_a0_3;
    s16 var_a1;
    s16 var_a2;
    s16 var_s1_2;
    s16 var_s1_3;
    s16 var_s1_4;
    s16 var_s1_5;
    s16 var_t0;
    s16 var_t1;
    s16 var_t2;
    s16 var_t3;
    s16 var_v0_3;
    s16 var_v0_8;
    s16 var_v1;
    s32 temp_lo;
    s32 temp_s2;
    s32 temp_s3_2;
    s32 temp_v0_10;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0_2;
    s32 var_lo;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_6;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0_2;
    s32 var_t0_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    void *temp_a0_7;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;

    temp_a3 = arg0->unk1C;
    sp38 = (s32) arg0->unk14;
    sp40 = (s32) arg0->unk16;
    temp_t4 = arg0->unk3A;
    saved_reg_gp->unk14DC = 6;
    sp48 = (s32) temp_t4;
    temp_fp = arg0->unk3E;
    if (sp38 == temp_t4) {
        saved_reg_gp->unk14DC = 4;
        var_v0_2 = 0;
        if (sp40 != temp_fp) {
            var_a2 = sp40 - temp_a3;
            if (sp40 < temp_fp) {
                var_a0 = temp_fp + temp_a3;
                var_a1 = sp48 - temp_a3;
                var_t1 = var_a1;
                var_t3 = var_a2;
                var_t2 = var_a0;
                var_v1 = sp48 + temp_a3;
            } else {
                var_a2 = temp_fp - temp_a3;
                var_a1 = sp48 - temp_a3;
                var_t1 = var_a1;
                var_t3 = var_a2;
                var_a0 = sp40 + temp_a3;
                var_t2 = var_a0;
                var_v1 = sp48 + temp_a3;
            }
            *(s16 *)0x8009FA98 = var_a1;
            *(s16 *)0x8009FA9A = var_a2;
            *(s16 *)0x8009FA9C = var_a1;
            *(s16 *)0x8009FA9E = var_a0;
            *(s16 *)0x8009FAA0 = var_v1;
            *(s16 *)0x8009FAA2 = var_a0;
            *(s16 *)0x8009FAA4 = var_v1;
            *(s16 *)0x8009FAA6 = var_a2;
            var_t0 = var_v1;
            goto block_18;
        }
        /* Duplicate return node #120. Try simplifying control flow for better match */
        return var_v0_2;
    }
    if (sp38 < sp48) {
        if (sp40 == temp_fp) {
            temp_a2 = sp48 + temp_a3;
            temp_a1 = temp_fp - temp_a3;
            var_t3 = temp_a1;
            temp_a0 = temp_fp + temp_a3;
            *(void *)0x8009FA98 = temp_a2;
            *(void *)0x8009FA9A = temp_a1;
            *(void *)0x8009FA9E = temp_a1;
            *(void *)0x8009FAA4 = temp_a2;
            temp_v1 = sp38 - temp_a3;
            var_t1 = temp_v1;
            var_t2 = temp_a0;
            saved_reg_gp->unk14DC = 4;
            *(void *)0x8009FA9C = temp_v1;
            *(void *)0x8009FAA0 = temp_v1;
            *(void *)0x8009FAA2 = temp_a0;
            *(void *)0x8009FAA6 = temp_a0;
            var_t0_2 = temp_a2 + 0xB4;
        } else {
            temp_a2_2 = sp40 - temp_a3;
            if (sp40 < temp_fp) {
                var_t3 = temp_a2_2;
                temp_a1_2 = temp_fp + temp_a3;
                *(void *)0x8009FA9A = temp_a2_2;
                *(s16 *)0x8009FAAE = temp_a2_2;
                temp_a0_2 = sp38 - temp_a3;
                var_t1 = temp_a0_2;
                var_t2 = temp_a1_2;
                temp_v1_2 = sp48 + temp_a3;
                *(void *)0x8009FA9E = (s16) (sp40 + temp_a3);
                *(void *)0x8009FA98 = temp_a0_2;
                *(void *)0x8009FA9C = temp_a0_2;
                *(void *)0x8009FAA2 = temp_a1_2;
                *(void *)0x8009FAA4 = temp_v1_2;
                *(void *)0x8009FAA6 = temp_a1_2;
                *(s16 *)0x8009FAA8 = temp_v1_2;
                *(void *)0x8009FAA0 = (s16) (sp48 - temp_a3);
                *(s16 *)0x8009FAAA = temp_fp - temp_a3;
                *(s16 *)0x8009FAAC = sp38 + temp_a3;
                var_t0_2 = temp_v1_2 + 0xB4;
            } else {
                temp_a0_3 = temp_fp - temp_a3;
                temp_a2_3 = sp38 - temp_a3;
                var_t1 = temp_a2_3;
                temp_a1_3 = sp40 + temp_a3;
                var_t2 = temp_a1_3;
                *(void *)0x8009FA98 = temp_a2_3;
                *(void *)0x8009FA9A = temp_a1_3;
                *(void *)0x8009FA9E = temp_a1_3;
                *(void *)0x8009FAAC = temp_a2_3;
                temp_v1_3 = sp48 + temp_a3;
                var_t0 = temp_v1_3;
                var_t3 = temp_a0_3;
                *(void *)0x8009FA9C = (s16) (sp38 + temp_a3);
                *(void *)0x8009FAA2 = (s16) (temp_fp + temp_a3);
                *(void *)0x8009FAA0 = temp_v1_3;
                *(void *)0x8009FAA4 = temp_v1_3;
                *(void *)0x8009FAA6 = temp_a0_3;
                *(void *)0x8009FAA8 = (s16) (sp48 - temp_a3);
                *(void *)0x8009FAAA = temp_a0_3;
                var_v0_3 = sp40 - temp_a3;
                goto block_17;
            }
        }
    } else {
        temp_a1_4 = temp_fp + temp_a3;
        if (sp40 == temp_fp) {
            temp_a0_4 = temp_fp - temp_a3;
            temp_a2_4 = sp48 - temp_a3;
            var_t1 = temp_a2_4;
            var_t2 = temp_a1_4;
            temp_v1_4 = sp38 + temp_a3;
            var_t3 = temp_a0_4;
            saved_reg_gp->unk14DC = 4;
            *(void *)0x8009FA98 = temp_a2_4;
            *(void *)0x8009FA9A = temp_a1_4;
            *(void *)0x8009FA9C = temp_v1_4;
            *(void *)0x8009FA9E = temp_a1_4;
            *(void *)0x8009FAA0 = temp_v1_4;
            *(void *)0x8009FAA2 = temp_a0_4;
            *(void *)0x8009FAA4 = temp_a2_4;
            *(void *)0x8009FAA6 = temp_a0_4;
            var_t0_2 = temp_v1_4 + 0xB4;
        } else {
            temp_a2_5 = temp_fp - temp_a3;
            if (temp_fp < sp40) {
                temp_a1_5 = sp40 + temp_a3;
                temp_v1_5 = sp48 - temp_a3;
                var_t1 = temp_v1_5;
                var_t3 = temp_a2_5;
                var_t2 = temp_a1_5;
                temp_a0_5 = sp38 + temp_a3;
                *(void *)0x8009FA9E = (s16) (temp_fp + temp_a3);
                *(void *)0x8009FA98 = temp_v1_5;
                *(void *)0x8009FA9A = temp_a2_5;
                *(void *)0x8009FA9C = temp_v1_5;
                *(void *)0x8009FAA0 = (s16) (sp38 - temp_a3);
                *(void *)0x8009FAA2 = temp_a1_5;
                *(void *)0x8009FAA4 = temp_a0_5;
                *(void *)0x8009FAA6 = temp_a1_5;
                *(void *)0x8009FAA8 = temp_a0_5;
                *(void *)0x8009FAAE = temp_a2_5;
                *(void *)0x8009FAAA = (s16) (sp40 - temp_a3);
                *(void *)0x8009FAAC = (s16) (sp48 + temp_a3);
                var_t0_2 = temp_a0_5 + 0xB4;
            } else {
                temp_v1_6 = temp_fp + temp_a3;
                temp_a2_6 = sp48 - temp_a3;
                var_t1 = temp_a2_6;
                var_t2 = temp_v1_6;
                temp_a0_6 = sp38 + temp_a3;
                var_t0 = temp_a0_6;
                *(void *)0x8009FA98 = temp_a2_6;
                *(void *)0x8009FA9A = temp_v1_6;
                *(void *)0x8009FA9E = temp_v1_6;
                *(void *)0x8009FAA0 = temp_a0_6;
                *(void *)0x8009FAA4 = temp_a0_6;
                *(void *)0x8009FAAC = temp_a2_6;
                temp_a1_6 = sp40 - temp_a3;
                var_t3 = temp_a1_6;
                *(void *)0x8009FA9C = (s16) (sp48 + temp_a3);
                *(void *)0x8009FAA2 = (s16) (sp40 + temp_a3);
                *(void *)0x8009FAA6 = temp_a1_6;
                *(void *)0x8009FAAA = temp_a1_6;
                *(void *)0x8009FAA8 = (s16) (sp38 - temp_a3);
                var_v0_3 = temp_fp - temp_a3;
block_17:
                *(void *)0x8009FAAE = var_v0_3;
block_18:
                var_t0_2 = var_t0 + 0xB4;
            }
        }
    }
    sp20 = 0;
    xbuild_80063f44((s32) (var_t1 + 0x7E4B) >> 9, (s32) (var_t0_2 + 0x80FF) >> 9, (s32) (0x7E4B - var_t2) >> 9, (s32) (0x80FF - (var_t3 - 0xB4)) >> 9, 0x80106138, &sp20);
    if (sp20 <= 0) {
        var_v0 = -2;
        goto block_117;
    }
    if (auto_func_80021e98(arg0, 0x80106138, sp20) != 0) {
        if ((arg1 << 0x10) != 0) {
            arg0->unk16 = temp_fp;
            arg0->unk14 = (s16) (u16) sp38;
            if ((recovered_func_8002225c(arg0, 0) << 0x10) != 0) {
                arg0->unk14 = (s16) (u16) sp48;
                arg0->unk16 = (s16) (u16) sp40;
                var_v0_2 = 1;
                if ((recovered_func_8002225c(arg0, 0) << 0x10) != 0) {
                    goto block_25;
                }
                goto block_119;
            }
            goto block_118;
        }
block_25:
        var_v0 = -2;
        goto block_117;
    }
    var_s1 = 0;
    temp_s0 = (arg0->unk12 * 0x68) + 0x801575A0;
    if (saved_reg_gp->unk14DC > 0) {
        temp_a0_7 = temp_s0;
loop_28:
        M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $s2, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
        var_v0_4 = 0;
        if (xbuild_800202f8(temp_a0_7, 0, arg0) >= sp28) {
            M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
            M2C_ERROR(/* unknown instruction: mtc2 $s2, $14 */);
            M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
            M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
            var_v0_4 = 0;
            if (xbuild_800202f8(temp_s0, 3, arg0) >= sp28) {
                M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
                M2C_ERROR(/* unknown instruction: mtc2 $s2, $14 */);
                M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
                M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
                var_v0_4 = 0;
                if (xbuild_800202f8(temp_s0, 2, arg0) >= sp28) {
                    M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
                    M2C_ERROR(/* unknown instruction: mtc2 $s2, $14 */);
                    M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
                    M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
                    var_v0_4 = xbuild_800202f8(temp_s0, 1, arg0) >= sp28;
                }
            }
        }
        var_s1 += 1;
        if (var_v0_4 != 0) {
            if (var_s1 >= saved_reg_gp->unk14DC) {
                return 0;
            }
            goto loop_28;
        }
        var_s7 = 0;
        if (sp20 > 0) {
            var_v0_5 = 0 * 2;
loop_37:
            temp_s0_2 = ((var_v0_5 + 0x80100000)->unk6138 * 0x68) + 0x801575A0;
            if ((((xbuild_800202f8(temp_s0_2, 0, arg0) << 0x10) == 0) || ((xbuild_8001fac0(temp_s0_2, 0, 1) << 0x10) == 0)) && (((xbuild_800202f8(temp_s0_2, 1, arg0) << 0x10) == 0) || ((xbuild_8001fac0(temp_s0_2, 1, 3) << 0x10) == 0)) && (((xbuild_800202f8(temp_s0_2, 2, arg0) << 0x10) == 0) || ((xbuild_8001fac0(temp_s0_2, 3, 2) << 0x10) == 0)) && (((xbuild_800202f8(temp_s0_2, 3, arg0) << 0x10) == 0) || ((xbuild_8001fac0(temp_s0_2, 2, 0) << 0x10) == 0))) {
                var_s7 += 1;
                var_v0_5 = var_s7 * 2;
                if (var_s7 < sp20) {
                    goto loop_37;
                }
            }
        }
        if (var_s7 == sp20) {
            temp_v0 = xbuild_800642a8(sp38, sp40, 0x80106138, var_s7);
            if (temp_v0 >= 0) {
                arg0->unk12 = temp_v0;
                goto block_49;
            }
            goto block_116;
        }
        if ((arg1 << 0x10) != 0) {
            var_s5 = 0x7FFFFFFF;
            sp68 = sp38 - sp48;
            sp70 = sp40 - temp_fp;
            sp50 = sp48 - (sp68 << 8);
            sp58 = temp_fp - (sp70 << 8);
            var_s6 = 0;
            if (var_s7 < sp20) {
                var_v0_6 = var_s7 * 2;
                do {
                    temp_s3 = (var_v0_6 + 0x80100000)->unk6138;
                    temp_s0_3 = (temp_s3 * 0x68) + 0x801575A0;
                    if ((xbuild_800202f8(temp_s0_3, 0, arg0) << 0x10) != 0) {
                        var_s1_2 = 0;
                        if (saved_reg_gp->unk14DC > 0) {
                            var_s2 = (var_s6 * 2) + 0x8009FAB0;
                            do {
                                if ((auto_func_8001fda4(temp_s0_3, 0, 1, var_s1_2) << 0x10) != 0) {
                                    auto_trap_80021fdc(temp_s0_3, temp_s0_3 + 8, var_s1_2, sp48, (s32) temp_fp, &sp30, &sp34);
                                    temp_v0_2 = xbuild_80044560(sp30, sp34, sp50, sp58);
                                    if (temp_v0_2 < var_s5) {
                                        var_s5 = temp_v0_2;
                                        var_s2 = (s16 *)0x8009FAB2;
                                        *(s16 *)0x8009FAB0 = temp_s3;
                                        *(s16 *)0x8009FAD0 = 0;
                                        var_s6 = 1;
                                    } else {
                                        temp_v0_3 = var_s6 * 2;
                                        if (temp_v0_2 == var_s5) {
                                            *var_s2 = temp_s3;
                                            var_s2 += 2;
                                            var_s6 += 1;
                                            (temp_v0_3 + 0x800A0000)->unk-530 = 0;
                                        }
                                    }
                                }
                                var_s1_2 += 1;
                            } while (var_s1_2 < saved_reg_gp->unk14DC);
                        }
                    }
                    if ((xbuild_800202f8(temp_s0_3, 1, arg0) << 0x10) != 0) {
                        var_s1_3 = 0;
                        if (saved_reg_gp->unk14DC > 0) {
                            do {
                                if ((auto_func_8001fda4(temp_s0_3, 1, 3, var_s1_3) << 0x10) != 0) {
                                    auto_trap_80021fdc(temp_s0_3 + 8, temp_s0_3 + 0x18, var_s1_3, sp48, (s32) temp_fp, &sp30, &sp34);
                                    temp_v0_4 = xbuild_80044560(sp30, sp34, sp50, sp58);
                                    if (temp_v0_4 < var_s5) {
                                        var_s5 = temp_v0_4;
                                        *(void *)0x8009FAB0 = temp_s3;
                                        *(void *)0x8009FAD0 = 1;
                                        var_s6 = 1;
                                    } else {
                                        temp_v1_7 = var_s6 * 2;
                                        if (temp_v0_4 == var_s5) {
                                            var_s6 += 1;
                                            *(0x8009FAB0 + temp_v1_7) = temp_s3;
                                            (temp_v1_7 + 0x800A0000)->unk-530 = 1;
                                        }
                                    }
                                }
                                var_s1_3 += 1;
                            } while (var_s1_3 < saved_reg_gp->unk14DC);
                        }
                    }
                    if ((xbuild_800202f8(temp_s0_3, 2, arg0) << 0x10) != 0) {
                        var_s1_4 = 0;
                        if (saved_reg_gp->unk14DC > 0) {
                            do {
                                if ((auto_func_8001fda4(temp_s0_3, 3, 2, var_s1_4) << 0x10) != 0) {
                                    auto_trap_80021fdc(temp_s0_3 + 0x18, temp_s0_3 + 0x10, var_s1_4, sp48, (s32) temp_fp, &sp30, &sp34);
                                    temp_v0_5 = xbuild_80044560(sp30, sp34, sp50, sp58);
                                    if (temp_v0_5 < var_s5) {
                                        var_s5 = temp_v0_5;
                                        *(void *)0x8009FAB0 = temp_s3;
                                        *(void *)0x8009FAD0 = 2;
                                        var_s6 = 1;
                                    } else {
                                        temp_v1_8 = var_s6 * 2;
                                        if (temp_v0_5 == var_s5) {
                                            var_s6 += 1;
                                            *(0x8009FAB0 + temp_v1_8) = temp_s3;
                                            (temp_v1_8 + 0x800A0000)->unk-530 = 2;
                                        }
                                    }
                                }
                                var_s1_4 += 1;
                            } while (var_s1_4 < saved_reg_gp->unk14DC);
                        }
                    }
                    if ((xbuild_800202f8(temp_s0_3, 3, arg0) << 0x10) != 0) {
                        var_s1_5 = 0;
                        if (saved_reg_gp->unk14DC > 0) {
                            do {
                                if ((auto_func_8001fda4(temp_s0_3, 2, 0, var_s1_5) << 0x10) != 0) {
                                    auto_trap_80021fdc(temp_s0_3 + 0x10, temp_s0_3, var_s1_5, sp48, (s32) temp_fp, &sp30, &sp34);
                                    temp_v0_6 = xbuild_80044560(sp30, sp34, sp50, sp58);
                                    if (temp_v0_6 < var_s5) {
                                        var_s5 = temp_v0_6;
                                        *(void *)0x8009FAB0 = temp_s3;
                                        *(void *)0x8009FAD0 = 3;
                                        var_s6 = 1;
                                    } else {
                                        temp_v1_9 = var_s6 * 2;
                                        if (temp_v0_6 == var_s5) {
                                            var_s6 += 1;
                                            *(0x8009FAB0 + temp_v1_9) = temp_s3;
                                            (temp_v1_9 + 0x800A0000)->unk-530 = 3;
                                        }
                                    }
                                }
                                var_s1_5 += 1;
                            } while (var_s1_5 < saved_reg_gp->unk14DC);
                        }
                    }
                    var_s7 += 1;
                    var_v0_6 = var_s7 * 2;
                } while (var_s7 < sp20);
            }
            sp60 = 0;
            var_s3 = 0;
            var_s2_2 = 0;
            var_s5_2 = 0;
            var_s0 = 0;
            if (var_s6 > 0) {
                var_a0_2 = 0 * 2;
loop_92:
                temp_v0_7 = (var_a0_2 + 0x800A0000)->unk-550 * 0x68;
                temp_s0_4 = temp_v0_7 + 0x801575A0;
                temp_v1_10 = (var_a0_2 + 0x800A0000)->unk-530;
                if (temp_v1_10 != 1) {
                    if (temp_v1_10 < 2) {
                        var_v0_7 = 0 - var_s3;
                        if (temp_v1_10 != 0) {

                        } else {
                            var_a0_3 = temp_s0_4->unk4;
                            var_v0_8 = temp_s0_4->unkC;
                            var_s2_2 = *(0x801575A0 + temp_v0_7) - temp_s0_4->unk8;
                            goto block_103;
                        }
                    } else if (temp_v1_10 != 2) {
                        var_v0_7 = 0 - var_s3;
                        if (temp_v1_10 != 3) {

                        } else {
                            var_a0_3 = temp_s0_4->unk14;
                            var_v0_8 = temp_s0_4->unk4;
                            var_s2_2 = temp_s0_4->unk10 - *(0x801575A0 + temp_v0_7);
                            goto block_103;
                        }
                    } else {
                        var_a0_3 = temp_s0_4->unk1C;
                        var_v0_8 = temp_s0_4->unk14;
                        var_s2_2 = temp_s0_4->unk18 - temp_s0_4->unk10;
                        goto block_103;
                    }
                } else {
                    var_a0_3 = temp_s0_4->unkC;
                    var_v0_8 = temp_s0_4->unk1C;
                    var_s2_2 = temp_s0_4->unk8 - temp_s0_4->unk18;
block_103:
                    var_s3 = var_a0_3 - var_v0_8;
                    var_v0_7 = 0 - var_s3;
                }
                temp_lo = (var_v0_7 - sp68) * (0 - sp70);
                temp_v0_8 = xbuild_8009d5b4(var_s2_2, var_s3, temp_lo);
                temp_v0_9 = auto_leaf_80044584(temp_v0_8, var_s2_2, var_s3);
                temp_s3_2 = (s32) (var_s3 << 0xE) / temp_v0_9;
                temp_s2 = (s32) (var_s2_2 << 0xE) / temp_v0_9;
                temp_v0_10 = xbuild_8009d5b4(sp68, sp70);
                temp_v1_11 = auto_leaf_80044584(temp_v0_10, sp68, sp70);
                var_s0_2 = temp_v0_10 - temp_v0_8;
                if (var_s0_2 < 0) {
                    var_s0_2 = 0 - var_s0_2;
                }
                var_s1_6 = var_s0_2 & 0x7FF;
                var_s0 = temp_s2;
                sp60 = 0 - temp_s3_2;
                if (var_s1_6 >= 0x400) {
                    var_s1_6 = 0x7FF - var_s1_6;
                }
                temp_v1_12 = (s32) (((s32) (temp_v1_11 * ((((0x400 - var_s1_6) & 0xFFF) * 4) + 0x80090000)->unk-6E4) >> 0x10) * 0xFF00) >> 0x10;
                if ((temp_lo - ((0 - sp68) * (var_s2_2 - sp70))) < 0) {
                    var_t0_3 = (0 - var_s0) * temp_v1_12;
                    var_lo = sp60 * temp_v1_12;
                } else {
                    var_t0_3 = var_s0 * temp_v1_12;
                    var_lo = temp_s3_2 * temp_v1_12;
                }
                var_s2_2 = var_t0_3 >> 0xE;
                var_s3 = var_lo >> 0xE;
                arg0->unk14 = (s16) (sp48 + var_s2_2);
                arg0->unk16 = (s16) (temp_fp + var_s3);
                var_s5_2 += 1;
                if ((recovered_func_8002225c(arg0, 0) << 0x10) != 0) {
                    var_a0_2 = var_s5_2 * 2;
                    if (var_s5_2 >= var_s6) {
                        goto block_113;
                    }
                    goto loop_92;
                }
                goto block_118;
            }
block_113:
            arg0->unk16 = temp_fp;
            arg0->unk14 = (s16) (u16) sp38;
            if ((recovered_func_8002225c(arg0, 0) << 0x10) != 0) {
                arg0->unk14 = (s16) (u16) sp48;
                arg0->unk16 = (s16) (u16) sp40;
                if ((recovered_func_8002225c(arg0, 0) << 0x10) != 0) {
                    arg0->unk14 = (s16) (sp48 + (sp60 >> 0xC));
                    arg0->unk16 = (s16) (temp_fp + (var_s0 >> 0xC));
                    var_v0_2 = 1;
                    if ((recovered_func_8002225c(arg0, 0) << 0x10) != 0) {
                        goto block_116;
                    }
                    goto block_119;
                }
            }
block_118:
            var_v0_2 = 1;
block_119:
            arg0->unk2C = (s32) (arg0->unk14 << 0x10);
            arg0->unk30 = (s32) (arg0->unk16 << 0x10);
            return var_v0_2;
        }
block_116:
        var_v0 = -1;
block_117:
        arg0->unk2C = arg0->unk38;
        arg0->unk30 = arg0->unk3C;
        arg0->unk34 = arg0->unk40;
        arg0->unk14 = arg0->unk3A;
        arg0->unk16 = arg0->unk3E;
        arg0->unk18 = arg0->unk42;
        return var_v0;
    }
block_49:
    return 0;
}
