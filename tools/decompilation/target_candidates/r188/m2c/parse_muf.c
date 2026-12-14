/* Unverified M2C draft; not matching C. */
? auto_large_800285b4(?, s32);                      /* extern */
s16 getclut(s16, s16);                              /* extern */
s16 material_compute_tpage(u8, s16, s16, s16);      /* extern */
s32 parse_muf_fragment(s32 *, u16);                 /* extern */
u16 stream_read_u16le(s32 *);                       /* extern */
u8 stream_read_u8(s32 *);                           /* extern */
s32 xbuild_800490d4(s16, u8, s16 *, s32);           /* extern */

s32 parse_muf(s32 arg0, s16 arg1) {
    s16 sp10;                                       /* compiler-managed */
    s16 sp12;                                       /* compiler-managed */
    u16 sp14;
    u16 sp16;
    s32 sp18;
    u16 sp20;
    s32 sp28;
    ? var_a0;
    s16 temp_s1_2;
    s16 temp_s2_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 var_s5;
    s16 var_s6;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_4;
    s32 temp_v0_2;
    s32 temp_v0_5;
    s32 var_a1;
    s32 var_fp;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u16 temp_a1;
    u16 temp_s0_3;
    u16 temp_s1;
    u16 temp_s4;
    u16 temp_v0;
    u8 temp_s3;
    u8 temp_v1;
    u8 temp_v1_2;
    void *temp_s0_5;
    void *temp_s2;
    void *temp_v0_6;
    void *temp_v1_3;
    void *temp_v1_4;

    var_s6 = 0x300;
    var_s5 = 0x198;
    sp18 = arg0;
    stream_read_u8(&sp18);
    temp_v0 = stream_read_u16le(&sp18);
    sp20 = temp_v0;
    var_fp = 0;
    if ((s32) temp_v0 > 0) {
        sp28 = (s32) arg1;
loop_2:
        temp_s3 = stream_read_u8(&sp18);
        temp_s4 = stream_read_u16le(&sp18);
        if (temp_s3 & 3) {
            var_s1 = 0x100;
            if (temp_s3 & 2) {
                var_s1 = 0x10;
            }
            temp_v0_2 = temp_s4 & 0xFFFF;
            (temp_v0_2 + 0x80170000)->unk6220 = (s8) (temp_s3 & 3);
            *(0x80156F18 + (temp_v0_2 * 4)) = sp18;
            var_s0 = 0;
            if (var_s1 != 0) {
                do {
                    stream_read_u16le(&sp18);
                    var_s0 += 1;
                } while (var_s0 < var_s1);
            }
            if (sp28 != 0) {
                if (((temp_s4 & 0xFFFF) + 0x80170000)->unk6220 == 1) {
                    if (var_s6 != 0x300) {
                        var_s6 = 0x300;
                        var_s5 += 1;
                    }
                    sp10 = var_s6;
                    sp12 = var_s5;
                    sp14 = 0x100;
                    sp16 = 1;
                    temp_s0 = temp_s4 & 0xFFFF;
                    xbuild_800490d4((s16) temp_s4, -1U, &sp10, *(0x80156F18 + (temp_s0 * 4)));
                    ((temp_s0 * 2) + 0x80100000)->unk14F0 = getclut(var_s6, var_s5);
                    temp_v0_3 = var_s5 + 1;
                    var_s5 = temp_v0_3;
                    var_a1 = 0;
                    if (temp_v0_3 >= 0x200) {
                        var_a0 = 0x800148F8;
                        goto block_33;
                    }
                } else {
                    temp_s0_2 = temp_s4 & 0xFFFF;
                    if ((temp_s0_2 + 0x80170000)->unk6220 == 2) {
                        sp10 = var_s6;
                        sp12 = var_s5;
                        sp14 = 0x10;
                        sp16 = 1;
                        xbuild_800490d4((s16) temp_s4, -2U, &sp10, *(0x80156F18 + (temp_s0_2 * 4)));
                        ((temp_s0_2 * 2) + 0x80100000)->unk14F0 = getclut(var_s6, var_s5);
                        temp_v0_4 = var_s6 + 0x40;
                        var_s6 = temp_v0_4;
                        var_v0_2 = var_s5 << 0x10;
                        if (temp_v0_4 == 0x400) {
                            var_s6 = 0x300;
                            var_s5 += 1;
                            var_v0_2 = var_s5 << 0x10;
                        }
                        var_a1 = 0;
                        if ((var_v0_2 >> 0x10) == 0x200) {
                            var_a0 = 0x8001490C;
                            goto block_33;
                        }
                    }
                }
            }
            goto block_34;
        }
        temp_s1 = stream_read_u16le(&sp18);
        temp_s0_3 = stream_read_u16le(&sp18);
        temp_a1 = stream_read_u16le(&sp18);
        temp_v0_5 = (temp_s4 & 0xFFFF) * 0x14;
        temp_s2 = temp_v0_5 + 0x80101D90;
        temp_s2->unkE = temp_s1;
        temp_s2->unk10 = temp_s0_3;
        temp_s2->unk5 = (s8) temp_a1;
        temp_s2->unk4 = temp_s3;
        if ((temp_a1 & 0xFFFF) == 1) {
            var_v0 = parse_muf_fragment(&sp18, temp_a1);
            if (var_v0 >= 0) {
                *(0x80101D90 + temp_v0_5) = (s32) saved_reg_gp->unk15F4;
                temp_s2->unk6 = (u16) (void *)0x800A5E36->unk0;
                temp_s2->unkA = (u16) (void *)0x800A5E36->unk-6;
                temp_s2->unkC = (u16) (void *)0x800A5E36->unk-4;
                temp_s2->unk4 = (u8) (void *)0x800A5E36->unk-12;
                if (sp28 != 0) {
                    temp_v0_6 = ((temp_s4 & 0xFFFF) * 0x14) + 0x80101D90;
                    sp10 = temp_v0_6->unkA;
                    sp12 = temp_v0_6->unkC;
                    sp14 = temp_v0_6->unkE;
                    temp_v1 = temp_v0_6->unk4;
                    switch (temp_v1) {              /* switch 1; irregular */
                    case 0:                         /* switch 1 */
                        var_v0_3 = (s32) ((sp14 + 3) << 0x10) >> 0x12;
block_26:
                        sp14 = (u16) var_v0_3;
                        break;
                    case 1:                         /* switch 1 */
                        var_v0_3 = (s32) ((sp14 + 1) << 0x10) >> 0x11;
                        goto block_26;
                    }
                    temp_s0_4 = (temp_s4 & 0xFFFF) * 0x14;
                    temp_s0_5 = temp_s0_4 + 0x80101D90;
                    sp16 = temp_s0_5->unk10;
                    *(0x80101D90 + temp_s0_4) = xbuild_800490d4((s16) temp_s4, temp_s0_5->unk4, (s16 *) &sp10, *(0x80101D90 + temp_s0_4));
                    temp_s1_2 = sp10 & 0xFFC0;
                    temp_s2_2 = sp12 & 0xFF00;
                    temp_s0_5->unk8 = material_compute_tpage(temp_s0_5->unk4, (s16) temp_s4, temp_s1_2, temp_s2_2);
                    temp_s0_5->unkA = (u16) (temp_s0_5->unkA - temp_s1_2);
                    temp_s0_5->unkC = (u16) (temp_s0_5->unkC - temp_s2_2);
                    temp_v1_2 = temp_s0_5->unk4;
                    switch (temp_v1_2) {            /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        temp_v1_3 = ((temp_s4 & 0xFFFF) * 0x14) + 0x80101D90;
                        temp_v1_3->unkA = (u16) (temp_v1_3->unkA * 4);
                        break;
                    case 1:                         /* switch 2 */
                        temp_v1_4 = ((temp_s4 & 0xFFFF) * 0x14) + 0x80101D90;
                        temp_v1_4->unkA = (u16) (temp_v1_4->unkA * 2);
                        break;
                    }
                }
                goto block_34;
            }
        } else {
            var_a0 = 0x80014920;
            var_a1 = temp_a1 & 0xFFFF;
block_33:
            auto_large_800285b4(var_a0, var_a1);
block_34:
            var_fp += 1;
            if (var_fp >= (s32) sp20) {
                goto block_35;
            }
            goto loop_2;
        }
    } else {
block_35:
        var_v0 = 0;
    }
    return var_v0;
}
