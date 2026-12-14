/* Unverified M2C draft; not matching C. */
? ResetCallback();                                  /* extern */
? StopCallback();                                   /* extern */
? VSyncCallback(?);                                 /* extern */
? auto_func_8002827c(s32, ?, s16);                  /* extern */
? auto_func_80028410(s32, ?, s16);                  /* extern */
s32 auto_leaf_80027f50(s32);                        /* extern */
? auto_leaf_8006cb88(?);                            /* extern */
? clearotagr(s32, ?);                               /* extern */
? drawotag(void *);                                 /* extern */
? drawsync(?);                                      /* extern */
? libapi_closeevent(s32);                           /* extern */
? libapi_disableevent(s32);                         /* extern */
? libapi_exitcriticalsection();                     /* extern */
? libapi_printf(?, s32, s32, s32, s32);             /* extern */
? putdispenv(void *);                               /* extern */
? putdrawenv(void *, ?, s32, ?);                    /* extern */
? resetgraph(?);                                    /* extern */
? setdefdispenv(?, ?, ?, ?, s32);                   /* extern */
? setdefdrawenv(?, ?, ?, ?, s32);                   /* extern */
? setdispmask(?, ?, ?, ?);                          /* extern */
? vsync(?);                                         /* extern */
s32 xbuild_80027ea4(s32);                           /* extern */
s32 xbuild_80027ef0(s32);                           /* extern */

