/* Unverified M2C draft; not matching C. */
s32 auto_func_800445e8(s32, s32);                   /* extern */
? auto_func_80069e04(s16, ?, ?);                    /* extern */
s32 game_rand16(u16);                               /* extern */
? split_8003779c(s16, s16, ?, s32);                 /* extern */
s32 xbuild_8004446c(?, ?, s32);                     /* extern */
s16 xbuild_8009d5b4(s32, s32);                      /* extern */

void split_80037f80(void *arg0, s16 arg1, s32 arg2) {
    s16 temp_s4;
    s16 temp_v0_3;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s2;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    u16 temp_a0;
    u8 temp_v1_4;
    u8 temp_v1_6;
    u8 var_s0;
    u8 var_s0_2;
    void *temp_v1_3;
    void *temp_v1_5;
    void *temp_v1_7;
    void *var_a1;

    var_s2 = arg2;
    if (*(s16 *)0x800EE318 > 0) {
        temp_v0 = auto_func_800445e8(*(s16 *)0x800EE2E4 - arg0->unk14, *(s16 *)0x800EE2E6 - arg0->unk16);
        var_v0 = temp_v0 < 0x831;
        if (temp_v0 >= 0x401) {
            var_s2 = (s32) (arg2 << 0x10) >> 0x11;
            var_v0 = temp_v0 < 0x831;
        }
        var_v0_2 = temp_v0 < 0xC01;
        if (var_v0 == 0) {
            var_s2 = (s32) (var_s2 << 0x10) >> 0x11;
            var_v0_2 = temp_v0 < 0xC01;
        }
        var_v0_3 = temp_v0 < 0x1001;
        if (var_v0_2 == 0) {
            var_s2 = (s32) (var_s2 << 0x10) >> 0x11;
            var_v0_3 = temp_v0 < 0x1001;
        }
        if (var_v0_3 == 0) {
            var_s2 = (s32) (var_s2 << 0x10) >> 0x11;
        }
        temp_a0 = arg0->unk1E;
        temp_v1 = ((((s8) arg0->unk77 + xbuild_8009d5b4(*(void *)0x800EE2E4 - arg0->unk14, *(void *)0x800EE2E6 - arg0->unk16)) & 0xFFF) - temp_a0) & 0xFFF;
        var_s4 = temp_v1;
        if (temp_v1 >= 0x801) {
            var_s4 = 0x1000 - temp_v1;
        }
        var_v0_4 = (s32) (((((s32) (var_s4 << 0x10) >> 0x11) * 4) + 0x80090000)->unk-6E4 * temp_v0) >> 0x10;
        if (var_v0_4 < 0) {
            var_v0_4 = 0 - var_v0_4;
        }
        if (*(s16 *)0x800EE2EC >= var_v0_4) {
            temp_s4 = ((var_s4 + temp_a0) - (*(u16 *)0x800EE2EE - 0x800)) & 0xFFF;
            temp_v1_2 = *(s32 *)0x80156DE0;
            if (((0x02000000 / (s32) (temp_v0 + 0x300)) < ((game_rand16(temp_a0) & 0x3FFF) + temp_v1_2)) || (temp_s0 = (*(s16 *)0x800EE320 << 7) + temp_v1_2, (((game_rand16() & 0xFFF) < temp_s0) != 0)) || ((*(s16 *)0x8009E764 == 0) && ((game_rand16() & 0xFFF) < 0x1F4)) || (temp_s0_2 = ((0x1F4 - (void *)0x800EE2D0->unk48) - (*(void *)0x8009E764 << 7)) - (void *)0x800EE2D0->unk4A, (((game_rand16() & 0x7FF) < temp_s0_2) != 0))) {
                if (arg0->unk4 & 0x1000) {
                    auto_func_80069e04(*(s16 *)0x8009E8CE, 9, 0);
                }
            } else {
                temp_v1_3 = ((void *)0x800EE2D0->unk12 * 0x68) + 0x801575A0;
                var_s0 = temp_v1_3->unk38;
                if (temp_v1_3->unk2F != 0) {
                    temp_v1_4 = temp_v1_3->unk2E;
                    if ((s32) var_s0 < (s32) temp_v1_4) {
                        var_s0 = temp_v1_4;
                    }
                }
                if (arg0 != NULL) {
                    temp_v0_2 = auto_func_800445e8(arg0->unk14 - (void *)0x800EE2D0->unk14, arg0->unk16 - (void *)0x800EE2D0->unk16);
                    if (temp_v0_2 >= 0x801) {
                        var_s0 = (u8) ((s32) var_s0 >> 1);
                    }
                    var_v0_5 = (s32) var_s0 < 0xFA1;
                    if (temp_v0_2 >= 0xBB9) {
                        var_s0 = (u8) ((s32) var_s0 >> 1);
                        var_v0_5 = (s32) var_s0 < 0xFA1;
                    }
                    if (var_v0_5 == 0) {
                        var_s0 = (u8) ((s32) var_s0 >> 1);
                    }
                }
                temp_s0_3 = var_s0 + (*(void *)0x8009E764 * 4);
                if (temp_s0_3 >= (game_rand16() & 0x3F)) {
                    temp_v1_5 = (arg0->unk12 * 0x68) + 0x801575A0;
                    var_s0_2 = temp_v1_5->unk38;
                    if (temp_v1_5->unk2F != 0) {
                        temp_v1_6 = temp_v1_5->unk2E;
                        if ((s32) var_s0_2 < (s32) temp_v1_6) {
                            var_s0_2 = temp_v1_6;
                        }
                    }
                    var_v0_6 = (s32) var_s0_2 < 0x14;
                    if (*(s32 *)0x80156D9C != 0) {
                        var_v0_6 = (var_s0_2 + 0xA) < 0x14;
                    }
                    if ((var_v0_6 != 0) || (var_v0_7 = temp_v0 < 0x200, (xbuild_8004446c(0xC00, 0x400, (temp_s4 << 0x10) == 0) != 0))) {
                        var_s2 = (u16) *(void *)0x8009E764 + (var_s2 + 2);
                        var_v0_7 = temp_v0 < 0x200;
                    }
                    if (var_v0_7 != 0) {
                        var_s2 += (s32) (var_s2 << 0x10) >> 0x11;
                    }
                    if (temp_s4 < 0x200) {
                        *(s32 *)0x80156EB4 = 0x28;
                        *(s32 *)0x80156EAC = 0x28;
                    }
                    if (temp_s4 < 0x556) {
                        *(void *)0x80156EB4 = 0x28;
                        var_a1 = arg0;
                    } else if (temp_s4 < 0xAAC) {
                        *(s32 *)0x80156EB0 = 0x28;
                        var_a1 = arg0;
                    } else {
                        if (temp_s4 >= 0xE00) {
                            *(void *)0x80156EB4 = 0x28;
                        }
                        *(void *)0x80156EAC = 0x28;
                        var_a1 = arg0;
                    }
                    temp_v1_7 = var_a1->unk24;
                    if ((temp_v1_7 != NULL) && (temp_v1_7->unk4 != 0)) {
                        var_a1 = temp_v1_7;
                    }
                    temp_v0_3 = xbuild_8009d5b4((void *)0x800EE2D0->unk14 - var_a1->unk14, (void *)0x800EE2D0->unk16 - var_a1->unk16);
                    temp_lo = (s16) ((arg1 * 0x2C) + 0x80090000)->unk-695E / (s32) *(s32 *)0x80156E94;
                    *(void *)0x80156EE0 = (s32) (*(s32 *)0x80156EE0 + ((s32) (((temp_v0_3 * 4) + 0x80090000)->unk-6E4 * temp_lo) >> 0x10));
                    temp_lo_2 = ((((0x400 - temp_v0_3) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * temp_lo;
                    *(void *)0x80156EE4 = (s32) (*(s32 *)0x80156EE4 + (temp_lo_2 >> 0x10));
                    split_8003779c((s16) var_s2, arg1, 0, temp_lo_2);
                }
            }
        }
    }
}
