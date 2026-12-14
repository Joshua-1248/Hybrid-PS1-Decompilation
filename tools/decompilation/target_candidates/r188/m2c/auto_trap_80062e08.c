/* Unverified M2C draft; not matching C. */
s32 auto_func_800445e8(s32, s32);                   /* extern */
s32 auto_leaf_80044584(s32, s16, s32);              /* extern */
s32 recovered_func_8005e444(s16, s32, s16, s16, s32, s32, s32, void *, s32 *, s32, s32, s32, s32, ? *, ? *, ? *, s32, void **); /* extern */
s32 xbuild_800444a8(s32, s32, s32, s32);            /* extern */
s32 xbuild_8005defc(s32, s32, ?);                   /* extern */
s32 xbuild_80064090(s16, s32);                      /* extern */
s32 xbuild_8009d5b4(s16, s32);                      /* extern */

s32 auto_trap_80062e08(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    ? sp48;
    s32 sp50;
    ? sp54;
    ? sp58;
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
    s16 temp_fp;
    s16 temp_s1;
    s16 temp_t1;
    s16 temp_v0;
    s16 var_s2;
    s16 var_s3_2;
    s32 temp_s0;
    s32 temp_s1_2;
    s32 temp_s4;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_s0;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    void *var_s3;

    sp68 = arg2;
    sp60 = arg0;
    sp50 = 0;
    temp_fp = arg1->unk0;
    temp_t1 = arg1->unk4;
    sp70 = (s32) temp_t1;
    sp78 = (s32) arg1->unk2;
    sp88 = (s32) ((arg3 * 0x2C) + 0x80090000)->unk-696E;
    if (xbuild_8005defc((temp_fp & 0xFFFF) | (temp_t1 << 0x10), (sp60->unk12 * 0x68) + 0x801575A0, 0x801575A0) != 0) {
        sp80 = (s32) sp60->unk12;
    } else {
        sp80 = xbuild_80064090(temp_fp, sp70);
    }
    if (sp80 == -1) {
        return 0;
    }
    var_s7 = 0x7FFFFFFF;
    var_s5 = 0x800EE34C;
    var_s6 = 0xE9;
    sp90 = NULL;
    temp_v0 = ((arg3 * 0x2C) + 0x80090000)->unk-6970;
    var_s3 = (void *)0x800EE34C;
    sp98 = (sp68 - temp_v0) & 0xFFF;
    spA0 = (sp68 + temp_v0) & 0xFFF;
    do {
        if ((var_s3->unk4 & 0x40) && (var_s5 != sp60) && (var_s5 != sp60->unk24)) {
            temp_s1 = var_s3->unk14 - temp_fp;
            temp_s0 = var_s3->unk16 - sp70;
            temp_s4 = (temp_s1 * temp_s1) + (temp_s0 * temp_s0);
            if ((temp_s4 < var_s7) && (temp_s4 != 0)) {
                temp_v0_2 = xbuild_8009d5b4(temp_s1, temp_s0);
                var_v0_2 = xbuild_8009d5b4(var_s3->unk1C, auto_leaf_80044584(temp_v0_2, temp_s1, temp_s0));
                var_a0 = temp_v0_2 - var_v0_2;
                if (var_v0_2 == 0) {
                    var_v0_2 = 1;
                    var_a0 = temp_v0_2 - 1;
                }
                if (xbuild_800444a8(var_a0 & 0xFFF, (temp_v0_2 + var_v0_2) & 0xFFF, sp98, spA0) != 0) {
                    var_s7 = temp_s4;
                    sp90 = var_s3;
                }
            }
        }
        var_s6 -= 1;
        var_s3 += 0x7C;
        var_s5 += 0x7C;
    } while (var_s6 != 0);
    temp_s1_2 = (s32) sp90 & (0 - ((sp88 * sp88) >= var_s7));
    if (temp_s1_2 != 0) {
        var_s3_2 = temp_s1_2->unk14;
        var_s2 = temp_s1_2->unk16;
        var_s0 = temp_s1_2->unk18 - (((s32) (temp_s1_2->unk56 << 0x10) >> 0x13) * 5);
        var_t0 = auto_func_800445e8(var_s3_2 - temp_fp, var_s2 - sp70) - temp_s1_2->unk1C;
        if (var_t0 <= 0) {
            var_t0 = 1;
        }
        sp50 = (s32) ((var_s0 - sp78) << 0x10) / var_t0;
    } else {
        var_s0 = sp78;
        var_t0 = sp88;
        var_s3_2 = temp_fp + ((s32) (((sp68 * 4) + 0x80090000)->unk-6E4 * sp88) >> 0x10);
        var_s2 = sp70 + ((s32) (((((0x400 - sp68) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * sp88) >> 0x10);
    }
    var_v0 = 0;
    if (recovered_func_8005e444(temp_fp, sp70, var_s3_2, var_s2, sp78, var_s0, sp80, sp60, &sp50, var_t0, 1, 0, 0x10, &sp54, &sp58, &sp48, temp_s1_2, &sp5C) == 2) {
        var_v0 = (s32) sp5C & (0 - ((sp5C->unk4 & 0x240) == 0x240));
    }
    return var_v0;
}