void auto_large_800285b4(s32 arg0, s32 arg1) {
    s16 temp_s0;
    s16 temp_s0_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a2;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_v0;
    void *temp_a0_3;
    void *temp_v0;

    auto_leaf_8006cb88(0xF2000002);
    libapi_disableevent(*(s32 *)0x800ED268);
    var_s3 = 0;
    libapi_closeevent(*(void *)0x800ED268);
    libapi_exitcriticalsection();
    VSyncCallback(0);
    StopCallback();
    ResetCallback();
    libapi_printf(0x800115BC, arg0, arg1, saved_reg_gp->unk1814, *(s32 *)0x8009E754);
    resetgraph(0);
    setdefdrawenv(0x800F8DC0, 0, 0, 0x140, 0xF0);
    setdefdrawenv(0x800F8EC0, 0, 0xF0, 0x140, 0xF0);
    setdefdispenv(0x800F8E1C, 0, 0xF0, 0x140, 0xF0);
    setdefdispenv(0x800F8F1C, 0, 0, 0x140, 0xF0);
    var_v0 = 0 << 8;
    do {
        temp_v0 = var_v0 + 0x800F8E38;
        temp_v0->unk3 = 3;
        temp_v0->unk7 = 2;
        temp_v0->unkC = 0x140;
        temp_v0->unkE = 0xF0;
        var_s3 += 1;
        var_v0 = var_s3 << 8;
    } while (var_s3 < 2);
    (void *)0x800F8E38->unk8 = 0;
    (void *)0x800F8E38->unkA = 0;
    (void *)0x800F8E38->unk108 = 0;
    (void *)0x800F8E38->unk10A = 0xF0;
    saved_reg_gp->unk1740 = 0;
    setdispmask(1, 2, 3, 0x800F8E38);
    var_s3_2 = 0;
loop_3:
    temp_v0_2 = 1 - saved_reg_gp->unk1740;
    saved_reg_gp->unk1740 = temp_v0_2;
    temp_v0_3 = temp_v0_2 << 8;
    saved_reg_gp->unk1868 = (void *) (temp_v0_3 + 0x800F8DC0);
    (temp_v0_3 + 0x800F8E38)->unk4 = 0x20;
    ((saved_reg_gp->unk1740 << 8) + 0x800F8E38)->unk5 = 0;
    ((saved_reg_gp->unk1740 << 8) + 0x800F8E38)->unk6 = (s8) (var_s3_2 & 0x7F);
    clearotagr(saved_reg_gp->unk1868 + 0x70, 2);
    auto_func_80028410(0x800115EC, 0x10, 0x14);
    auto_func_80028410(0x80011604, 0x10, 0x1A);
    auto_func_80028410(arg0, 0x10, 0x26);
    auto_func_80028410(xbuild_80027ea4(arg1), 0x10, 0x2C);
    auto_func_80028410(xbuild_80027ef0(arg1), 0x58, 0x2C);
    auto_func_80028410(auto_leaf_80027f50(arg1), 0xA6, 0x2C);
    auto_func_80028410(0x8001161C, 0x10, 0x3C);
    auto_func_80028410(0x80011648, 0x10, 0x42);
    auto_func_80028410(0x8001167C, 0x10, 0x5E);
    var_s1 = 0;
    auto_func_80028410(xbuild_80027ea4(*(void *)0x8009E754), 0x70, 0x5E);
    auto_func_80028410(0x8001168C, 0x10, 0x64);
    var_s0 = 0 * 2;
    auto_func_80028410(xbuild_80027ea4(saved_reg_gp->unk1814), 0x70, 0x64);
    auto_func_80028410(0x8001169C, 0x10, 0x6C);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E928), 0x64, 0x6C);
    auto_func_80028410(0x800116AC, 0x10, 0x72);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E92C), 0x64, 0x72);
    auto_func_80028410(0x800116BC, 0x10, 0x78);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E930), 0x64, 0x78);
    auto_func_80028410(0x800116CC, 0x10, 0x7E);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E934), 0x64, 0x7E);
    auto_func_80028410(0x800116DC, 0x10, 0x84);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E72C), 0x64, 0x84);
    auto_func_80028410(0x800116EC, 0x10, 0x8A);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E730), 0x64, 0x8A);
    auto_func_80028410(0x800116FC, 0x10, 0x90);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E938), 0x64, 0x90);
    auto_func_80028410(0x8001170C, 0x10, 0x96);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E93C), 0x64, 0x96);
    auto_func_80028410(0x8001171C, 0x10, 0x9C);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E734), 0x64, 0x9C);
    auto_func_80028410(0x8001172C, 0x10, 0xA2);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E73C), 0x64, 0xA2);
    auto_func_80028410(0x8001173C, 0x10, 0xA8);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E958), 0x64, 0xA8);
    auto_func_80028410(0x8001174C, 0x10, 0xAE);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E76C), 0x64, 0xAE);
    auto_func_80028410(0x8001175C, 0x10, 0xB6);
    auto_func_80028410(xbuild_80027ea4(*(s32 *)0x8009E968), 0x64, 0xB6);
    auto_func_80028410(0x8001176C, 0x10, 0xC0);
    auto_func_80028410(xbuild_80027ea4((s32) *(s16 *)0x8009E8C4), 0x64, 0xC0);
    auto_func_80028410(0x80011778, 0x10, 0xC6);
    auto_func_80028410(xbuild_80027ea4((s32) *(s16 *)0x8009E8CA), 0x64, 0xC6);
    auto_func_80028410(0x80011784, 0x10, 0xCC);
    auto_func_80028410(xbuild_80027ea4((s32) *(s16 *)0x8009E8C6), 0x64, 0xCC);
    auto_func_80028410(0x80011790, 0x10, 0xD2);
    auto_func_80028410(xbuild_80027ea4((s32) *(s16 *)0x8009E826), 0x64, 0xD2);
    auto_func_80028410(0x8001179C, 0x10, 0xD8);
    auto_func_80028410(xbuild_80027ea4((s32) *(s16 *)0x8009E7B6), 0x64, 0xD8);
    do {
        temp_s0 = ((var_s0 + var_s1) * 2) + 0x66;
        auto_func_80028410(0x8009D060, 0xB4, temp_s0);
        auto_func_8002827c((var_s1 + 0x30) & 0xFF, 0xD8, temp_s0);
        temp_a0 = *(0x800F7D80 + (var_s1 * 4));
        var_s1 += 1;
        auto_func_80028410(xbuild_80027ea4(temp_a0), 0xEC, temp_s0);
        var_s0 = var_s1 * 2;
    } while (var_s1 < 0xA);
    var_s1_2 = 0;
    var_s0_2 = 0 * 2;
    do {
        temp_s0_2 = ((var_s0_2 + var_s1_2) * 2) + 0xA2;
        auto_func_80028410(0x8009D060, 0xB4, temp_s0_2);
        auto_func_8002827c((var_s1_2 + 0x30) & 0xFF, 0xD8, temp_s0_2);
        temp_a0_2 = *(0x80101010 + (var_s1_2 * 4));
        var_s1_2 += 1;
        auto_func_80028410(xbuild_80027ea4(temp_a0_2), 0xEC, temp_s0_2);
        var_s0_2 = var_s1_2 * 2;
    } while (var_s1_2 < 0xA);
    temp_a0_3 = saved_reg_gp->unk1868;
    temp_a0_3->unk78 = (s32) ((temp_a0_3->unk78 & 0xFF000000) | (temp_a0_3->unk70 & 0xFFFFFF));
    temp_a2 = (temp_a0_3 + 0x78) & 0xFFFFFF;
    temp_a0_3->unk70 = (s32) ((temp_a0_3->unk70 & 0xFF000000) | temp_a2);
    putdrawenv(temp_a0_3, 0xFFFFFF, temp_a2, 0xFF000000);
    putdispenv(saved_reg_gp->unk1868 + 0x5C);
    drawotag(saved_reg_gp->unk1868 + 0x78);
    drawsync(0);
    vsync(0);
    var_s3_2 += 1;
    goto loop_3;
}
