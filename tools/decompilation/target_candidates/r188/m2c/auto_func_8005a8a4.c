/* Unverified M2C draft; not matching C. */
? auto_func_80044acc(?, ?, ?, ?, s32, s32, s32, s32); /* extern */
? auto_func_80045ed0();                             /* extern */
? auto_func_80046274(s32);                          /* extern */
? auto_func_80046328(?);                            /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_800491ac(?);                            /* extern */
? auto_func_8005b9d8(?, ?);                         /* extern */
? auto_leaf_80045064(?, ?, ?);                      /* extern */
? auto_unusual_80045fc0(s32 *, s32 *);              /* extern */
? sprintf(? *, ?, s32, s32);                        /* extern */
? vsync(?);                                         /* extern */
? xbuild_80044e74(s32, s32);                        /* extern */
? xbuild_80044fa8(? *);                             /* extern */
? xbuild_8004507c(s32, ?);                          /* extern */
? xbuild_800458b4();                                /* extern */
? xbuild_80047758(s32, s32, s32, ?);                /* extern */
? xbuild_8004849c(?, ?, ?);                         /* extern */
? xbuild_800485dc(?);                               /* extern */

void auto_func_8005a8a4(s16 arg0, s32 arg1) {
    ? sp20;
    s32 sp40;
    s32 sp44;
    ? *var_a0;
    ? var_a1;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_s2;
    s32 temp_t0;
    s32 var_a2;
    s32 var_a3;
    s32 var_s0;
    s32 var_s1;
    s32 var_s7;
    s32 var_v0;
    void *temp_a0;
    void *temp_s0;
    void *temp_v1;
    void *temp_v1_2;

    xbuild_8004507c(*(s32 *)0x8008B110, 0x12);
    var_s7 = 1;
    auto_func_80046328(1);
    vsync(0);
    xbuild_800485dc(0x280);
    auto_func_800491ac(0x280);
    xbuild_8004849c(0, 0, 0);
    do {
loop_1:
        auto_func_80046c08(0);
        auto_func_80044acc(0xB4, 0x18, 0x118, 0x50, 0x20, 0x20, 0x20, 0x80);
        auto_func_80048c94();
        if (*(s32 *)0x800ED0D4 != 0) {
            auto_func_8005b9d8(1, 1);
        }
        auto_leaf_80045064(0x60, 0x60, 0xFA);
        xbuild_80044fa8((? *)0x8008BB80);
        xbuild_80044e74(0xBE, 0x1E);
        auto_func_80045ed0();
        xbuild_80044fa8((? *)0x8008BB88);
        xbuild_80044e74(0xBE, 0x28);
        auto_func_80045ed0();
        xbuild_80044fa8((? *)0x8008BB94);
        xbuild_80044e74(0xBE, 0x46);
        auto_func_80045ed0();
        xbuild_80044fa8((? *)0x8008BB9C);
        xbuild_80044e74(0xBE, 0x5A);
        auto_func_80045ed0();
        sprintf(&sp20, 0x8009D2F0, *(s32 *)0x8009E768);
        xbuild_80044fa8(&sp20);
        xbuild_80044e74(0x122, 0x1E);
        auto_func_80045ed0();
        sprintf(&sp20, 0x8009D2F0, *(s32 *)0x8009E8E8);
        xbuild_80044fa8(&sp20);
        xbuild_80044e74(0x122, 0x28);
        auto_func_80045ed0();
        sprintf(&sp20, 0x8009D2F0, *(s32 *)0x8009E884);
        xbuild_80044fa8(&sp20);
        xbuild_80044e74(0x122, 0x46);
        auto_func_80045ed0();
        xbuild_80044fa8((? *)0x8008BBAC);
        xbuild_80044e74(0x158, 0x1E);
        auto_func_80045ed0();
        xbuild_80044e74(0x158, 0x28);
        auto_func_80045ed0();
        xbuild_80044e74(0x158, 0x46);
        auto_func_80045ed0();
        sprintf(&sp20, 0x8009D2F0, *(s32 *)0x8009E984);
        xbuild_80044fa8(&sp20);
        xbuild_80044e74(0x19A, 0x1E);
        auto_func_80045ed0();
        sprintf(&sp20, 0x8009D2F0, *(s32 *)0x8009E8A0);
        xbuild_80044fa8(&sp20);
        xbuild_80044e74(0x19A, 0x28);
        auto_func_80045ed0();
        sprintf(&sp20, 0x8009D2F0, *(s32 *)0x8009E818);
        xbuild_80044fa8(&sp20);
        xbuild_80044e74(0x19A, 0x46);
        auto_func_80045ed0();
        sprintf(&sp20, 0x8009D2F0, *(s32 *)0x8009E898);
        xbuild_80044fa8(&sp20);
        xbuild_80044e74(0x19A, 0x5A);
        auto_func_80045ed0();
        temp_t0 = (*(s32 *)0x8009E7A0 / 60) / 3600;
        var_a3 = ((*(s32 *)0x8009E7A0 / 60) % 3600) / 60;
        if (temp_t0 != 0) {
            var_a1 = 0x800150E4;
            var_a3 = temp_t0;
        } else {
            var_a1 = 0x800150F8;
        }
        sprintf(&sp20, var_a1, 0x8008BBB4, var_a3);
        xbuild_80044fa8(&sp20);
        auto_unusual_80045fc0(&sp40, &sp44);
        xbuild_80044e74(0x258 - sp40, 0xCE);
        auto_func_80045ed0();
        auto_leaf_80045064(0xC0, 0xC0, 0xC0);
        if (arg0 & 0x8000) {
            var_a0 = *((*(s16 *)0x8009E764 * 4) + ((*(s32 *)0x8009D204 * 0xC) + 0x8008BAF4));
        } else if (arg0 < 0xA) {
            var_a0 = *((arg0 * 4) + ((*(void *)0x8009D204 * 0x2C) + 0x8008B8EC));
        } else {
            var_a0 = ((*(void *)0x8009D204 * 0x2C) + 0x80090000)->unk-46EC;
        }
        xbuild_80044fa8(var_a0);
        auto_unusual_80045fc0(&sp40, &sp44);
        temp_v1 = *(void **)0x8009E78C;
        xbuild_80044e74((s32) (temp_v1->unk98 - sp40) >> 1, (((s32) temp_v1->unk94 >> 1) - sp44) - 2);
        auto_func_80045ed0();
        if (arg0 == -3) {
            xbuild_80044fa8((? *)0x80015108);
            goto block_15;
        }
        if (arg0 == -5) {
            xbuild_80044fa8((? *)0x8001513C);
block_15:
            auto_unusual_80045fc0(&sp40, &sp44);
            temp_v1_2 = *(void *)0x8009E78C;
            xbuild_80044e74((s32) (temp_v1_2->unk98 - sp40) >> 1, (s32) temp_v1_2->unk94 >> 1);
            auto_func_80045ed0();
        }
        temp_a0 = *(void *)0x8009E78C;
        temp_s2 = (temp_a0->unk98 - 0x40) / 10;
        temp_a0_2 = temp_a0->unk94 - 0x28;
        temp_a0_3 = temp_a0_2 << 7;
        var_v0 = temp_a0_3;
        if (temp_a0_2 & 0x01000000) {
            var_v0 = temp_a0_3 + 7;
        }
        temp_a0_4 = var_v0 >> 3;
        if (arg0 != -4) {
            var_s1 = 0;
            var_s0 = 0 * 2;
            do {
                temp_s0 = var_s0 + arg1;
                xbuild_80047758((var_s1 * temp_s2) + 0x20, ((s32) (temp_a0_4 * 9) >> 8) + 0x10, (temp_s0->unk0 & 0x1F) + 0x229, 1);
                if (temp_s0->unk14 < 0) {
                    var_a2 = 0x228;
                } else {
                    var_a2 = (((var_s1 * 2) + arg1)->unk14 & 0x1F) + 0x229;
                }
                xbuild_80047758((var_s1 * temp_s2) + 0x20, ((s32) (temp_a0_4 * 0xB) >> 8) + 0x10, var_a2, 1);
                var_s1 += 1;
                var_s0 = var_s1 * 2;
            } while (var_s1 < 0xA);
        }
        auto_leaf_80045064(0x8C, 0x64, 0xD2);
        xbuild_80044fa8(((*(void *)0x8009D204 * 4) + 0x800A0000)->unk-2D38);
        auto_unusual_80045fc0(&sp40, &sp44);
        auto_func_80046274(((*(void *)0x8009E78C)->unk94 - sp44) - 0x16);
        auto_func_80045ed0();
        xbuild_800458b4();
        auto_func_80048c94();
        auto_func_800488d8();
        if (!(*(u16 *)0x80176218 & 0x20)) {
            var_s7 = 0;
            goto loop_1;
        }
    } while (var_s7 != 0);
    auto_func_80046328(1);
    xbuild_8004849c(0, 0, 0);
}
