/* Unverified M2C draft; not matching C. */
? func_8006E8AC(s16 *, ?);                          /* extern */
? setfognear(?, ?);                                 /* extern */
? xbuild_8006e69c(?, s32 *);                        /* extern */
? xbuild_8006e85c(?, ?, ?);                         /* extern */

void room_render_gte_setup(void) {
    s16 sp10;
    s16 sp12;
    s16 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;

    sp14 = 0;
    sp10 = (s16) *(s32 *)0x8009E7B8;
    sp12 = 0 - *(u16 *)0x8009E826;
    func_8006E8AC(&sp10, 0x801014C8);
    sp10 = 0;
    sp14 = 0;
    sp12 = 0 - *(void *)0x8009E826;
    func_8006E8AC(&sp10, 0x80101838);
    sp18 = 0;
    sp1C = 0;
    sp20 = 0;
    xbuild_8006e69c(0x801014C8, &sp18);
    xbuild_8006e69c(0x80101838, &sp18);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $0 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $1 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $2 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $3 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $4 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $5 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $6 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $7 */);
    saved_reg_gp->unk1540 = (s32) *(s32 *)0x8009D308;
    setfognear(0x3E8, M2C_ERROR(/* unknown instruction: ctc2 $a1, $26 */));
    xbuild_8006e85c(0, 0, 0);
}
