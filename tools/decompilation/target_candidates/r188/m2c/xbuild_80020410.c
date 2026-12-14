/* Unverified M2C draft; not matching C. */
s16 xbuild_800202f8(void *, ?, ?);                  /* extern */

s32 xbuild_80020410(s32 arg0, void *arg1, ? arg2) {
    s32 sp10;
    s32 var_v0;

    M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
    M2C_ERROR(/* unknown instruction: mtc2 $s3, $14 */);
    M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
    M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */);
    var_v0 = 0;
    if (xbuild_800202f8(arg1, 0) >= sp10) {
        M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
        M2C_ERROR(/* unknown instruction: mtc2 $s3, $14 */);
        M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
        M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */);
        var_v0 = 0;
        if (xbuild_800202f8(arg1, 3, arg2) >= sp10) {
            M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
            M2C_ERROR(/* unknown instruction: mtc2 $s3, $14 */);
            M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
            M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */);
            var_v0 = 0;
            if (xbuild_800202f8(arg1, 2, arg2) >= sp10) {
                M2C_ERROR(/* unknown instruction: mtc2 $v1, $12 */);
                M2C_ERROR(/* unknown instruction: mtc2 $s3, $14 */);
                M2C_ERROR(/* unknown instruction: mtc2 $v0, $13 */);
                M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */);
                var_v0 = xbuild_800202f8(arg1, 1, arg2) >= sp10;
            }
        }
    }
    return var_v0;
}
