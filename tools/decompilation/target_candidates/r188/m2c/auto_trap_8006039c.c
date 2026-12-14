/* Unverified M2C draft; not matching C. */
s32 auto_func_800445e8(s32, s32, s32);              /* extern */
? auto_func_8005fd10(s32, s32, s32, s32, s32, s32, s16 *, s32 *); /* extern */
? auto_func_8005ff40(s32, s32, s32, s16 *);         /* extern */
s32 auto_func_80060150(void *, s32, s32, s32, s32 *, s32 *); /* extern */
s32 auto_leaf_80044584(s32, s16, s32);              /* extern */
? auto_switch_8005f7ec(s16 *, s32, s32);            /* extern */
? ecd_alloc(?, s16, s16, s16, s32, s32, s32, s32);  /* extern */
? entity_fx_runtime_pre_deactivate(?, s16, s16, s16, s32, s32, s32); /* extern */
s32 game_rand16();                                  /* extern */
s32 recovered_func_8005e444(s32, s32, s16, s16, s32, s32, s32, void *, s32 *, s32, s32, s32, s32, s32 *, s32 *, s16 *, void *, s32 *); /* extern */
? split_80037e1c(void *, s16, s16);                 /* extern */
? split_80038544(s16, s32, s16, s16, void *);       /* extern */
s32 xbuild_800444a8(s32, s32, s32, s32);            /* extern */
? xbuild_8005f8e4(s16 *, s32, s32);                 /* extern */
? xbuild_8005fb0c(s32, s32, s32 *, s32 *);          /* extern */
s32 xbuild_8005fe94(s32, void *);                   /* extern */
s32 xbuild_8009d5b4(s16, s32);                      /* extern */

