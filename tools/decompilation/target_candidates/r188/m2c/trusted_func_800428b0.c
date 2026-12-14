/* Unverified M2C draft; not matching C. */
? auto_func_8001d658(?);                            /* extern */
s32 auto_func_80041ff0();                           /* extern */
? auto_func_80046328(?);                            /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_8004c03c(s16, s16, s16, s32);           /* extern */
? auto_func_8005b754(?, ?);                         /* extern */
? auto_func_8005b9d8(?, ?);                         /* extern */
? auto_func_8006849c(?, ?);                         /* extern */
? auto_leaf_8004990c();                             /* extern */
s32 load_model(?, ?);                               /* extern */
? model_render_setup_8002dc44(?, s16, ?, ?, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
? model_reset_slots();                              /* extern */
? muf_loader();                                     /* extern */
s32 split_80047238(s32);                            /* extern */
? xbuild_8001d204(?);                               /* extern */
? xbuild_8001d5c0();                                /* extern */
? xbuild_80046d44(s16 *);                           /* extern */
? xbuild_80046dcc();                                /* extern */
? xbuild_80047638(s16, s16, s32);                   /* extern */
? xbuild_80047758(s32, s32, ?, ?);                  /* extern */
? xbuild_800483f4(?, ?, ?);                         /* extern */
s16 xbuild_80049920();                              /* extern */

s32 trusted_func_800428b0(void) {
    s16 sp48;
    s16 sp4A;
    s16 sp4C;
    s16 sp4E;
    u16 sp50;                                       /* compiler-managed */
    u16 sp58;
    u16 sp60;
    u16 sp68;
    u16 sp70;
    u16 sp78;
    u16 sp80;                                       /* compiler-managed */
    u16 sp88;
    s16 sp90;
    u16 sp98;
    s32 spA0;
    s32 spA8;
    s32 spB0;
    u16 spB8;
    u32 spC0;
    s32 spD8;
    s16 temp_s0;
    s16 temp_s5;
    s16 temp_v0;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_9;
    s16 var_a0;
    s16 var_a1;
    s16 var_a2;
    s16 var_s1;
    s16 var_s2;
    s16 var_s2_2;
    s16 var_s2_3;
    s16 var_s2_4;
    s16 var_s3;
    s16 var_s3_2;
    s32 temp_a0;
    s32 temp_lo;
    s32 temp_s1;
    s32 temp_s4;
    s32 temp_v0_2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u16 temp_v0_8;

    *(u16 *)0x80176218 = 0;
loop_1:
    sp88 = 0;
    sp80 = 0;
    sp78 = 0;
    sp50 = 1;
    sp68 = 1;
    sp60 = 1;
    sp58 = 1;
loop_2:
    if (split_80047238((*(s32 *)0x8009E880 << 6) + 0x8008ABBC) != 0) {
        auto_func_8005b754(1, 0x80012620);
        muf_loader();
        goto loop_2;
    }
    model_reset_slots();
loop_5:
    if ((load_model(0x80012630, 0) << 0x10) != 0) {
        auto_func_8005b754(1, 0x80012644);
        goto loop_5;
    }
    xbuild_8001d204(0);
    auto_func_8001d658(3);
    spC0 = *(u32 *)0x800ED114;
    auto_func_80046328(1);
    auto_leaf_8004990c();
    sp70 = 0x20;
    spA8 = 0;
    spA0 = 0;
    spB0 = 0;
loop_8:
    if ((u32) *(void *)0x800ED114 < spC0) {
        spC0 = *(void *)0x800ED114;
    }
    if (((*(void *)0x800ED114 - spC0) / 960) >= 0x21) {
        xbuild_8001d5c0();
        xbuild_8001d204(1);
        return 3;
    }
    spB8 = (u16) ((u32) ((*(void **)0x8009E78C)->unk94 - 0xF0) >> 1);
    if ((s16) sp70 < 0xFF) {
        sp70 += 8;
    }
    var_s1 = xbuild_80049920();
    if ((s16) sp70 < var_s1) {
        var_s1 = (s16) sp70;
    }
    if (*(s32 *)0x800ED0D4 != 0) {
        auto_func_8005b9d8(0, 1);
    }
    auto_func_8004c03c(*(s16 *)0x8008ABB4, 0x28, var_s1, 0);
    var_s2 = 1;
    var_v0_2 = 1 << 0x10;
    do {
        temp_v0_2 = var_v0_2 >> 0x10;
        temp_a0 = temp_v0_2 * 0x1B;
        var_a1 = temp_a0 + 0x6F;
        if (temp_v0_2 == 3) {
            var_a1 = temp_a0 + 0x73;
        }
        var_a2 = (s16) sp70;
        if (var_s2 == (s16) sp50) {
            var_a0 = *(0x8008ABB4 + (var_s2 * 2));
            var_a2 = var_s1;
            var_a3 = 1;
        } else {
            var_a0 = *(0x8008ABB4 + ((s32) (var_s2 << 0x10) >> 0xF));
            var_a3 = (s16) sp70 < 0x80;
        }
        auto_func_8004c03c(var_a0, var_a1, var_a2, var_a3);
        temp_v0 = var_s2 + 1;
        var_s2 = temp_v0;
        var_v0_2 = var_s2 << 0x10;
    } while (temp_v0 < 4);
    sp78 = (sp78 + 0x20) & 0xFFF;
    temp_v0_3 = sp80 + 1;
    sp80 = temp_v0_3;
    if (temp_v0_3 >= 6) {
        sp80 = 0;
    }
    model_render_setup_8002dc44(0, (s16) sp88, 0, 0x258, 0x41A, (s32) sp78, 0x80, 0x80, 0x80, 0, 0x80, 0, 0, 0, 0xFF, 0x1A000, (s32) (s16) ((*(void *)0x8009E78C)->unk94 - 0x11D));
    var_s2_2 = 0;
    var_s3 = 0;
    do {
        xbuild_80047638(var_s3, (s16) spB8, var_s2_2 + 0x10F);
        xbuild_80047638(var_s3, (s16) spB8 + 0x78, var_s2_2 + 0x113);
        temp_v0_4 = var_s3 + 0xA0;
        var_s3 = temp_v0_4;
        var_s2_2 += 1;
    } while (temp_v0_4 < 0x280);
    var_s2_3 = 0;
    xbuild_80046dcc();
    sp98 = (void *)0x801032A4->unk0;
    temp_s5 = (void *)0x801032A4->unk-2;
    sp90 = temp_s5;
    temp_s4 = spA8 >> 8;
    spD8 = spB8 << 0x10;
    var_s3_2 = 0;
    do {
loop_31:
        temp_lo = var_s3_2 * (temp_s5 * 2);
        temp_s1 = ((spD8 >> 0x10) - (spA0 >> 8)) + (var_s2_3 * (s16) sp98);
        xbuild_80047758(temp_lo - (temp_s4 - 0xC0), temp_s1, 0x10D, 0);
        xbuild_80047758((temp_lo + (temp_s5 + 0xC0)) - temp_s4, temp_s1, 0x10E, 0);
        temp_v0_6 = var_s3_2 + 1;
        var_s3_2 = temp_v0_6;
        temp_v0_5 = var_s2_3 + 1;
        if (temp_v0_6 < 3) {
            goto loop_31;
        }
        var_s2_3 = temp_v0_5;
        var_s3_2 = 0;
    } while (temp_v0_5 < 5);
    spA0 = (spA0 + 0x68) & 0x3FFF;
    spA8 = (spA8 + 0x88) & 0x7FFF;
    var_s2_4 = 0;
    var_v0_3 = 0 << 0x10;
    do {
        temp_s0 = ((s16) spB8 - (spB0 >> 8)) + ((var_v0_3 >> 0x10) * (s16) sp98);
        xbuild_80047638(0x140, temp_s0, 0x10D);
        xbuild_80047638((s16) (u16) sp90 + 0x140, temp_s0, 0x10E);
        xbuild_80047638(0xC0, temp_s0, 0x10D);
        xbuild_80047638((s16) (u16) sp90 + 0xC0, temp_s0, 0x10E);
        temp_v0_7 = var_s2_4 + 1;
        var_s2_4 = temp_v0_7;
        var_v0_3 = var_s2_4 << 0x10;
    } while (temp_v0_7 < 5);
    spB0 = (spB0 + 0xE0) & 0x3FFF;
    sp48 = 0xE1;
    sp4A = spB8 + 0xA;
    sp4C = 0xBE;
    sp4E = 0xDC;
    xbuild_80046d44(&sp48);
    xbuild_800483f4(0, 0, 0);
    auto_func_80048c94();
    auto_func_800488d8();
    if (*(void *)0x80176218 & 0x1000) {
        if (sp58 == 0) {
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            temp_v0_8 = sp50 - 1;
            sp50 = temp_v0_8;
            if ((temp_v0_8 << 0x10) == 0) {
                sp50 = 3;
            }
            sp58 = 1;
            spC0 = *(void *)0x800ED114;
        }
    } else {
        sp58 = 0;
    }
    if (*(void *)0x80176218 & 0x4000) {
        if (sp60 == 0) {
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            temp_v0_9 = sp50 + 1;
            sp50 = temp_v0_9;
            if (temp_v0_9 == 4) {
                sp50 = 1;
            }
            sp60 = 1;
            spC0 = *(void *)0x800ED114;
        }
    } else {
        sp60 = 0;
    }
    if (*(void *)0x80176218 & 0x20) {
        if (sp68 == 0) {
            sp68 = 1;
            auto_leaf_8004990c();
            auto_func_8006849c(0x10, 0xE0);
            xbuild_8001d5c0();
            xbuild_8001d204(1);
            if ((s16) sp50 != 2) {
                if ((s16) sp50 < 3) {
                    var_v0 = 0;
                    if ((s16) sp50 != 1) {
                        goto block_59;
                    }
                    /* Duplicate return node #61. Try simplifying control flow for better match */
                    return var_v0;
                }
                if ((s16) sp50 != 3) {
                    var_v0 = 2;
                    if ((s16) sp50 != 4) {
block_59:
                        spC0 = *(void *)0x800ED114;
                        goto loop_8;
                    }
                    return var_v0;
                }
                if ((auto_func_80041ff0() << 0x10) != 0) {
                    return 3;
                }
                goto loop_1;
            }
            return 1;
        }
        goto loop_8;
    }
    sp68 = 0;
    goto loop_8;
}
