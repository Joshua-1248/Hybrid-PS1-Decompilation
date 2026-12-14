/* Unverified M2C draft; not matching C. */
? auto_unusual_8006e44c();                          /* extern */
? auto_unusual_8006e4ec();                          /* extern */
? func_8006E8AC(s16 *, ? *, s16, s16);              /* extern */
? set_geom_offset(s32, s32);                        /* extern */
? set_geom_screen(s32);                             /* extern */
? split_8002a304(s16, s16, s32, s16, s32, s32 *, ? *); /* extern */
? xbuild_8006e33c(?, ? *, ?);                       /* extern */
? xbuild_8006e58c(? *, ? *);                        /* extern */
? xbuild_8006e69c(? *, s32 *);                      /* extern */
? xbuild_8006e6cc(?);                               /* extern */
? xbuild_8006e6fc(?);                               /* extern */
? xbuild_8006e72c(?);                               /* extern */

void model_render_setup_8002dc44(u16 arg0, u16 arg1, s16 arg2, s16 arg3, u16 arg4, u16 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, s32 arg15, s32 arg16) {
    s16 sp20;
    s16 sp22;
    s16 sp24;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s16 sp38;
    s16 sp3A;
    u16 sp3C;
    s16 sp40;
    u16 sp42;
    s16 sp44;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    ? sp58;
    ? sp78;
    s32 sp98;
    s32 sp9C;
    s32 spA0;
    s32 spA8;
    u16 spB0;
    u16 spB8;
    u16 spC0;
    u8 spC8;
    u8 spD0;
    u8 spD8;
    u8 spE0;
    u8 spE8;
    u8 spF0;
    s32 spF8;
    s16 var_v0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_s2;
    void *temp_v1_2;

    spB0 = arg0;
    spC0 = arg5;
    spC8 = arg6;
    spD0 = arg7;
    spD8 = arg8;
    spE0 = arg12;
    spE8 = arg13;
    saved_reg_gp->unk80 = (s32) (saved_reg_gp->unk80 + 0x81);
    spF0 = arg14;
    spB8 = arg1;
    set_geom_screen(*(s32 *)0x8009D308);
    sp20 = 0;
    sp22 = 0;
    sp24 = 0;
    func_8006E8AC(&sp20, (? *)0x801014C8);
    sp28 = 0;
    sp2C = 0;
    sp30 = 0;
    xbuild_8006e69c((? *)0x801014C8, &sp28);
    xbuild_8006e6cc(0x801014C8);
    xbuild_8006e72c(0x801014C8);
    set_geom_screen(0xA0);
    set_geom_offset((s32) (*(void **)0x8009E78C)->unk98 >> 1, (s16) arg16 + 0x80);
    sp38 = arg2;
    sp3A = arg3;
    sp3C = arg4;
    M2C_ERROR(/* unknown instruction: lwc2 $0, ($v0) */);
    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v0) */);
    M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
    sp40 = 0;
    sp44 = 0;
    sp42 = spC0;
    spA8 *= 2;
    sp48 = (s32) sp38;
    sp4C = (s32) sp3A;
    sp50 = (s32) (s16) sp3C;
    func_8006E8AC(&sp40, &sp58, sp3A, (s16) sp3C);
    xbuild_8006e69c(&sp58, &sp48);
    auto_unusual_8006e44c();
    temp_v0 = spC8 << 5;
    sp98 = temp_v0;
    *(s16 *)0x800A0500 = (s16) temp_v0;
    *(s16 *)0x800A0502 = arg9 << 5;
    *(s16 *)0x800A0508 = arg10 << 5;
    *(s16 *)0x800A050E = arg11 << 5;
    spF8 = spE0 << 5;
    temp_v0_2 = spD0 << 5;
    sp9C = temp_v0_2;
    *(s16 *)0x800A0506 = (s16) temp_v0_2;
    *(u16 *)0x800A0504 = (u16) spF8;
    temp_v0_3 = spD8 << 5;
    spA0 = temp_v0_3;
    *(s16 *)0x800A050C = (s16) temp_v0_3;
    *(s16 *)0x800A050A = spE8 << 5;
    *(s16 *)0x800A0510 = spF0 << 5;
    xbuild_8006e6fc(0x800A0500);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $13 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $14 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $15 */);
    xbuild_8006e33c(0x800A04C0, &sp58, 0x800A04E0);
    sp48 = 0;
    sp4C = 0;
    sp50 = 0;
    sp40 = 0;
    sp44 = 0;
    sp42 = (0 - saved_reg_gp->unk80) & 0xFFF;
    func_8006E8AC(&sp40, &sp78);
    xbuild_8006e69c(&sp78, &sp48);
    xbuild_8006e58c((? *)0x800A04E0, &sp78);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $8 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $9 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $10 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $11 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $12 */);
    *(s16 *)0x800A0520 = (s16) (arg15 >> 4);
    temp_v1 = arg15 >> 5;
    *(s16 *)0x800A0530 = (s16) temp_v1;
    if (*(s16 *)0x8009E74A == 0) {
        temp_v0_4 = arg15 * 0xDC;
        var_s2 = temp_v0_4 >> 8;
        *(s16 *)0x800A0528 = (s16) (temp_v0_4 >> 0xD);
    } else {
        var_s2 = arg15;
        *(void *)0x800A0528 = (s16) temp_v1;
    }
    xbuild_8006e58c(&sp58, (? *)0x800A0520);
    var_v0 = (s16) spC0;
    if (var_v0 < 0) {
        var_v0 += 0x3FF;
    }
    auto_unusual_8006e4ec();
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $21 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $22 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $23 */);
    split_8002a304((s16) spB0, (s16) spB8, var_v0 >> 0xA, (s16) spA8, var_s2, &sp98, &sp58);
    temp_v1_2 = *(void *)0x8009E78C;
    *(void *)0x800A0504 = 1U;
    *(void *)0x800A050A = 1;
    *(void *)0x800A0510 = 1;
    set_geom_offset((s32) temp_v1_2->unk98 >> 1, temp_v1_2->unk9C);
}
