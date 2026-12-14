/* Unverified M2C draft; not matching C. */
? SetDrawMode(void *, ?, ?, u16, s32);              /* extern */
? auto_func_80045ed0();                             /* extern */
? auto_func_80046274(?);                            /* extern */
? auto_func_80046328(?);                            /* extern */
? auto_func_800488d8();                             /* extern */
? auto_func_80048c94();                             /* extern */
? auto_func_80069e04(?, ?, ?);                      /* extern */
? auto_leaf_80045064(?, ?, ?);                      /* extern */
? auto_leaf_800472fc(?, ?, ?);                      /* extern */
? auto_leaf_80047398(?, ?, ?);                      /* extern */
? drawsync(?);                                      /* extern */
s32 game_rand16(u16);                               /* extern */
? xbuild_80044e74(?, s32);                          /* extern */
? xbuild_80044fa8(s32);                             /* extern */
? xbuild_8004507c(?, ?);                            /* extern */
? xbuild_800458b4();                                /* extern */
? xbuild_80047310(s32, u32, s32, u32);              /* extern */
? xbuild_800473ac(s32, u32, ?, s32);                /* extern */
? xbuild_80047638(s32, ?, s32);                     /* extern */
? xbuild_80047a14(?, ?, ?, ?, s32, s32, s32);       /* extern */
? xbuild_800483f4(?, ?, ?);                         /* extern */

