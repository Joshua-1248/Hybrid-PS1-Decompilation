/* Unverified M2C draft; not matching C. */
? auto_func_80045ed0();                             /* extern */
? auto_func_80046274(s32);                          /* extern */
? auto_func_80046328(?);                            /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048b30(?);                            /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_800491ac(?);                            /* extern */
? auto_func_8005b754(?, ?);                         /* extern */
? auto_leaf_80045064(?, ?, ?);                      /* extern */
s32 func_80046bcc(s32);                             /* extern */
? muf_loader();                                     /* extern */
s32 split_80047238(?);                              /* extern */
? vsync(?);                                         /* extern */
? xbuild_80044f14(u16 *);                           /* extern */
? xbuild_8004507c(s32, ?);                          /* extern */
? xbuild_800458b4();                                /* extern */
? xbuild_80046d44(s16 *);                           /* extern */
? xbuild_80046dcc();                                /* extern */
? xbuild_8004849c(?, ?, ?);                         /* extern */
? xbuild_800485dc(?);                               /* extern */
? xbuild_8005a1e0(?);                               /* extern */

void auto_func_8005a27c(s32 arg0, ? arg1) {
    s16 sp10;
    s16 sp12;
    s16 sp14;
    s16 sp16;
    u16 *sp18;
    ? var_s6;
    s16 var_v0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s7;
    u16 *temp_a0;
    u16 *var_fp;
    u16 *var_s1;
    u16 temp_s0;
    u16 temp_v0;
    u16 var_v1;

    if (*(s32 *)0x8009E738 != 0) {
        var_s7 = 0x14;
        xbuild_8004507c(*(s32 *)0x8008B110, 0x12);
    } else {
        var_s7 = 0xE;
    }
loop_3:
    muf_loader();
    if (split_80047238(0x80015098) != 0) {
        auto_func_8005b754(1, 0x800150AC);
        goto loop_3;
    }
loop_5:
    if ((func_80046bcc(arg0) << 0x10) != 0) {
        auto_func_8005b754(1, 0x800150BC);
        goto loop_5;
    }
    auto_func_80046328(1);
    vsync(0);
    xbuild_800485dc(0x280);
    auto_func_800491ac(0x280);
    var_s4 = 0x100;
    auto_func_800488d8();
    xbuild_8005a1e0(arg1);
    auto_leaf_80045064(0xFF, 0xFF, 0xFF);
    var_fp = (u16 *)0x800F7DB8;
    var_s5 = 1;
    var_s6 = 2;
    xbuild_8004849c(0, 0, 0);
    auto_func_800491ac(0x280);
    sp18 = NULL;
loop_8:
    auto_func_80046c08(0);
    sp10 = 0;
    sp14 = 0x280;
    if ((*(void **)0x8009E78C)->unk94 == 0xF0) {
        sp12 = 0xBD;
        var_v0 = 0x33;
    } else {
        sp12 = 0xC5;
        var_v0 = 0x3B;
    }
    sp16 = var_v0;
    if (*(void *)0x8009E738 != 0) {
        xbuild_80046d44(&sp10);
        var_s1 = var_fp;
        auto_func_80048c94();
        var_s3 = 0;
    } else {
        var_s1 = var_fp;
        xbuild_80046dcc();
        var_s3 = 0;
    }
    var_s2 = var_s4;
    if (*var_fp != 0) {
loop_16:
        if (var_s3 == 1) {
            sp18 = var_s1;
        }
        var_s3 += 1;
        temp_a0 = var_s1;
        temp_v0 = *var_s1;
        var_v1 = temp_v0;
        if (temp_v0 != 0) {
loop_20:
            if (var_v1 != 0xA) {
                var_s1 += 2;
                var_v1 = *var_s1;
                if (var_v1 != 0) {
                    goto loop_20;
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
        var_s2 += var_s7;
        if ((var_s2 < 0x101) && (*var_s1 != 0)) {
            goto loop_16;
        }
    }
    var_s4 -= var_s5;
    xbuild_800458b4();
    if (var_s4 < 0xA6) {
        if (var_s3 != 1) {
            var_s4 += var_s7;
        }
        var_fp = sp18;
    }
    if (*(void *)0x8009E738 != 0) {
        xbuild_80046dcc();
        auto_func_80048c94();
    } else {
        xbuild_80046d44(&sp10);
    }
    auto_func_80048c94();
    auto_func_80048b30(var_s6);
    if (((var_s7 + 0xA6) < var_s2) && !(*(u16 *)0x80176218 & 0x8F0)) {
        var_s5 = 4;
        if (*(void *)0x80176218 & 0x1000) {
            var_s6 = 0;
        } else {
            var_s5 = 1;
            if (*(void *)0x80176218 & 0x4000) {
                var_s6 = 8;
            } else {
                var_s6 = 4;
            }
        }
        goto loop_8;
    }
}
