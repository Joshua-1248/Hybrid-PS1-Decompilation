/* Unverified M2C draft; not matching C. */
? LoadImage(s16 *, void *, s16);                    /* extern */
? SetDrawMode(void *, ?, ?, u16, s32);              /* extern */
s32 auto_func_800199d8(?, ?);                       /* extern */
? auto_func_80019ac8(?, ?, ?);                      /* extern */
s32 auto_func_8001a0bc(?, ?, void *);               /* extern */
? auto_func_80044acc(?, ?, ?, ?, s32, s32, s32, s32); /* extern */
? auto_func_80045ed0();                             /* extern */
? auto_func_80046274(?);                            /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_80048b30(?);                            /* extern */
? auto_func_80048c94(void *, ?, s32, ?);            /* extern */
s32 auto_func_80049984(s32);                        /* extern */
? auto_func_800524e8(s32, ?);                       /* extern */
? auto_func_80055a50();                             /* extern */
? auto_func_80055a88();                             /* extern */
? auto_func_8005b9d8(?, ?);                         /* extern */
? auto_func_8006849c(?, ?);                         /* extern */
? auto_leaf_80045064(?, ?, ?);                      /* extern */
? auto_unusual_80045fc0(s32 *, ?);                  /* extern */
? drawsync(?);                                      /* extern */
? libapi_printf(?, s32, s32);                       /* extern */
s32 xbuild_8001b448(?, ?, ? *, s32 *);              /* extern */
? xbuild_80044e74(s32, ?);                          /* extern */
? xbuild_80044ec8(? *);                             /* extern */
? xbuild_80044fa8(s32);                             /* extern */
? xbuild_8004507c(s32, ?);                          /* extern */
? xbuild_800458b4();                                /* extern */
? xbuild_80048bf8();                                /* extern */
? xbuild_80048c24();                                /* extern */
? xbuild_80049028();                                /* extern */
? xbuild_80049080();                                /* extern */

