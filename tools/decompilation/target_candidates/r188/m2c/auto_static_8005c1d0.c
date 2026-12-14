/* Unverified M2C draft; not matching C. */
? auto_func_80046c08(?);                            /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_800491ac(?);                            /* extern */
? auto_func_800595b8(?, ?, s16);                    /* extern */
? auto_func_8005b754(?, ?);                         /* extern */
? auto_func_8005b9d8(?, ?);                         /* extern */
s32 func_80046bcc(?);                               /* extern */
? muf_loader();                                     /* extern */
s32 split_80047238(?);                              /* extern */
? vsync(?);                                         /* extern */
? xbuild_80047a14(s16, s16, u16, ?, s32, s32, s32); /* extern */
? xbuild_8004849c(?, ?, ?);                         /* extern */

void auto_static_8005c1d0(void) {
    s32 temp_v1;
    s32 var_s0;
    s32 var_s1;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_v0;
    u32 var_s3;

    var_s1 = 0;
    var_s6 = 1;
    var_s5 = 1;
    var_s7 = 1;
loop_1:
    muf_loader();
    if (split_80047238(0x8001522C) != 0) {
        auto_func_8005b754(1, 0x80015244);
        goto loop_1;
    }
loop_3:
    if ((func_80046bcc(0x80015254) << 0x10) != 0) {
        auto_func_8005b754(1, 0x8001526C);
        goto loop_3;
    }
    xbuild_8004849c(0, 0, 0);
    auto_func_800491ac(0x280);
    var_s4 = 0;
    var_s3 = 0;
loop_6:
    var_s3 += 1;
loop_7:
    if (var_s3 >= 0xAU) {
        var_s3 = 0;
        var_s4 ^= 1;
    }
    auto_func_80046c08(0);
    if (*(s32 *)0x800ED0D4 != 0) {
        auto_func_8005b9d8(1, 1);
    }
    temp_v1 = var_s1 * 4;
    if (var_s4 & 1) {
        xbuild_80047a14(*(0x8008CD24 + temp_v1), (temp_v1 + 0x8008CD24)->unk2, ((var_s1 * 2) + 0x80090000)->unk-32C8, 1, 0x60, 0x60, 0x60);
    }
    if ((u32) *(void *)0x800ED114 < *(void *)0x800ED114) {

    }
    var_s0 = (*(void *)0x800ED114 - *(void *)0x800ED114) / 960;
    if (*(void *)0x800ED0D4 != 0) {
        auto_func_8005b9d8(0, 1);
        var_v0 = var_s0 < 0x1F;
    } else {
        auto_func_800595b8(0x21C, 0x18, (s16) (0x1E - var_s0));
        var_v0 = var_s0 < 0x1F;
    }
    if (var_v0 == 0) {
        var_s0 = 0x1E;
    }
    if (var_s0 != 0x1E) {
        auto_func_80048c94();
        auto_func_800488d8();
        vsync(0);
        if (*(u16 *)0x80176218 & 0x820) {
            if (var_s7 != 0) {
                goto block_25;
            }
        } else {
            var_s7 = 0;
block_25:
            if (*(void *)0x80176218 & 0x8000) {
                if (var_s5 == 0) {
                    var_s1 -= 1;
                    var_s5 = 1;
                    if (var_s1 < 0) {
                        var_s1 = 4;
                    }
                }
            } else {
                var_s5 = 0;
            }
            if (*(void *)0x80176218 & 0x2000) {
                var_s3 += 1;
                if (var_s6 == 0) {
                    var_s3 -= 1;
                    var_s1 += 1;
                    var_s6 = 1;
                    if (var_s1 >= 5) {
                        var_s1 = 0;
                    }
                    goto loop_6;
                }
            } else {
                var_s6 = 0;
                goto loop_6;
            }
            goto loop_7;
        }
    }
    *(s32 *)0x8009D204 = (s32) (var_s1 + 0x800A0000)->unk-2D08;
}
