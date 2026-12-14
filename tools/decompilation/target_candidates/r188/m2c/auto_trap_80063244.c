/* Unverified M2C draft; not matching C. */
s32 auto_func_800445e8(s32, s32);                   /* extern */
? auto_func_8005fd10(s32, s32, s32, s32, s32, void *, s16 *, s32 *); /* extern */
? auto_func_8005ff40(s32, s32, void *, s16 *);      /* extern */
s32 auto_leaf_80044584(s32, s16, s32);              /* extern */
? ecd_alloc(?, s16, s16, s16, s32, s32, s32, s32);  /* extern */
? entity_fx_runtime_pre_deactivate(?, s16, s16, s16, s32, s32, s32); /* extern */
s32 game_rand16();                                  /* extern */
s32 recovered_func_8005e444(s32, s32, s16, s16, s32, s32, s32, void *, s32 *, s32, s32, s32, s32, ? *, s32 *, s16 *, s32, void **); /* extern */
? split_80037e1c(void *, s16, s16);                 /* extern */
? split_80038544(s16, void *, s16, s16, void *);    /* extern */
s32 xbuild_800444a8(s32, s32, s32, s32);            /* extern */
? xbuild_8005fb0c(s32, s32, s32 *, ? *);            /* extern */
s32 xbuild_8009d5b4(s16, s32);                      /* extern */

