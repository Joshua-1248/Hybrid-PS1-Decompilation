/* Unverified M2C draft; not matching C. */
? auto_func_8007bab4(u8, u8, u8 *, s16);            /* extern */
? auto_func_8007bbbc(u8, u8, s32, u16 *);           /* extern */
? auto_func_8007d160(u8, u8, s32, u16 *);           /* extern */
s32 auto_leaf_80077800(s32, s16);                   /* extern */

void auto_static_800781e4(s16 arg0, s16 arg1, s8 arg2) {
    u8 sp38;
    u16 sp48;
    u8 sp4C;
    u8 sp4D;
    s8 sp54;
    s8 sp55;
    s32 sp68;
    s16 var_a0;
    s16 var_a1;
    s32 temp_s3;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s8 temp_v0;
    u8 temp_a2;
    u8 temp_s2;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    void *temp_s0;
    void *temp_s6;

    temp_s0 = ((arg0 * 4) + 0x80170000)->unk18A8 + (arg1 * 0xB0);
    temp_s2 = temp_s0->unk17;
    auto_func_8007bab4(temp_s0->unk26, (temp_s2 + temp_s0)->unk37, &sp38, arg0);
    if (temp_s0->unk1C == 1) {
        var_a0 = arg0;
        if (temp_s0->unk15 == 0) {
            var_a1 = arg1;
            temp_s0->unk1D = arg2;
            temp_s0->unk1C = 0U;
            temp_s0->unk15 = 1U;
            goto block_33;
        }
    }
    if (temp_s0->unk1E == 2) {
        var_a0_2 = arg0 << 0x10;
        if (temp_s0->unk19 == 0) {
            var_s1 = 0;
            if ((s32) sp38 > 0) {
                temp_s6 = temp_s2 + temp_s0;
                temp_s3 = arg2 & 0xFF;
                sp68 = temp_s3 * 0x1900;
                var_s2 = 0;
                do {
                    auto_func_8007bbbc(temp_s0->unk26, temp_s6->unk37, var_s2 >> 0x10, &sp48);
                    temp_v1 = temp_s0->unk18;
                    if (temp_v1 != 1) {
                        if ((s32) temp_v1 < 2) {
                            temp_v0 = arg2 & 0x7F;
                            if (temp_v1 != 0) {
                                var_a2 = var_s2 >> 0x10;
                            } else {
                                sp55 = temp_v0;
                                sp54 = temp_v0;
                                goto block_20;
                            }
                        } else {
                            var_a2 = var_s2 >> 0x10;
                            if (temp_v1 != 2) {

                            } else {
                                goto block_20;
                            }
                        }
                    } else {
                        if ((u32) ((arg2 - 0x41) & 0xFF) < 0x3FU) {
                            if ((temp_s3 * 0x64) < 0) {

                            }
                        }
block_20:
                        var_a2 = var_s2 >> 0x10;
                    }
                    var_s1 += 1;
                    auto_func_8007d160(temp_s0->unk26, temp_s6->unk37, var_a2, &sp48);
                    var_s2 += 0x10000;
                } while (var_s1 < (s32) sp38);
                var_a0_2 = arg0 << 0x10;
            }
        }
        temp_s0->unk90 = auto_leaf_80077800(var_a0_2 >> 0x10, arg1);
        temp_s0->unk1E = 0U;
        return;
    }
    var_a0_3 = arg0 << 0x10;
    if (temp_s0->unk1F == 2) {
        temp_a2 = temp_s0->unk1B;
        if (temp_a2 == 0x10) {
            var_s1_2 = 0;
            if ((s32) sp38 > 0) {
                var_a2_2 = 0;
                do {
                    temp_v1_2 = temp_s0->unk1A;
                    *(0x800DBF34 + (temp_v1_2 * 4))(temp_s0->unk26, (temp_s2 + temp_s0)->unk37, var_a2_2, sp48 | (sp4A << 0x10), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (s32) temp_v1_2, arg2 & 0xFF);
                    var_s1_2 += 1;
                    var_a2_2 = var_s1_2;
                } while (var_s1_2 < (s32) sp38);
                var_a0_3 = arg0 << 0x10;
            }
        } else {
            temp_v1_3 = temp_s0->unk1A;
            ((temp_v1_3 * 4) + 0x800E0000)->unk-40CC(temp_s0->unk26, (temp_s2 + temp_s0)->unk37, temp_a2, sp48 | (sp4A << 0x10), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */), (s32) temp_v1_3, arg2 & 0xFF);
            var_a0_3 = arg0 << 0x10;
        }
        temp_s0->unk90 = auto_leaf_80077800(var_a0_3 >> 0x10, arg1);
        temp_s0->unk1F = 0U;
        return;
    }
    var_a0 = arg0;
    var_a1 = arg1;
block_33:
    temp_s0->unk90 = auto_leaf_80077800((s32) var_a0, var_a1);
}
