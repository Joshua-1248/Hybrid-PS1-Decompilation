/* Unverified M2C draft; not matching C. */
? auto_func_800194bc(?);                            /* extern */
s32 auto_func_800199d8(?, ?);                       /* extern */
s32 auto_func_80019ac8(?, ?, ?);                    /* extern */
s32 auto_func_8001a85c(?);                          /* extern */
? auto_func_8001a9f0(?);                            /* extern */
s32 auto_func_8001ae50(?, ?, ?);                    /* extern */
s32 auto_func_8001b074(s32, s32);                   /* extern */
s32 auto_func_80051980(?);                          /* extern */
? auto_func_80052260(?, ?);                         /* extern */
? auto_func_80052358();                             /* extern */
? auto_func_80052448();                             /* extern */
? auto_func_800524e8(?, ?);                         /* extern */
? auto_func_8005258c();                             /* extern */
? auto_func_800525bc(?);                            /* extern */
? auto_func_80055420();                             /* extern */
? auto_func_80055a50();                             /* extern */
? auto_func_80055a88(?);                            /* extern */
s32 auto_leaf_8001b394(s32);                        /* extern */
? func_80019EFC(?, ?);                              /* extern */
? libapi_printf(?);                                 /* extern */
s32 shared_entry_prefix_8001b3b4();                 /* extern */
? vsync(?);                                         /* extern */
? xbuild_8004507c(s32, ?);                          /* extern */

