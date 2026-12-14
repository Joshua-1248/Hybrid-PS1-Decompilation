/* Unverified M2C draft; not matching C. */
? auto_func_800194bc(?, u8 *);                      /* extern */
? libapi_close(s32);                                /* extern */
s32 libapi_lseek(s32, s32, ?);                      /* extern */
s32 libapi_open(s32, ?);                            /* extern */
s32 libapi_read(s32, u8 *, ?);                      /* extern */
s32 libapi_write(s32, u8 *, ?);                     /* extern */
u8 xbuild_8006a038(s32, u8);                        /* extern */

s32 auto_func_8001a514(s32 arg0, u8 *arg1, s32 arg2) {
    u8 sp10;
    u8 sp8E;
    s8 sp8F;
    u8 sp90;
    s32 sp110;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    u8 *var_a0_2;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *var_s0;
    u8 *var_v0_2;
    u8 *var_v1;
    u8 temp_a1;
    u8 var_a0;

    var_a1 = arg1;
    var_s4 = arg2;
    var_v1 = &sp10;
    do {
        *var_v1 = *var_a1;
        var_v1 += 1;
        var_a1 += 1;
    } while ((s32) var_v1 < (s32) &sp90);
    if (var_s4 >= 2) {
        var_s4 = (var_s4 * 2) - 2;
        var_a0 = 0;
        var_s0 = &sp10;
        do {
            temp_a1 = *var_s0;
            var_s0 += 1;
            var_a0 = xbuild_8006a038(var_a0 & 0xFFFF, temp_a1);
        } while ((s32) var_s0 < (s32) &sp8E);
        sp8E = var_a0;
        sp8F = (s8) (var_a0 >> 8);
    }
    sp110 = 1;
loop_7:
    var_s5 = 7;
loop_8:
    var_s2 = 3;
loop_9:
    var_s1 = -1;
    temp_v0 = libapi_open(arg0, 2);
    if ((temp_v0 != -1) && (libapi_lseek(temp_v0, var_s4 << 7, 0) != -1)) {
        var_s1 = libapi_write(temp_v0, &sp10, 0x80);
        libapi_close(temp_v0);
    }
    if (var_s1 != 0x80) {
        var_s2 -= 1;
        if (var_s2 >= 0) {
            goto loop_9;
        }
    }
    var_s2_2 = 7;
loop_15:
    var_s1_2 = -1;
    var_s0_2 = 0x7F;
    var_v0_2 = &sp90 + 0x7F;
    do {
        *var_v0_2 = 0xE1;
        var_s0_2 -= 1;
        var_v0_2 -= 1;
    } while (var_s0_2 >= 0);
    temp_v0_2 = libapi_open(arg0, 1);
    if ((temp_v0_2 != -1) && (libapi_lseek(temp_v0_2, var_s4 << 7, 0) != -1)) {
        var_s1_2 = libapi_read(temp_v0_2, &sp90, 0x80);
        libapi_close(temp_v0_2);
    }
    if (var_s1_2 != 0x80) {
        var_s2_2 -= 1;
        if (var_s2_2 < 0) {

        } else {
            goto loop_15;
        }
    }
    var_s0_3 = 0;
    var_a1_2 = &sp90;
    var_a0_2 = &sp10;
loop_24:
    var_a1_2 += 1;
    if (*var_a0_2 != *var_a1_2) {
        auto_func_800194bc(0x80010B04, var_a1_2);
    } else {
        var_s0_3 += 1;
        var_a0_2 += 1;
        if (var_s0_3 < 0x80) {
            goto loop_24;
        }
    }
    if (var_s0_3 != 0x80) {
        var_s5 -= 1;
        if (var_s5 < 0) {
            var_v0 = -1;
            if (var_s0_3 == 0x80) {
                goto block_30;
            }
        } else {
            goto loop_8;
        }
    } else {
block_30:
        var_s4 += 1;
        if (sp110 != 0) {
            sp110 = 0;
            goto loop_7;
        }
        var_v0 = 0;
    }
    return var_v0;
}
