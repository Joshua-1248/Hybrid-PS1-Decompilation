/* Unverified M2C draft; not matching C. */
? auto_func_800194bc(?);                            /* extern */
s32 auto_func_8001a264(? *, ? *, ?);                /* extern */
s32 libapi_firstfile2(? *, ? *);                    /* extern */
? xbuild_80019f84(?, ?, s32, ? *);                  /* extern */

s32 auto_func_8001a85c(s32 arg0) {
    ? sp10;
    ? sp30;
    ? sp58;
    ? *var_v1;
    ? var_a0;
    ? var_a0_2;
    ? var_a0_3;
    s32 var_a0_4;
    s32 var_s1;

    var_s1 = 8;
    if (*(s32 *)0x800874D4 == 0) {
        var_a0 = 0x80010B08;
        goto block_19;
    }
    xbuild_80019f84(0, 0, *(s32 *)0x80087418, &sp10);
loop_3:
    var_s1 -= 1;
    *(s32 *)0x8009EEF8 = 0;
    if (libapi_firstfile2(&sp10, &sp30) == &sp30) {
        auto_func_800194bc(0x80010B28);
        if (auto_func_8001a264(&sp10, &sp58, 2) != 0) {
            var_a0_2 = 0x80010B48;
            goto block_8;
        }
        if (sp78 != 0x59F10003) {
            var_a0_2 = 0x80010B68;
block_8:
            auto_func_800194bc(var_a0_2);
            return -1;
        }
        if (arg0 == 0) {
            var_a0_3 = 0x80010B80;
            goto block_16;
        }
        auto_func_800194bc(0x80010B94);
        var_a0_4 = 0;
        var_v1 = &unksp-A8;
loop_12:
        var_a0_4 += 1;
        if (var_v1->unk100 == 0) {
            var_v1 += 4;
            if (var_a0_4 >= 8) {
                var_a0 = 0x80010BC8;
                goto block_19;
            }
            goto loop_12;
        }
        var_a0_3 = 0x80010BA8;
block_16:
        auto_func_800194bc(var_a0_3);
        return 1;
    }
    if (var_s1 < 0) {
        *(s32 *)0x8009EEF8 = 1;
        var_a0 = 0x80010BF0;
block_19:
        auto_func_800194bc(var_a0);
        return 0;
    }
    goto loop_3;
}
