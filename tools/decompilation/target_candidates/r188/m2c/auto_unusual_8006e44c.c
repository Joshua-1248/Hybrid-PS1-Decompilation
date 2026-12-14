/* Unverified M2C draft; not matching C. */
? libapi_printf(?);                                 /* extern */

void auto_unusual_8006e44c(void) {
    s32 temp_t6;
    void *temp_t7;

    temp_t6 = *(s32 *)0x80097E1C;
    if (temp_t6 >= 0x280) {
        *(s32 *)0x80097E10 = saved_reg_ra;
        libapi_printf(0x800980A0);
        return;
    }
    temp_t7 = temp_t6 + 0x80097E20;
    *(0x80097E20 + temp_t6) = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t0, $0 */);
    temp_t7->unk4 = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t1, $1 */);
    temp_t7->unk8 = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t0, $2 */);
    temp_t7->unkC = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t1, $3 */);
    temp_t7->unk10 = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t0, $4 */);
    temp_t7->unk14 = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t0, $5 */);
    temp_t7->unk18 = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t1, $6 */);
    temp_t7->unk1C = (s32) M2C_ERROR(/* unknown instruction: cfc2 $t2, $7 */);
    *(void *)0x80097E1C = (s32) (temp_t6 + 0x20);
}
