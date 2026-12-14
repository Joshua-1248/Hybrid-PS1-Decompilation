/* Unverified M2C draft; not matching C. */
s32 xbuild_8001fac0(s32 arg0, s32 arg1, s32 arg2) {
    s16 temp_t3;
    s16 temp_t4;
    s16 temp_t6;
    s16 temp_t7;
    s16 var_a1_2;
    s16 var_a2_2;
    s16 var_a3;
    s16 var_t0;
    s16 var_v1_2;
    s32 temp_a1_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_t1;
    s32 var_t5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    void *temp_a0;
    void *temp_a1;
    void *var_t2;

    var_t5 = 0;
    temp_a1 = arg0 + ((s32) (arg1 << 0x10) >> 0xD);
    temp_a0 = arg0 + ((s32) (arg2 << 0x10) >> 0xD);
    temp_t7 = temp_a1->unk0;
    temp_t4 = temp_a1->unk4;
    temp_t6 = temp_a0->unk0;
    temp_t3 = temp_a0->unk4;
    if ((s16) saved_reg_gp->unk14DC > 0) {
        var_t2 = (void *)0x8009FA98;
loop_2:
        var_t1 = var_t5 + 1;
        if (var_t1 == (s16) saved_reg_gp->unk14DC) {
            var_t1 = 0;
        }
        M2C_ERROR(/* unknown instruction: mtc2 $t9, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $s0, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $a0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_a2 = sp0;
        M2C_ERROR(/* unknown instruction: mtc2 $t9, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $a0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_a1 = sp0;
        if (var_a2 < 0) {
            var_a2 = -1;
        } else if (var_a2 != 0) {
            var_a2 = 1;
        }
        if (var_a1 < 0) {
            var_a1 = -1;
        } else if (var_a1 != 0) {
            var_a1 = 1;
        }
        if (var_a2 != 0) {
            if (var_a1 != 0) {
                if (var_a2 != var_a1) {
                    goto block_15;
                }
                goto block_48;
            }
            goto block_16;
        }
block_15:
block_16:
        M2C_ERROR(/* unknown instruction: mtc2 $s1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $t9, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $s0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_v1 = sp0;
        M2C_ERROR(/* unknown instruction: mtc2 $s1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $a0, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_v0_2 = sp0;
        if (var_v1 < 0) {
            var_v1 = -1;
        } else if (var_v1 != 0) {
            var_v1 = 1;
        }
        if (var_v0_2 < 0) {
            var_v0_2 = -1;
        } else if (var_v0_2 != 0) {
            var_v0_2 = 1;
        }
        if (var_v1 == var_v0_2) {
            if (var_v1 == 0) {
                if ((var_a2 | var_a1) == 0) {
                    if (temp_t4 == temp_t3) {
                        var_t0 = temp_t7;
                        if (temp_t7 < temp_t6) {
                            var_a3 = temp_t6;
                        } else {
                            var_t0 = temp_t6;
                            var_a3 = temp_t7;
                        }
                        var_a1_2 = (s16) var_t2->unk0;
                        var_v1_2 = *(0x8009FA98 + (var_t1 * 4));
                        var_a2_2 = var_a1_2;
                        if (var_a1_2 >= var_v1_2) {
                            var_a2_2 = var_v1_2;
                            goto block_38;
                        }
                    } else {
                        var_t0 = temp_t4;
                        if (temp_t4 < temp_t3) {
                            var_a3 = temp_t3;
                        } else {
                            var_t0 = temp_t3;
                            var_a3 = temp_t4;
                        }
                        var_a1_2 = var_t2->unk2;
                        var_v1_2 = ((var_t1 * 4) + 0x8009FA98)->unk2;
                        var_a2_2 = var_a1_2;
                        if (var_a1_2 >= var_v1_2) {
                            var_a2_2 = var_v1_2;
block_38:
                            var_v1_2 = var_a1_2;
                        }
                    }
                    temp_a1_2 = var_v1_2 < var_t0;
                    if ((var_a2_2 < var_t0) || (var_v0 = 1, ((var_a3 < var_a2_2) != 0))) {
                        var_v0_3 = var_t0 < var_a2_2;
                        if ((temp_a1_2 != 0) || (var_v0_3 = var_t0 < var_a2_2, ((var_a3 < var_v1_2) != 0))) {
                            if ((var_v0_3 != 0) || (var_v0 = 1, (temp_a1_2 != 0))) {
                                if (var_a3 >= var_a2_2) {
                                    var_t5 += 1;
                                    if (temp_a1_2 == 0) {
                                        goto block_47;
                                    }
                                    goto block_49;
                                }
                                goto block_48;
                            }
                            /* Duplicate return node #51. Try simplifying control flow for better match */
                            return var_v0;
                        }
                        goto block_47;
                    }
                    /* Duplicate return node #51. Try simplifying control flow for better match */
                    return var_v0;
                }
                goto block_47;
            }
block_48:
            var_t5 += 1;
block_49:
            var_t2 += 4;
            if (var_t5 >= (s16) saved_reg_gp->unk14DC) {
                goto block_50;
            }
            goto loop_2;
        }
block_47:
        return 1;
    }
block_50:
    var_v0 = 0;
    return var_v0;
}
