/* Unverified M2C draft; not matching C. */
? auto_func_8001d658(u16);                          /* extern */
? auto_func_80045ed0();                             /* extern */
? auto_func_80046274(s32);                          /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_80048b30(?);                            /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_800491ac(?);                            /* extern */
? auto_func_8005b754(?, ?);                         /* extern */
? auto_leaf_80045064(?, ?, ?);                      /* extern */
s32 func_80046bcc(s32);                             /* extern */
? xbuild_8001d204(?);                               /* extern */
? xbuild_8001d5c0();                                /* extern */
? xbuild_80044f14(u16 *);                           /* extern */
? xbuild_8004507c(s32, ?, ?);                       /* extern */
? xbuild_800458b4();                                /* extern */
? xbuild_8004849c(?, ?, ?);                         /* extern */
? xbuild_8005a1e0(?);                               /* extern */

void auto_func_8005a5e8(s32 arg0, ? arg1, s32 arg2) {
    s32 sp10;
    u16 *sp18;
    s32 sp20;
    ? var_s6;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    u16 *temp_a0;
    u16 *var_s1;
    u16 *var_s7;
    u16 temp_s0;
    u16 temp_v0;
    u16 var_v1;

    sp10 = arg2;
    if (*(s32 *)0x8009E738 != 0) {
        sp20 = 0x14;
        xbuild_8004507c(*(s32 *)0x8008B110, 0x12, 0x14);
    } else {
        sp20 = 0x10;
    }
loop_3:
    if ((func_80046bcc(arg0) << 0x10) != 0) {
        auto_func_8005b754(1, 0x800150CC);
        goto loop_3;
    }
    xbuild_8005a1e0(arg1);
    auto_leaf_80045064(0xFF, 0xFF, 0xFF);
    if (sp10 != 0) {
        xbuild_8001d204(0);
        auto_func_8001d658((u16) sp10);
    }
    var_s7 = (u16 *)0x800F7DB8;
    var_s4 = 0x100;
    var_s5 = 1;
    var_s6 = 2;
    xbuild_8004849c(0, 0, 0);
    auto_func_800491ac(0x280);
    sp18 = NULL;
loop_8:
    auto_func_80046c08(0);
    var_s1 = var_s7;
    var_s3 = 0;
    var_s2 = var_s4;
    if (*var_s7 != 0) {
loop_10:
        if (var_s3 == 1) {
            sp18 = var_s1;
        }
        var_s3 += 1;
        temp_a0 = var_s1;
        temp_v0 = *var_s1;
        var_v1 = temp_v0;
        if (temp_v0 != 0) {
loop_13:
            if (var_v1 != 0xA) {
                var_s1 += 2;
                var_v1 = *var_s1;
                if (var_v1 != 0) {
                    goto loop_13;
                }
            }
        }
        temp_s0 = *var_s1;
        *var_s1 = 0;
        xbuild_80044f14(temp_a0);
        auto_func_80046274(var_s2);
        auto_func_80045ed0();
        if (temp_s0 != 0) {
            *var_s1 = 0xA;
            var_s1 += 2;
        }
        var_s2 += sp20;
        if ((var_s2 < 0x101) && (*var_s1 != 0)) {
            goto loop_10;
        }
    }
    var_s4 -= var_s5;
    xbuild_800458b4();
    if (var_s4 < -0x20) {
        var_s4 += sp20;
        var_s7 = sp18;
    }
    auto_func_80048c94();
    auto_func_80048c94();
    auto_func_80048b30(var_s6);
    if ((var_s2 > 0) && !(*(u16 *)0x80176218 & 0x8F0)) {
        var_s5 = 2;
        if (*(void *)0x80176218 & 0x1000) {
            var_s6 = 2;
        } else {
            var_s5 = 1;
            if (*(void *)0x80176218 & 0x4000) {
                var_s6 = 4;
            } else {
                var_s6 = 2;
            }
        }
        goto loop_8;
    }
    if (sp10 != 0) {
        xbuild_8001d5c0();
        xbuild_8001d204(1);
    }
}
