/* Unverified M2C draft; not matching C. */
s32 _card_clear(s32);                               /* extern */
? auto_func_800194bc(s8 *);                         /* extern */
? auto_func_800194f0(?);                            /* extern */
? auto_func_800196d0();                             /* extern */
? auto_func_800197e4();                             /* extern */
s32 auto_func_8001980c();                           /* extern */
s32 auto_func_8001987c();                           /* extern */
s8 auto_leaf_80027db4(u32);                         /* extern */
s32 libapi_card_info(s32);                          /* extern */
s32 libapi_card_load(s32);                          /* extern */
s32 libapi_card_status(s32);                        /* extern */
? libapi_card_wait(s32);                            /* extern */
? vsync(?);                                         /* extern */
? xbuild_80019990(s32, s32);                        /* extern */

s32 auto_func_80019ac8(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp10;                                       /* compiler-managed */
    s8 sp14;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_s0;
    s32 var_s3;
    s32 var_s7;
    s32 var_v0;
    s8 *var_a0;
    s8 *var_a0_2;
    s8 *var_a0_3;

    var_s7 = 0;
loop_1:
    var_s3 = 0;
    auto_func_800194bc((s8 *)0x80010878);
    temp_s1 = (arg0 * 0x10) | (arg1 & 3);
    *(s32 *)0x800874C4 = 0;
    *(s32 *)0x800874C8 = 0;
    *(s32 *)0x800874CC = 0;
    *(s32 *)0x800874D8 = 0;
    libapi_card_wait(temp_s1);
    xbuild_80019990(arg0, arg1);
    auto_func_800197e4();
    temp_v0 = libapi_card_info(temp_s1);
    if (temp_v0 != 1) {
        auto_func_800194bc((s8 *)0x8001088C);
        goto block_28;
    }
    temp_v0_2 = auto_func_8001980c();
    if (temp_v0_2 & 4) {
        auto_func_800194bc((s8 *)0x800108A8);
        return -2;
    }
    if (temp_v0_2 & 2) {
        var_a0 = (s8 *)0x800108C8;
        goto block_29;
    }
    *(s32 *)0x800874C4 = temp_v0;
    if (temp_v0_2 & 8) {
        var_s3 = 1;
        auto_func_800194bc((s8 *)0x800108E4);
        *(s32 *)0x800874D0 = temp_v0;
        xbuild_80019990(arg0, arg1);
        auto_func_800197e4();
        if (_card_clear(temp_s1) != 1) {
            auto_func_800194bc((s8 *)0x800108F8);
            goto block_28;
        }
        temp_s2 = auto_func_8001987c();
        xbuild_80019990(arg0, arg1);
        if (!(temp_s2 & 0x10)) {
            var_a0 = (s8 *)0x80010914;
            goto block_29;
        }
        var_a0_2 = (s8 *)0x80010934;
        goto block_14;
    }
    var_a0_2 = (s8 *)0x80010948;
block_14:
    auto_func_800194bc(var_a0_2);
    auto_func_800194bc((s8 *)0x8001095C);
    *(void *)0x800874CC = 1;
    if ((var_s3 != 0) || (arg2 != 0)) {
        libapi_card_wait(temp_s1);
        *(s32 *)0x800874D4 = 0;
        auto_func_800194bc((s8 *)0x80010970);
        auto_func_800197e4();
        temp_v0_3 = libapi_card_load(temp_s1);
        if (temp_v0_3 != 1) {
            auto_func_800194bc((s8 *)0x80010980);
block_28:
            *(void *)0x800874D8 = 1;
            var_a0 = (s8 *)0x80010A50;
            goto block_29;
        }
        temp_s0 = libapi_card_status(temp_s1);
        temp_s2_2 = auto_func_8001980c();
        temp_v0_4 = libapi_card_status(temp_s1);
        sp10 = *(s32 *)0x8001099C;
        sp14 = *(s8 *)0x800109A0;
        sp10 = auto_leaf_80027db4((u32) (temp_s0 & 0xF0) >> 4);
        unksp11 = auto_leaf_80027db4(temp_s0 & 0xF);
        auto_func_800194bc((s8 *)0x800109A4);
        auto_func_800194bc(&sp10);
        sp10 = auto_leaf_80027db4((u32) (temp_v0_4 & 0xF0) >> 4);
        unksp11 = auto_leaf_80027db4(temp_v0_4 & 0xF);
        auto_func_800194bc((s8 *)0x800109B0);
        auto_func_800194bc(&sp10);
        if (temp_s2_2 & 8) {
            var_a0_3 = (s8 *)0x800109BC;
            goto block_27;
        }
        if (temp_s2_2 & 1) {
            auto_func_800194bc((s8 *)0x800109D8);
            *(s32 *)0x800874D4 = temp_v0_3;
            return 0;
        }
        if (temp_s2_2 & 4) {
            var_a0 = (s8 *)0x800109F0;
        } else {
            var_a0 = (s8 *)0x80010A24;
            if (temp_s2_2 & 2) {
                var_a0 = (s8 *)0x80010A08;
            }
        }
block_29:
        var_s0 = 0;
        auto_func_800194bc(var_a0);
        auto_func_800194bc((s8 *)0x80010A6C);
        *(void *)0x800874C8 = 1;
        auto_func_800196d0();
        do {
            vsync(0);
            var_s0 += 1;
        } while (var_s0 < 5);
        auto_func_800194f0(1);
        if (var_s7 < 8) {
            var_s7 += 1;
            auto_func_800194bc((s8 *)0x80010A80);
            goto loop_1;
        }
        var_v0 = -3;
        if (*(void *)0x800874D8 == 0) {
            var_v0 = -1;
        }
        return var_v0;
    }
    var_a0_3 = (s8 *)0x80010A44;
block_27:
    auto_func_800194bc(var_a0_3);
    return 0;
}
