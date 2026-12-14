/* Unverified M2C draft; not matching C. */
void room_emit_subdivided_textured_quad(s16 *arg0, s32 arg1, u8 *arg2) {
    s16 sp10;
    s8 sp12;
    ? sp13;
    s16 sp14;
    ? sp17;
    s16 sp18;
    s16 sp1A;
    s16 sp1C;
    ? sp1F;
    s16 sp20;
    s16 sp22;
    s16 sp24;
    ? sp27;
    s16 sp28;
    s16 sp2A;
    s16 sp2C;
    ? sp2F;
    u8 sp30;
    u8 sp31;
    u8 sp32;
    u8 sp33;
    s32 sp38;
    s32 temp_s3;
    s32 var_a0;
    s32 var_v0;
    s32 var_v1;
    void *temp_a0;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a3;

    if (arg1 < 2) {
        var_v1 = 0;
        if ((arg0->unk4 < 0xA0) || (arg0->unkC < 0xA0) || (arg0->unk14 < 0xA0) || (arg0->unk1C < 0xA0)) {
            var_v1 = 1;
        }
        if (var_v1 == 0) {
            if ((arg1 == 0) && (arg0->unk4 < 0x300)) {
                var_v1 = 1;
            }
            if (var_v1 != 0) {
                goto block_11;
            }
            goto block_16;
        }
block_11:
        if ((arg0->unk4 >= 0) || (arg0->unkC >= 0) || (arg0->unk14 >= 0) || (arg0->unk1C >= 0)) {
            sp13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp18 = (s16) ((s32) (arg0->unk0 + arg0->unk8) >> 1);
            sp1A = (s16) ((s32) (arg0->unk2 + arg0->unkA) >> 1);
            sp1C = (s16) ((s32) (arg0->unk4 + arg0->unkC) >> 1);
            sp20 = (s16) ((s32) (arg0->unk0 + arg0->unk10) >> 1);
            sp22 = (s16) ((s32) (arg0->unk2 + arg0->unk12) >> 1);
            sp24 = (s16) ((s32) (arg0->unk4 + arg0->unk14) >> 1);
            sp28 = (s16) ((s32) (arg0->unk0 + arg0->unk8 + arg0->unk10 + arg0->unk18) >> 2);
            temp_s3 = arg1 + 1;
            sp2A = (s16) ((s32) (arg0->unk2 + arg0->unkA + arg0->unk12 + arg0->unk1A) >> 2);
            sp2C = (s16) ((s32) (arg0->unk4 + arg0->unkC + arg0->unk14 + arg0->unk1C) >> 2);
            sp30 = arg2->unk0;
            sp31 = arg2->unk1;
            sp32 = (u8) ((u8) arg2->unk2 >> 1);
            sp33 = (u8) ((u8) arg2->unk3 >> 1);
            room_emit_subdivided_textured_quad(&sp10, temp_s3, &sp30);
            sp13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            unksp1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp1F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            unksp23 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp27 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp28 = (s16) ((s32) (arg0->unk8 + arg0->unk18) >> 1);
            sp2A = (s16) ((s32) (arg0->unkA + arg0->unk1A) >> 1);
            sp30 += sp32;
            sp2C = (s16) ((s32) (arg0->unkC + arg0->unk1C) >> 1);
            room_emit_subdivided_textured_quad(&sp10, temp_s3, &sp30, sp32);
            sp13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            unksp1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp1F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp20 = (s16) ((s32) (arg0->unk10 + arg0->unk18) >> 1);
            sp22 = (s16) ((s32) (arg0->unk12 + arg0->unk1A) >> 1);
            sp24 = (s16) ((s32) (arg0->unk14 + arg0->unk1C) >> 1);
            unksp2B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp2F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp31 += sp33;
            room_emit_subdivided_textured_quad(&sp10, temp_s3, &sp30);
            unksp1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp1F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            unksp2B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp2F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            unksp23 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp27 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
            sp10 = (s16) ((s32) (arg0->unk0 + arg0->unk10) >> 1);
            sp12 = (s16) ((s32) (arg0->unk2 + arg0->unk12) >> 1);
            sp30 -= sp32;
            sp14 = (s16) ((s32) (arg0->unk4 + arg0->unk14) >> 1);
            room_emit_subdivided_textured_quad(&sp10, temp_s3, &sp30, sp32);
        }
    } else {
block_16:
        if (arg0->unk4 >= 0x7D1) {
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $2, 0x8($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $3, 0xc($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $4, 0x10($s2) */);
            M2C_ERROR(/* unknown instruction: lwc2 $5, 0x14($s2) */);
            temp_a0 = *(void **)0x8009E888;
            *(void *)0x8009E888 = (void *) (temp_a0 + 0x18);
            temp_a0->unk3 = 5;
            temp_a0->unk4 = 0;
            temp_a0->unk7 = 0x28;
            M2C_ERROR(/* unknown instruction: swc2 $12, 0x8($a0) */);
            M2C_ERROR(/* unknown instruction: swc2 $13, 0xc($a0) */);
            M2C_ERROR(/* unknown instruction: swc2 $14, 0x10($a0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($v0) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v0) */);
            M2C_ERROR(/* unknown instruction: swc2 $14, ($v0) */);
            temp_a1 = *(void **)0x8009E78C;
            temp_a0->unk0 = (s32) ((temp_a0->unk0 & 0xFF000000) | (temp_a1->unk80 & 0xFFFFFF));
            var_a0 = (s32) temp_a0 & 0xFFFFFF;
            var_v0 = temp_a1->unk80 & 0xFF000000;
            goto block_22;
        }
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($s2) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s2) */);
        M2C_ERROR(/* unknown instruction: lwc2 $2, 0x8($s2) */);
        M2C_ERROR(/* unknown instruction: lwc2 $3, 0xc($s2) */);
        M2C_ERROR(/* unknown instruction: lwc2 $4, 0x10($s2) */);
        M2C_ERROR(/* unknown instruction: lwc2 $5, 0x14($s2) */);
        temp_a3 = *(void *)0x8009E888;
        *(void *)0x8009E888 = (void *) (temp_a3 + 0x34);
        temp_a3->unk3 = 0xC;
        sp38 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
        M2C_ERROR(/* unknown instruction: swc2 $12, 0x8($a3) */);
        M2C_ERROR(/* unknown instruction: swc2 $13, 0x14($a3) */);
        M2C_ERROR(/* unknown instruction: swc2 $14, 0x20($a3) */);
        if ((sp38 & 0x40000) || (M2C_ERROR(/* unknown instruction: lwc2 $6, ($t1) */), M2C_ERROR(/* unknown instruction: mtc2 $v0, $8 */), temp_a3->unkE = (u16) *(u16 *)0x8009E972, temp_a3->unk1A = (u16) saved_reg_gp->unk191C, M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */), M2C_ERROR(/* unknown instruction: mtc2 $v0, $8 */), temp_a3->unkC = (u8) arg2->unk0, temp_a3->unkD = (u8) arg2->unk1, M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */), M2C_ERROR(/* unknown instruction: mtc2 $v0, $8 */), temp_a3->unk18 = (s8) (arg2->unk0 + arg2->unk2), temp_a3->unk19 = (u8) arg2->unk1, M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */), M2C_ERROR(/* unknown instruction: mtc2 $v0, $8 */), temp_a3->unk24 = (u8) arg2->unk0, temp_a3->unk25 = (s8) (arg2->unk1 + arg2->unk3), M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */), temp_a3->unk7 = 0x3E, M2C_ERROR(/* unknown instruction: lwc2 $0, ($a0) */), M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($a0) */), temp_a3->unk30 = (s8) (arg2->unk0 + arg2->unk2), temp_a3->unk31 = (s8) (arg2->unk1 + arg2->unk3), sp38 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */), M2C_ERROR(/* unknown instruction: swc2 $14, ($v0) */), ((sp38 & 0x40000) != 0))) {
            *(void *)0x8009E888 = (void *) (*(void *)0x8009E888 - 0x34);
            return;
        }
        temp_a1_2 = *(void *)0x8009E78C;
        temp_a3->unk0 = (s32) ((temp_a3->unk0 & 0xFF000000) | (temp_a1_2->unk80 & 0xFFFFFF));
        var_a0 = (s32) temp_a3 & 0xFFFFFF;
        var_v0 = temp_a1_2->unk80 & 0xFF000000;
block_22:
        (*(void *)0x8009E78C)->unk80 = (s32) (var_v0 | var_a0);
    }
}
