/* Unverified M2C draft; not matching C. */
s32 auto_func_800206f4(void *, ?, s32);             /* extern */
? auto_func_800209cc(void *, s16, s32, ?);          /* extern */
s32 auto_leaf_80044584(s32, s32, s32);              /* extern */
s32 xbuild_8001fac0(void *, ?, ?);                  /* extern */
s32 xbuild_8001ffb0(void *, ?, void *);             /* extern */
? xbuild_80063f44(s32, s32, s32, s32, s32, s32 *);  /* extern */
s16 xbuild_800642a8(s32, s32, ?, s32);              /* extern */
s32 xbuild_8009d5b4(s32, s32);                      /* extern */

s32 auto_trap_800211cc(void *arg0) {
    s32 sp18;
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s32 sp40;
    s32 *sp48;
    s16 temp_a0;
    s16 temp_a0_10;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a0_4;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a0_8;
    s16 temp_a0_9;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_a1_3;
    s16 temp_a1_4;
    s16 temp_a1_5;
    s16 temp_a1_6;
    s16 temp_a1_7;
    s16 temp_a1_8;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_a2_3;
    s16 temp_a2_4;
    s16 temp_a2_5;
    s16 temp_a2_6;
    s16 temp_a2_7;
    s16 temp_a2_8;
    s16 temp_fp;
    s16 temp_s3;
    s16 temp_s7;
    s16 temp_t3;
    s16 temp_v0_3;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 var_a0;
    s16 var_a3;
    s16 var_s0;
    s16 var_t0;
    s16 var_t0_2;
    s16 var_t1;
    s16 var_t2;
    s16 var_v0_2;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_t0_3;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v0_4;
    void *temp_a0_7;
    void *temp_s0_2;
    void *temp_s0_3;

    temp_t3 = arg0->unk14;
    sp28 = (s32) temp_t3;
    saved_reg_gp->unk14DC = 6;
    sp30 = (s32) arg0->unk16;
    temp_fp = arg0->unk3A;
    temp_s7 = arg0->unk3E;
    temp_s3 = arg0->unk1C;
    if (temp_t3 == temp_fp) {
        saved_reg_gp->unk14DC = 4;
        if (sp30 == temp_s7) {
            goto block_2;
        }
        temp_a0 = temp_s7 + temp_s3;
        if (sp30 < temp_s7) {
            temp_a1 = sp28 - temp_s3;
            var_a3 = temp_a1;
            *(s16 *)0x8009FA98 = temp_a1;
            *(s16 *)0x8009FA9C = temp_a1;
            temp_a2 = sp30 - temp_s3;
            var_t2 = temp_a2;
            *(s16 *)0x8009FA9A = temp_a2;
            *(s16 *)0x8009FA9E = temp_a0;
            *(s16 *)0x8009FAA2 = temp_a0;
            *(s16 *)0x8009FAA6 = temp_a2;
            var_t1 = temp_a0;
        } else {
            temp_a2_2 = temp_s7 - temp_s3;
            temp_a1_2 = sp28 - temp_s3;
            var_a3 = temp_a1_2;
            var_t2 = temp_a2_2;
            *(void *)0x8009FA98 = temp_a1_2;
            *(void *)0x8009FA9A = temp_a2_2;
            *(void *)0x8009FA9C = temp_a1_2;
            *(void *)0x8009FAA6 = temp_a2_2;
            temp_a0_2 = sp30 + temp_s3;
            var_t1 = temp_a0_2;
            *(void *)0x8009FA9E = temp_a0_2;
            *(void *)0x8009FAA2 = temp_a0_2;
        }
        temp_v1 = sp28 + temp_s3;
        *(s16 *)0x8009FAA0 = temp_v1;
        *(s16 *)0x8009FAA4 = temp_v1;
        var_t0 = temp_v1;
        goto block_20;
    }
    if (temp_t3 < temp_fp) {
        if (sp30 == temp_s7) {
            temp_a2_3 = temp_fp + temp_s3;
            var_t0_2 = temp_a2_3;
            temp_a1_3 = sp30 - temp_s3;
            var_t2 = temp_a1_3;
            *(void *)0x8009FA98 = temp_a2_3;
            *(void *)0x8009FA9A = temp_a1_3;
            *(void *)0x8009FA9E = temp_a1_3;
            *(void *)0x8009FAA4 = temp_a2_3;
            temp_v1_2 = sp28 - temp_s3;
            var_a3 = temp_v1_2;
            *(void *)0x8009FA9C = temp_v1_2;
            *(void *)0x8009FAA0 = temp_v1_2;
            var_a0 = sp30 + temp_s3;
            var_t1 = var_a0;
            goto block_15;
        }
        temp_a2_4 = sp30 - temp_s3;
        if (sp30 < temp_s7) {
            var_t2 = temp_a2_4;
            temp_a1_4 = temp_s7 + temp_s3;
            temp_v1_3 = temp_fp + temp_s3;
            *(void *)0x8009FA9A = temp_a2_4;
            *(s16 *)0x8009FAAE = temp_a2_4;
            temp_a0_3 = sp28 - temp_s3;
            var_a3 = temp_a0_3;
            var_t1 = temp_a1_4;
            *(void *)0x8009FA98 = temp_a0_3;
            *(void *)0x8009FA9C = temp_a0_3;
            *(void *)0x8009FAA2 = temp_a1_4;
            *(void *)0x8009FAA4 = temp_v1_3;
            *(void *)0x8009FAA6 = temp_a1_4;
            *(s16 *)0x8009FAA8 = temp_v1_3;
            *(void *)0x8009FA9E = (s16) (sp30 + temp_s3);
            *(void *)0x8009FAA0 = (s16) (temp_fp - temp_s3);
            *(s16 *)0x8009FAAA = temp_s7 - temp_s3;
            *(s16 *)0x8009FAAC = sp28 + temp_s3;
            var_t0_3 = temp_v1_3 + 0xB4;
        } else {
            temp_v1_4 = temp_fp + temp_s3;
            temp_a0_4 = temp_s7 - temp_s3;
            temp_a2_5 = sp28 - temp_s3;
            var_a3 = temp_a2_5;
            *(void *)0x8009FA98 = temp_a2_5;
            *(void *)0x8009FAAC = temp_a2_5;
            temp_a1_5 = sp30 + temp_s3;
            var_t1 = temp_a1_5;
            var_t0 = temp_v1_4;
            var_t2 = temp_a0_4;
            *(void *)0x8009FA9A = temp_a1_5;
            *(void *)0x8009FA9E = temp_a1_5;
            *(void *)0x8009FAA0 = temp_v1_4;
            *(void *)0x8009FAA4 = temp_v1_4;
            *(void *)0x8009FAA6 = temp_a0_4;
            *(void *)0x8009FAAA = temp_a0_4;
            *(void *)0x8009FA9C = (s16) (sp28 + temp_s3);
            *(void *)0x8009FAA2 = (s16) (temp_s7 + temp_s3);
            *(void *)0x8009FAA8 = (s16) (temp_fp - temp_s3);
            var_v0_2 = sp30 - temp_s3;
            goto block_19;
        }
    } else if (sp30 == temp_s7) {
        temp_a2_6 = temp_fp - temp_s3;
        var_a3 = temp_a2_6;
        temp_a1_6 = sp30 + temp_s3;
        var_t1 = temp_a1_6;
        *(void *)0x8009FA98 = temp_a2_6;
        *(void *)0x8009FA9A = temp_a1_6;
        *(void *)0x8009FA9E = temp_a1_6;
        *(void *)0x8009FAA4 = temp_a2_6;
        temp_v1_5 = sp28 + temp_s3;
        var_t0_2 = temp_v1_5;
        *(void *)0x8009FA9C = temp_v1_5;
        *(void *)0x8009FAA0 = temp_v1_5;
        var_a0 = sp30 - temp_s3;
        var_t2 = var_a0;
block_15:
        saved_reg_gp->unk14DC = 4;
        *(void *)0x8009FAA2 = var_a0;
        *(void *)0x8009FAA6 = var_a0;
        var_t0_3 = var_t0_2 + 0xB4;
    } else {
        temp_v1_6 = temp_fp - temp_s3;
        if (temp_s7 < sp30) {
            var_a3 = temp_v1_6;
            temp_a2_7 = temp_s7 - temp_s3;
            var_t2 = temp_a2_7;
            temp_a1_7 = sp30 + temp_s3;
            var_t1 = temp_a1_7;
            *(void *)0x8009FA98 = temp_v1_6;
            *(void *)0x8009FA9A = temp_a2_7;
            *(void *)0x8009FA9C = temp_v1_6;
            *(void *)0x8009FAA2 = temp_a1_7;
            *(void *)0x8009FAA6 = temp_a1_7;
            *(void *)0x8009FAAE = temp_a2_7;
            temp_a0_5 = sp28 + temp_s3;
            *(void *)0x8009FA9E = (s16) (temp_s7 + temp_s3);
            *(void *)0x8009FAA0 = (s16) (sp28 - temp_s3);
            *(void *)0x8009FAA4 = temp_a0_5;
            *(void *)0x8009FAA8 = temp_a0_5;
            *(void *)0x8009FAAA = (s16) (sp30 - temp_s3);
            *(void *)0x8009FAAC = (s16) (temp_fp + temp_s3);
            var_t0_3 = temp_a0_5 + 0xB4;
        } else {
            temp_a2_8 = temp_fp - temp_s3;
            var_a3 = temp_a2_8;
            temp_v1_7 = temp_s7 + temp_s3;
            var_t1 = temp_v1_7;
            *(void *)0x8009FA98 = temp_a2_8;
            *(void *)0x8009FA9A = temp_v1_7;
            *(void *)0x8009FA9E = temp_v1_7;
            *(void *)0x8009FAAC = temp_a2_8;
            temp_a0_6 = sp28 + temp_s3;
            var_t0 = temp_a0_6;
            *(void *)0x8009FAA0 = temp_a0_6;
            *(void *)0x8009FAA4 = temp_a0_6;
            temp_a1_8 = sp30 - temp_s3;
            var_t2 = temp_a1_8;
            *(void *)0x8009FA9C = (s16) (temp_fp + temp_s3);
            *(void *)0x8009FAA2 = (s16) (sp30 + temp_s3);
            *(void *)0x8009FAA6 = temp_a1_8;
            *(void *)0x8009FAAA = temp_a1_8;
            *(void *)0x8009FAA8 = (s16) (sp28 - temp_s3);
            var_v0_2 = temp_s7 - temp_s3;
block_19:
            *(void *)0x8009FAAE = var_v0_2;
block_20:
            var_t0_3 = var_t0 + 0xB4;
        }
    }
    xbuild_80063f44((s32) (var_a3 + 0x7E4B) >> 9, (s32) (var_t0_3 + 0x80FF) >> 9, (s32) (0x7E4B - var_t1) >> 9, (s32) (0x80FF - (var_t2 - 0xB4)) >> 9, 0x80106138, &sp18);
    if (sp18 <= 0) {
        var_v0 = -2;
        goto block_65;
    }
    var_s4 = auto_func_800206f4(arg0, 0x80106138, sp18);
    if (var_s4 == 0) {
        temp_s1 = sp28 - temp_fp;
        temp_s0 = sp30 - temp_s7;
        temp_v0 = xbuild_8009d5b4(temp_s1, temp_s0);
        temp_v0_2 = auto_leaf_80044584(temp_v0, temp_s1, temp_s0);
        if (temp_s3 < temp_v0_2) {
            temp_s6 = (temp_v0_2 / temp_s3) - 1;
            if (temp_s6 > 0) {
                var_s0 = temp_s3;
                sp38 = (s32) arg0->unk14;
                var_s1 = 0;
                sp40 = (s32) arg0->unk16;
                if (temp_s6 > 0) {
                    sp48 = (temp_v0 * 4) + 0x8008F91C;
loop_28:
                    arg0->unk14 = (s16) (temp_fp + ((s32) (*sp48 * var_s0) >> 0xF));
                    arg0->unk16 = (s16) (temp_s7 + ((s32) (*(0x8008F91C + (((0x400 - temp_v0) & 0xFFF) * 4)) * var_s0) >> 0xF));
                    var_s4 = auto_func_800206f4(arg0, 0x80106138, sp18);
                    if (var_s4 == 0) {
                        var_s1 += 1;
                        var_s0 += temp_s3;
                        if (var_s1 < temp_s6) {
                            goto loop_28;
                        }
                    }
                }
                arg0->unk14 = (s16) (u16) sp38;
                arg0->unk16 = (s16) (u16) sp40;
            }
        }
        var_s4_2 = 0;
        if (var_s4 != 0) {
            goto block_32;
        }
        temp_s0_2 = (arg0->unk12 * 0x68) + 0x801575A0;
        if (saved_reg_gp->unk14DC > 0) {
            temp_a0_7 = temp_s0_2;
loop_35:
            M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
            M2C_ERROR(/* unknown instruction: mtc2 $s1, $14 */);
            M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
            M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
            var_v0_3 = 0;
            if (xbuild_8001ffb0(temp_a0_7, 0, arg0) >= sp20) {
                M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
                M2C_ERROR(/* unknown instruction: mtc2 $s1, $14 */);
                M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
                M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
                var_v0_3 = 0;
                if (xbuild_8001ffb0(temp_s0_2, 3, arg0) >= sp20) {
                    M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
                    M2C_ERROR(/* unknown instruction: mtc2 $s1, $14 */);
                    M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
                    M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
                    var_v0_3 = 0;
                    if (xbuild_8001ffb0(temp_s0_2, 2, arg0) >= sp20) {
                        M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
                        M2C_ERROR(/* unknown instruction: mtc2 $s1, $14 */);
                        M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
                        M2C_ERROR(/* unknown instruction: swc2 $24, ($s3) */);
                        var_v0_3 = xbuild_8001ffb0(temp_s0_2, 1, arg0) >= sp20;
                    }
                }
            }
            var_s4_2 += 1;
            if (var_v0_3 != 0) {
                if (var_s4_2 >= saved_reg_gp->unk14DC) {
                    goto block_41;
                }
                goto loop_35;
            }
            var_s1_2 = 0;
            if (sp18 > 0) {
                var_v0_4 = 0 * 2;
loop_47:
                temp_s0_3 = ((var_v0_4 + 0x80100000)->unk6138 * 0x68) + 0x801575A0;
                if ((((0 - !(temp_s0_3->unk40 & 1)) == 0) || ((xbuild_8001fac0(temp_s0_3, 0, 1) << 0x10) == 0) || (xbuild_8001ffb0(temp_s0_3, 0, arg0) == 0)) && ((temp_s0_3->unk40 & 2) || ((xbuild_8001fac0(temp_s0_3, 1, 3) << 0x10) == 0) || (xbuild_8001ffb0(temp_s0_3, 1, arg0) == 0)) && ((temp_s0_3->unk40 & 4) || ((xbuild_8001fac0(temp_s0_3, 3, 2) << 0x10) == 0) || (xbuild_8001ffb0(temp_s0_3, 2, arg0) == 0)) && ((temp_s0_3->unk40 & 8) || ((xbuild_8001fac0(temp_s0_3, 2, 0) << 0x10) == 0) || (xbuild_8001ffb0(temp_s0_3, 3, arg0) == 0))) {
                    var_s1_2 += 1;
                    var_v0_4 = var_s1_2 * 2;
                    if (var_s1_2 < sp18) {
                        goto loop_47;
                    }
                }
            }
            if (var_s1_2 == sp18) {
                temp_v0_3 = xbuild_800642a8(sp28, sp30, 0x80106138, var_s1_2);
                if (temp_v0_3 >= 0) {
                    arg0->unk12 = temp_v0_3;
                    auto_func_800209cc(arg0, temp_v0_3, sp18, 0x80106138);
                    return 0;
                }
            }
            var_v0 = -1;
            goto block_65;
        }
block_41:
        temp_a0_8 = temp_s0_2->unk22;
        arg0->unk5A = temp_a0_8;
        temp_a0_9 = temp_a0_8 + 1 + arg0->unk56;
        temp_v0_4 = temp_a0_9 << 0x10;
        if (arg0->unk18 < temp_a0_9) {
            arg0->unk18 = temp_a0_9;
            arg0->unk34 = temp_v0_4;
            arg0->unk40 = temp_v0_4;
        }
        temp_a0_10 = temp_s0_2->unk20;
        arg0->unk58 = temp_a0_10;
        if (temp_a0_10 < arg0->unk18) {
            temp_v0_5 = temp_a0_10 << 0x10;
            arg0->unk18 = temp_a0_10;
            arg0->unk34 = temp_v0_5;
            arg0->unk40 = temp_v0_5;
        }
block_2:
        return 0;
    }
block_32:
    var_v0 = -2;
block_65:
    arg0->unk2C = arg0->unk38;
    arg0->unk30 = arg0->unk3C;
    arg0->unk34 = arg0->unk40;
    arg0->unk14 = arg0->unk3A;
    arg0->unk16 = arg0->unk3E;
    arg0->unk18 = arg0->unk42;
    return var_v0;
}