s32 auto_trap_8006039c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 arg5, void *arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    s16 sp48;
    s16 sp50;
    s32 sp58;
    s32 sp5C;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    s32 sp6C;
    s32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp80;
    s32 sp88;
    s32 sp90;
    s32 sp98;
    s32 spA0;
    s32 spA8;
    ? var_a0_3;
    ? var_a0_4;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_s3;
    s16 var_a1_2;
    s16 var_a2;
    s16 var_a3;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_s0;
    s32 var_s1;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_v1;
    u16 temp_v1_2;
    void *var_fp;
    void *var_s3;

    var_s1 = 0;
    sp80 = arg0;
    sp88 = arg1;
    sp90 = arg2;
    sp98 = arg3;
    if (arg9 != 0) {
        var_s7 = 0x7FFFFFFF;
        var_fp = NULL;
        var_s5 = 0x800EE34C;
        spA0 = (arg3 - arg7) & 0xFFF;
        var_s6 = 0xE9;
        var_s3 = (void *)0x800EE34C;
        spA8 = (arg3 + arg7) & 0xFFF;
        do {
            if ((var_s3->unk4 & 0x40) && (var_s5 != arg6) && (var_s5 != arg6->unk24)) {
                temp_s1 = var_s3->unk14 - sp80;
                temp_s0 = var_s3->unk16 - sp88;
                temp_s4 = (temp_s1 * temp_s1) + (temp_s0 * temp_s0);
                if ((temp_s4 < var_s7) && (temp_s4 != 0)) {
                    temp_v0 = xbuild_8009d5b4(temp_s1, temp_s0);
                    var_v0_2 = xbuild_8009d5b4(var_s3->unk1C, auto_leaf_80044584(temp_v0, temp_s1, temp_s0));
                    var_a0 = temp_v0 - var_v0_2;
                    if (var_v0_2 == 0) {
                        var_v0_2 = 1;
                        var_a0 = temp_v0 - 1;
                    }
                    if (xbuild_800444a8(var_a0 & 0xFFF, (temp_v0 + var_v0_2) & 0xFFF, spA0, spA8) != 0) {
                        var_s7 = temp_s4;
                        var_fp = var_s3;
                    }
                }
            }
            var_s6 -= 1;
            var_s3 += 0x7C;
            var_s5 += 0x7C;
        } while (var_s6 != 0);
        var_s1 = (s32) var_fp & (0 - ((arg8 * arg8) >= var_s7));
    }
    if (arg6 == (void *)0x800EE2D0) {
        temp_s2 = var_s1->unk14;
        temp_s3 = var_s1->unk16;
        temp_v0_2 = var_s1->unk56 << 0x10;
        temp_a2 = temp_v0_2 >> 0x11;
        temp_s0_2 = (var_s1->unk18 - temp_a2) - (temp_v0_2 >> 0x12);
        var_t0 = auto_func_800445e8(temp_s2 - sp80, temp_s3 - sp88, temp_a2) - var_s1->unk1C;
        if (var_t0 <= 0) {
            var_t0 = 1;
        }
        if (var_t0 >= 0xF3D) {
            var_a0_2 = 0;
        } else {
            sp58 = (s32) ((temp_s0_2 - sp90) << 0x10) / var_t0;
            var_a0_2 = 0;
            if (recovered_func_8005e444(sp80, sp88, temp_s2, temp_s3, sp90, temp_s0_2, (s32) *(s16 *)0x800EE2E2, arg6, &sp58, var_t0, 1, 1, 0x10, &sp5C, &sp60, &sp50, (void *) var_s1, &sp64) == 2) {
                var_a0_2 = sp64 == var_s1;
            }
        }
        if (var_a0_2 == 0) {
            var_s1 = 0;
        }
    }
    if (var_s1 != 0) {
        var_s0 = auto_func_80060150((void *) var_s1, sp80, sp88, sp98, &sp68, &sp6C);
        var_a1 = xbuild_8005fe94(sp90, (void *) var_s1);
        *arg4 = (s32) ((var_a1 - sp90) << 0x10) / var_s0;
    } else {
        var_a1 = sp90;
        sp68 = sp80 + ((s32) (((sp98 * 4) + 0x80090000)->unk-6E4 * arg8) >> 0x10);
        sp6C = sp88 + ((s32) (((((0x400 - sp98) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * arg8) >> 0x10);
        if (arg9 == 0) {
            var_a1 = sp90 + ((s32) (arg8 * *arg4) >> 0x10);
        }
        var_s0 = arg8;
    }
    temp_v0_3 = recovered_func_8005e444(sp80, sp88, (s16) sp68, (s16) sp6C, sp90, var_a1, arg5, arg6, arg4, var_s0, 1, 0, 0x10, &sp70, &sp74, &sp48, (void *) var_s1, &sp78);
    var_v0 = 0x20;
    if (temp_v0_3 != 4) {
        var_v0 = 0;
        if (temp_v0_3 != 0) {
            if (temp_v0_3 == 1) {
                xbuild_8005fb0c(sp80, sp88, &sp74, &sp70);
            } else {
                auto_func_8005fd10(sp80, sp88, sp90, sp98, *arg4, sp78, &sp48, &sp74);
            }
            if ((temp_v0_3 == 1) && (sp70 < 4)) {
                xbuild_8005f8e4(&sp48, sp74, sp70);
            }
            var_v0 = 1;
            if (sp74 != -1) {
                var_a0_3 = 0xC1;
                if (game_rand16() & 1) {
                    var_a0_3 = 0xC0;
                }
                ecd_alloc(var_a0_3, sp48, sp4C, (s16) (sp4A + 0xC), (s32) (s16) sp74, 0, 0, -2);
                auto_switch_8005f7ec(&sp48, sp74, arg10);
                var_v0 = 1;
            }
            if (temp_v0_3 != 1) {
                if ((sp74 >= 0) && (sp78->unk4 & 0x200)) {
                    temp_v1 = sp78->unk1A;
                    if (((u32) (temp_v1 - 0x5E) < 2U) || ((s16) temp_v1 == 0x63) || ((s16) temp_v1 == 0x65)) {
                        auto_func_8005ff40(sp80, sp88, sp78, &sp48);
                        var_a1_2 = sp48.unk0;
                        var_a2 = sp48.unk4;
                        var_a3 = sp48.unk2;
                        var_a0_4 = 0x12;
                    } else {
                        var_a0_4 = 0x1F;
                        var_a1_2 = sp48;
                        var_a2 = sp4C;
                        var_a3 = (s16) sp4A;
                    }
                    entity_fx_runtime_pre_deactivate(var_a0_4, var_a1_2, var_a2, var_a3, -1, (s32) (s16) sp74, 0);
                }
                if ((s16) sp78->unk1A == 0) {
                    split_80037e1c(arg6, (s16) arg10, (s16) arg11);
                    return 0x10;
                }
                split_80038544((s16) sp98, sp78, (s16) arg10, (s16) arg11, arg6);
                temp_v1_2 = sp78->unk1A;
                var_v0 = 8;
                if ((u32) (temp_v1_2 - 0x5E) >= 2U) {
                    if (((s16) temp_v1_2 == 0x63) || ((s16) temp_v1_2 == 0x65)) {
                        return 8;
                    }
                    var_v0 = 4;
                    if (!(sp78->unk4 & 0x200)) {
                        var_v0 = 2;
                    }
                    /* Duplicate return node #56. Try simplifying control flow for better match */
                    return var_v0;
                }
                /* Duplicate return node #56. Try simplifying control flow for better match */
                return var_v0;
            }
            /* Duplicate return node #56. Try simplifying control flow for better match */
            return var_v0;
        }
    }
    return var_v0;
}
