/* Unverified M2C draft; not matching C. */
? auto_func_80045ed0();                             /* extern */
? auto_func_800488d8();                             /* extern */
? auto_leaf_80045064(?, ?, ?, ?);                   /* extern */
? sprintf(? *, ?, s32);                             /* extern */
? xbuild_80044e74(s32, s32);                        /* extern */
? xbuild_80044fa8(? *);                             /* extern */
? xbuild_8004805c(?, ?, ?);                         /* extern */

void auto_func_8005c4cc(u8 *arg0, ? arg3) {
    u8 *sp10;
    ? sp818;
    ? var_a3;
    s32 temp_s7;
    s32 temp_v1;
    s32 var_a2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    u8 **temp_v0_2;
    u8 *var_a0;
    u8 temp_v0;
    u8 var_v1;

    var_a0 = arg0;
    var_a3 = arg3;
    temp_s7 = *(s32 *)0x8009E738;
    *(void *)0x8009E738 = 0;
    sp10 = var_a0;
    var_s4 = 1;
    temp_v0 = *var_a0;
    var_v1 = temp_v0;
    if (temp_v0 != 0) {
        var_a3 = 0xA;
loop_2:
        if (var_v1 == 0xD) {
            *var_a0 = 0;
        }
        if ((*var_a0 == 0xA) && (*var_a0 = 0, temp_v0_2 = &(&sp10)[var_s4], var_s4 += 1, *temp_v0_2 = var_a0 + 1, (var_s4 == 0x200))) {
            *var_a0 = 0;
        } else {
            var_a0 += 1;
            var_v1 = *var_a0;
            if (var_v1 != 0) {
                goto loop_2;
            }
        }
    }
    var_s3 = 0x28;
    var_s2 = -0x14;
    auto_leaf_80045064(0x80, 0x80, 0x80, var_a3);
    do {
        if (var_s2 > 0) {
            var_a2 = var_s2 / 14;
            var_s1 = (var_a2 * 0xE) - var_s2;
        } else {
            var_a2 = 0;
            var_s1 = 0 - var_s2;
        }
        var_s0 = var_a2;
        if (var_s0 < var_s4) {
loop_13:
            sprintf(&sp818, 0x8009D300, var_s0);
            xbuild_80044fa8(&sp818);
            xbuild_80044e74(var_s3 - 0x18, var_s1);
            auto_func_80045ed0();
            xbuild_80044fa8((sp + (var_s0 * 4))->unk10);
            xbuild_80044e74(var_s3, var_s1);
            var_s1 += 0xE;
            auto_func_80045ed0();
            if (var_s1 < 0xF1) {
                var_s0 += 1;
                if (var_s0 >= var_s4) {

                } else {
                    goto loop_13;
                }
            }
        }
        xbuild_8004805c(0, 0, 0);
        auto_func_800488d8();
        if (*(u16 *)0x80176218 & 0x8000) {
            var_s3 -= 1;
            if (var_s3 < -0x140) {
                var_s3 = -0x140;
            }
        }
        if (*(void *)0x80176218 & 0x2000) {
            var_s3 += 1;
            if (var_s3 >= 0x155) {
                var_s3 = 0x154;
            }
        }
        if (*(void *)0x80176218 & 0x1000) {
            if (*(void *)0x80176218 & 0x80) {
                var_s2 -= 1;
            } else {
                var_s2 -= 4;
            }
            if (var_s2 < -0x28) {
                var_s2 = -0x28;
            }
        }
        if (*(void *)0x80176218 & 0x4000) {
            if (*(void *)0x80176218 & 0x80) {
                var_s2 += 1;
            } else {
                var_s2 += 4;
            }
            temp_v1 = (var_s4 * 0xE) + 0x28;
            if (temp_v1 < var_s2) {
                var_s2 = temp_v1;
            }
        }
    } while (!(*(void *)0x80176218 & 0x10));
    *(void *)0x8009E738 = temp_s7;
}
