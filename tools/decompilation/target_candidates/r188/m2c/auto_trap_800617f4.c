/* Unverified M2C draft; not matching C. */
s32 auto_func_800445e8(s32, s32);                   /* extern */
s32 recovered_func_8005e444(s16, s16, s32, s32, s32, s32, s32, s32, s32 *, s32, s32, s32, s32, ? *, ? *, s16 *, s32, void **); /* extern */
? xbuild_80063f44(s32, s32, s32, s32, s32, s32 *);  /* extern */
s16 xbuild_800642a8(s16, s16, ?, s32);              /* extern */

s32 auto_trap_800617f4(void *arg0, void **arg1) {
    s16 sp48;
    ? sp50;
    s32 sp60;
    ? sp64;
    ? sp68;
    void *sp6C;
    s32 sp70;
    ? *var_a0_2;
    ? *var_a3;
    s16 *var_t3;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_s3_2;
    s16 temp_s4;
    s16 temp_s5;
    s16 temp_s6;
    s16 temp_s7;
    s16 temp_v0;
    s16 temp_v1_4;
    s16 var_a0;
    s16 var_a1;
    s16 var_t0;
    s16 var_v1;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_lo;
    s32 temp_s3;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_v1_3;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s1;
    s32 var_s2;
    s32 var_t0_2;
    s32 var_t2;
    s32 var_t2_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    u16 temp_v1;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1_2;

    *arg1 = NULL;
    temp_v1 = arg0->unk44;
    temp_s5 = arg0->unk14;
    temp_s6 = arg0->unk16;
    temp_s7 = arg0->unk18;
    temp_s2 = arg0->unk3A;
    temp_s4 = arg0->unk3E;
    temp_s1 = arg0->unk42;
    if (!(temp_v1 & 0xF)) {
        var_v0_2 = temp_s5 < temp_s2;
        if (temp_v1 != 0) {
            temp_s3 = arg0->unk6E - arg0->unk6A;
            var_v0 = 1;
            if (temp_s3 >= 0) {
                temp_t0 = (s32) (temp_s3 * arg0->unk50) >> 7;
                if (temp_t0 > 0) {
                    temp_lo = (s32) (((s32) ((arg0->unk4E << 9) * temp_s3) >> 0x10) << 0x10) / temp_t0;
                    temp_a0 = arg0->unk52;
                    sp60 = temp_lo;
                    if (recovered_func_8005e444(temp_s2, temp_s4, temp_s2 + ((s32) (((temp_a0 * 4) + 0x80090000)->unk-6E4 * temp_t0) >> 0x10), temp_s4 + ((s32) (((((0x400 - temp_a0) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * temp_t0) >> 0x10), (s32) temp_s1, temp_s1 + ((s32) (temp_lo * temp_t0) >> 0x10), (s32) arg0->unk12, arg0->unk24, &sp60, temp_t0, 0, 0, 0, &sp64, &sp68, &sp48, 0, &sp6C) == 1) {
                        arg0->unk44 = (u16) ((s32) (auto_func_800445e8(sp48 - temp_s2, sp4C - temp_s4) << 7) / (s16) arg0->unk50);
                    } else {
                        arg0->unk44 = (u16) temp_s3;
                    }
                    goto block_7;
                }
                goto block_21;
            }
            /* Duplicate return node #53. Try simplifying control flow for better match */
            return var_v0;
        }
        goto block_8;
    }
block_7:
    var_v0_2 = temp_s5 < temp_s2;
block_8:
    var_a0 = temp_s5;
    if (var_v0_2 != 0) {
        var_a1 = temp_s2;
    } else {
        var_a0 = temp_s2;
        var_a1 = temp_s5;
    }
    var_v1 = temp_s6;
    if (temp_s6 < temp_s4) {
        var_t0 = temp_s4;
    } else {
        var_v1 = temp_s4;
        var_t0 = temp_s6;
    }
    temp_s3_2 = arg0->unk1C;
    var_s2 = temp_s7 - temp_s3_2;
    if (temp_s7 < temp_s1) {
        var_s1 = temp_s1 + temp_s3_2;
    } else {
        var_s2 = temp_s1 - temp_s3_2;
        var_s1 = temp_s7 + temp_s3_2;
    }
    xbuild_80063f44((s32) (var_a0 + 0x7E4B) >> 9, (s32) (var_a1 + 0xB4 + 0x80FF) >> 9, (s32) (0x7FB3 - var_v1) >> 9, (s32) (0x80FF - (var_t0 + 0xB4)) >> 9, 0x80106138, &sp70);
    if (sp70 > 0) {
        temp_v0 = xbuild_800642a8(temp_s5, temp_s6, 0x80106138, sp70);
        if (temp_v0 != -1) {
            temp_v1_2 = (temp_v0 * 0x68) + 0x801575A0;
            temp_a0_2 = arg0->unk18;
            var_v0 = 1;
            if (temp_v1_2->unk20 >= temp_a0_2) {
                var_t2 = 0;
                if (temp_a0_2 < temp_v1_2->unk22) {
                    goto block_21;
                }
                var_a0_2 = &sp50;
                var_a1_2 = arg0->unk38;
                var_a2 = arg0->unk3C;
                temp_v1_3 = (s32) (arg0->unk2C - var_a1_2) >> 2;
                temp_a3 = (s32) (arg0->unk30 - var_a2) >> 2;
                do {
                    var_a1_2 += temp_v1_3;
                    var_a2 += temp_a3;
                    var_a0_2->unk0 = (s16) (var_a1_2 >> 0x10);
                    var_a0_2->unk2 = (s16) (var_a2 >> 0x10);
                    var_t2 += 1;
                    var_a0_2 += 4;
                } while (var_t2 < 4);
                var_t3 = (s16 *)0x80106138;
                var_t2_2 = 0;
                if (sp70 > 0) {
loop_26:
                    temp_v0_2 = ((*var_t3 * 0x68) + 0x80150000)->unk7600;
                    var_t3 += 2;
                    sp6C = temp_v0_2;
                    if (temp_v0_2 != NULL) {
loop_27:
                        if (((sp6C->unk4 & 0x800010) == 0x10) && (sp6C != arg0) && (sp6C != arg0->unk24)) {
                            var_t0_2 = 0;
                            var_a3 = &sp50;
                            temp_t1 = temp_s3_2 + sp6C->unk1C;
loop_31:
                            var_v0_3 = var_a3->unk0 - sp6C->unk14;
                            if (var_v0_3 < 0) {
                                var_v0_3 = 0 - var_v0_3;
                            }
                            if (temp_t1 >= var_v0_3) {
                                var_v0_4 = var_a3->unk2 - sp6C->unk16;
                                if (var_v0_4 < 0) {
                                    var_v0_4 = 0 - var_v0_4;
                                }
                                if (temp_t1 >= var_v0_4) {
                                    temp_v1_4 = sp6C->unk18;
                                    temp_a1 = temp_v1_4 < var_s2;
                                    temp_a0_3 = temp_v1_4 - sp6C->unk56;
                                    if (((temp_a1 != 0) || (var_s1 < temp_v1_4)) && ((temp_a0_3 < var_s2) || (var_s1 < temp_a0_3)) && ((var_v0_5 = temp_v1_4 < var_s1, (temp_a1 != 0)) || (var_v0_5 = temp_v1_4 < var_s1, ((var_s2 < temp_a0_3) != 0)))) {
                                        if (var_v0_5 == 0) {
                                            var_t0_2 += 1;
                                            if (var_s1 >= temp_a0_3) {
                                                goto block_45;
                                            }
                                            goto block_47;
                                        }
                                        goto block_46;
                                    }
block_45:
                                    *arg1 = sp6C;
                                    return 1;
                                }
                                goto block_46;
                            }
block_46:
                            var_t0_2 += 1;
block_47:
                            var_a3 += 4;
                            if (var_t0_2 >= 4) {
                                goto block_48;
                            }
                            goto loop_31;
                        }
block_48:
                        temp_v0_3 = sp6C->unk20;
                        sp6C = temp_v0_3;
                        if (temp_v0_3 == NULL) {
                            goto block_49;
                        }
                        goto loop_27;
                    }
block_49:
                    var_t2_2 += 1;
                    if (var_t2_2 >= sp70) {
                        goto block_50;
                    }
                    goto loop_26;
                }
block_50:
                var_v0 = -1;
                if (temp_v0 == arg0->unk12) {
                    return 0;
                }
                arg0->unk12 = temp_v0;
                /* Duplicate return node #53. Try simplifying control flow for better match */
                return var_v0;
            }
            return var_v0;
        }
    }
block_21:
    return 1;
}
