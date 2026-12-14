/* R201 reviewed C89 reconstruction candidate; not behaviorally validated or matching. */
/* Japanese 5.877, fixed-address PS1 C89 candidate helpers. Not a portable PC API. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
#define B(a) (*(volatile u8 *)(a))
#define SB(a) (*(volatile s8 *)(a))
#define H(a) (*(volatile u16 *)(a))
#define SH(a) (*(volatile s16 *)(a))
#define W(a) (*(volatile u32 *)(a))
#define I(a) (*(volatile s32 *)(a))
#define GP(o) (0x8009d054U+(o))
#define PTR(a) ((u8 *)(a))
#define MASK24 0xffffffU

extern s32 auto_func_800194bc();
extern s32 auto_func_800199d8();
extern s32 auto_func_80019ac8();
extern s32 auto_func_8001b2c4();
extern s32 auto_func_80044e9c();
extern s32 auto_func_80045ed0();
extern s32 auto_func_80046c08();
extern s32 auto_func_800488d8();
extern s32 auto_func_80048c94();
extern s32 auto_func_80055a50();
extern s32 auto_func_80055a88();
extern s32 auto_func_8005b9d8();
extern s32 auto_func_8006849c();
extern s32 auto_leaf_80045064();
extern s32 auto_leaf_8004990c();
extern s32 xbuild_80044e74();
extern s32 xbuild_80044fa8();
extern s32 xbuild_80047758();
extern s32 xbuild_80047a14();
extern s16 xbuild_80049920();
s32 auto_func_80051980(s32 arg0) {
    s32 sp20[5];
    s32 sp38;
    s32 sp40;
    s32 sp48;
    s32 sp50;
    s32 sp58;
    s32 sp60;
    s32 sp68;
    s32 sp70;
    s32 sp78;
    s32 sp80;
    s16 var_s4;
    s32 *temp_a0;
    s32 *temp_a0_2;
    s32 *temp_s0;
    s32 *var_v1;
    s32 *var_v1_2;
    s32 *var_v1_6;
    s32 *var_v1_7;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_t1;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 var_fp;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s3;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_t0_3;
    s32 var_v0;
    u8 temp_v0_2;
    u8 temp_v0_4;
    u8 temp_v0_6;
    u8 var_v0_2;
    u8 var_v0_3;
    u8 var_v0_4;
    u8 var_v1_3;
    u8 var_v1_4;
    u8 var_v1_5;
    void *var_a0;

    sp38 = arg0;
    auto_func_800194bc(0x800138A8);
    sp48 = 1;
    sp68 = 1;
    sp60 = 1;
    sp58 = 1;
    sp50 = 1;
    sp70 = 0x2C4;
    var_s2 = 0;
    sp40 = 0;
    if (sp38 != 0) {
        sp70 = 0x2C5;
    }
    if (auto_func_8001b2c4((s32 (*)[]) &sp20[0]) == 0) {
        auto_leaf_8004990c();
        var_s1 = 0;
        if (sp38 != 0) {
            var_v1 = &sp20[0];
loop_5:
            var_v0 = var_s1 < 5;
            if (*var_v1 >= 0) {
                var_s1 += 1;
                var_v1++;
                if (var_s1 >= 5) {
                    var_v0 = var_s1 < 5;
                } else {
                    goto loop_5;
                }
            }
            if (var_v0 != 0) {
                var_s2 = var_s1;
            }
            goto block_16;
        }
        var_v1_2 = &sp20[0];
loop_12:
        if (*var_v1_2 < 0) {
            var_s1 += 1;
            var_v1_2++;
            if (var_s1 < 5) {
                goto loop_12;
            }
        } else {
            var_s2 = var_s1;
        }
        if (var_s1 == 5) {
            return -2;
        }
block_16:
        sp80 = I(0x8009E738);
        I(0x8009E738) = 0;
        auto_leaf_80045064(0x60, 0x60, 0x60);
loop_17:
        sp78 = (s32) xbuild_80049920();
        auto_func_80046c08(0);
        if (I(0x800ED0D4) != 0) {
            auto_func_8005b9d8(0, 1);
        }
        var_s1_2 = 0;
        var_s3 = 0x18;
        var_fp = 0;
        var_s7 = 0x2C;
        var_s6 = 0x1C;
        var_s5 = 0x20;
        do {
            temp_s0 = &sp20[var_fp/4];
            temp_v0 = *temp_s0;
            if (temp_v0 >= 0) {
                var_s4 = SH(0x8008B6DC+var_s1_2*2);
                xbuild_80047758(0x14, var_s5, SH(0x8008B708+((temp_v0>>3)&6)), 1);
                xbuild_80044fa8(W(0x8008B6E8+((*temp_s0>>2)&12)));
                auto_func_80044e9c(W(0x8008B6F8+((*temp_s0>>4)&12)));
                xbuild_80044e74(0x7A, var_s6);
                auto_func_80045ed0();
                temp_v1 = *temp_s0 & 0xF;
                if (temp_v1 == 0xF) {
                    var_a0 = (void *)0x800138B8;
                } else {
                    B(W(0x8008B71C)+6) = (s8) (B(0x8008B710+temp_v1) + 0x30);
                    var_a0 = I(0x8008B71C);
                }
                xbuild_80044fa8(var_a0);
                xbuild_80044e74(0x7A, var_s7);
                auto_func_80045ed0();
            } else {
                var_s4 = 0x2C3;
            }
            var_t0 = 0x60;
            if (var_s1_2 == var_s2) {
                var_v0_2 = 0x80;
                if (sp40 == 0) {
                    var_v1_3 = (u8) sp78;
                    var_t0 = 0x80;
                    var_s0 = 0x30;
                    var_v0_2 = var_v1_3;
                } else {
                    var_t0 = 0x40;
                    var_v1_3 = 0x40;
                    var_s0 = 0x30;
                }
            } else {
                var_v1_3 = 0x60;
                var_v0_2 = 0x60;
                var_s0 = 0;
            }
            xbuild_80047a14(0x2A, var_s3, (s32) var_s4, 1, var_v0_2 & 0xFF, var_v1_3 & 0xFF, var_t0);
            temp_v0_2 = B(0x80013912);
            xbuild_80047a14(0x2A, var_s3, 0x2CC, 2, (s32) temp_v0_2, (s32) temp_v0_2, (s32) temp_v0_2);
            temp_v0_3 = var_s0 & 0xFF;
            xbuild_80047a14(0x2A, var_s3, 0x2CC, 2, temp_v0_3, temp_v0_3, temp_v0_3);
            var_s3 += 0x28;
            var_fp += 4;
            var_s7 += 0x28;
            var_s6 += 0x28;
            var_s1_2 += 1;
            var_s5 += 0x28;
        } while (var_s1_2 < 5);
        var_t0_2 = 0x60;
        if (sp40 != 0) {
            var_v1_4 = 0x60;
            if (sp48 == 0) {
                var_v1_4 = (u8) sp78;
                var_t0_2 = 0x80;
                var_s0_2 = 0x20;
                var_v0_3 = var_v1_4;
            } else {
                goto block_36;
            }
        } else {
            var_v1_4 = 0x60;
block_36:
            var_v0_3 = 0x60;
            var_s0_2 = 0;
        }
        xbuild_80047a14(0xDC, 0x90, sp70, 1, var_v0_3 & 0xFF, var_v1_4 & 0xFF, var_t0_2);
        temp_v0_4 = B(0x80013912);
        xbuild_80047a14(0xDC, 0x90, 0x2CC, 2, (s32) temp_v0_4, (s32) temp_v0_4, (s32) temp_v0_4);
        temp_v0_5 = var_s0_2 & 0xFF;
        xbuild_80047a14(0xDC, 0x90, 0x2CC, 2, temp_v0_5, temp_v0_5, temp_v0_5);
        if ((sp40 != 0) && (var_t0_3 = 0x80, (sp48 != 0))) {
            var_v1_5 = (u8) sp78;
            var_v0_4 = var_v1_5;
        } else {
            var_t0_3 = 0x60;
            var_v1_5 = 0x60;
            var_v0_4 = 0x60;
        }
        xbuild_80047a14(0xDC, 0xB8, 0x2C6, 1, var_v0_4 & 0xFF, var_v1_5 & 0xFF, var_t0_3);
        temp_v0_6 = B(0x80013912);
        xbuild_80047a14(0xDC, 0xB8, 0x2CC, 2, (s32) temp_v0_6, (s32) temp_v0_6, (s32) temp_v0_6);
        temp_v0_7 = var_s0_2 & 0xFF;
        xbuild_80047a14(0xDC, 0xB8, 0x2CC, 2, temp_v0_7, temp_v0_7, temp_v0_7);
        auto_func_80048c94();
        auto_func_800488d8();
        auto_func_80055a50();
        temp_s0_2 = auto_func_800199d8(0, 0);
        auto_func_80055a88();
        if (temp_s0_2 == 0) {
            if (!(I(0x800ED114) & 0x3F)) {
                auto_func_800194bc(0x800138C4);
                auto_func_80055a50();
                auto_func_80019ac8(0, 0, 0);
                auto_func_80055a88();
                if (I(0x800874C4) == 0) {
                    auto_func_800194bc(0x800138CC);
                    goto block_45;
                }
                if (I(0x800874D0) != 0) {
                    auto_func_800194bc(0x800138E0);
                    I(0x8009E738) = sp80;
                    return -4;
                }
                goto block_48;
            }
block_48:
            if (H(0x80176218) & 0x1000) {
                if (sp50 == 0) {
                    sp50 = 1;
                    temp_s0_3 = var_s2;
                    if (sp40 != 0) {
                        sp48 = sp48 == 0;
                        auto_func_8006849c(4, 0xE0);
                    } else {
                        var_s2 -= 1;
                        if (var_s2 < 0) {
                            var_s2 = 4;
                        }
                    }
                    if (sp38 == 0) {
                        temp_a0 = &(&sp20[0])[var_s2];
                        if (*temp_a0 < 0) {
                            var_v1_6 = temp_a0;
                            var_s2_2 = var_s2 - 1;
                            do {
                                var_v1_6--;
                                if (var_s2_2 < 0) {
                                    var_v1_6 = &sp20[4];
                                    var_s2_2 = 4;
                                }
                                var_s2_2 -= 1;
                            } while (*var_v1_6 < 0);
                            var_s2 = var_s2_2 + 1;
                        }
                    }
                    if (temp_s0_3 != var_s2) {
                        auto_func_8006849c(4, 0xE0);
                    }
                }
            } else {
                sp50 = 0;
            }
            if (H(0x80176218) & 0x4000) {
                if (sp58 == 0) {
                    sp58 = 1;
                    temp_s0_4 = var_s2;
                    if (sp40 != 0) {
                        sp48 = sp48 == 0;
                        auto_func_8006849c(4, 0xE0);
                    } else {
                        var_s2 += 1;
                        if (var_s2 == 5) {
                            var_s2 = 0;
                        }
                        if (sp38 == 0) {
                            temp_a0_2 = &(&sp20[0])[var_s2];
                            if (*temp_a0_2 < 0) {
                                var_v1_7 = temp_a0_2;
                                var_s2_3 = var_s2 + 1;
                                do {
                                    var_v1_7++;
                                    if (var_s2_3 == 5) {
                                        var_v1_7 = &sp20[0];
                                        var_s2_3 = 0;
                                    }
                                    var_s2_3 += 1;
                                } while (*var_v1_7 < 0);
                                var_s2 = var_s2_3 - 1;
                            }
                        }
                    }
                    if (temp_s0_4 != var_s2) {
                        auto_func_8006849c(4, 0xE0);
                    }
                }
            } else {
                sp58 = 0;
            }
            if (H(0x80176218) & 0xA000) {
                if (sp60 == 0) {
                    auto_func_8006849c(4, 0xE0);
                    sp60 = 1;
                    temp_t1 = sp40 == 0;
                    sp40 = temp_t1;
                    if (temp_t1 != 0) {
                        sp48 = 1;
                    }
                }
            } else {
                sp60 = 0;
            }
            if (H(0x80176218) & 0x20) {
                if (sp68 == 0) {
                    sp68 = 1;
                    auto_func_8006849c(0x10, 0xE0);
                    if (sp40 != 0) {
                        I(0x8009E738) = sp80;
                        if (sp48 == 0) {
                            auto_func_800194bc(0x800138F4);
                            return var_s2;
                        }
                        auto_func_800194bc(0x80013904);
                        return -1;
                    }
                    sp40 = 1;
                    sp48 = 1;
                    goto loop_17;
                }
                goto loop_17;
            }
            sp68 = 0;
            goto loop_17;
        }
block_45:
        I(0x8009E738) = sp80;
        return -3;
    }
    return -2;
}
