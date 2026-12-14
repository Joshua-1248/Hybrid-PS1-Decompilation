/* Unverified M2C draft; not matching C. */
void *xbuild_8006e33c(void *arg0, void *arg1, void *arg2) {
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $0 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t1, $1 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t2, $2 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t3, $3 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $4 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t0, $0 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t2, $1 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t0, $0 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t2, $1 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t0, $0 */);
    M2C_ERROR(/* unknown instruction: mtc2 $t2, $1 */);
    arg2->unk0 = (s32) ((M2C_ERROR(/* unknown instruction: mfc2 $t6, $9 */) << 0x10) | (M2C_ERROR(/* unknown instruction: mfc2 $t3, $9 */) & 0xFFFF));
    arg2->unkC = (s32) ((M2C_ERROR(/* unknown instruction: mfc2 $t8, $11 */) << 0x10) | (M2C_ERROR(/* unknown instruction: mfc2 $t5, $11 */) & 0xFFFF));
    arg2->unk4 = (s32) ((M2C_ERROR(/* unknown instruction: mfc2 $t0, $9 */) & 0xFFFF) | (M2C_ERROR(/* unknown instruction: mfc2 $t4, $10 */) << 0x10));
    arg2->unk8 = (s32) ((M2C_ERROR(/* unknown instruction: mfc2 $t1, $10 */) << 0x10) | (M2C_ERROR(/* unknown instruction: mfc2 $t7, $10 */) & 0xFFFF));
    M2C_ERROR(/* unknown instruction: swc2 $11, 0x10($a2) */);
    return arg2;
}
