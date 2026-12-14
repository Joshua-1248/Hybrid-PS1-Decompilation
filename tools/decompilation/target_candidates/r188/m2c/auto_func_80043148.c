/* Unverified M2C draft; not matching C. */
? auto_func_80046328(?);                            /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_800491ac(?);                            /* extern */
? auto_func_80053450(s16, ?);                       /* extern */
? auto_func_8005a27c(s32 *, ? *);                   /* extern */
? auto_func_8005a8a4(s16, ?);                       /* extern */
? auto_func_8005b754(?, ?);                         /* extern */
? auto_func_8005be58(s32);                          /* extern */
s32 auto_func_800677b0(s32);                        /* extern */
? auto_func_80067a4c();                             /* extern */
? auto_func_80067c80();                             /* extern */
s32 auto_func_80067d84(s32 *);                      /* extern */
? auto_func_8006a1e0(?, ?);                         /* extern */
? auto_func_8006ae08(?, void *);                    /* extern */
? auto_func_8006ba20(?, s16);                       /* extern */
? auto_leaf_8001b6f4(s16, ?);                       /* extern */
? auto_switch_8002904c();                           /* extern */
s32 func_80046bcc(s32 *);                           /* extern */
? init_mainman_player_ecd();                        /* extern */
? libapi_printf(?, s32 *);                          /* extern */
? libapi_strcpy(s32 *, s32);                        /* extern */
? load_level_resources(s16, ?);                     /* extern */
? muf_loader();                                     /* extern */
s32 split_80047238(?);                              /* extern */
? sprintf(? *, ?, s16, s16, s32);                   /* extern */
? xbuild_8004849c(?, ?, ?);                         /* extern */
? xbuild_8006a0b8(?, s32);                          /* extern */

