/* Unverified M2C switch-aware draft. */
? auto_func_80044acc(s32, ?, s16, s32, s32, s32, s32, s32); /* extern */
? auto_func_80045ed0();                             /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048dc4();                             /* extern */
s32 auto_func_80049984(?);                          /* extern */
? auto_func_8004b1ac();                             /* extern */
? auto_func_80068330(?, ?);                         /* extern */
? auto_func_8006849c(?, ?);                         /* extern */
? auto_leaf_80045064(s32, ?, s32);                  /* extern */
? auto_leaf_8004990c();                             /* extern */
? auto_leaf_8004b5e0();                             /* extern */
? auto_switch_8004c37c();                           /* extern */
? auto_unusual_80045fc0(s32 *, ?);                  /* extern */
s32 debug_ai_tuning_screen();                       /* extern */
? drawsync(?);                                      /* extern */
? func_800496d4();                                  /* extern */
? func_800496f4();                                  /* extern */
? func_80049974(?);                                 /* extern */
? player_add_ammo(?, ?);                            /* extern */
? vsync(?);                                         /* extern */
? xbuild_8001dab0();                                /* extern */
? xbuild_8001db24();                                /* extern */
? xbuild_80044e74(s32, s32);                        /* extern */
? xbuild_80044fa8(s32);                             /* extern */
? xbuild_800458b4();                                /* extern */
? xbuild_80048bf8();                                /* extern */
? xbuild_80048efc(?, ?, ?);                         /* extern */
? xbuild_80049028();                                /* extern */
? xbuild_80049080();                                /* extern */
s32 xbuild_80049920();                              /* extern */
? xbuild_8004b5a0();                                /* extern */
s32 xbuild_8004b6ec();                              /* extern */

