/* Unverified M2C draft; not matching C. */
? xbuild_8004790c(?, s32, s32, s32);                /* extern */
s32 xbuild_8009d5b4(s32, s32);                      /* extern */

void ecd_render_primitive_8002bfc0(void *arg0, void *arg1) {
    u16 sp10;
    u16 sp12;
    s16 sp14;
    u16 sp18;
    s16 sp1A;
    s16 sp1C;
    u8 sp20;
    u8 sp21;
    u8 sp22;
    s16 sp28;
    s16 sp2A;
    s16 sp2C;
    s16 sp30;
    s16 sp32;
    s16 sp34;
    u16 sp38;
    ? sp40;
    s32 sp48;
    s32 sp4C;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_8;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 temp_lo_4;
    s32 temp_lo_5;
    s32 temp_lo_6;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s3;
    s32 temp_v0_5;
    s32 temp_v1_3;
    s32 var_a3;
    s32 var_t1;
    u16 temp_a1;
    u16 temp_a3;
    u16 temp_t0;
    u16 temp_v0;
    u16 temp_v1;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 temp_v1_5;
    u8 var_v0;
    u8 var_v0_2;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_v1_4;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        xbuild_8004790c(0);
        temp_s2 = arg0->unk8;
        temp_v0 = arg0->unk14 - *(u16 *)0x8009E8C4;
        sp10 = temp_v0;
        sp18 = temp_v0;
        temp_v0_2 = arg0->unk16 - *(u16 *)0x8009E8CA;
        sp14 = temp_v0_2;
        sp1C = temp_v0_2;
        temp_lo = temp_s2 * arg1->unk4;
        temp_v1 = *(u16 *)0x8009E8C6;
        temp_s3 = (s32) (arg1->unk8 * temp_s2) >> 0x10;
        sp12 = (arg0->unk18 - temp_v1) - temp_s3;
        sp1A = arg0->unk18 - temp_v1;
        temp_s2_2 = temp_lo >> 8;
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($a0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($a0) */);
        sp48 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
        if (!(sp48 & 0x40000)) {
            M2C_ERROR(/* unknown instruction: swc2 $14, ($a0) */);
            M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($v0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v0) */);
            M2C_ERROR(/* unknown instruction: swc2 $14, ($v0) */);
            sp10 = sp18;
            temp_v1_2 = arg1->unk0;
            if (temp_v1_2 & 0x200) {
                var_v0 = *(u8 *)0x80101005 + 0x20;
                goto block_7;
            }
            if (temp_v1_2 & 0x100) {
                temp_v0_3 = *(s16 *)0x8009E748;
                var_v0 = 0x80;
                if (temp_v0_3 >= 0x71) {
                    var_v0 = temp_v0_3 + 0x10;
                }
block_7:
                sp22 = var_v0;
                sp21 = var_v0;
                sp20 = var_v0;
            } else {
                temp_v0_4 = *(void *)0x8009E748;
                var_v0_2 = 0x30;
                if (temp_v0_4 >= 0x21) {
                    var_v0_2 = temp_v0_4 + 0x10;
                }
                sp22 = var_v0_2;
                sp21 = var_v0_2;
                sp20 = var_v0_2;
                M2C_ERROR(/* unknown instruction: lwc2 $6, ($v0) */);
                M2C_ERROR(/* unknown instruction: mtc2 $t5, $8 */);
                M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */);
            }
            if (sp4C <= 0) {
                sp4C = 1;
            }
            temp_v1_3 = *(s32 *)0x8009D308;
            temp_lo_2 = ((s32) ((sp20 + sp21 + sp22) * temp_s2_2) >> 0x11) * temp_v1_3;
            temp_v0_5 = sp4C + temp_v1_3;
            temp_lo_3 = temp_lo_2 / temp_v0_5;
            xbuild_8004790c(0, temp_lo_2 / temp_v0_5, temp_lo);
            var_t1 = 4;
            var_a3 = (s32) ((xbuild_8009d5b4((s16) arg0->unk14 - (s16) *(void *)0x8009E8C4, (s16) arg0->unk16 - (s16) *(void *)0x8009E8CA) - *(s16 *)0x800EE2EE) & 0xFFF) >> 2;
            do {
                temp_a0 = *(void *)0x8009E888;
                *(void *)0x8009E888 = (u32) (temp_a0 + 0x14);
                temp_a0->unk3 = 4;
                temp_a0->unk8 = sp10;
                temp_a0->unkA = sp12;
                var_t1 -= 1;
                temp_a0->unk10 = (s16) (sp10 + ((s32) (*(0x8008F91C + (var_a3 * 4)) * temp_lo_3) >> 0x10));
                temp_lo_4 = *(0x8008F91C + (((0x400 - var_a3) & 0xFFF) * 4)) * temp_lo_3;
                var_a3 = (var_a3 + 0x400) & 0xFFF;
                temp_a0->unkC = 0;
                temp_a0->unkD = 0;
                temp_a0->unkE = 0;
                temp_a0->unk4 = (s32) sp20;
                temp_a0->unk7 = 0x52;
                temp_v1_4 = *(void **)0x8009E78C;
                temp_a1 = sp12 + (temp_lo_4 >> 0x10);
                temp_a0->unk12 = temp_a1;
                temp_a2 = (temp_a0->unk0 & 0xFF000000) | (temp_v1_4->unk80 & 0xFFFFFF);
                temp_a0->unk0 = temp_a2;
                temp_v1_4->unk80 = (s32) ((temp_v1_4->unk80 & 0xFF000000) | (temp_a0 & 0xFFFFFF));
            } while (var_t1 != 0);
            xbuild_8004790c(1, (s32) temp_a1, temp_a2, var_a3);
            temp_a1_2 = (arg1->unk2 * 0x14) + 0x80101D90;
            temp_t0 = temp_a1_2->unk10;
            temp_s2_3 = (s32) (temp_s2_2 * arg1->unk6) >> 8;
            temp_lo_5 = temp_t0 * temp_s2_3;
            temp_a3 = temp_a1_2->unkE;
            temp_v0_6 = arg0->unk14 - *(void *)0x8009E8C4;
            sp28 = temp_v0_6;
            sp30 = temp_v0_6;
            temp_v0_7 = arg0->unk16 - *(void *)0x8009E8CA;
            sp2C = temp_v0_7;
            sp34 = temp_v0_7;
            temp_v0_8 = (arg0->unk18 - *(void *)0x8009E8C6) - (temp_s3 - (temp_lo_5 >> 0x10));
            temp_a2_2 = temp_lo_5 >> 0xF;
            sp2A = temp_v0_8;
            sp32 = temp_v0_8 - temp_a2_2;
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($v1) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v1) */);
            M2C_ERROR(/* unknown instruction: lwc2 $2, ($v0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $3, 0x4($v0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $4, ($v1) */);
            M2C_ERROR(/* unknown instruction: lwc2 $5, 0x4($v1) */);
            M2C_ERROR(/* unknown instruction: swc2 $12, ($v0) */);
            M2C_ERROR(/* unknown instruction: swc2 $13, ($v0) */);
            temp_lo_6 = (s32) (((s32) (temp_a3 * temp_s2_3) >> 0x10) * (sp3A - sp42)) / temp_a2_2;
            temp_v1_5 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_v1_5 + 0x28);
            temp_v1_5->unk3 = 9;
            temp_v1_5->unk8 = (u16) (sp38 - temp_lo_6);
            temp_v1_5->unkA = (u16) sp42;
            temp_v1_5->unk10 = (s16) (sp38 + temp_lo_6);
            temp_v1_5->unk12 = (u16) sp42;
            temp_v1_5->unk18 = (s16) (sp38 - temp_lo_6);
            temp_v1_5->unk1A = (u16) sp3A;
            temp_v1_5->unk20 = (s16) (sp38 + temp_lo_6);
            temp_v1_5->unk22 = (u16) sp3A;
            temp_v1_5->unkC = (s8) temp_a1_2->unkA;
            temp_v1_5->unkD = (s8) temp_a1_2->unkC;
            temp_v1_5->unk14 = (s8) (((u8) temp_a1_2->unkA + temp_a3) - 1);
            temp_v1_5->unk15 = (s8) temp_a1_2->unkC;
            temp_v1_5->unk1C = (s8) temp_a1_2->unkA;
            temp_v1_5->unk1D = (s8) (((u8) temp_a1_2->unkC + temp_t0) - 1);
            temp_v1_5->unk24 = (s8) (((u8) temp_a1_2->unkA + temp_a3) - 1);
            temp_v1_5->unk25 = (s8) (((u8) temp_a1_2->unkC + temp_t0) - 1);
            temp_v1_5->unk4 = (s32) sp20;
            temp_v1_5->unk7 = 0x2E;
            temp_v1_5->unk16 = (s16) ((temp_a1_2->unk8 & 0xFF9F) | 0x20);
            temp_a1_3 = *(void *)0x8009E78C;
            temp_v1_5->unkE = (u16) temp_a1_2->unk6;
            temp_v1_5->unk0 = (s32) ((temp_v1_5->unk0 & 0xFF000000) | (temp_a1_3->unk80 & 0xFFFFFF));
            temp_a1_3->unk80 = (s32) ((temp_a1_3->unk80 & 0xFF000000) | (temp_v1_5 & 0xFFFFFF));
        }
    }
}
