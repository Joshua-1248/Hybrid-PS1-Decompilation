/* Unverified M2C draft; not matching C. */
? auto_unusual_8006e44c();                          /* extern */
? auto_unusual_8006e4ec();                          /* extern */
? func_8006EB3C(?, ?, s16, s32);                    /* extern */
? split_8002a1fc(s16, ?);                           /* extern */
? split_8002a304(s16, s16, s16, s16, s32, s32 *, s32); /* extern */
? xbuild_8006e33c(?, ?, ?);                         /* extern */
? xbuild_8006e58c(?, ?);                            /* extern */
? xbuild_8006e69c(?, ?);                            /* extern */
? xbuild_8006e6fc(?, ?);                            /* extern */
s32 xbuild_8009d5b4(s32, s32);                      /* extern */

void ecd_render_model(void *arg0, void *arg1, ? arg2) {
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s16 temp_a2;
    s16 temp_v0;
    s16 temp_v1;
    s32 temp_a3;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1_3;
    s32 var_s0;
    s32 var_v0;
    s32 var_v0_3;
    u16 temp_v1_2;
    u16 temp_v1_4;
    u8 temp_a0;
    u8 var_v0_2;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        saved_reg_gp->unk1510 = (s16) (arg0->unk14 - *(u16 *)0x8009E8C4);
        saved_reg_gp->unk1512 = (s16) (arg0->unk18 - *(u16 *)0x8009E8C6);
        saved_reg_gp->unk1514 = (s16) (arg0->unk16 - *(u16 *)0x8009E8CA);
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($t0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($t0) */);
        M2C_ERROR(/* unknown instruction: swc2 $19, ($t0) */);
        temp_a3 = saved_reg_gp->unk1520;
        if (temp_a3 >= 0x51) {
            temp_a2 = saved_reg_gp->unk1514;
            saved_reg_gp->unk1518 = 0;
            *(s32 *)0x800A0490 = (s32) saved_reg_gp->unk1510;
            *(s32 *)0x800A0494 = (s32) saved_reg_gp->unk1512;
            *(s32 *)0x800A0498 = (s32) temp_a2;
            saved_reg_gp->unk1520 = (s32) (temp_a3 * 2);
            saved_reg_gp->unk151C = 0;
            saved_reg_gp->unk151A = (u16) arg0->unk1E;
            func_8006EB3C(0x8009E56C, 0x800A04A0, temp_a2, temp_a3);
            xbuild_8006e69c(0x800A04A0, 0x800A0490);
            auto_unusual_8006e44c();
            temp_v1 = (arg0->unk1E - xbuild_8009d5b4((s16) arg0->unk14 - (s16) *(void *)0x8009E8C4, (s16) arg0->unk16 - (s16) *(void *)0x8009E8CA)) & 0xFFF;
            saved_reg_gp->unk1504 = temp_v1;
            var_v0 = temp_v1 >> 0xA;
            if (temp_v1 < 0) {
                var_v0 = (s32) (temp_v1 + 0x3FF) >> 0xA;
            }
            saved_reg_gp->unk1504 = (s16) var_v0;
            temp_v1_2 = arg1->unk0;
            if (temp_v1_2 & 0x200) {
                var_v0_2 = *(u8 *)0x80101005 + 0x20;
                goto block_9;
            }
            if (temp_v1_2 & 0x100) {
                temp_v0 = *(s16 *)0x8009E748;
                var_v0_2 = 0x80;
                if (temp_v0 >= 0x71) {
                    var_v0_2 = temp_v0 + 0x10;
                }
block_9:
                saved_reg_gp->unk1526 = var_v0_2;
                saved_reg_gp->unk1525 = var_v0_2;
                saved_reg_gp->unk1524 = var_v0_2;
            } else {
                saved_reg_gp->unk1524 = (u8) *(u8 *)0x8009E84C;
                saved_reg_gp->unk1525 = (u8) *(u8 *)0x8009E84D;
                saved_reg_gp->unk1526 = (u8) *(u8 *)0x8009E84E;
            }
            temp_v0_2 = saved_reg_gp->unk1524 << 5;
            sp20 = temp_v0_2;
            *(s16 *)0x800A0504 = (s16) temp_v0_2;
            *(s16 *)0x800A0502 = (s16) temp_v0_2;
            *(s16 *)0x800A0500 = (s16) temp_v0_2;
            temp_a0 = saved_reg_gp->unk1526;
            temp_v1_3 = saved_reg_gp->unk1525 << 5;
            sp24 = temp_v1_3;
            *(s16 *)0x800A050A = (s16) temp_v1_3;
            *(s16 *)0x800A0508 = (s16) temp_v1_3;
            *(s16 *)0x800A0506 = (s16) temp_v1_3;
            temp_v0_3 = temp_a0 << 5;
            sp28 = temp_v0_3;
            *(s16 *)0x800A0510 = (s16) temp_v0_3;
            *(s16 *)0x800A050E = (s16) temp_v0_3;
            *(s16 *)0x800A050C = (s16) temp_v0_3;
            if ((temp_a0 << 5) < 0x600) {
                *(void *)0x800A050E = 0x600;
            }
            xbuild_8006e6fc(0x800A0500, 0x800A0500);
            M2C_ERROR(/* unknown instruction: ctc2 $t4, $13 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t5, $14 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t6, $15 */);
            xbuild_8006e33c(0x800A04C0, 0x800A04A0, 0x800A04E0);
            M2C_ERROR(/* unknown instruction: ctc2 $t4, $8 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t5, $9 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t4, $10 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t5, $11 */);
            M2C_ERROR(/* unknown instruction: ctc2 $t6, $12 */);
            *(s16 *)0x800A0520 = (s16) ((s32) arg0->unk8 >> 5);
            *(s16 *)0x800A0530 = (s16) ((s32) arg0->unk8 >> 5);
            if (!(arg0->unk4 & 0x01000000) && (*(s16 *)0x8009E74A == 0)) {
                temp_v0_4 = arg0->unk8 * 0xDC;
                var_s0 = temp_v0_4 >> 8;
                var_v0_3 = temp_v0_4 >> 0xD;
            } else {
                var_s0 = arg0->unk8;
                var_v0_3 = var_s0 >> 5;
            }
            *(s16 *)0x800A0528 = (s16) var_v0_3;
            xbuild_8006e58c(0x800A04A0, 0x800A0520);
            auto_unusual_8006e4ec();
            temp_v1_4 = arg1->unk2;
            saved_reg_gp->unk150C = temp_v1_4;
            saved_reg_gp->unk1508 = (u16) arg1->unk4;
            split_8002a1fc((s16) temp_v1_4, arg2);
            if (arg1->unk0 & 0x400) {
                saved_reg_gp->unk150C = (u16) (saved_reg_gp->unk150C | 0x80);
            }
            split_8002a304((s16) saved_reg_gp->unk150C, (s16) saved_reg_gp->unk1508, saved_reg_gp->unk1504, (s16) saved_reg_gp->unk1520, var_s0, &sp20, 0x800A04A0);
        }
    }
}
