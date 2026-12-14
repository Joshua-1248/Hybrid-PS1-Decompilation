/* Unverified M2C draft; not matching C. */
void xbuild_8005fb0c(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    s16 temp_a0;
    s32 temp_a1;
    s32 temp_t2;
    s32 temp_t3;
    s32 var_a1;
    void *var_v1;

    temp_a1 = *arg3;
    if ((temp_a1 < 4) && (temp_t3 = *arg2, temp_t2 = (temp_t3 * 0x68) + 0x801575A0, (((temp_a1 * 2) + temp_t2)->unk30 != -1))) {
        switch (temp_a1) {                          /* irregular */
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        }
        M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $a0, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($sp) */);
        var_a1 = 0;
        if (sp0 > 0) {
            temp_a0 = ((*arg3 * 2) + temp_t2)->unk30;
            var_v1 = (temp_a0 * 0x68) + 0x801575A0;
            *arg2 = (s32) temp_a0;
loop_17:
            if (var_v1->unk30 != temp_t3) {
                var_a1 += 1;
                var_v1 += 2;
                if (var_a1 >= 4) {

                } else {
                    goto loop_17;
                }
            } else {
                *arg3 = var_a1;
            }
        }
    }
}