void auto_trap_8005b05c(s32 arg0) {
    s16 sp24;
    s32 sp30;
    s32 sp38;
    s16 *temp_v1_3;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_t0;
    s32 var_a0;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s2_5;
    s32 var_s2_7;
    s32 var_v0_2;
    u16 *temp_s0_2;
    u16 *temp_v1;
    u16 *temp_v1_2;
    u16 temp_a0_3;
    u16 var_v0;
    u32 temp_hi;
    u32 temp_s6;
    u32 temp_s7;
    u32 var_s2_6;
    u32 var_s7;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a1;
    void *temp_a2;
    void *temp_s0;
    void *var_s2_2;
    void *var_s3;

    sp30 = arg0;
    xbuild_8004507c(0, 1);
    var_s2 = 0;
    do {
        (&sp20[0])[var_s2] = game_rand16() & 0x1F;
        var_s2 += 1;
    } while (var_s2 < 8);
    sp38 = 0;
    auto_func_80046328(1);
    auto_leaf_80045064(0xC0, 0xC0, 0xC0);
    auto_func_80069e04(4, 4, 1);
    var_s7 = 0;
loop_3:
    temp_s6 = (*(void **)0x8009E78C)->unk94;
    auto_leaf_80045064(0x8C, 0x8C, 0x8C);
    xbuild_800483f4(0, 0, 0);
    auto_func_80048c94();
    drawsync(0);
    var_s2_2 = NULL;
    if (sp30 == 0) {
        var_s0 = 1;
        do {
            xbuild_80047638(var_s0 * 0x28, 0x64, *(0x8009E920 + (s32) var_s2_2) + 0x13F);
            var_s2_2 = (void *) var_s0;
            var_s0 = (s32) (var_s2_2 + 1);
        } while ((s32) var_s2_2 < 6);
        var_s2_2 = NULL;
    }
    do {
        var_s1 = 0;
        var_s3 = var_s2_2 + var_s7 + 0xD;
loop_9:
        temp_a0 = *(void **)0x8009E888;
        *(void *)0x8009E888 = (void *) (temp_a0 + 0x14);
        temp_a0->unk3 = 4;
        temp_a0->unk7 = 0x64;
        temp_a0->unk4 = 0;
        temp_a0->unk5 = 0x40;
        temp_a0->unk6 = 0;
        temp_a0->unk8 = (s16) ((var_s1 * 4) + 0x32);
        temp_a0->unkA = (s16) (((s32) var_s2_2 * 0x10) + 8);
        temp_a0->unk10 = 4;
        temp_a0->unk12 = 0xA;
        temp_a1 = ((((s32) var_s3 % 10) + 0x1E3) * 0x14) + 0x80101D90;
        temp_a0->unkC = (s8) temp_a1->unkA;
        temp_a0->unkD = (s8) temp_a1->unkC;
        temp_a0->unkE = (u16) temp_a1->unk6;
        temp_a2 = *(void *)0x8009E78C;
        temp_a0->unk0 = (s32) ((temp_a0->unk0 & 0xFF000000) | (temp_a2->unk80 & 0xFFFFFF));
        temp_a2->unk80 = (s32) ((temp_a2->unk80 & 0xFF000000) | ((s32) temp_a0 & 0xFFFFFF));
        temp_s0 = *(void *)0x8009E888;
        *(void *)0x8009E888 = (void *) (temp_s0 + 0xC);
        SetDrawMode(temp_s0, 0, 1, temp_a1->unk8, 0);
        temp_a0_2 = *(void *)0x8009E78C;
        temp_s0->unk0 = (s32) ((temp_s0->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
        temp_a0_2->unk80 = (s32) ((temp_a0_2->unk80 & 0xFF000000) | ((s32) temp_s0 & 0xFFFFFF));
        var_s1 += 1;
        var_s3 += 0xD;
        if (var_s1 < 0xF) {
            goto loop_9;
        }
        var_s2_2 += 1;
    } while ((s32) var_s2_2 < 0xE);
    auto_leaf_80047398(0, 0x80, 0);
    var_s2_3 = 0;
    var_s1_2 = 0 << 5;
    do {
        temp_s0_2 = &(&sp20[0])[var_s2_3];
        xbuild_800473ac(var_s1_2 + 0x24, temp_s6, 8, 0 - ((s32) (temp_s0_2->unk0 << 0x10) >> 0x12));
        xbuild_800473ac(0x11C - var_s1_2, temp_s6, -8, 0 - ((s32) (temp_s0_2->unk8 << 0x10) >> 0x12));
        var_s2_3 += 1;
        var_s1_2 = var_s2_3 << 5;
    } while (var_s2_3 < 4);
    var_s2_4 = 0;
    do {
        temp_s0_3 = game_rand16();
        temp_v1 = &(&sp20[0])[var_s2_4];
        temp_a0_3 = *temp_v1 + ((temp_s0_3 & 0x1F) - (game_rand16() & 0x1F));
        *temp_v1 = temp_a0_3;
        if (var_s7 & 0x40) {
            var_v0 = temp_a0_3 + 1;
        } else {
            var_v0 = (&sp20[0])[var_s2_4] - 1;
        }
        (&sp20[0])[var_s2_4] = var_v0;
        temp_v1_2 = &(&sp20[0])[var_s2_4];
        var_v0_2 = var_s2_4 * 2;
        if ((s16) *temp_v1_2 >= 0x80) {
            *temp_v1_2 = 0x7F;
            var_v0_2 = var_s2_4 * 2;
        }
        temp_v1_3 = var_v0_2 + &sp20[0];
        if (*temp_v1_3 < 0) {
            *temp_v1_3 = 0;
        }
        var_s2_4 += 1;
    } while (var_s2_4 < 8);
    sp24 = game_rand16(temp_a0_3) & 0x7F;
    xbuild_80047a14(0xAA, 0xAC, 0x29C, 1, 0, 0x48, 0);
    xbuild_80047a14(0x10C, 0xA2, 0x29D, 1, 0, 0x48, 0);
    auto_leaf_800472fc(0, 0x40, 0);
    var_s2_5 = 0;
    var_a0 = 0;
    do {
        xbuild_80047310(var_a0, 0U, var_s2_5, temp_s6);
        var_s2_5 += 0x10;
        var_a0 = var_s2_5;
    } while (var_s2_5 < 0x140);
    var_s2_6 = 0;
    if (temp_s6 != 0) {
        do {
            xbuild_80047310(0, var_s2_6, 0x140, var_s2_6);
            var_s2_6 += 0x10;
        } while (var_s2_6 < temp_s6);
    }
    auto_leaf_800472fc(0, 0x40, 0);
    temp_hi = var_s7 % temp_s6;
    temp_s7 = var_s7 / temp_s6;
    xbuild_80047310(0, temp_hi, 0x140, temp_hi);
    auto_leaf_800472fc(0, 0x48, 0);
    temp_t0 = sp38 + (game_rand16() & 0x3F);
    sp38 = temp_t0;
    temp_s0_4 = temp_t0 >> 2;
    xbuild_80047310(0xBA, (u32) temp_s0_4, 0x140, (u32) temp_s0_4);
    if (temp_s6 < (u32) temp_s0_4) {
        sp38 = 0;
    }
    auto_func_80048c94();
    drawsync(0);
    var_s2_7 = 0;
    if (sp30 == 0) {
loop_31:
        xbuild_80044fa8(*((var_s2_7 * 4) + ((*(s32 *)0x8009D204 * 0x10) + 0x8008B918)));
        xbuild_80044e74(0x14, (var_s2_7 * 0x10) + 0x14);
        var_s2_7 += 1;
        auto_func_80045ed0();
        if (var_s2_7 < 4) {
            goto loop_31;
        }
    } else {
        do {
            xbuild_80044fa8(*((var_s2_7 * 4) + ((*(void *)0x8009D204 << 5) + 0x8008B928)));
            xbuild_80044e74(0x14, (var_s2_7 * 0x10) + 0x14);
            var_s2_7 += 1;
            auto_func_80045ed0();
        } while (var_s2_7 < 8);
    }
    xbuild_80044fa8(((*(void *)0x8009D204 * 4) + 0x800A0000)->unk-2D38);
    auto_func_80046274(0x96);
    auto_func_80045ed0();
    xbuild_800458b4();
    auto_func_80048c94();
    auto_func_800488d8();
    if (temp_s7 < 0x3DU) {
block_37:
        var_s7 = temp_s7 + 1;
        goto loop_3;
    }
    if (!(*(u16 *)0x80176218 & 0x20)) {
        goto block_37;
    }
    auto_func_80046328(1);
}
