/* Unverified M2C draft; not matching C. */
void room_emit_subdivided_flat_quad(s16 *arg0, s32 arg1) {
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
    s16 temp_a2;
    s32 temp_s2;
    s32 var_v1;
    void *temp_a0;
    void *temp_a1;

    if (arg1 < 2) {
        var_v1 = 0;
        if ((arg0->unk4 < 0xA0) || (arg0->unkC < 0xA0) || (arg0->unk14 < 0xA0) || (arg0->unk1C < 0xA0)) {
            var_v1 = 1;
        }
        if (var_v1 != 0) {
            if ((arg0->unk4 >= 0) || (arg0->unkC >= 0) || (arg0->unk14 >= 0) || (arg0->unk1C >= 0)) {
                sp13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp18 = (s16) ((s32) (arg0->unk0 + arg0->unk8) >> 1);
                sp1A = (s16) ((s32) (arg0->unk2 + arg0->unkA) >> 1);
                sp1C = (s16) ((s32) (arg0->unk4 + arg0->unkC) >> 1);
                sp20 = (s16) ((s32) (arg0->unk0 + arg0->unk10) >> 1);
                sp22 = (s16) ((s32) (arg0->unk2 + arg0->unk12) >> 1);
                temp_s2 = arg1 + 1;
                sp24 = (s16) ((s32) (arg0->unk4 + arg0->unk14) >> 1);
                sp28 = (s16) ((s32) (arg0->unk0 + arg0->unk8 + arg0->unk10 + arg0->unk18) >> 2);
                sp2A = (s16) ((s32) (arg0->unk2 + arg0->unkA + arg0->unk12 + arg0->unk1A) >> 2);
                temp_a2 = arg0->unk1C;
                sp2C = (s16) ((s32) (arg0->unk4 + arg0->unkC + arg0->unk14 + temp_a2) >> 2);
                room_emit_subdivided_flat_quad(&sp10, temp_s2, temp_a2);
                sp13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                unksp1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp1F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                unksp23 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp27 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp28 = (s16) ((s32) (arg0->unk8 + arg0->unk18) >> 1);
                sp2A = (s16) ((s32) (arg0->unkA + arg0->unk1A) >> 1);
                sp2C = (s16) ((s32) (arg0->unkC + arg0->unk1C) >> 1);
                room_emit_subdivided_flat_quad(&sp10, temp_s2);
                sp13 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp17 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                unksp1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp1F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp20 = (s16) ((s32) (arg0->unk10 + arg0->unk18) >> 1);
                sp22 = (s16) ((s32) (arg0->unk12 + arg0->unk1A) >> 1);
                sp24 = (s16) ((s32) (arg0->unk14 + arg0->unk1C) >> 1);
                unksp2B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp2F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                room_emit_subdivided_flat_quad(&sp10, temp_s2);
                unksp1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp1F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                unksp2B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp2F = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                unksp23 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp27 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                sp10 = (s16) ((s32) (arg0->unk0 + arg0->unk10) >> 1);
                sp12 = (s16) ((s32) (arg0->unk2 + arg0->unk12) >> 1);
                sp14 = (s16) ((s32) (arg0->unk4 + arg0->unk14) >> 1);
                room_emit_subdivided_flat_quad(&sp10, temp_s2);
            }
        } else {
            goto block_12;
        }
    } else {
block_12:
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($s1) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($s1) */);
        M2C_ERROR(/* unknown instruction: lwc2 $2, 0x8($s1) */);
        M2C_ERROR(/* unknown instruction: lwc2 $3, 0xc($s1) */);
        M2C_ERROR(/* unknown instruction: lwc2 $4, 0x10($s1) */);
        M2C_ERROR(/* unknown instruction: lwc2 $5, 0x14($s1) */);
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
        temp_a1->unk80 = (s32) ((temp_a1->unk80 & 0xFF000000) | ((s32) temp_a0 & 0xFFFFFF));
    }
}