s32 auto_func_80052a00(s32 arg0) {
    ? var_a0;
    ? var_a0_2;
    ? var_a0_3;
    ? var_a0_4;
    ? var_a1;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s1;
    s32 var_s2;
    u32 var_s0;

    xbuild_8004507c(*(s32 *)0x8008B110, 0x12);
    var_a0 = 0x800139D0;
loop_1:
    auto_func_800194bc(var_a0);
loop_2:
    *(s32 *)0x800874D0 = 0;
    var_s0 = 0;
    auto_func_80055a50();
    auto_func_80052260(0, 1);
    auto_func_80052358();
loop_3:
    if (auto_func_80019ac8(0, 0, 1) != 0) {
        var_s0 += 1;
        if (var_s0 < 0xB5U) {
            goto loop_3;
        }
    }
    *(void *)0x800874D0 = 0;
    if (*(s32 *)0x800874C4 == 0) {
        auto_func_80052260(0, 2);
        auto_func_80052260(1, 0);
        auto_func_80052358();
        auto_func_80052448();
        goto block_123;
    }
    if (*(s32 *)0x800874C8 == 0) {
        if (*(s32 *)0x800874D4 == 0) {
            auto_func_80052260(0, 0xB);
            auto_func_80052260(1, 0x1D);
            auto_func_80052260(2, 0xC);
            auto_func_80052260(3, 0xD);
            auto_func_80052260(4, 0xE);
            auto_func_80052358();
            auto_func_80055a88();
            do {

            } while (*(u16 *)0x80176218 & 0x60);
loop_12:
            auto_func_80055420();
            temp_s0 = *(void *)0x80176218 & 0x60;
            auto_func_80055a50();
            temp_s1 = auto_func_800199d8(0, 0);
            auto_func_80055a88();
            if (temp_s1 == 0) {
                vsync(3);
                if (temp_s0 != 0) {
                    if (!(temp_s0 & 0x40)) {
                        var_s0_2 = 0;
                        auto_func_80055a50();
                        auto_func_800194bc(0x800139E4);
                        auto_func_80019ac8(0, 0, 0);
                        if (*(void *)0x800874C4 == 0) {
loop_16:
                            if (var_s0_2 < 4) {
                                func_80019EFC(0, 0);
                                var_s0_2 += 1;
                                if (*(void *)0x800874C4 == 0) {
                                    goto loop_16;
                                }
                            }
                            if (*(void *)0x800874C4 == 0) {
                                auto_func_80055a88();
                                auto_func_800524e8(-2, 0);
                                return -1;
                            }
                            goto block_20;
                        }
block_20:
                        if (*(void *)0x800874D0 == 0) {
                            if (temp_s1 == 0) {
                                auto_func_80052260(0, 0xF);
                                auto_func_8005258c();
                                auto_func_80052358();
                                if (shared_entry_prefix_8001b3b4() < 0) {
                                    auto_func_80052260(0, 0x10);
                                    auto_func_80052260(1, 7);
                                    auto_func_80052358();
                                    auto_func_80052448();
                                }
                                var_a0 = 0x80013A04;
                                goto loop_1;
                            }
                            goto block_108;
                        }
                        goto block_94;
                    }
                    /* Duplicate return node #124. Try simplifying control flow for better match */
                    return -1;
                }
                goto loop_12;
            }
            auto_func_800524e8(-2, 0);
            return -1;
        }
        auto_func_80052260(0, 1);
        auto_func_80052358();
        temp_v0 = auto_func_8001a85c(0);
        var_a0_2 = 0;
        if (temp_v0 != 1) {
            auto_func_80052260(0, 1);
            var_s0_3 = 0;
            auto_func_8005258c();
            auto_func_80052358();
            do {
                vsync(0);
                var_s0_3 += 1;
            } while (var_s0_3 < 0x1E);
            if (*(void *)0x800874C4 != 0) {
                if (*(void *)0x800874D0 == 0) {
                    auto_func_80019ac8(0, 0, 0);
                }
                var_a0_2 = -2;
                if (*(void *)0x800874C4 != 0) {
                    temp_v1 = *(void *)0x800874D0;
                    if (temp_v1 == 0) {
                        temp_v0_2 = *(void *)0x800874C8;
                        if (temp_v0_2 != 0) {
                            if (temp_v1 != 0) {
                                goto block_35;
                            }
                            var_a0_2 = -1;
                            if (temp_v0_2 == 0) {

                            } else {
                                goto block_108;
                            }
                            goto block_122;
                        }
                        goto block_38;
                    }
                }
                goto block_122;
            }
block_35:
            var_a0_2 = -2;
            goto block_122;
        }
block_38:
        if (temp_v0 == 0) {
            auto_func_800194bc(0x80013A18);
            temp_v0_3 = auto_func_8001ae50(0, 0, 1);
            if (temp_v0_3 <= 0) {
                if (temp_v0_3 == -4) {
                    auto_func_80055a88(0);
                    auto_func_800524e8(-2, 0);
                    return -1;
                }
                auto_func_80019ac8(0, 0, 1);
                if ((*(void *)0x800874C4 != 0) && (*(void *)0x800874D0 == 0) && (*(void *)0x800874C8 == 0)) {
                    auto_func_800194bc(0x80013A38);
                    auto_func_80019ac8(0, 0, 0);
                } else {
                    auto_func_800194bc(0x80013A54);
                }
                if (*(void *)0x800874C4 == 0) {
                    auto_func_80052260(0, 5);
                    var_a0_3 = 1;
                    var_a1 = 0;
                    goto block_54;
                }
                if (*(void *)0x800874D0 == 0) {
                    if ((*(void *)0x800874C8 == 0) && (*(void *)0x800874D4 != 0)) {
                        goto block_55;
                    }
                    goto block_108;
                }
                auto_func_80052260(0, 6);
                auto_func_80052260(1, 0x1B);
                var_a0_3 = 2;
                var_a1 = 7;
block_54:
                auto_func_80052260(var_a0_3, var_a1);
block_55:
                var_s0_4 = 0;
                auto_func_80055a88();
loop_56:
                var_s0_4 += 1;
                if (auto_func_800199d8(0, 0) == 0) {
                    if (var_s0_4 >= 8) {
                        auto_func_80052260(0, 0x11);
                        auto_func_80052260(1, 0);
                        auto_func_80052358();
                        do {

                        } while (*(void *)0x80176218 & 0x20);
loop_61:
                        auto_func_80055420();
                        temp_s0_2 = *(void *)0x80176218 & 0x20;
                        auto_func_80055a50();
                        temp_s1_2 = auto_func_800199d8(0, 0);
                        auto_func_80055a88();
                        if (temp_s1_2 == 0) {
                            vsync(3);
                            if (temp_s0_2 != 0) {
                                return -1;
                            }
                            goto loop_61;
                        }
                        auto_func_800524e8(-2, 0);
                        return -1;
                    }
                    goto loop_56;
                }
                auto_func_800524e8(-2, 0);
                return -1;
            }
            goto block_66;
        }
        if (temp_v0 == -1) {
            auto_func_8001a9f0(var_a0_2);
        }
block_66:
        auto_func_800194bc(0x80013A74);
        var_s1 = auto_func_80019ac8(0, 0, 0);
        if (*(void *)0x800874C4 == 0) {
            var_s2 = -3;
        } else {
            var_s2 = -4;
            if (*(void *)0x800874D0 == 0) {
                var_s2 = -2;
                if (var_s1 == 0) {
                    auto_func_800194bc(0x80013A90);
                    auto_func_80055a88();
                    var_s2 = auto_func_80051980(1);
                    auto_func_80055a50();
                }
            }
        }
        if (var_s2 >= 0) {
            var_s1 = auto_func_80019ac8(0, 0, 0);
            if (*(void *)0x800874C4 == 0) {
                var_s2 = -3;
            } else if (*(void *)0x800874D0 != 0) {
                var_s2 = -4;
            } else if (var_s1 != 0) {
                var_s2 = -2;
            }
        }
        switch (var_s2) {                           /* irregular */
        case -3:
            var_a0_2 = -2;
            goto block_122;
        default:
            if (auto_leaf_8001b394(var_s2) != 0) {
                auto_func_80055a88(0);
                auto_func_80052260(0, 0x12);
                auto_func_80052260(1, 0x13);
                auto_func_80052260(2, 0xE);
                auto_func_80052358();
                auto_func_80055a88();
                do {

                } while (*(void *)0x80176218 & 0x60);
loop_88:
                auto_func_80055420();
                temp_s0_3 = *(void *)0x80176218 & 0x60;
                auto_func_80055a50();
                temp_s1_3 = auto_func_800199d8(0, 0);
                auto_func_80055a88();
                if (temp_s1_3 == 0) {
                    vsync(3);
                    if (temp_s0_3 != 0) {
                        if (!(temp_s0_3 & 0x40)) {
                            auto_func_80055a50();
                            var_s1 = auto_func_80019ac8(0, 0, 0);
                            if (*(void *)0x800874C4 == 0) {
                                var_a0_2 = -2;
                                goto block_122;
                            }
                            if (*(void *)0x800874D0 != 0) {
                            case -4:
block_94:
                                auto_func_800524e8(-1, 7);
                                goto loop_2;
                            }
                            if (var_s1 == 0) {
                                goto block_96;
                            }
                            goto block_108;
                        }
                        /* Duplicate return node #124. Try simplifying control flow for better match */
                        return -1;
                    }
                    goto loop_88;
                }
                auto_func_800524e8(-2, 0);
                return -1;
            }
block_96:
            auto_func_80052260(0, 0x14);
            auto_func_8005258c();
            auto_func_80052358();
            temp_v0_4 = auto_func_8001b074(var_s2, arg0);
            var_a0_4 = 0x80013AB0;
            if (temp_v0_4 < 0) {
                var_a0_4 = 0x80013AA0;
            }
            auto_func_800194bc(var_a0_4);
            auto_func_800194bc(0x80013ABC);
            if (temp_v0_4 == -4) {
                auto_func_80052260(0, 0x16);
                auto_func_80052260(1, 5);
                auto_func_80052260(2, 0);
                auto_func_80055a88();
                auto_func_80052448();
                return -1;
            }
            if (temp_v0_4 != -2) {
                var_s1 = auto_func_80019ac8(0, 0, 0);
            }
            if ((temp_v0_4 < 0) || (var_s1 != 0) || (*(void *)0x800874C4 == 0) || (*(void *)0x800874D0 != 0)) {
                auto_func_800525bc(0x16);
                goto block_123;
            }
            auto_func_80052260(0, 0x15);
            auto_func_80052260(1, 7);
            auto_func_80052358();
            auto_func_80055a88();
            auto_func_80052448();
            return 0;
        }
    } else {
    case -2:
block_108:
        var_s0_5 = 0;
        libapi_printf(0x80013AD0);
        auto_func_80055a50();
loop_109:
        func_80019EFC(0, 0);
        if (*(void *)0x800874C8 != 0) {
            var_s0_5 += 1;
            if (var_s0_5 < 4) {
                goto loop_109;
            }
        }
        auto_func_80055a88();
        var_a0_2 = -2;
        if (*(void *)0x800874C4 != 0) {
            var_a0_2 = -1;
            if (*(void *)0x800874D0 == 0) {
                temp_v0_5 = auto_func_800199d8(0, 0);
                if (temp_v0_5 == 0) {
                    var_a0_2 = -1;
                } else {
                    var_a0_2 = -2;
                    if (temp_v0_5 == -2) {

                    } else {
                        auto_func_800194bc(0x80013ADC);
                        var_a0_2 = -3;
                    }
                }
            }
        }
block_122:
        auto_func_800524e8(var_a0_2, 0);
block_123:
        auto_func_80055a88();
        return -1;
    }
}
