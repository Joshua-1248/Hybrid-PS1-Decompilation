/* Unverified M2C draft; not matching C. */
? func_8006EDCC();                                  /* extern */

s32 initgeom(void) {
    *(s32 *)0x80097E00 = saved_reg_ra;
    func_8006EDCC();
    M2C_ERROR(/* mtc0 $v0, $12 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $29 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $30 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $26 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $27 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $28 */);
    M2C_ERROR(/* unknown instruction: ctc2 $zero, $24 */);
    M2C_ERROR(/* unknown instruction: ctc2 $zero, $25 */);
    return M2C_ERROR(/* mfc0 $12 */) | 0x40000000;
}