void auto_large_80053630(void) {
    ? sp20;
    s16 sp1020;
    s16 sp1022;
    s16 sp1024;
    s16 sp1026;
    ? sp1028;
    ? sp1050;
    s32 sp1078;
    s32 sp107C;
    s32 sp1080;
    s32 sp1088;
    s32 sp1090;
    s32 sp1098;
    s32 sp10A0;
    s32 sp10A8;
    s32 sp10B0;
    s32 sp10B8;
    s32 sp10C0;
    s32 sp10C8;
    s32 sp10D0;
    ? *sp10D8;
    ? *var_a1_4;
    ? *var_a1_5;
    s16 temp_a2_6;
    s32 temp_a2_5;
    s32 temp_s0;
    s32 temp_s0_4;
    s32 temp_t1_2;
    s32 temp_t5;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a1_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    s32 var_v1;
    u16 *var_v1_2;
    u16 temp_t1;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1_3;
    u16 temp_v1_4;
    u16 var_a1;
    u16 var_a1_3;
    u32 temp_v1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_a0_6;
    void *temp_a1;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a3;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_v1_2;

    sp10B0 = 1;
    sp10A8 = 1;
    sp10A0 = 1;
    sp1090 = 0;
    sp1088 = 0;
    sp1098 = 1;
    *(s32 *)0x8009E738 = 0;
    xbuild_8004507c(*(s32 *)0x8008B110, 0x12);
loop_1:
    auto_func_80055a50();
    auto_func_80019ac8(0, 0, 1);
    var_a0 = -2;
    if ((*(s32 *)0x800874C4 == 0) || (var_a0 = -1, (*(s32 *)0x800874D0 != 0)) || (var_a0 = -3, (*(s32 *)0x800874C8 != 0))) {
        auto_func_800524e8(var_a0, 0);
    }
    if ((*(void *)0x800874C4 == 0) || (*(void *)0x800874D0 != 0) || (*(void *)0x800874C8 != 0)) {
        auto_func_80055a88();
        return;
    }
loop_11:
    auto_func_80055a50();
    sp1080 = xbuild_8001b448(0, 0, &sp20, &sp1078);
    auto_func_80055a88();
    libapi_printf(0x80013B10, sp1080, sp1078);
    if (sp1078 >= 0x10) {
        sp1078 = 0xF;
    }
    sp10B8 = (sp1080 + 0xF) - sp1078;
    sp10C8 = 0xF - sp1078;
    if (sp10B8 >= 0x10) {
        sp10B8 = 0xF;
    }
    sp10D0 = 0;
    temp_v1 = 0x140 - (sp10B8 * 0x11);
    sp10C0 = (s32) (temp_v1 + (temp_v1 >> 0x1F)) >> 1;
    var_s5 = sp1080 - 1;
    sp10D8 = &sp20;
loop_16:
    auto_func_80055a50();
    temp_s0 = auto_func_800199d8(0, 0);
    auto_func_80055a88();
    var_a0_2 = -2;
    if (temp_s0 == 0) {
        if (sp10D0 >= 0x40) {
            auto_func_80019ac8(0, 0, 0);
            sp10D0 = 0;
            if (*(void *)0x800874C4 != 0) {
                var_a0_2 = -1;
                if ((*(void *)0x800874D0 != 0) || (var_a0_2 = -3, (*(void *)0x800874C8 != 0)) || (*(s32 *)0x800874D4 == 0)) {
                    goto block_22;
                }
                goto block_23;
            }
            var_a0_2 = -2;
            goto block_22;
        }
block_23:
        *(void *)0x8009E738 = 0;
        temp_t5 = sp1088 + 1;
        sp1088 = temp_t5;
        if (temp_t5 >= 3) {
            sp1088 = 0;
            sp1090 = sp1090 == 0;
        }
        auto_func_80046c08(0);
        if (*(s32 *)0x800ED0D4 != 0) {
            auto_func_8005b9d8(0, 1);
        }
        auto_leaf_80045064(0xC4, 0xC4, 0xC4);
        xbuild_80044fa8(*(0x8008C058 + (*(s32 *)0x8009D204 * 0x14)));
        auto_func_80046274(0x1E);
        auto_func_80045ed0();
        xbuild_80044fa8(((*(void *)0x8009D204 * 0x14) + 0x8008C058)->unk4);
        xbuild_80044e74(0x18, 0x4C);
        auto_func_80045ed0();
        xbuild_80044fa8(*((sp10C8 * 4) + ((*(void *)0x8009D204 << 6) + 0x8008BFDC)));
        auto_unusual_80045fc0(&sp107C, 0);
        xbuild_80044e74(0x128 - sp107C, 0x4C);
        auto_func_80045ed0();
        if (var_s5 >= 0) {
            xbuild_80044fa8((((sp10D8 + (var_s5 << 8))->unkFC * 4) + ((*(void *)0x8009D204 * 0x3C) + 0x8008C01C))->unk-4);
            auto_unusual_80045fc0(&sp107C, 0);
            xbuild_80044e74(0x128 - sp107C, 0x6F);
            auto_func_80045ed0();
            auto_leaf_80045064(0x80, 0x80, 0x80);
            xbuild_80044fa8(((*(void *)0x8009D204 * 0x14) + 0x8008C058)->unk8);
            auto_func_80046274(0xB6);
            auto_func_80045ed0();
        }
        xbuild_80044fa8(((*(void *)0x8009D204 * 0x14) + 0x8008C058)->unkC);
        auto_func_80046274(0xC8);
        auto_func_80045ed0();
        if ((var_s5 >= 0) && (sp1090 != 0)) {
            var_s1 = 0;
            var_a1 = 0x5C;
            temp_t1 = sp10C0 + (var_s5 * 0x11);
            do {
                temp_a2 = *(void **)0x8009E888;
                var_s1 += 1;
                *(void *)0x8009E888 = (void *) (temp_a2 + 0x10);
                temp_a2->unk3 = 3;
                temp_a2->unk7 = 0x40;
                temp_a2->unk4 = 0xFF;
                temp_a2->unk5 = 0xFF;
                temp_a2->unk6 = 0xFF;
                temp_a0 = *(void **)0x8009E78C;
                temp_a2->unk8 = temp_t1;
                temp_a2->unkC = (u16) (temp_t1 + 0x11);
                temp_a2->unkE = var_a1;
                temp_a2->unkA = var_a1;
                temp_a2->unk0 = (s32) ((temp_a2->unk0 & 0xFF000000) | (temp_a0->unk80 & 0xFFFFFF));
                temp_a0->unk80 = (s32) ((temp_a0->unk80 & 0xFF000000) | ((s32) temp_a2 & 0xFFFFFF));
                var_a1 += 0x11;
            } while (var_s1 < 2);
            var_s1_2 = 0;
            var_v1 = var_s5;
            do {
                temp_a2_2 = *(void *)0x8009E888;
                var_s1_2 += 1;
                *(void *)0x8009E888 = (void *) (temp_a2_2 + 0x10);
                temp_a2_2->unk3 = 3;
                temp_a2_2->unk7 = 0x40;
                temp_a2_2->unk4 = 0xFF;
                temp_a2_2->unk5 = 0xFF;
                temp_a2_2->unk6 = 0xFF;
                temp_a1 = *(void *)0x8009E78C;
                temp_a2_2->unkA = 0x5CU;
                temp_a2_2->unkE = 0x6DU;
                temp_v0 = sp10C0 + (var_v1 * 0x11);
                temp_a2_2->unkC = temp_v0;
                temp_a2_2->unk8 = temp_v0;
                temp_a2_2->unk0 = (s32) ((temp_a2_2->unk0 & 0xFF000000) | (temp_a1->unk80 & 0xFFFFFF));
                temp_a1->unk80 = (s32) ((temp_a1->unk80 & 0xFF000000) | ((s32) temp_a2_2 & 0xFFFFFF));
                var_v1 = var_s5 + var_s1_2;
            } while (var_s1_2 < 2);
        }
        temp_t1_2 = sp10B8 + 1;
        var_s1_3 = 0;
        if (temp_t1_2 > 0) {
            var_a1_2 = sp10C0;
            do {
                temp_a2_3 = *(void *)0x8009E888;
                var_s1_3 += 1;
                *(void *)0x8009E888 = (void *) (temp_a2_3 + 0x10);
                temp_a2_3->unk3 = 3;
                temp_a2_3->unk7 = 0x40;
                temp_a2_3->unk4 = 0x40;
                temp_a2_3->unk5 = 0x40;
                temp_a2_3->unk6 = 0x40;
                temp_a2_3->unkC = (u16) var_a1_2;
                temp_a2_3->unk8 = (u16) var_a1_2;
                temp_a2_3->unkA = 0x5CU;
                temp_a2_3->unkE = 0x6DU;
                temp_a0_2 = *(void *)0x8009E78C;
                temp_a2_3->unk0 = (s32) ((temp_a2_3->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
                temp_a0_2->unk80 = (s32) ((temp_a0_2->unk80 & 0xFF000000) | ((s32) temp_a2_3 & 0xFFFFFF));
                var_a1_2 += 0x11;
            } while (var_s1_3 < temp_t1_2);
        }
        var_s1_4 = 0;
        var_a1_3 = 0x5C;
        do {
            temp_a2_4 = *(void *)0x8009E888;
            var_s1_4 += 1;
            *(void *)0x8009E888 = (void *) (temp_a2_4 + 0x10);
            temp_a2_4->unk3 = 3;
            temp_a2_4->unk7 = 0x40;
            temp_a2_4->unk4 = 0x40;
            temp_a2_4->unk5 = 0x40;
            temp_a2_4->unk6 = 0x40;
            temp_a0_3 = *(void *)0x8009E78C;
            temp_a2_4->unkC = (u16) (sp10C0 + (sp10B8 * 0x11));
            temp_a2_4->unkE = var_a1_3;
            temp_a2_4->unkA = var_a1_3;
            temp_a2_4->unk8 = (u16) sp10C0;
            temp_a2_4->unk0 = (s32) ((temp_a2_4->unk0 & 0xFF000000) | (temp_a0_3->unk80 & 0xFFFFFF));
            temp_a0_3->unk80 = (s32) ((temp_a0_3->unk80 & 0xFF000000) | ((s32) temp_a2_4 & 0xFFFFFF));
            var_a1_3 += 0x11;
        } while (var_s1_4 < 2);
        temp_v1_2 = *(void *)0x8009E888;
        *(void *)0x8009E888 = (void *) (temp_v1_2 + 0x18);
        temp_v1_2->unk3 = 5;
        temp_v1_2->unk7 = 0x28;
        temp_v1_2->unk4 = 0x20;
        temp_v1_2->unk5 = 0x20;
        temp_v1_2->unk6 = 0x20;
        temp_v1_2->unkA = 0x5CU;
        temp_v1_2->unk8 = (u16) sp10C0;
        temp_v1_2->unkE = 0x5CU;
        temp_v0_2 = sp10C0 + (sp10B8 * 0x11);
        temp_v1_2->unkC = temp_v0_2;
        temp_v1_2->unk12 = 0x6D;
        temp_v1_2->unk16 = 0x6D;
        temp_a0_4 = *(void *)0x8009E78C;
        temp_v1_2->unk14 = temp_v0_2;
        temp_v1_2->unk10 = (u16) sp10C0;
        temp_a2_5 = (temp_v1_2->unk0 & 0xFF000000) | (temp_a0_4->unk80 & 0xFFFFFF);
        temp_v1_2->unk0 = temp_a2_5;
        temp_a0_4->unk80 = (s32) ((temp_a0_4->unk80 & 0xFF000000) | ((s32) temp_v1_2 & 0xFFFFFF));
        auto_func_80048c94(temp_a0_4, 0xFF000000, temp_a2_5, 0xFFFFFF);
        var_s1_5 = 0;
        if (sp1080 > 0) {
            var_s4 = 1;
            do {
                sp1024 = 4;
                sp1026 = 0x10;
                temp_v1_3 = (void *)0x8010559C->unk0;
                temp_s0_2 = sp10D8 + (var_s1_5 << 8);
                temp_a2_6 = ((u16) (void *)0x8010559C->unk2 >> 2) + ((temp_v1_3 & 0xF) << 6);
                sp1020 = temp_a2_6;
                sp1022 = (void *)0x8010559C->unk4 + ((temp_v1_3 & 0x10) * 0x10);
                LoadImage(&sp1020, temp_s0_2, temp_a2_6);
                drawsync(0);
                sp1024 = 0x10;
                temp_v1_4 = (void *)0x8010559C->unk-2;
                sp1026 = 1;
                sp1020 = (temp_v1_4 & 0x3F) * 0x10;
                sp1022 = (temp_v1_4 >> 6) & 0x1FF;
                LoadImage(&sp1020, temp_s0_2 + 0x80);
                drawsync(0);
                temp_a0_5 = *(void *)0x8009E888;
                *(void *)0x8009E888 = (void *) (temp_a0_5 + 0x14);
                temp_a0_5->unk3 = 4;
                temp_a0_5->unk7 = 0x65;
                temp_a0_5->unk10 = 0x10U;
                temp_a0_5->unk12 = 0x10;
                temp_a0_5->unk8 = (u16) (sp10C0 + var_s4);
                temp_a0_5->unkA = 0x5DU;
                temp_a0_5->unkC = (s8) (void *)0x8010559C->unk2;
                var_s1_5 += 1;
                temp_a0_5->unkD = (s8) (void *)0x8010559C->unk4;
                temp_a0_5->unkE = (u16) (void *)0x8010559C->unk-2;
                temp_a3 = *(void *)0x8009E78C;
                temp_a0_5->unk0 = (s32) ((temp_a0_5->unk0 & 0xFF000000) | (temp_a3->unk80 & 0xFFFFFF));
                temp_a3->unk80 = (s32) ((temp_a3->unk80 & 0xFF000000) | ((s32) temp_a0_5 & 0xFFFFFF));
                temp_s0_3 = *(void *)0x8009E888;
                *(void *)0x8009E888 = (void *) (temp_s0_3 + 0xC);
                SetDrawMode(temp_s0_3, 0, 1, (void *)0x8010559C->unk0, 0);
                temp_a0_6 = *(void *)0x8009E78C;
                temp_s0_3->unk0 = (s32) ((temp_s0_3->unk0 & 0xFF000000) | (temp_a0_6->unk80 & 0xFFFFFF));
                temp_a0_6->unk80 = (s32) ((temp_a0_6->unk80 & 0xFF000000) | ((s32) temp_s0_3 & 0xFFFFFF));
                auto_func_80048c94(temp_a0_6);
                var_s4 += 0x11;
            } while (var_s1_5 < sp1080);
        }
        auto_func_80044acc(0x1E, 0x80, 0x104, 0x28, 0x18, 0x18, 0x18, 0x80);
        auto_func_80048c94();
        if (var_s5 >= 0) {
            var_a0_3 = 0;
            var_a1_4 = sp10D8;
            var_v1_2 = sp10D8 + (var_s5 << 8) + 0xA0;
loop_45:
            var_a1_4->unk1008 = (u16) *var_v1_2;
            var_a0_3 += 1;
            if (*var_v1_2 != 0) {
                var_v1_2 += 2;
                var_a1_4 += 2;
                if (var_a0_3 < 0x10) {
                    goto loop_45;
                }
            }
            var_a0_4 = 0;
            var_a1_5 = sp10D8;
loop_48:
            var_a1_5->unk1030 = (u16) *var_v1_2;
            var_v1_2 += 2;
            if (*var_v1_2 != 0) {
                var_a0_4 += 1;
                var_a1_5 += 2;
                if (var_a0_4 < 0x10) {
                    goto loop_48;
                }
            }
            *(void *)0x8009E738 = 1;
            auto_leaf_80045064(0xC4, 0xC4, 0xC4);
            xbuild_80044e74(0x20, 0x82);
            xbuild_80044ec8(&sp1028);
            auto_func_80045ed0();
            xbuild_80044e74(0x20, 0x93);
            xbuild_80044ec8(&sp1050);
            auto_func_80045ed0();
            xbuild_800458b4();
            auto_func_80048c94();
            drawsync(0);
        }
        *(void *)0x8009E738 = 0;
        auto_func_80048b30(4);
        if ((var_s5 >= 0) && (*(u16 *)0x80176218 & 0x20)) {
            if (sp10A8 == 0) {
                xbuild_80049028();
                xbuild_80048bf8();
                sp10A8 = 1;
                temp_s0_4 = auto_func_80049984(((*(void *)0x8009D204 * 0x14) + 0x8008C058)->unk10);
                xbuild_80048c24();
                xbuild_80049080();
                if (temp_s0_4 != 0) {
                    temp_v0_3 = auto_func_8001a0bc(0, 0, sp10D8 + (var_s5 << 8) + 0xE4);
                    if (temp_v0_3 != 0) {
                        auto_func_800524e8(temp_v0_3, 7);
                        goto loop_1;
                    }
                    libapi_printf(0x80013B2C);
                    goto loop_11;
                }
            }
            goto block_58;
        }
        sp10A8 = 0;
block_58:
        if (*(void *)0x80176218 & 0x40) {
            if (sp10B0 != 0) {
                goto block_62;
            }
            return;
        }
        sp10B0 = 0;
block_62:
        if (*(void *)0x80176218 & 0x8000) {
            if (sp1098 == 0) {
                var_s5 -= 1;
                sp1098 = 1;
                if (var_s5 < 0) {
                    var_s5 = sp1080 - 1;
                }
                if (sp1080 >= 2) {
                    auto_func_8006849c(4, 0xE0);
                }
            }
        } else {
            sp1098 = 0;
        }
        if (*(void *)0x80176218 & 0x2000) {
            if (sp10A0 == 0) {
                sp10A0 = 1;
                var_s5 += 1;
                var_v0 = sp1080 < 2;
                if (var_s5 >= sp1080) {
                    var_s5 = 0;
                    var_v0 = sp1080 < 2;
                }
                if (var_v0 == 0) {
                    auto_func_8006849c(4, 0xE0);
                }
            }
        } else {
            sp10A0 = 0;
        }
        sp10D0 += 1;
        goto loop_16;
    }
block_22:
    auto_func_800524e8(var_a0_2, 0);
}
