/* Unverified M2C draft; not matching C. */
s32 auto_func_8001fda4(s32 arg0, s32 arg1, s32 arg2, s16 arg3) {
    s32 var_a0;
    s32 var_a2;
    s32 var_t0;
    s32 var_v0;
    s32 var_v1;

    if ((arg3 + 1) == saved_reg_gp->unk14DC) {

    }
    M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t2, $13 */);
    M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
    var_t0 = sp0;
    M2C_ERROR(/* unknown instruction: mtc2 $a1, $12 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v0, $14 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t2, $13 */);
    M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
    var_a2 = sp0;
    if (var_t0 < 0) {
        var_t0 = -1;
    } else if (var_t0 != 0) {
        var_t0 = 1;
    }
    if (var_a2 < 0) {
        var_a2 = -1;
    } else if (var_a2 != 0) {
        var_a2 = 1;
    }
    if ((var_t0 == 0) || (var_a2 == 0) || (var_t0 != var_a2)) {
        M2C_ERROR(/* unknown instruction: mtc2 $t3, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $a1, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $t4, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_a0 = sp0;
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $t2, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v1, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_v1 = sp0;
        if (var_a0 < 0) {
            var_a0 = -1;
        } else if (var_a0 != 0) {
            var_a0 = 1;
        }
        if (var_v1 < 0) {
            var_v1 = -1;
            goto block_21;
        }
        var_v0 = var_t0 | var_a2;
        if (var_v1 != 0) {
            var_v1 = 1;
block_21:
            var_v0 = var_t0 | var_a2;
        }
        if ((var_v0 | var_a0 | var_v1) != 0) {
            if ((var_a0 == 0) || (var_v1 == 0) || (var_a0 != var_v1)) {
                return 1;
            }
            /* Duplicate return node #28. Try simplifying control flow for better match */
            return 0;
        }
        goto block_27;
    }
block_27:
    return 0;
}
