/* Unverified M2C draft; not matching C. */
s32 auto_func_800199d8(s32, ? *);                   /* extern */
s32 auto_func_8001a264(? *, u8 *, ?);               /* extern */
? func_80044880(void *, ? *, ?);                    /* extern */
s32 libapi_firstfile2(? *, ? *);                    /* extern */
s32 libapi_nextfile(? *);                           /* extern */
? libapi_strncpy(void *, ? *, ?);                   /* extern */
? xbuild_80019f84(s32, ? *, void *, ? *);           /* extern */

s32 xbuild_8001b448(s32 arg0, ? *arg1, u8 *arg2, s32 *arg3) {
    ? sp10;
    ? sp38;
    u8 sp58;
    ? sp5C;
    u8 spD8;
    ? *var_a1;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    s8 *var_v0_4;
    s8 *var_v0_6;
    u16 temp_v0;
    u8 *var_a0;
    u8 *var_a0_2;
    u8 *var_s0_2;
    u8 *var_v1_7;
    void *var_s0;
    void *var_v0_5;

    *arg3 = 0;
    xbuild_80019f84(0x80010A90, &sp38);
    var_v0 = -1;
    if (auto_func_800199d8(arg0, arg1) == 0) {
        if (libapi_firstfile2(&sp38, &sp10) == 0) {
            return 0;
        }
        var_v0 = -1;
        if (auto_func_800199d8(arg0, arg1) == 0) {
            libapi_strncpy(arg2 + 0xE4, &sp10, 0x14);
            arg2->unkF8 = 0;
            var_v0_2 = sp28 + 0x1FFF;
            if (var_v0_2 < 0) {
                var_v0_2 = sp28 + 0x3FFE;
            }
            var_v1 = var_v0_2 >> 0xD;
            var_s2 = 1;
            if (var_v1 <= 0) {
                var_v1 = 1;
            }
            arg2->unkFC = var_v1;
            var_s0 = arg2 + 0x100;
            *arg3 += var_v1;
loop_9:
            if (libapi_nextfile(&sp10) != 0) {
                libapi_strncpy(var_s0 + 0xE4, &sp10, 0x14);
                var_s0->unkF8 = 0;
                var_v0_3 = sp28 + 0x1FFF;
                if (var_v0_3 < 0) {
                    var_v0_3 = sp28 + 0x3FFE;
                }
                var_v1_2 = var_v0_3 >> 0xD;
                if (var_v1_2 <= 0) {
                    var_v1_2 = 1;
                }
                var_s0->unkFC = var_v1_2;
                var_s2 += 1;
                *arg3 += var_v1_2;
                var_s0 += 0x100;
                if (var_s2 != 0x10) {
                    if (auto_func_800199d8(arg0, arg1) != 0) {
                        return -1;
                    }
                    goto loop_9;
                }
                goto block_17;
            }
block_17:
            var_v0 = var_s2;
            if (var_s2 > 0) {
                var_s0_2 = arg2;
                do {
                    xbuild_80019f84(arg0, arg1, var_s0_2 + 0xE4, &sp38);
                    var_v1_3 = 0x3F;
                    if (auto_func_8001a264(&sp38, &sp58, 0) != 0) {
                        var_v0_4 = var_s0_2 + 0x3F;
                        do {
                            *var_v0_4 = 0;
                            var_v1_3 -= 1;
                            var_v0_4 -= 1;
                        } while (var_v1_3 >= 0);
                        var_v1_4 = 0xF;
                        var_v0_5 = var_s0_2 + 0x1E;
                        do {
                            var_v0_5->unk80 = 0x8FFF;
                            var_v1_4 -= 1;
                            var_v0_5 -= 2;
                        } while (var_v1_4 >= 0);
                        var_s0_2->unkA0 = 0;
                        goto block_33;
                    }
                    func_80044880(var_s0_2 + 0xA0, &sp5C, 0x20);
                    var_v1_5 = 0;
                    var_a1 = &sp10;
                    var_a0 = var_s0_2;
                    do {
                        temp_v0 = var_a1->unkA8;
                        var_a1 += 2;
                        var_v1_5 += 1;
                        var_a0->unk80 = temp_v0;
                        var_a0 += 2;
                    } while (var_v1_5 < 0x10);
                    var_v1_6 = 0x7F;
                    if (auto_func_8001a264(&sp38, &spD8, 1) != 0) {
                        var_v0_6 = var_s0_2 + 0x7F;
                        do {
                            *var_v0_6 = 0;
                            var_v1_6 -= 1;
                            var_v0_6 -= 1;
                        } while (var_v1_6 >= 0);
                        var_s0_2 += 0x100;
                    } else {
                        var_v1_7 = var_s0_2;
                        var_a0_2 = &spD8;
                        do {
                            *var_v1_7 = *var_a0_2;
                            var_v1_7 += 1;
                            var_a0_2 += 1;
                        } while ((s32) var_v1_7 < (s32) (var_s0_2 + 0x80));
block_33:
                        var_s0_2 += 0x100;
                    }
                    var_v0 = var_s2;
                } while ((s32) var_s0_2 < (s32) ((var_s2 << 8) + arg2));
            }
            /* Duplicate return node #35. Try simplifying control flow for better match */
            return var_v0;
        }
        /* Duplicate return node #35. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
