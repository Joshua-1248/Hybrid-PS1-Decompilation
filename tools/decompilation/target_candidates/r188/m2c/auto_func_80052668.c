/* Unverified M2C draft; not matching C. */
? auto_func_800194bc(?);                            /* extern */
s32 auto_func_800199d8(?, ?);                       /* extern */
s32 auto_func_80019ac8(?, ?, ?);                    /* extern */
s32 auto_func_8001a85c(?);                          /* extern */
s32 auto_func_8001af18(s32, s32);                   /* extern */
s32 auto_func_80051980(?);                          /* extern */
? auto_func_80052260(?, ?);                         /* extern */
? auto_func_80052358();                             /* extern */
? auto_func_80052448();                             /* extern */
? auto_func_800524e8(?, ?);                         /* extern */
? auto_func_8005258c();                             /* extern */
? auto_func_800525bc(?);                            /* extern */
? auto_func_80055a50();                             /* extern */
? auto_func_80055a88(s32);                          /* extern */
? auto_func_8005b754(?, ?);                         /* extern */
s32 func_80046bcc(?);                               /* extern */
? xbuild_8004507c(s32, ?);                          /* extern */

s32 auto_func_80052668(s32 arg0) {
    ? var_a0;
    ? var_a0_2;
    ? var_a0_3;
    ? var_a1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0_2;
    u32 var_s0;

    xbuild_8004507c(*(s32 *)0x8008B110, 0x12);
loop_1:
    if ((func_80046bcc(0x80013934) << 0x10) != 0) {
        auto_func_8005b754(0, 0x80013958);
        goto loop_1;
    }
loop_3:
    *(s32 *)0x800874D0 = 0;
    var_s0 = 0;
    auto_func_80055a50();
    auto_func_80052260(0, 1);
    auto_func_80052358();
loop_4:
    if (auto_func_80019ac8(0, 0, 1) != 0) {
        var_s0 += 1;
        if (var_s0 < 0xB5U) {
            goto loop_4;
        }
    }
    *(void *)0x800874D0 = 0;
    if (*(s32 *)0x800874C4 == 0) {
        var_a1 = 2;
        goto block_8;
    }
    if (*(s32 *)0x800874C8 == 0) {
        auto_func_80052260(0, 1);
        auto_func_8005258c();
        auto_func_80052358();
        temp_s0 = auto_func_8001a85c(1) > 0;
        auto_func_800194bc(0x80013964);
        if ((auto_func_80019ac8(0, 0, 0) == 0) && (*(void *)0x800874D0 == 0)) {
            if (temp_s0 == 0) {
                var_a1 = 4;
block_8:
                auto_func_80052260(0, var_a1);
                auto_func_80052260(1, 0);
                auto_func_80052358();
                auto_func_80052448();
                goto block_43;
            }
            auto_func_80055a88(0);
            var_s0_2 = auto_func_80051980(0);
            auto_func_80055a50();
            if (var_s0_2 >= 0) {
                auto_func_800194bc(0x8001397C);
                temp_a0 = auto_func_80019ac8(0, 0, 0);
                if (*(s32 *)0x800874C4 == 0) {
                    var_s0_2 = -3;
                } else if (*(void *)0x800874D0 != 0) {
                    var_s0_2 = -4;
                } else if (temp_a0 != 0) {
                    var_s0_2 = -2;
                }
            }
            if (var_s0_2 != -2) {
                if (var_s0_2 == -3) {
                    var_a0 = -2;
                    goto block_26;
                }
                var_a0 = -1;
                if (var_s0_2 == -4) {
block_26:
                    auto_func_800524e8(var_a0, 7);
                    goto loop_3;
                }
                if (var_s0_2 >= 0) {
                    auto_func_80052260(0, 8);
                    auto_func_8005258c();
                    auto_func_80052358();
                    temp_v0 = auto_func_8001af18(var_s0_2, arg0);
                    var_a0_2 = 0x800139A0;
                    if (temp_v0 < 0) {
                        var_a0_2 = 0x80013990;
                    }
                    auto_func_800194bc(var_a0_2);
                    auto_func_800194bc(0x800139AC);
                    temp_a0_2 = auto_func_80019ac8(0, 0, 0);
                    if ((temp_v0 < 0) || (temp_a0_2 != 0) || (*(void *)0x800874C4 == 0) || (*(void *)0x800874D0 != 0)) {
                        auto_func_800525bc(0xA);
                        goto block_43;
                    }
                    auto_func_80055a88(temp_a0_2);
                    return 0;
                }
                goto block_43;
            }
            goto block_36;
        }
        goto loop_3;
    }
block_36:
    auto_func_80019ac8(0, 0, 0);
    var_a0_3 = -2;
    if (*(void *)0x800874C4 != 0) {
        var_a0_3 = -1;
        if (*(void *)0x800874D0 == 0) {
            temp_v0_2 = auto_func_800199d8(0, 0);
            if (temp_v0_2 == 0) {
                var_a0_3 = -1;
            } else {
                var_a0_3 = -2;
                if (temp_v0_2 != -2) {
                    auto_func_800194bc(0x800139C0);
                    var_a0_3 = -3;
                }
            }
        }
    }
    auto_func_800524e8(var_a0_3, 0);
block_43:
    auto_func_80055a88();
    return -1;
}