s32 auto_trap_80063244(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 sp48;
    s32 sp50;
    ? sp54;
    s32 sp58;
    void *sp5C;
    void *sp60;
    s32 sp68;
    s32 sp70;
    s32 sp78;
    s32 sp80;
    s32 sp88;
    void *sp90;
    s32 sp98;
    s32 spA0;
    ? var_a0_2;
    ? var_a0_3;
    s16 temp_s1;
    s16 temp_s7;
    s16 var_a1;
    s16 var_a2;
    s16 var_a3;
    s16 var_s2;
    s16 var_s3_2;
    s16 var_t0;
    s32 temp_s0;
    s32 temp_s1_2;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_fp;
    s32 var_s0;
    s32 var_s5;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_v1;
    u16 temp_v1_2;
    void *var_s3;

    var_fp = 0x7FFFFFFF;
    var_s5 = 0x800EE34C;
    sp68 = arg2;
    sp98 = (arg2 - 0x20) & 0xFFF;
    var_s6 = 0xE9;
    sp70 = arg3;
    spA0 = (arg2 + 0x20) & 0xFFF;
    sp60 = arg0;
    sp90 = NULL;
    sp78 = (s32) arg1->unk0;
    sp80 = (s32) arg1->unk4;
    sp88 = (s32) arg1->unk2;
    temp_s7 = ((arg3 * 0x2C) + 0x80090000)->unk-696E;
    var_s3 = (void *)0x800EE34C;
    sp50 = 0;
    do {
        if ((var_s3->unk4 & 0x40) && (var_s5 != sp60) && (var_s5 != sp60->unk24)) {
            temp_s1 = var_s3->unk14 - sp78;
            temp_s0 = var_s3->unk16 - sp80;
            temp_s4 = (temp_s1 * temp_s1) + (temp_s0 * temp_s0);
            if ((temp_s4 < var_fp) && (temp_s4 != 0)) {
                temp_v0 = xbuild_8009d5b4(temp_s1, temp_s0);
                var_v0_2 = xbuild_8009d5b4(var_s3->unk1C, auto_leaf_80044584(temp_v0, temp_s1, temp_s0));
                var_a0 = temp_v0 - var_v0_2;
                if (var_v0_2 == 0) {
                    var_v0_2 = 1;
                    var_a0 = temp_v0 - 1;
                }
                if (xbuild_800444a8(var_a0 & 0xFFF, (temp_v0 + var_v0_2) & 0xFFF, sp98, spA0) != 0) {
                    var_fp = temp_s4;
                    sp90 = var_s3;
                }
            }
        }
        var_s6 -= 1;
        var_s3 += 0x7C;
        var_s5 += 0x7C;
    } while (var_s6 != 0);
    temp_s1_2 = (s32) sp90 & (0 - ((temp_s7 * temp_s7) >= var_fp));
    var_t0 = temp_s7;
    if (temp_s1_2 != 0) {
        var_s2 = temp_s1_2->unk14;
        var_s3_2 = temp_s1_2->unk16;
        var_s0 = temp_s1_2->unk18 - (((s32) (temp_s1_2->unk56 << 0x10) >> 0x13) * 5);
        var_t0 = auto_func_800445e8(var_s2 - sp78, var_s3_2 - sp80) - temp_s1_2->unk1C;
        if (var_t0 <= 0) {
            var_t0 = 1;
        }
        sp50 = (s32) ((var_s0 - sp88) << 0x10) / var_t0;
    } else {
        var_s0 = sp88;
        var_s2 = sp78 + ((s32) (((sp68 * 4) + 0x80090000)->unk-6E4 * temp_s7) >> 0x10);
        var_s3_2 = sp80 + ((s32) (((((0x400 - sp68) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * temp_s7) >> 0x10);
    }
    temp_v0_2 = recovered_func_8005e444(sp78, sp80, var_s2, var_s3_2, sp88, var_s0, (s32) sp60->unk12, sp60, &sp50, (s32) var_t0, 1, 0, 0x10, &sp54, &sp58, &sp48, temp_s1_2, &sp5C);
    var_v0 = 0x20;
    if (temp_v0_2 != 4) {
        var_v0 = 0;
        if (temp_v0_2 != 0) {
            if (temp_v0_2 == 1) {
                xbuild_8005fb0c(sp78, sp80, &sp58, &sp54);
            } else {
                auto_func_8005fd10(sp78, sp80, sp88, sp68, sp50, sp5C, &sp48, &sp58);
            }
            var_v0 = 1;
            if (sp58 != -1) {
                var_a0_2 = 0xC1;
                if (game_rand16() & 1) {
                    var_a0_2 = 0xC0;
                }
                ecd_alloc(var_a0_2, sp48, sp4C, (s16) (sp4A + 0xC), (s32) (s16) sp58, 0, 0, -2);
                var_v0 = 1;
            }
            if (temp_v0_2 != 1) {
                if ((sp58 >= 0) && (sp5C->unk4 & 0x200)) {
                    temp_v1 = sp5C->unk1A;
                    if (((u32) (temp_v1 - 0x5E) < 2U) || ((s16) temp_v1 == 0x63) || ((s16) temp_v1 == 0x65)) {
                        auto_func_8005ff40(sp78, sp80, sp5C, &sp48);
                        var_a1 = sp48.unk0;
                        var_a2 = sp48.unk4;
                        var_a3 = sp48.unk2;
                        var_a0_3 = 0x12;
                    } else {
                        var_a0_3 = 0x1F;
                        var_a1 = sp48;
                        var_a2 = sp4C;
                        var_a3 = (s16) sp4A;
                    }
                    entity_fx_runtime_pre_deactivate(var_a0_3, var_a1, var_a2, var_a3, -1, (s32) (s16) sp58, 0);
                }
                if ((s16) sp5C->unk1A == 0) {
                    split_80037e1c(sp60, (s16) sp70, (s16) arg4);
                    return 0x10;
                }
                split_80038544((s16) sp68, sp5C, (s16) sp70, (s16) arg4, sp60);
                temp_v1_2 = sp5C->unk1A;
                var_v0 = 8;
                if ((u32) (temp_v1_2 - 0x5E) >= 2U) {
                    if (((s16) temp_v1_2 == 0x63) || ((s16) temp_v1_2 == 0x65)) {
                        return 8;
                    }
                    var_v0 = 4;
                    if (!(sp5C->unk4 & 0x200)) {
                        var_v0 = 2;
                    }
                    /* Duplicate return node #42. Try simplifying control flow for better match */
                    return var_v0;
                }
                /* Duplicate return node #42. Try simplifying control flow for better match */
                return var_v0;
            }
            /* Duplicate return node #42. Try simplifying control flow for better match */
            return var_v0;
        }
    }
    return var_v0;
}
