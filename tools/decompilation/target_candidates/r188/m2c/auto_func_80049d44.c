/* Unverified M2C draft; not matching C. */
? auto_func_80044acc(s32, ?, s32, ?, s32, s32, s32, s32); /* extern */
? auto_func_80045ed0();                             /* extern */
? auto_func_80046274(?);                            /* extern */
? auto_func_80048dc4();                             /* extern */
? auto_func_8006849c(?, ?);                         /* extern */
? auto_leaf_80045064(s32, ?, s32);                  /* extern */
? auto_leaf_8004990c();                             /* extern */
? func_80049974(?);                                 /* extern */
? material_position_wrapper(?, s32, s16, s32);      /* extern */
? xbuild_80044e74(?, s32);                          /* extern */
? xbuild_80044fa8(s32);                             /* extern */
s16 xbuild_80049920();                              /* extern */
? xbuild_80055b70();                                /* extern */

s32 auto_func_80049d44(void) {
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s32 sp40;
    s16 *var_s4;
    s16 temp_s0;
    s16 var_a2;
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 var_a1;
    s32 var_a3;
    s32 var_fp;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s7;
    u16 temp_v0_2;
    u16 temp_v0_4;

    var_s2 = 0;
    var_s7 = 1;
    sp40 = 1;
    sp38 = 1;
    sp30 = 1;
    sp28 = 1;
    var_fp = 1;
    sp20 = 1;
    auto_leaf_8004990c();
loop_1:
    var_s1 = 0;
    temp_s0 = xbuild_80049920();
    auto_leaf_80045064(0xC0, 0x80, 0x80);
    temp_s0_2 = temp_s0 & 0xFF;
    var_s3 = 0x4A;
    var_s4 = (s16 *)0x8008C072;
    xbuild_80044fa8(((*(s32 *)0x8009D204 * 4) + 0x800A0000)->unk-2D44);
    auto_func_80046274(0x3C);
    auto_func_80045ed0();
    func_80049974(1);
    do {
        if (var_s1 == var_s2) {
            auto_leaf_80045064(temp_s0_2, 0xFF, temp_s0_2);
            if (var_s2 != 0) {
                var_a1 = ((var_s2 + 1) * 0xE) + 0x3C;
                var_a2 = *(0x8008AD5C + (*(0x8008C072 + (var_s2 * 2)) * 2));
                var_a3 = temp_s0_2;
                goto block_7;
            }
        } else {
            auto_leaf_80045064(0x40, 0x80, 0xA0);
            if (var_s1 != 0) {
                var_a1 = var_s3;
                var_a3 = 0x80;
                var_a2 = *(0x8008AD5C + (*var_s4 * 2));
block_7:
                material_position_wrapper(0xC1, var_a1, var_a2, var_a3);
            }
        }
        xbuild_80044fa8(*((var_s1 * 4) + ((*(void *)0x8009D204 << 5) + 0x8008B854)));
        if (var_s1 == 0) {
            auto_func_80046274(0x4A);
        } else {
            xbuild_80044e74(0x73, var_s3);
        }
        var_s3 += 0xE;
        auto_func_80045ed0();
        var_s1 += 1;
        var_s4 += 2;
    } while (var_s1 < 8);
    auto_func_80044acc((s32) ((((*(void **)0x8009E78C)->unk98 - 0xA) - 0x60) << 0xF) >> 0x10, 0x38, 0x60 | 6, 0x83, 0x20, 0x20, 0x20, 0);
    auto_func_80048dc4();
    if (*(u16 *)0x80176218 & 0x1000) {
        if (var_fp == 0) {
            var_fp = 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s2 -= 1;
            if (var_s2 < 0) {
                var_s2 = 7;
            }
        }
    } else {
        var_fp = 0;
    }
    if (*(void *)0x80176218 & 0x4000) {
        if (sp20 == 0) {
            sp20 = 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s2 += 1;
            if (var_s2 >= 8) {
                var_s2 = 0;
            }
        }
    } else {
        sp20 = 0;
    }
    if (*(void *)0x80176218 & 0x40) {
        if (sp30 == 0) {
            goto block_34;
        }
        goto block_26;
    }
    sp30 = 0;
block_26:
    if (*(void *)0x80176218 & 0x800) {
        if (sp38 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            xbuild_80055b70();
            return 0;
        }
        goto block_30;
    }
    sp38 = 0;
block_30:
    if (var_s2 == 0) {
        if (*(void *)0x80176218 & 0x20) {
            if (sp28 == 0) {
block_34:
                auto_func_8006849c(0x10, 0xE0);
                xbuild_80055b70();
                return 1;
            }
            goto loop_1;
        }
        sp28 = 0;
        goto loop_1;
    }
    if (*(void *)0x80176218 & 0x8000) {
        if (var_s7 == 0) {
            auto_func_8006849c(0x26, 0xE0);
            temp_v0 = var_s2 * 2;
            temp_v0_2 = *(0x8008C072 + temp_v0) - 1;
            *(0x8008C072 + temp_v0) = temp_v0_2;
            var_s7 = 1;
            if (temp_v0_2 & 0x8000) {
                *(0x8008C072 + temp_v0) = 6U;
            }
        }
    } else {
        var_s7 = 0;
    }
    if (*(void *)0x80176218 & 0x2000) {
        if (sp40 == 0) {
            auto_func_8006849c(0x26, 0xE0);
            temp_v0_3 = var_s2 * 2;
            sp40 = 1;
            temp_v0_4 = *(0x8008C072 + temp_v0_3) + 1;
            *(0x8008C072 + temp_v0_3) = temp_v0_4;
            if ((s16) temp_v0_4 == 7) {
                *(0x8008C072 + temp_v0_3) = 0U;
            }
        }
    } else {
        sp40 = 0;
    }
    goto loop_1;
}
