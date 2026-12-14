/* Unverified M2C draft; not matching C. */
u32 split_8003abbc(void *arg0, void *arg1) {
    s16 temp_v0;
    s16 var_a0;

    var_a0 = 0;
loop_1:
    temp_v0 = var_a0 + 1;
    M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t2, $14 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
    M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
    if (sp0 >= 0) {
        return 0U;
    }
    var_a0 = temp_v0;
    if (temp_v0 >= 3) {
        M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $a0, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        return (u32) sp0 >> 0x1F;
    }
    goto loop_1;
}
