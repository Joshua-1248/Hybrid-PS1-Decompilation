/* Unverified M2C draft; not matching C. */
? auto_unusual_8006e44c(u16, s32, s32);             /* extern */
? auto_unusual_8006e4ec();                          /* extern */
? func_8006E8AC(s16 *, ? *);                        /* extern */
? xbuild_8006e69c(? *, s32 *);                      /* extern */
? xbuild_8006e6cc(? *);                             /* extern */
? xbuild_8006e72c(? *);                             /* extern */

void ecd_render_geometry_8002c768(void *arg0, void *arg1) {
    s16 sp10;
    u16 sp12;
    s16 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    ? sp28;
    u16 sp48;
    u16 sp4A;
    u16 sp4C;
    u16 sp50;
    u16 sp52;
    u16 sp54;
    u16 sp58;
    u16 sp5A;
    u16 sp5C;
    u16 sp60;
    u16 sp62;
    u16 sp64;
    s32 sp68;
    s32 sp70;
    s32 sp74;
    s16 temp_a1;
    s16 temp_s3;
    s16 temp_v0_6;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1_3;
    s8 var_v0;
    u16 temp_a0;
    u16 temp_s6;
    u16 temp_s7;
    u16 temp_v0_4;
    u16 temp_v0_5;
    u16 temp_v1_2;
    u16 var_v0_2;
    u32 temp_a3;
    void *temp_a0_4;
    void *temp_v1;
    void *temp_v1_4;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        temp_s3 = arg1->unk2;
        temp_v0 = temp_s3 * 0x14;
        temp_v1 = temp_v0 + 0x80101D90;
        if (*(0x80101D90 + temp_v0) != 0) {
            temp_s6 = temp_v1->unkE;
            temp_v0_2 = arg0->unk8;
            temp_lo = temp_s6 * temp_v0_2;
            temp_s7 = temp_v1->unk10;
            temp_a0 = *(u16 *)0x8009E8C6;
            sp64 = 0;
            sp5C = 0;
            sp54 = 0;
            temp_lo_2 = temp_s7 * temp_v0_2;
            sp4C = 0;
            temp_v0_3 = temp_lo >> 0x10;
            temp_v1_2 = 0 - temp_v0_3;
            sp58 = temp_v1_2;
            sp48 = temp_v1_2;
            sp60 = (u16) temp_v0_3;
            sp50 = (u16) temp_v0_3;
            temp_v0_4 = (arg0->unk18 - temp_a0) - (temp_lo_2 >> 0xF);
            sp52 = temp_v0_4;
            sp4A = temp_v0_4;
            temp_v0_5 = arg0->unk18 - temp_a0;
            sp62 = temp_v0_5;
            sp5A = temp_v0_5;
            auto_unusual_8006e44c(temp_a0, temp_lo_2, temp_lo);
            sp10 = 0;
            sp14 = 0;
            sp12 = arg0->unk1E;
            func_8006E8AC(&sp10, &sp28);
            sp18 = 0;
            sp1C = 0;
            sp20 = 0;
            xbuild_8006e69c(&sp28, &sp18);
            xbuild_8006e6cc(&sp28);
            xbuild_8006e72c(&sp28);
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($s4) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s4) */);
            sp48.unk0 = M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
            sp48.unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
            sp48.unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s2) */);
            sp50.unk0 = M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
            sp50.unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
            sp50.unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($s0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s0) */);
            sp58.unk0 = M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
            sp58.unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
            sp58.unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($s1) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s1) */);
            sp60.unk0 = M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
            sp60.unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
            sp60.unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
            auto_unusual_8006e4ec();
            temp_a0_2 = arg0->unk14 - *(u16 *)0x8009E8C4;
            sp50 += temp_a0_2;
            sp48 += temp_a0_2;
            sp60 += temp_a0_2;
            sp58 += temp_a0_2;
            temp_a0_3 = arg0->unk16 - *(u16 *)0x8009E8CA;
            sp54 += temp_a0_3;
            sp4C += temp_a0_3;
            sp64 += temp_a0_3;
            sp5C += temp_a0_3;
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($s4) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s4) */);
            M2C_ERROR(/* unknown instruction: lwc2 $2, ($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $3, 0x4($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $4, ($s0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $5, 0x4($s0) */);
            sp70 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
            if (!(sp70 & 0x40000)) {
                M2C_ERROR(/* unknown instruction: swc2 $12, ($s4) */);
                M2C_ERROR(/* unknown instruction: swc2 $13, ($s2) */);
                M2C_ERROR(/* unknown instruction: swc2 $14, ($s0) */);
                M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
                M2C_ERROR(/* unknown instruction: lwc2 $0, ($s1) */);
                M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s1) */);
                M2C_ERROR(/* unknown instruction: swc2 $14, ($s1) */);
                sp70 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
                if (!(sp70 & 0x40000)) {
                    temp_a3 = *(void *)0x8009E888;
                    *(void *)0x8009E888 = (u32) (temp_a3 + 0x28);
                    temp_a3->unk3 = 9;
                    temp_a3->unk7 = 0x2C;
                    temp_a1 = arg1->unk0;
                    if (temp_a1 & 0x200) {
                        var_v0 = *(u8 *)0x80101005 + 0x20;
                        goto block_9;
                    }
                    if (temp_a1 & 0x100) {
                        temp_v0_6 = *(s16 *)0x8009E748;
                        var_v0 = 0x80;
                        if (temp_v0_6 >= 0x71) {
                            var_v0 = temp_v0_6 + 0x10;
                        }
block_9:
                        temp_a3->unk4 = var_v0;
                        temp_a3->unk5 = var_v0;
                        temp_a3->unk6 = var_v0;
                    } else {
                        M2C_ERROR(/* unknown instruction: lwc2 $6, ($t0) */);
                        M2C_ERROR(/* unknown instruction: mtc2 $v0, $8 */);
                        M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */);
                        temp_a3->unk4 = sp68;
                    }
                    temp_v1_3 = temp_a1 & 0x1800;
                    if (temp_v1_3 != 0) {
                        temp_a3->unk7 = 0x2E;
                        if (temp_v1_3 == 0x800) {
                            var_v0_2 = (((temp_s3 * 0x14) + 0x80100000)->unk1D98 & 0xFF9F) | 0x20;
                        } else if (temp_a1 & 0x800) {
                            var_v0_2 = ((temp_s3 * 0x14) + 0x80100000)->unk1D98 & 0xFF9F;
                        } else {
                            var_v0_2 = (((temp_s3 * 0x14) + 0x80100000)->unk1D98 & 0xFF9F) | 0x40;
                        }
                    } else {
                        temp_a3->unk7 = 0x2C;
                        var_v0_2 = ((temp_s3 * 0x14) + 0x80100000)->unk1D98;
                    }
                    temp_a3->unk16 = var_v0_2;
                    temp_a3->unk8 = sp48;
                    temp_a3->unkA = sp4A;
                    temp_a3->unk10 = sp50;
                    temp_a3->unk12 = sp52;
                    temp_a3->unk18 = sp58;
                    temp_a3->unk1A = sp5A;
                    temp_a3->unk20 = sp60;
                    temp_a3->unk22 = sp62;
                    temp_v1_4 = (temp_s3 * 0x14) + 0x80101D90;
                    temp_a3->unkE = (u16) temp_v1_4->unk6;
                    temp_a3->unkC = (s8) temp_v1_4->unkA;
                    temp_a3->unkD = (s8) temp_v1_4->unkC;
                    temp_a3->unk14 = (s8) (((u8) temp_v1_4->unkA + temp_s6) - 1);
                    temp_a3->unk15 = (s8) temp_v1_4->unkC;
                    temp_a3->unk1C = (s8) temp_v1_4->unkA;
                    temp_a3->unk1D = (s8) (((u8) temp_v1_4->unkC + temp_s7) - 1);
                    temp_a3->unk24 = (s8) (((u8) temp_v1_4->unkA + temp_s6) - 1);
                    temp_a3->unk25 = (s8) (((u8) temp_v1_4->unkC + temp_s7) - 1);
                    temp_a0_4 = *(void **)0x8009E78C;
                    temp_a3->unk0 = (s32) ((temp_a3->unk0 & 0xFF000000) | (temp_a0_4->unk80 & 0xFFFFFF));
                    temp_a0_4->unk80 = (s32) ((temp_a0_4->unk80 & 0xFF000000) | (temp_a3 & 0xFFFFFF));
                }
            }
        }
    }
}
