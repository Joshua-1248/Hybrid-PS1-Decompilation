/* Unverified M2C draft; not matching C. */
? libapi_printf(?);                                 /* extern */

void auto_unusual_8006e4ec(void) {
    s32 temp_t6;

    temp_t6 = *(s32 *)0x80097E1C;
    if (temp_t6 <= 0) {
        *(s32 *)0x80097E10 = saved_reg_ra;
        libapi_printf(0x800980D1);
        return;
    }
    *(void *)0x80097E1C = (s32) (temp_t6 - 0x20);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $0 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t1, $1 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $2 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t1, $3 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $4 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t0, $5 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t1, $6 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t2, $7 */);
}
