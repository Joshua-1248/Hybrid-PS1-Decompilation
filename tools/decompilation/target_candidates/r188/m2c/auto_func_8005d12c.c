/* Unverified M2C draft; not matching C. */
? auto_func_80046328(?);                            /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_8004c03c(s16, s16, s16, s32);           /* extern */
? auto_func_8005b9d8(?, ?);                         /* extern */
? auto_func_8006849c(?, ?);                         /* extern */
? auto_leaf_8004990c();                             /* extern */
? vsync(?);                                         /* extern */
? xbuild_8001d204(?);                               /* extern */
? xbuild_8001d5c0();                                /* extern */
s16 xbuild_80049920();                              /* extern */

s32 auto_func_8005d12c(void) {
    s32 sp10;
    s32 sp18;
    s32 sp20;
    s32 sp28;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_a0;
    s16 var_a1;
    s16 var_a2;
    s16 var_fp;
    s16 var_s0;
    s16 var_s0_2;
    s16 var_s3;
    s16 var_v0;
    s32 temp_v1;
    s32 var_a3;
    s32 var_s1;
    s32 var_v0_2;
    u32 var_s6;

    sp28 = 1;
    sp20 = 1;
    sp18 = 1;
    sp10 = 1;
    auto_func_80046328(1);
    auto_func_80046c08(1);
    var_fp = 0x20;
    auto_leaf_8004990c();
    var_s0 = 0;
    do {
        vsync(0);
        temp_v0 = var_s0 + 1;
        var_s0 = temp_v0;
    } while (temp_v0 < 0xF);
    var_s6 = 0xC;
    if (*(s32 *)0x800ED0E8 == 0) {
        var_s6 = 0xB;
        if (*(s32 *)0x8009E96C == 0x1F) {
            var_s6 = 0xC;
            goto block_5;
        }
        var_v0 = 0x274;
    } else {
block_5:
        var_v0 = 0x273;
    }
    *(s16 *)0x8008CD58 = var_v0;
    var_s1 = 1;
loop_8:
    if ((u32) *(void *)0x800ED114 < *(void *)0x800ED114) {

    }
    if (((*(void *)0x800ED114 - *(void *)0x800ED114) / 960) >= 0x21) {
        xbuild_8001d5c0();
        xbuild_8001d204(1);
        return -2;
    }
    if (var_fp < 0xFF) {
        var_fp += 8;
    }
    var_s3 = xbuild_80049920();
    if (var_fp < var_s3) {
        var_s3 = var_fp;
    }
    auto_func_80046c08(0);
    if (*(s32 *)0x800ED0D4 != 0) {
        auto_func_8005b9d8(0, 1);
    }
    var_s0_2 = 1;
    auto_func_8004c03c(*(s16 *)0x8008CD44, 0x14, var_s3, 0);
    if (var_s6 > 1U) {
        var_v0_2 = 1 << 0x10;
        do {
            temp_v1 = var_v0_2 >> 0x10;
            if (temp_v1 == var_s1) {
                var_a0 = *(0x8008CD44 + (var_s1 * 2));
                var_a1 = (var_s1 * 0x11) + 0x1A;
                var_a2 = var_s3;
                var_a3 = 1;
            } else {
                var_a0 = *(0x8008CD44 + (temp_v1 * 2));
                var_a1 = (temp_v1 * 0x11) + 0x1A;
                var_a2 = var_fp;
                var_a3 = var_fp < 0x80;
            }
            auto_func_8004c03c(var_a0, var_a1, var_a2, var_a3);
            temp_v0_2 = var_s0_2 + 1;
            var_s0_2 = temp_v0_2;
            var_v0_2 = var_s0_2 << 0x10;
        } while ((u32) temp_v0_2 < var_s6);
    }
    auto_func_80048c94();
    auto_func_800488d8();
    if (*(u16 *)0x80176218 & 0x50E0) {

    }
    if (*(void *)0x80176218 & 0x1000) {
        if (sp10 == 0) {
            sp10 = 1;
            auto_func_8006849c(4, 0xE0);
            var_s1 -= 1;
            auto_leaf_8004990c();
            if (var_s1 == 0) {
                var_s1 = var_s6 - 1;
            }
        }
    } else {
        sp10 = 0;
    }
    if (*(void *)0x80176218 & 0x4000) {
        if (sp18 == 0) {
            sp18 = 1;
            auto_func_8006849c(4, 0xE0);
            var_s1 += 1;
            auto_leaf_8004990c();
            if (var_s1 == var_s6) {
                var_s1 = 1;
            }
        }
    } else {
        sp18 = 0;
    }
    if (*(void *)0x80176218 & 0x40) {
        if (sp28 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            return -1;
        }
        sp28 = 0;
        goto block_40;
    }
block_40:
    if (*(void *)0x80176218 & 0x20) {
        if (sp20 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            xbuild_8001d5c0();
            xbuild_8001d204(1);
            if (var_s1 == (var_s6 - 1)) {
                return -1;
            }
            return var_s1 - 1;
        }
        goto loop_8;
    }
    sp20 = 0;
    goto loop_8;
}
