/* Unverified M2C draft; not matching C. */
s32 ecd_emit_render_quad_8002bae4(s16 arg0, s32 arg1, void *arg2, s32 arg3) {
    s16 sp0;
    s16 sp2;
    s16 sp4;
    s16 sp8;
    s16 spA;
    s16 spC;
    u16 sp10;
    ? sp18;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 var_v0_4;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_lo;
    s32 temp_t0;
    s32 temp_v1_2;
    s32 var_v0;
    s8 var_v0_2;
    u16 temp_t5;
    u16 temp_t6;
    u16 var_v0_3;
    u32 temp_t0_2;
    void *temp_a0_2;
    void *temp_v1;
    void *temp_v1_3;

    var_v0 = (u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860;
    if (var_v0 != 0) {
        temp_v1 = (arg0 * 0x14) + 0x80101D90;
        temp_t6 = temp_v1->unkE;
        temp_a1 = arg2->unk8;
        temp_t5 = temp_v1->unk10;
        temp_v0 = arg2->unk14 - *(u16 *)0x8009E8C4;
        sp0 = temp_v0;
        sp8 = temp_v0;
        temp_v0_2 = arg2->unk16 - *(u16 *)0x8009E8CA;
        sp4 = temp_v0_2;
        spC = temp_v0_2;
        temp_t0 = (s32) (arg1 * temp_a1) >> 0x10;
        temp_v0_3 = (arg2->unk18 - *(u16 *)0x8009E8C6) - temp_t0;
        sp2 = temp_v0_3;
        temp_a0 = (s32) (temp_t5 * temp_a1) >> 0xF;
        spA = (temp_v0_3 - temp_a0) - temp_t0;
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($sp) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($sp) */);
        M2C_ERROR(/* unknown instruction: lwc2 $2, ($v0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $3, 0x4($v0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $4, ($sp) */);
        M2C_ERROR(/* unknown instruction: lwc2 $5, 0x4($sp) */);
        sp20 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
        var_v0 = (s32) &sp10;
        if (!(sp20 & 0x40000)) {
            M2C_ERROR(/* unknown instruction: swc2 $12, ($v0) */);
            M2C_ERROR(/* unknown instruction: swc2 $13, ($v0) */);
            M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
            temp_t0_2 = *(void *)0x8009E888;
            *(void *)0x8009E888 = (u32) (temp_t0_2 + 0x28);
            temp_t0_2->unk3 = 9;
            temp_lo = (s32) (((s32) (temp_t6 * temp_a1) >> 0x10) * (sp12 - sp1A)) / temp_a0;
            if (arg3 & 0x200) {
                var_v0_2 = *(u8 *)0x80101005 + 0x20;
                goto block_7;
            }
            if (arg3 & 0x100) {
                temp_v0_4 = *(s16 *)0x8009E748;
                var_v0_2 = 0x80;
                if (temp_v0_4 >= 0x71) {
                    var_v0_2 = temp_v0_4 + 0x10;
                }
block_7:
                temp_t0_2->unk4 = var_v0_2;
                temp_t0_2->unk5 = var_v0_2;
                temp_t0_2->unk6 = var_v0_2;
            } else {
                M2C_ERROR(/* unknown instruction: lwc2 $6, ($t7) */);
                M2C_ERROR(/* unknown instruction: mtc2 $v0, $8 */);
                M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */);
                temp_t0_2->unk4 = sp28;
            }
            temp_v1_2 = arg3 & 0x1800;
            if (temp_v1_2 != 0) {
                temp_t0_2->unk7 = 0x2E;
                if (temp_v1_2 == 0x800) {
                    var_v0_3 = (((arg0 * 0x14) + 0x80100000)->unk1D98 & 0xFF9F) | 0x20;
                } else if (arg3 & 0x800) {
                    var_v0_3 = ((arg0 * 0x14) + 0x80100000)->unk1D98 & 0xFF9F;
                } else {
                    var_v0_3 = (((arg0 * 0x14) + 0x80100000)->unk1D98 & 0xFF9F) | 0x40;
                }
            } else {
                temp_t0_2->unk7 = 0x2C;
                var_v0_3 = ((arg0 * 0x14) + 0x80100000)->unk1D98;
            }
            temp_t0_2->unk16 = var_v0_3;
            if (arg3 & 0x2000) {
                temp_t0_2->unk8 = (s16) (sp10 + temp_lo);
                temp_t0_2->unkA = (u16) sp1A;
                temp_t0_2->unk10 = (s16) (sp10 - temp_lo);
                temp_t0_2->unk12 = (u16) sp1A;
                temp_t0_2->unk18 = (s16) (sp10 + temp_lo);
                temp_t0_2->unk1A = (u16) sp12;
                var_v0_4 = sp10 - temp_lo;
            } else {
                temp_t0_2->unk8 = (s16) (sp10 - temp_lo);
                temp_t0_2->unkA = (u16) sp1A;
                temp_t0_2->unk10 = (s16) (sp10 + temp_lo);
                temp_t0_2->unk12 = (u16) sp1A;
                temp_t0_2->unk18 = (s16) (sp10 - temp_lo);
                temp_t0_2->unk1A = (u16) sp12;
                var_v0_4 = sp10 + temp_lo;
            }
            temp_t0_2->unk20 = var_v0_4;
            temp_t0_2->unk22 = (u16) sp12;
            temp_v1_3 = (arg0 * 0x14) + 0x80101D90;
            temp_t0_2->unkE = (u16) temp_v1_3->unk6;
            temp_t0_2->unkC = (s8) temp_v1_3->unkA;
            temp_t0_2->unkD = (s8) temp_v1_3->unkC;
            temp_t0_2->unk14 = (s8) (((u8) temp_v1_3->unkA + temp_t6) - 1);
            temp_t0_2->unk15 = (s8) temp_v1_3->unkC;
            temp_t0_2->unk1C = (s8) temp_v1_3->unkA;
            temp_t0_2->unk1D = (s8) (((u8) temp_v1_3->unkC + temp_t5) - 1);
            temp_t0_2->unk24 = (s8) (((u8) temp_v1_3->unkA + temp_t6) - 1);
            temp_t0_2->unk25 = (s8) (((u8) temp_v1_3->unkC + temp_t5) - 1);
            temp_a0_2 = *(void **)0x8009E78C;
            temp_t0_2->unk0 = (s32) ((temp_t0_2->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
            var_v0 = (temp_a0_2->unk80 & 0xFF000000) | (temp_t0_2 & 0xFFFFFF);
            temp_a0_2->unk80 = var_v0;
        }
    }
    return var_v0;
}