s32 auto_func_80043148(void) {
    s32 sp18;
    s32 sp1C;
    s16 sp20;
    s8 sp22;
    ? sp58;
    ? var_s2;
    s16 temp_a0;
    s16 temp_a3;
    s16 var_a0;
    s32 *var_a1;
    s32 temp_a0_2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1;
    u16 temp_v0;
    u32 var_v0_2;
    void *var_a1_2;

    var_s2 = 0;
    *(u16 *)0x8009E79A = -1U;
    saved_reg_gp->unk1860 = 0U;
    var_s3 = 1;
    auto_func_80067c80();
    sp18 = (void *)0x80012690->unk0;
    sp1C = (void *)0x80012690->unk4;
    sp20 = (void *)0x80012690->unk8;
    sp22 = (void *)0x80012690->unkA;
    unksp21 = *(u8 *)0x8009E8CE + 0x30;
loop_1:
    if ((auto_func_80067d84(&sp18) << 0x10) != 0) {
        libapi_printf(0x8001269C, &sp18);
        auto_func_8005b754(1, 0x800126BC);
        goto loop_1;
    }
    auto_func_80067c80();
loop_4:
    *(s32 *)0x801010C0 = 0;
    if (*(s16 *)0x8009E906 != 0) {
loop_5:
        if ((auto_func_800677b0(*(s32 *)0x8008A3B8) << 0x10) != 0) {
            libapi_printf(0x800126C8, (s32 *) *(s16 *)0x8009E824);
            auto_func_8005b754(1, 0x800126F0);
            goto loop_5;
        }
    } else {
loop_7:
        if ((auto_func_800677b0(((*(void *)0x8009E824 * 0x18) + 0x8008A2BC)->unkC) << 0x10) != 0) {
            libapi_printf(0x80012704, (s32 *) *(void *)0x8009E824);
            auto_func_8005b754(1, 0x80012730);
            goto loop_7;
        }
    }
    auto_func_80067a4c();
    if ((*(void *)0x8009E906 == 0) && (var_s3 != 0)) {
        var_a1 = ((s16) *(void *)0x8009E8CE * 8) + ((*(void *)0x8009E824 << 5) + 0x8008AA34);
        if (*(s32 *)0x8009E96C != 0) {
            var_a1 += 4;
        }
        libapi_strcpy(&sp18, *var_a1);
        if ((*(void **)0x8009E78C)->unk94 != 0xF0) {
            unksp1F = 0x50;
        }
        *(s32 *)0x8009E738 = 1;
        temp_a3 = *(void *)0x8009E824;
        sprintf(&sp58, 0x80012740, temp_a3, temp_a3, (s32) (s16) *(void *)0x8009E8CE);
        auto_func_8005a27c(&sp18, &sp58);
    } else {
        auto_func_80046328(1);
    }
    load_level_resources(*(void *)0x8009E824, var_s2);
    var_s2 = 0;
    init_mainman_player_ecd();
    auto_func_80046328(1);
    auto_switch_8002904c();
    if (*(void *)0x8009E906 != 0) {
loop_18:
        if ((func_80046bcc((s32 *)0x80012758) << 0x10) != 0) {
            auto_func_8005b754(1, 0x8001276C);
            goto loop_18;
        }
        auto_func_80046328(1);
        auto_func_800491ac(0x280);
        goto block_32;
    }
    if ((*(s32 *)0x80156D88 != 0) && (*(void *)0x801010C0 == 0)) {
        temp_v0 = saved_reg_gp->unk1860 + 1;
        saved_reg_gp->unk1860 = temp_v0;
        if ((s16) temp_v0 >= 5) {
            *(void *)0x8009E79A = -1U;
            *(s16 *)0x8009E8C8 = 1;
        }
    } else {
        saved_reg_gp->unk1860 = 0U;
    }
    if (*(void *)0x8009E8C8 != 0) {
        libapi_strcpy(&sp18, (((s16) *(void *)0x8009E8CE * 4) + 0x80090000)->unk-53C4);
        if ((*(void *)0x8009E78C)->unk94 != 0xF0) {
            unksp1F = 0x50;
        }
loop_29:
        if ((func_80046bcc(&sp18) << 0x10) != 0) {
            auto_func_8005b754(1, 0x80012778);
            goto loop_29;
        }
        auto_func_80046328(1);
        auto_func_800491ac(0x280);
        xbuild_8004849c(0, 0, 0);
block_32:
        auto_func_80046c08(1);
        return 0;
    }
    if (*(void *)0x80156D88 != 0) {
        var_s3 = 0;
        auto_func_8006ba20(1, (s16) *(void *)0x8009E8CE);
        *(void *)0x8009E79A = (u16) *(void *)0x8009E824;
        var_s2 = 1;
        goto block_66;
    }
    var_v1 = 0;
    if ((s16) *(void *)0x8009E79A < 0) {
        var_s3 = 1;
        var_a1_2 = (void *)0x8008AA14;
        temp_a0 = *(void *)0x8009E824;
        var_v0 = 0 * 2;
loop_37:
        var_v0_2 = var_v1 - 7;
        if (temp_a0 != *(0x8008AA14 + var_v0)) {
            var_v1 += 1;
            var_v0 = var_v1 * 2;
            if (var_v1 >= 8) {
                var_v0_2 = var_v1 - 7;
            } else {
                goto loop_37;
            }
        }
        if (var_v0_2 < 2U) {
            if ((*(void *)0x8009E824 != 9) && ((*(void *)0x8009E96C | (1 << (s16) *(void *)0x8009E8CE)) == 0x1F)) {
                *(void *)0x8009E824 = 9;
                goto block_57;
            }
            *(void *)0x8009E738 = 1;
            *(void *)0x8009E824 = 0xF;
            (void *)0x800DA578->unk13 = 0xF;
            auto_leaf_8001b6f4(temp_a0, 0x8008AA14);
            auto_func_80053450(*(void *)0x8009E824, 0x800DA578);
            *(void *)0x8009E738 = 0;
            if (*(s32 *)0x8009E8C0 == 0) {
loop_45:
                muf_loader();
                if (split_80047238(0x80012784) != 0) {
                    auto_func_8005b754(1, 0x80012798);
                    goto loop_45;
                }
loop_47:
                if ((func_80046bcc((s32 *)0x800127A4) << 0x10) != 0) {
                    auto_func_8005b754(1, 0x800127B8);
                    goto loop_47;
                }
                *(void *)0x8009E738 = 0;
                xbuild_8006a0b8(0x800EB4B0, (((s16) *(void *)0x8009E8CE * 4) + 0x80090000)->unk-55DC);
                auto_func_8005a8a4(-2, 0x800EB4B0);
                if (*(void *)0x8009E96C == 0x1F) {
                    xbuild_8006a0b8(0x800EB4B0, saved_reg_gp->unkAC);
                    auto_func_8005a8a4(-3, 0x800EB4B0);
                }
                if (*(s16 *)0x8009E764 == 2) {
                    xbuild_8006a0b8(0x800EB4B0, saved_reg_gp->unkA8);
                    auto_func_8005a8a4(-5, 0x800EB4B0);
                }
            }
            auto_func_8005be58(*(s32 *)0x80156DC4);
            saved_reg_gp->unk1760 = 0;
            return 0;
        }
        var_a1_2 = (void *)0x8009E824;
        temp_a0_2 = var_v1 + 1;
        var_v0_3 = temp_a0_2;
        if (temp_a0_2 < 0) {
            var_v0_3 = var_v1 + 8;
        }
        *(void *)0x8009E824 = (s16) (((temp_a0_2 - ((var_v0_3 >> 3) * 8)) * 2) + 0x80090000)->unk-55EC;
block_57:
        auto_func_8006ae08(0x800DA578, var_a1_2);
        auto_func_8006a1e0(0x800DA578, 0x800EB468);
        *(void *)0x8009E738 = 1;
        auto_leaf_8001b6f4();
        auto_func_80053450(*(void *)0x8009E824, 0x800DA578);
        *(void *)0x8009E738 = 0;
loop_58:
        muf_loader();
        if (split_80047238(0x80012784) != 0) {
            auto_func_8005b754(1, 0x80012798);
            goto loop_58;
        }
loop_60:
        if ((func_80046bcc((s32 *)0x800127A4) << 0x10) != 0) {
            auto_func_8005b754(1, 0x800127B8);
            goto loop_60;
        }
        var_a0 = -4;
        if (*(void *)0x8009E8C0 == 0) {
            var_a0 = *(void *)0x8009E824;
        }
        auto_func_8005a8a4(var_a0, 0x800EB468);
        saved_reg_gp->unk1760 = 1;
        goto block_66;
    }
    *(void *)0x8009E824 = (s16) *(void *)0x8009E79A;
block_66:
    if ((s16) *(void *)0x8009E79A >= 0) {
        *(void *)0x8009E79A = -1U;
    } else if (*(void *)0x8009E824 >= 9) {
        *(void *)0x8009E824 = 0;
    }
    goto loop_4;
}
