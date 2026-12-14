/* Unverified M2C draft; not matching C. */
? auto_func_80069e04(?, ?, ?);                      /* extern */
? libapi_printf(?, u8 *, u8 *, ?);                  /* extern */
s32 libapi_strcmp(u8 *, s32);                       /* extern */
? xbuild_8001dbb0();                                /* extern */

s32 auto_func_80043978(s32 arg0) {
    u8 sp10;
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;
    u8 *var_v1;

    var_a1 = 0;
    var_v1 = &sp10;
    do {
        *var_v1 = *(0x80096C0C + *((var_a1 * 2) + arg0));
        var_a1 += 1;
        var_v1 = &(&sp10)[var_a1];
    } while (var_a1 < 0x14);
    (&sp10)[var_a1] = 0;
    libapi_printf(0x800127C8, &sp10, &sp10, 0x80096C0C);
    if (libapi_strcmp(&sp10, saved_reg_gp->unkA8) == 0) {
        *(s32 *)0x8009E880 = 1;
        goto block_31;
    }
    if (libapi_strcmp(&sp10, saved_reg_gp->unkAC) == 0) {
        *(s32 *)0x8009E96C = 0x1F;
        goto block_31;
    }
    if (libapi_strcmp(&sp10, *(s32 *)0x8008AA24) == 0) {
        *(void *)0x8009E96C = (s32) (*(void *)0x8009E96C | 0x11);
        goto block_31;
    }
    if (libapi_strcmp(&sp10, *(s32 *)0x8008AA28) == 0) {
        *(void *)0x8009E96C = (s32) (*(void *)0x8009E96C | 0x12);
        goto block_31;
    }
    if (libapi_strcmp(&sp10, *(s32 *)0x8008AA2C) == 0) {
        *(void *)0x8009E96C = (s32) (*(void *)0x8009E96C | 0x16);
        goto block_31;
    }
    if (libapi_strcmp(&sp10, *(s32 *)0x8008AA30) == 0) {
        *(void *)0x8009E96C = (s32) (*(void *)0x8009E96C | 0x18);
        goto block_31;
    }
    if (libapi_strcmp(&sp10, 0x800127D4) == 0) {
        *(s32 *)0x8009E8C0 = 1;
        (void *)0x800ED0E0->unkC = 1;
        goto block_31;
    }
    if (libapi_strcmp(&sp10, 0x800127EC) == 0) {
        *(void *)0x8009E8C0 = 1;
        (void *)0x800ED0E0->unk30 = 1;
        goto block_31;
    }
    if (libapi_strcmp(&sp10, 0x80012804) == 0) {
        (void *)0x800ED0E0->unk4 = 1;
        goto block_31;
    }
    if (libapi_strcmp(&sp10, 0x8001281C) == 0) {
        *(s32 *)0x8009E81C = 1;
        *(void *)0x8009E7E0 = (s32) (*(s32 *)0x8009E7E0 ^ 1);
        var_v0_2 = (void *)0x800ED0E0->unk30 ^ 1;
        goto block_30;
    }
    if (libapi_strcmp(&sp10, 0x80012834) == 0) {
        *(void *)0x8009E7E0 = 1;
        *(s32 *)0x8009E7EC = 1;
        goto block_31;
    }
    if (libapi_strcmp(&sp10, 0x8001284C) == 0) {
        *(s32 *)0x8009E830 = 1;
        goto block_31;
    }
    if (libapi_strcmp(&sp10, 0x80012864) == 0) {
        *(s32 *)0x8009E778 = 1;
        goto block_31;
    }
    var_v0 = 0;
    if (libapi_strcmp(&sp10, 0x8001287C) == 0) {
        var_v0_2 = 1;
        *(void *)0x8009E830 = 1;
        *(void *)0x8009E7EC = 1;
        *(void *)0x8009E7E0 = 1;
        *(void *)0x8009E880 = 1;
        *(s32 *)0x8009E740 = 1;
        *(void *)0x8009E8C0 = 1;
        *(s32 *)0x8009E82C = 1;
        *(void *)0x8009E96C = 0x1F;
        *(s32 *)0x8009E834 = 1;
        (void *)0x800ED0E0->unkC = 1;
        (void *)0x800ED0E0->unk4 = 1;
block_30:
        (void *)0x800ED0E0->unk30 = var_v0_2;
block_31:
        auto_func_80069e04(4, 0, 1);
        xbuild_8001dbb0();
        var_v0 = 1;
    }
    return var_v0;
}