void auto_switch_8004b72c(void) {
    s32 sp20;
    u16 sp28;                                       /* compiler-managed */
    s32 sp30;
    s32 sp38;
    s32 sp40;
    ? var_a1;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_v0;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a2;
    s32 var_a3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_v0;
    s32 var_v1;
    u16 temp_v0_2;

    xbuild_8001dab0();
    var_s6 = 1;
    func_800496f4();
    var_s7 = 1;
    var_s5 = 1;
    var_s4 = 1;
    sp28 = 0;
    sp30 = 0;
    sp38 = 1;
    drawsync(0);
    vsync(0);
    xbuild_80048efc(0, 0, 0);
    xbuild_80049028();
    xbuild_80048bf8();
    auto_leaf_8004990c();
    auto_func_8006849c(0x10, 0xE0);
    xbuild_8004b5a0();
default:                                            /* switch 1 */
loop_1:
    auto_leaf_8004b5e0();
    temp_v0 = xbuild_8004b6ec();
    if (temp_v0 == 1) {
        if (*(s32 *)0x8009E81C != 0) {
            *(s32 *)0x800ED110 = 0;
            *(s32 *)0x8009E7E0 = 0;
            *(void *)0x8009E81C = 0;
        }
        *(s32 *)0x8009E778 = 0;
        *(void *)0x800ED110 = (s32) (*(void *)0x800ED110 ^ 1);
        *(void *)0x8009E7EC = (s32) (*(s32 *)0x8009E7EC ^ 1);
        *(void *)0x8009E7E0 = (s32) (*(void *)0x8009E7E0 ^ 1);
        auto_func_80068330(0x40, 0xE0);
    }
    if (temp_v0 == 2) {
        *(void *)0x800ED0F8 = (s32) (*(s32 *)0x800ED0F8 ^ 1);
        auto_func_80068330(0x40, 0xE0);
    }
    if (temp_v0 == 3) {
        *(s32 *)0x8009E834 = 1;
        *(s32 *)0x8009E8C0 = 1;
        *(s32 *)0x80156D9C = 1;
        *(s32 *)0x80156DA4 = 0x1C20;
        *(s32 *)0x80156DA0 = 1;
        *(s32 *)0x80156DA8 = 0x1C20;
        auto_func_80068330(0x40, 0xE0);
    }
    if (temp_v0 == 4) {
        *(void *)0x8009E834 = 1;
        *(void *)0x8009E8C0 = 1;
        temp_v0_2 = *(u16 *)0x800EE318 + 0x19;
        *(void *)0x800EE318 = temp_v0_2;
        temp_v1 = *(s32 *)0x80156DDC + 0x64;
        if (temp_v1 < (s16) temp_v0_2) {
            *(void *)0x800EE318 = (u16) temp_v1;
        }
        auto_func_80068330(0x40, 0xE0);
    }
    if (temp_v0 == 5) {
        *(void *)0x8009E834 = 1;
        *(void *)0x8009E8C0 = 1;
        player_add_ammo(0, 0xA);
        player_add_ammo(1, 0xA);
        player_add_ammo(2, 8);
        player_add_ammo(3, 0x14);
        player_add_ammo(4, 8);
        player_add_ammo(5, 1);
        player_add_ammo(6, 1);
        auto_func_80068330(0x40, 0xE0);
    }
    if (temp_v0 == 6) {
        *(void *)0x8009E778 = 1;
        auto_func_80068330(0x40, 0xE0);
    }
    var_s2 = 6;
    if (*(void *)0x8009E7E0 == 0) {
        var_s2 = 5;
        if ((*(void *)0x8009E778 == 0) && (*(s32 *)0x8009E880 == 0)) {
            var_s2 = 4;
        }
    }
    temp_s1 = xbuild_80049920();
    auto_leaf_80045064(0xC0, 0x80, 0x80);
    xbuild_80044fa8(((*(s32 *)0x8009D204 * 4) + 0x800A0000)->unk-2D44);
    auto_unusual_80045fc0(&sp20, 0);
    xbuild_80044e74((s32) ((*(void **)0x8009E78C)->unk98 - sp20) >> 1, 0x3C);
    auto_func_80045ed0();
    func_80049974(0);
    if (sp30 < sp20) {
        sp30 = sp20;
    }
    var_s0 = 0;
    if (var_s2 > 0) {
        temp_s1_2 = temp_s1 & 0xFF;
        sp40 = (s32) (s16) sp28;
        do {
            var_a0 = 0x40;
            if (var_s0 == sp40) {
                var_a0 = temp_s1_2;
                var_a1 = 0xFF;
                var_a2 = temp_s1_2;
            } else {
                var_a1 = 0x80;
                var_a2 = 0xA0;
            }
            auto_leaf_80045064(var_a0, var_a1, var_a2);
            xbuild_80044fa8(*((var_s0 * 4) + ((*(void *)0x8009D204 * 0x18) + 0x8008B8D4)));
            auto_unusual_80045fc0(&sp20, 0);
            temp_v1_2 = var_s0 + 1;
            if (*(s32 *)0x8009E738 != 0) {
                var_v0 = temp_v1_2 * 0x10;
            } else {
                var_v0 = temp_v1_2 * 0xC;
            }
            xbuild_80044e74((s32) ((*(void *)0x8009E78C)->unk98 - sp20) >> 1, var_v0 + 0x3C);
            auto_func_80045ed0();
            if (sp30 < sp20) {
                sp30 = sp20;
            }
            var_s0 += 1;
        } while (var_s0 < var_s2);
    }
    xbuild_800458b4();
    temp_v1_3 = var_s2 + 1;
    if (*(void *)0x8009E738 != 0) {
        var_a3 = (temp_v1_3 * 0x10) | 5;
    } else {
        var_a3 = (temp_v1_3 * 0xC) + 5;
    }
    auto_func_80044acc((s32) ((((*(void *)0x8009E78C)->unk98 - 0xA) - sp30) << 0xF) >> 0x10, 0x38, (s16) (sp30 + 7), var_a3, 0x20, 0x20, 0x20, 0);
    auto_func_80048dc4();
    if (*(u16 *)0x80176218 & 0x1000) {
        if (var_s4 == 0) {
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            temp_v0_3 = sp28 - 1;
            sp28 = temp_v0_3;
            var_s4 = 1;
            if (temp_v0_3 == -1) {
                sp28 = var_s2 - 1;
            }
        }
    } else {
        var_s4 = 0;
    }
    if (*(void *)0x80176218 & 0x4000) {
        if (var_s5 == 0) {
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            temp_v0_4 = sp28 + 1;
            sp28 = temp_v0_4;
            var_s5 = 1;
            if (temp_v0_4 == var_s2) {
                sp28 = 0;
            }
        }
    } else {
        var_s5 = 0;
    }
    if (*(void *)0x80176218 & 0x800) {
        if (sp38 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            goto block_84;
        }
        goto block_51;
    }
    sp38 = 0;
block_51:
    if (*(void *)0x80176218 & 0x100) {
        if (var_s6 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            xbuild_80049080();
            temp_v0_5 = auto_func_80049984(0x80012CC4);
            if (temp_v0_5 != 0) {
                if (temp_v0_5 <= 0) {
                    var_s6 = 1;
                    if (temp_v0_5 != -1) {
                        goto block_61;
                    }
                    *(s16 *)0x8009E964 = 1;
                    *(s16 *)0x8009E8C8 = 1;
                    goto block_84;
                }
                var_s6 = 1;
                if (temp_v0_5 != 1) {
                    goto block_61;
                }
                goto block_84;
            }
            var_s6 = 1;
            xbuild_80049080();
block_61:
            sp38 = 1;
            var_s7 = 1;
            var_s5 = 1;
            var_s4 = 1;
            goto block_63;
        }
        goto block_63;
    }
    var_s6 = 0;
block_63:
    if (*(void *)0x80176218 & 0x20) {
        if (var_s7 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            var_s7 = 1;
            switch ((s16) sp28) {                   /* switch 1 */
            case 1:                                 /* switch 1 */
                xbuild_80049080();
                if ((debug_ai_tuning_screen() << 0x10) != 0) {
                    var_s6 = 1;
                    xbuild_80049080();
                    var_s7 = 1;
                    var_s5 = 1;
                    var_s4 = 1;
                    sp28 = 0;
                    sp38 = 1;
                    goto loop_1;
                }
            case 0:                                 /* switch 1 */
block_84:
                xbuild_80049080();
                auto_func_800488d8();
                auto_func_800488d8();
                break;
            case 2:                                 /* switch 1 */
                xbuild_80049080();
                var_v1 = auto_func_80049984(0x80012CD8);
                switch (var_v1) {                   /* switch 2; irregular */
                default:                            /* switch 2 */
                    var_s6 = 1;
block_85:
block_86:
                    sp38 = 1;
                    var_s7 = 1;
                    var_s5 = 1;
                    var_s4 = 1;
                    goto loop_1;
                case -1:                            /* switch 2 */
                    *(s32 *)0x80156D88 = 0x20;
                    goto block_84;
                case 0:                             /* switch 2 */
block_80:
                    var_s6 = 1;
                    xbuild_80049080();
                    goto block_86;
                }
                break;
            case 3:                                 /* switch 1 */
                xbuild_80049080();
                var_v1 = auto_func_80049984(0x80012CC4);
                if (var_v1 != 0) {
                    if (var_v1 <= 0) {
                        var_s6 = 1;
                        if (var_v1 == -1) {
                            *(void *)0x8009E964 = 1;
                            *(void *)0x8009E8C8 = 1;
                            goto block_84;
                        }
                        goto block_85;
                    }
                    var_s6 = 1;
                    if (var_v1 != 1) {
                        goto block_85;
                    }
                    goto block_84;
                }
                goto block_80;
            case 4:                                 /* switch 1 */
                auto_switch_8004c37c();
                break;
            case 5:                                 /* switch 1 */
                xbuild_80049080();
                auto_func_8004b1ac();
                xbuild_80049080();
                var_s6 = 1;
                if (*(s16 *)0x8009E79A >= 0) {
                    *(void *)0x8009E964 = 1;
                    goto block_84;
                }
                goto block_85;
            }
        } else {
            goto loop_1;
        }
    } else {
        var_s7 = 0;
        goto loop_1;
    }
    do {

    } while (*(void *)0x80176218 & 0x60);
    func_800496d4();
    xbuild_8001db24();
}
