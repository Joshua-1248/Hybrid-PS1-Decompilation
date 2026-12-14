/* Unverified M2C draft; not matching C. */
s32 xbuild_80064358(void *arg0, void *arg1, void *arg2, void *arg3) {
    s16 temp_a1;
    s16 temp_a1_2;
    s16 var_a0;
    s16 var_a2;
    s16 var_a3;
    s16 var_t0_2;
    s16 var_v1;
    s32 temp_a3;
    s32 var_t0;
    s32 var_t1;
    s32 var_t2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;

    M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v1, $13 */);
    M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
    var_t2 = sp0;
    M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v1, $13 */);
    M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
    var_t1 = sp0;
    if (var_t2 < 0) {
        var_t2 = -1;
    } else if (var_t2 > 0) {
        var_t2 = 1;
    }
    if (var_t1 < 0) {
        var_t1 = -1;
    } else if (var_t1 > 0) {
        var_t1 = 1;
    }
    if ((var_t2 == 0) || (var_t1 == 0) || (var_v0 = 0, (var_t2 != var_t1))) {
        M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v1, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_t0 = sp0;
        M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v1, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_v0_2 = sp0;
        if (var_t0 < 0) {
            var_t0 = -1;
        } else if (var_t0 > 0) {
            var_t0 = 1;
        }
        if (var_v0_2 < 0) {
            var_v0_2 = -1;
        } else if (var_v0_2 > 0) {
            var_v0_2 = 1;
        }
        if (var_t0 == var_v0_2) {
            var_v0 = 0;
            if (var_t0 == 0) {
                if ((var_t2 | var_t1) == 0) {
                    temp_a1 = arg0->unk4;
                    var_a0 = arg1->unk4;
                    if (temp_a1 == var_a0) {
                        var_a0 = (s16) arg0->unk0;
                        temp_a1_2 = (s16) arg1->unk0;
                        var_t0_2 = var_a0;
                        if (var_a0 < temp_a1_2) {
                            var_a0 = temp_a1_2;
                        } else {
                            var_t0_2 = temp_a1_2;
                        }
                        var_a2 = (s16) arg2->unk0;
                        var_a3 = (s16) arg3->unk0;
                        var_v1 = var_a2;
                        if (var_a2 >= var_a3) {
                            var_v1 = var_a3;
                        } else {
                            goto block_32;
                        }
                    } else {
                        var_t0_2 = temp_a1;
                        if (temp_a1 >= var_a0) {
                            var_t0_2 = var_a0;
                            var_a0 = temp_a1;
                        }
                        var_a3 = arg2->unk4;
                        var_a2 = arg3->unk4;
                        var_v1 = var_a3;
                        if (var_a3 >= var_a2) {
                            var_v1 = var_a2;
block_32:
                            var_a2 = var_a3;
                        }
                    }
                    temp_a3 = var_a2 < var_t0_2;
                    if ((var_v1 < var_t0_2) || (var_v0 = 1, ((var_a0 < var_v1) != 0))) {
                        var_v0_3 = var_t0_2 < var_v1;
                        if ((temp_a3 != 0) || (var_v0_3 = var_t0_2 < var_v1, ((var_a0 < var_a2) != 0))) {
                            if ((var_v0_3 != 0) || (var_v0 = 1, (temp_a3 != 0))) {
                                if (var_a0 >= var_v1) {
                                    var_v0 = 0;
                                    if (temp_a3 == 0) {
                                        goto block_41;
                                    }
                                    /* Duplicate return node #43. Try simplifying control flow for better match */
                                    return var_v0;
                                }
                                var_v0 = 0;
                                /* Duplicate return node #43. Try simplifying control flow for better match */
                                return var_v0;
                            }
                            /* Duplicate return node #43. Try simplifying control flow for better match */
                            return var_v0;
                        }
                        goto block_41;
                    }
                    /* Duplicate return node #43. Try simplifying control flow for better match */
                    return var_v0;
                }
                goto block_41;
            }
            /* Duplicate return node #43. Try simplifying control flow for better match */
            return var_v0;
        }
block_41:
        return 1;
    }
    return var_v0;
}
