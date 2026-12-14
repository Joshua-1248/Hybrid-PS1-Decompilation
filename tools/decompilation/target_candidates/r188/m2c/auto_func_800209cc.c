/* Unverified M2C draft; not matching C. */
? libapi_printf(?, s32, s32, s16 *);                /* extern */
s32 xbuild_80064be8(void *, s16);                   /* extern */

s32 auto_func_800209cc(void *arg0, s16 arg1, s32 arg2, s16 *arg3) {
    s16 *sp10;
    s16 *var_a3;
    s16 *var_s6;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_s4;
    s16 temp_t0;
    s16 temp_t2;
    s16 temp_v0_11;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_9;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 var_s4;
    s16 var_s5;
    s16 var_v0_6;
    s16 var_v0_7;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_s3;
    s32 temp_v0_10;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 var_s7;
    s32 var_s7_2;
    s32 var_t4;
    s32 var_t5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *var_t1;

    var_s7 = 0;
    temp_v0 = (arg1 * 0x68) + 0x801575A0;
    var_s5 = temp_v0->unk20;
    var_s4 = temp_v0->unk22;
    sp10 = arg3;
    if (arg2 > 0) {
        var_s6 = sp10;
        do {
            temp_a1 = *var_s6;
            temp_v0_2 = (temp_a1 * 0x68) + 0x801575A0;
            temp_s1 = temp_v0_2->unk20;
            temp_s2 = temp_v0_2->unk22;
            temp_s3 = temp_s1 < var_s5;
            if (((temp_s3 != 0) || (var_s4 < temp_s2)) && ((temp_s1 - temp_s2) >= arg0->unk56) && (xbuild_80064be8(arg0, temp_a1) != 0)) {
                var_v0 = var_s4 < temp_s2;
                if (temp_s3 != 0) {
                    var_v0 = var_s4 < temp_s2;
                    if (temp_s1 >= (arg0->unk18 - arg0->unk54)) {
                        var_s5 = temp_s1;
                    }
                }
                if ((var_v0 != 0) && ((arg0->unk18 - arg0->unk56) >= temp_s2)) {
                    var_s4 = temp_s2;
                }
            }
            var_s7 += 1;
            var_s6 += 2;
        } while (var_s7 < arg2);
    }
    arg0->unk5A = var_s4;
    if ((arg0->unk1A == 0) || (arg0->unk4 & 0x04000000)) {
        temp_s4 = var_s4 + 1 + arg0->unk56;
        temp_v0_3 = temp_s4 << 0x10;
        if (arg0->unk18 < temp_s4) {
            arg0->unk18 = temp_s4;
            arg0->unk34 = temp_v0_3;
            arg0->unk40 = temp_v0_3;
        }
    }
    arg0->unk58 = var_s5;
    if (var_s5 < arg0->unk18) {
        temp_v0_4 = var_s5 << 0x10;
        arg0->unk18 = var_s5;
        arg0->unk34 = temp_v0_4;
        arg0->unk40 = temp_v0_4;
    }
    if ((arg0->unk1A == 0) || (arg0->unk4 & 0x04000000)) {
        var_t5 = 0;
        temp_v0_5 = arg0->unk56;
        temp_a0 = arg0->unk5A;
        var_t4 = 0;
        if (temp_a0 >= (arg0->unk18 - temp_v0_5)) {
            temp_v0_6 = temp_a0 + temp_v0_5 + 1;
            arg0->unk18 = temp_v0_6;
            arg0->unk34 = (s32) (temp_v0_6 << 0x10);
        }
        temp_v0_7 = arg0->unk58;
        if (temp_v0_7 < arg0->unk18) {
            arg0->unk18 = temp_v0_7;
            arg0->unk34 = (s32) (arg0->unk58 << 0x10);
        }
        var_s7_2 = 0;
        if (arg2 > 0) {
            var_a3 = sp10;
loop_27:
            var_t1 = ((*var_a3 * 0x68) + 0x80150000)->unk7600;
            if (var_t1 != NULL) {
loop_29:
                if ((var_t1->unk4 & 0x10) && (var_t1 != arg0->unk24)) {
                    temp_v1 = arg0->unk1C + var_t1->unk1C;
                    var_v0_2 = arg0->unk14 - var_t1->unk14;
                    if (var_v0_2 < 0) {
                        var_v0_2 = 0 - var_v0_2;
                    }
                    if (temp_v1 >= var_v0_2) {
                        var_v0_3 = arg0->unk16 - var_t1->unk16;
                        if (var_v0_3 < 0) {
                            var_v0_3 = 0 - var_v0_3;
                        }
                        if ((temp_v1 >= var_v0_3) && (arg0 != var_t1)) {
                            temp_a0_2 = var_t1->unk18;
                            temp_v1_2 = arg0->unk18;
                            temp_a2 = temp_a0_2 - var_t1->unk56;
                            temp_a1_2 = temp_a2 - 1;
                            if (temp_a1_2 >= temp_v1_2) {
                                if (temp_a1_2 < arg0->unk58) {
                                    arg0->unk58 = temp_a1_2;
                                }
                                goto block_72;
                            }
                            var_v0_4 = temp_a0_2 < temp_v1_2;
                            if (((temp_v1_2 >= temp_a0_2) && (var_v0_4 = temp_a0_2 < temp_v1_2, ((temp_a0_2 < (temp_v1_2 - arg0->unk56)) == 0))) || ((var_v0_4 == 0) && (temp_v1_2 >= temp_a2))) {
                                temp_a0_3 = var_t1->unk18;
                                temp_t0 = arg0->unk18;
                                temp_t2 = arg0->unk56;
                                temp_a1_3 = (temp_a0_3 - temp_t0) + temp_t2 + 1;
                                temp_a2_2 = (temp_a0_3 - var_t1->unk56) - (temp_t0 + 1);
                                var_v0_5 = temp_a2_2;
                                if (temp_a2_2 < 0) {
                                    var_v0_5 = 0 - var_v0_5;
                                }
                                var_v1 = temp_a1_3;
                                if (temp_a1_3 < 0) {
                                    var_v1 = 0 - var_v1;
                                }
                                if (var_v0_5 < var_v1) {
                                    if (var_t5 == 0) {
                                        var_v0_6 = temp_t0 + temp_a2_2;
                                        if (((temp_t0 + temp_a2_2) - temp_t2) >= arg0->unk5A) {
                                            var_t4 += temp_a2_2;
                                            goto block_65;
                                        }
                                    }
                                    if (var_t4 == 0) {
                                        temp_v1_3 = arg0->unk18;
                                        var_t5 += temp_a1_3;
                                        if (arg0->unk58 >= (temp_v1_3 + temp_a1_3)) {
                                            var_v0_7 = temp_v1_3 + temp_a1_3;
                                            goto block_61;
                                        }
                                    }
                                    if (!(arg0->unk4 & 0x04200000)) {
                                        goto block_69;
                                    }
                                    goto block_68;
                                    goto block_71;
                                }
                                if (var_t4 == 0) {
                                    var_v0_7 = temp_t0 + temp_a1_3;
                                    if (arg0->unk58 >= (temp_t0 + temp_a1_3)) {
                                        var_t5 += temp_a1_3;
block_61:
                                        arg0->unk18 = var_v0_7;
                                        temp_v0_8 = var_v0_7 << 0x10;
                                        arg0->unk34 = temp_v0_8;
                                        arg0->unk40 = temp_v0_8;
                                        goto block_72;
                                    }
                                }
                                if (var_t5 == 0) {
                                    temp_v0_9 = arg0->unk18;
                                    var_t4 += temp_a2_2;
                                    if (((temp_v0_9 + temp_a2_2) - arg0->unk56) >= arg0->unk5A) {
                                        var_v0_6 = temp_v0_9 + temp_a2_2;
block_65:
                                        arg0->unk18 = var_v0_6;
                                        temp_v0_10 = var_v0_6 << 0x10;
                                        arg0->unk34 = temp_v0_10;
                                        arg0->unk40 = temp_v0_10;
                                        temp_v0_11 = arg0->unk18;
                                        if (temp_v0_11 < arg0->unk58) {
                                            arg0->unk58 = temp_v0_11;
                                        }
                                        goto block_72;
                                    }
                                }
                                if (arg0->unk4 & 0x04200000) {
block_68:
                                    arg0->unk48 = -1;
                                } else {
block_69:
                                    if (arg0->unk1A != 0) {
                                        libapi_printf(0x800113B0, (s32) (0 - ((arg0 - 0x800EE2D0) * 0x42108421)) >> 2, temp_a2_2, var_a3);
                                        arg0->unk4 = (s32) (arg0->unk4 | 0x80);
                                    }
                                }
block_71:
                                return -1;
                            }
                            goto block_72;
                        }
                        goto block_72;
                    }
                    goto block_72;
                }
block_72:
                var_t1 = var_t1->unk20;
                if (var_t1 == NULL) {
                    goto block_73;
                }
                goto loop_29;
            }
block_73:
            var_s7_2 += 1;
            var_a3 += 2;
            if (var_s7_2 >= arg2) {
                goto block_74;
            }
            goto loop_27;
        }
block_74:
        /* Duplicate return node #75. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
