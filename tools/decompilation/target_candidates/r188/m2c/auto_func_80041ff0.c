/* Unverified M2C draft; not matching C. */
? auto_func_8001d658(?);                            /* extern */
s32 auto_func_80041a80();                           /* extern */
? auto_func_80046328(?);                            /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_8004c03c(s16, s16, s16, s32);           /* extern */
? auto_func_8005b754(?, ?);                         /* extern */
? auto_func_8005b9d8(?, ?);                         /* extern */
? auto_func_80067704(s16, s16, s16);                /* extern */
? auto_func_80068330(?, ?);                         /* extern */
? auto_func_8006849c(?, ?);                         /* extern */
? auto_leaf_8004990c();                             /* extern */
s32 func_80046bcc(?);                               /* extern */
? muf_loader();                                     /* extern */
s32 split_80047238(?);                              /* extern */
? vsync(?);                                         /* extern */
? xbuild_8001d204(?);                               /* extern */
? xbuild_8001d5c0();                                /* extern */
s16 xbuild_80049920();                              /* extern */
? xbuild_8004c1e8(s32, ?, ?, ?, s32, s32);          /* extern */

s32 auto_func_80041ff0(void) {
    s32 sp18;
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s16 temp_v0_3;
    s16 temp_v0_6;
    s16 var_a0;
    s16 var_a1_2;
    s16 var_a2;
    s16 var_s1;
    s16 var_s4;
    s32 temp_v0_2;
    s32 temp_v0_5;
    s32 var_a1;
    s32 var_a1_3;
    s32 var_a3;
    s32 var_fp;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s2;
    u16 temp_v0;
    u16 temp_v0_4;

    var_s2 = 1;
    sp38 = 1;
    var_fp = 1;
    sp30 = 1;
    sp28 = 1;
    sp20 = 1;
    sp18 = 1;
loop_1:
    muf_loader();
    if (split_80047238(0x800125E0) != 0) {
        auto_func_8005b754(1, 0x800125F4);
        goto loop_1;
    }
loop_3:
    if ((func_80046bcc(0x80012600) << 0x10) != 0) {
        auto_func_8005b754(1, 0x80012614);
        goto loop_3;
    }
    xbuild_8001d204(0);
    auto_func_8001d658(4);
    auto_func_80046328(1);
    auto_func_80046c08(1);
    var_s4 = 0x20;
    auto_leaf_8004990c();
    var_s0 = 0;
    do {
        vsync(0);
        var_s0 += 1;
    } while (var_s0 < 0xF);
loop_8:
    if ((u32) *(void *)0x800ED114 < *(void *)0x800ED114) {

    }
    if (((*(void *)0x800ED114 - *(void *)0x800ED114) / 960) < 0x21) {
        if (var_s4 < 0xFF) {
            var_s4 += 8;
        }
        var_s1 = xbuild_80049920();
        if (var_s4 < var_s1) {
            var_s1 = var_s4;
        }
        auto_func_80046c08(0);
        if (*(s32 *)0x800ED0D4 != 0) {
            auto_func_8005b9d8(0, 1);
        }
        auto_func_8004c03c(*(s16 *)0x8008ABA4, 0x22, var_s1, 0);
        var_s0_2 = 1;
        do {
            if (var_s0_2 == var_s2) {
                if (var_s2 == 4) {
                    xbuild_8004c1e8(*(s32 *)0x8009E960, 0x7F, 0x152, 0x99, (s32) var_s1, 1);
                }
                var_a1 = var_s0_2 * 2;
                if (var_s0_2 == 5) {
                    xbuild_8004c1e8((s32) *(s16 *)0x8009E858, 0x7F, 0x152, 0xAE, (s32) var_s1, 1);
                    var_a1 = var_s0_2 * 2;
                }
                var_a0 = *(0x8008ABA4 + var_a1);
                var_a1_2 = (((var_a1 + var_s0_2) * 8) - var_s0_2) + 0x3C;
                var_a2 = var_s1;
                var_a3 = 1;
            } else {
                if (var_s0_2 == 4) {
                    xbuild_8004c1e8(*(void *)0x8009E960, 0x7F, 0x152, 0x99, (s32) var_s4, var_s4 < 0x80);
                }
                var_a1_3 = var_s0_2 * 2;
                if (var_s0_2 == 5) {
                    xbuild_8004c1e8((s32) *(void *)0x8009E858, 0x7F, 0x152, 0xAE, (s32) var_s4, var_s4 < 0x80);
                    var_a1_3 = var_s0_2 * 2;
                }
                var_a0 = *(0x8008ABA4 + var_a1_3);
                var_a1_2 = (((var_a1_3 + var_s0_2) * 8) - var_s0_2) + 0x3C;
                var_a2 = var_s4;
                var_a3 = var_s4 < 0x80;
            }
            var_s0_2 += 1;
            auto_func_8004c03c(var_a0, var_a1_2, var_a2, var_a3);
        } while (var_s0_2 < 7);
        auto_func_80048c94();
        auto_func_800488d8();
        if ((*(u16 *)0x80176218 & 0x1000) && !(*(void *)0x80176218 & 0xA000)) {
            if (sp18 == 0) {
                var_s2 -= 1;
                auto_leaf_8004990c();
                auto_func_8006849c(4, 0xE0);
                if (var_s2 == 0) {
                    var_s2 = 6;
                }
                sp18 = 1;
            }
        } else {
            sp18 = 0;
        }
        if ((*(void *)0x80176218 & 0x4000) && !(*(void *)0x80176218 & 0xA000)) {
            if (sp20 == 0) {
                var_s2 += 1;
                auto_leaf_8004990c();
                auto_func_8006849c(4, 0xE0);
                if (var_s2 == 7) {
                    var_s2 = 1;
                }
                sp20 = 1;
            }
        } else {
            sp20 = 0;
        }
        if (*(void *)0x80176218 & 0x8000) {
            switch (var_s2) {                       /* switch 1; irregular */
            case 1:                                 /* switch 1 */
                if (var_fp == 0) {
                    temp_v0 = *(u16 *)0x8009E764 - 1;
                    *(void *)0x8009E764 = temp_v0;
                    var_fp = 1;
                    if (temp_v0 & 0x8000) {
                        *(void *)0x8009E764 = 2U;
                    }
                    auto_func_8006849c(0x26, 0xE0);
                }
                break;
            case 3:                                 /* switch 1 */
                if (var_fp == 0) {
                    var_fp = 1;
                    *(void *)0x8009E950 = (s16) ((u16) *(void *)0x8009E950 ^ 1);
                    auto_func_8006849c(0x26, 0xE0);
block_60:
                    auto_func_80067704(*(void *)0x8009E858, (s16) *(void *)0x8009E960, *(void *)0x8009E950);
                }
                break;
            case 4:                                 /* switch 1 */
                temp_v0_2 = *(void *)0x8009E960 - 4;
                *(void *)0x8009E960 = temp_v0_2;
                if (temp_v0_2 < 0) {
                    *(void *)0x8009E960 = 0;
                }
                goto block_60;
            case 5:                                 /* switch 1 */
                temp_v0_3 = (u16) *(void *)0x8009E858 - 4;
                *(void *)0x8009E858 = temp_v0_3;
                if (temp_v0_3 & 0x8000) {
                    *(void *)0x8009E858 = 0;
                }
                auto_func_80067704(*(void *)0x8009E858, (s16) *(void *)0x8009E960, *(s16 *)0x8009E950);
                auto_func_80068330(0x26, 0xE0);
                break;
            }
        } else {
            var_fp = 0;
        }
        if (*(void *)0x80176218 & 0x2000) {
            switch (var_s2) {                       /* switch 2; irregular */
            case 1:                                 /* switch 2 */
                if (sp38 == 0) {
                    sp38 = 1;
                    temp_v0_4 = *(void *)0x8009E764 + 1;
                    *(void *)0x8009E764 = temp_v0_4;
                    if ((s16) temp_v0_4 >= 3) {
                        *(void *)0x8009E764 = 0U;
                    }
                    auto_func_8006849c(0x26, 0xE0);
                }
                break;
            case 3:                                 /* switch 2 */
                if (sp38 == 0) {
                    sp38 = 1;
                    *(void *)0x8009E950 = (s16) ((u16) *(void *)0x8009E950 ^ 1);
                    auto_func_8006849c(0x26, 0xE0);
block_84:
                    auto_func_80067704(*(void *)0x8009E858, (s16) *(void *)0x8009E960, *(void *)0x8009E950);
                }
                break;
            case 4:                                 /* switch 2 */
                temp_v0_5 = *(void *)0x8009E960 + 4;
                *(void *)0x8009E960 = temp_v0_5;
                if (temp_v0_5 >= 0x80) {
                    *(void *)0x8009E960 = 0x7F;
                }
                goto block_84;
            case 5:                                 /* switch 2 */
                temp_v0_6 = (u16) *(void *)0x8009E858 + 4;
                *(void *)0x8009E858 = temp_v0_6;
                if (temp_v0_6 >= 0x80) {
                    *(void *)0x8009E858 = 0x7F;
                } else {
                    auto_func_80068330(0x26, 0xE0);
                }
                goto block_84;
            }
        } else {
            sp38 = 0;
        }
        if (*(void *)0x80176218 & 0x40) {
            if (sp30 != 0) {
                goto block_90;
            }
            goto block_99;
        }
        sp30 = 0;
block_90:
        if (*(void *)0x80176218 & 0x20) {
            if (sp28 == 0) {
                sp28 = 1;
                switch (var_s2) {                   /* switch 3; irregular */
                case 2:                             /* switch 3 */
                    auto_func_8006849c(0x10, 0xE0);
                    if ((auto_func_80041a80() << 0x10) != 0) {
                        goto block_96;
                    }
                    sp38 = 1;
                    var_fp = 1;
                    sp30 = 1;
                    sp28 = 1;
                    sp20 = 1;
                    sp18 = 1;
                    auto_func_80046328(1);
                    goto block_101;
                case 6:                             /* switch 3 */
                    auto_func_8006849c(0x10, 0xE0);
block_99:
                    xbuild_8001d5c0();
                    xbuild_8001d204(1);
                    return 0;
                }
            } else {
                goto block_101;
            }
        } else {
            sp28 = 0;
block_101:
            *(s16 *)0x8008ABA6 = *(void *)0x8009E764 + 0xE2;
            *(s16 *)0x8008ABAA = (u16) *(void *)0x8009E950 + 0xE6;
            goto loop_8;
        }
    } else {
block_96:
        xbuild_8001d5c0();
        xbuild_8001d204(1);
        return 1;
    }
}
