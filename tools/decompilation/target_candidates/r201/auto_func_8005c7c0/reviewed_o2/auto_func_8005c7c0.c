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

extern s32 auto_func_8001d658();
extern s32 auto_func_80046328();
extern s32 auto_func_80046c08();
extern s32 auto_func_800488d8();
extern s32 auto_func_80048c94();
extern s32 auto_func_8005b754();
extern s32 auto_func_8005b9d8();
extern s32 auto_func_8006849c();
extern s32 auto_leaf_8004990c();
extern s32 func_80046bcc();
extern s32 func_8006A1B0();
extern s32 muf_loader();
extern s32 split_80047238();
extern s32 vsync();
extern s32 xbuild_8001d204();
extern s32 xbuild_8001d5c0();
extern s32 xbuild_80047758();
extern s32 xbuild_80049920();
s32 auto_func_8005c7c0(u16 *arg0) {
    u16 sp10[32];
    u16 *sp50;
    s32 sp58;
    u32 sp60;
    s32 sp68;
    s32 sp70;
    s32 sp78;
    s32 sp80;
    s32 sp88;
    s32 sp90;
    s32 sp98;
    s32 spA0;
    u16 *spB8;
    s16 temp_v0_7;
    s16 temp_v0_8;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 temp_s6;
    s32 temp_s6_2;
    s32 temp_t0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_6;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s0_7;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s7;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    u16 *var_a0;
    u16 *var_a0_4;
    u16 *var_s0_6;
    u16 *var_v1;
    u16 *var_v1_2;
    u16 *var_v1_3;
    u16 temp_v0;
    u16 temp_v0_9;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v1;

    sp50 = arg0;
loop_1:
    if (split_80047238(0x80015290) < 0) {
        auto_func_8005b754(1, 0x800152A0);
        muf_loader();
        goto loop_1;
    }
loop_3:
    if ((func_80046bcc(0x800152B0) << 0x10) != 0) {
        auto_func_8005b754(1, 0x800152C4);
        goto loop_3;
    }
    xbuild_8001d204(0);
    auto_func_8001d658(4);
    auto_func_80046328(1);
    auto_func_80046c08(1);
    var_s0 = 0;
    auto_leaf_8004990c();
    sp58 = 0x20;
    do {
        vsync(0);
        var_s0 += 1;
        var_a0 = sp10;
    } while (var_s0 < 0xF);
    spA0 = 1;
    sp98 = 1;
    sp90 = 1;
    var_s0_2 = 0;
    sp88 = 1;
    var_v1 = sp50;
    sp80 = 1;
    sp60 = W(0x800ED114);
    sp78 = 1;
    do {
        temp_v0 = *var_v1;
        var_v1++;
        var_s0_2 += 1;
        *var_a0 = temp_v0;
        var_a0++;
    } while (var_s0_2 < 0x20);
    var_s0_3 = 0;
    var_v1_2 = sp10;
loop_10:
    var_v0 = var_s0_3 < 0x14;
    if ((s16) *var_v1_2 >= 0) {
        var_s0_3 += 1;
        var_v1_2++;
        if (var_s0_3 >= 0x20) {
            var_v0 = var_s0_3 < 0x14;
        } else {
            goto loop_10;
        }
    }
    sp70 = var_s0_3;
    if (var_v0 == 0) {
        sp70 = 0x13;
    }
    var_s7 = 0;
    if (sp70 == 0x13) {
        var_s7 = 3;
        sp68 = 4;
    } else {
        sp68 = 0;
    }
    spB8 = sp10;
loop_19:
    if ((u32) W(0x800ED114) < sp60) {
        sp60 = W(0x800ED114);
    }
    if (((W(0x800ED114) - sp60) / 960) != 0xF0) {
        if (sp58 < 0xFF) {
            sp58 += 8;
        }
        xbuild_80049920();
        auto_func_80046c08(0);
        if (I(0x800ED0D4) != 0) {
            auto_func_8005b9d8(0, 1);
        }
        temp_v1 = W(0x8009E78C);
        temp_v0_2 = I((u32)temp_v1+0x98);
        var_a0_2 = temp_v0_2 - 0x80;
        if (var_a0_2 < 0) {
            var_a0_2 = temp_v0_2 - 0x79;
        }
        temp_v0_3 = I((u32)temp_v1+0x94) - 0x28;
        var_v0_2 = temp_v0_3 << 8;
        temp_s6 = var_a0_2 >> 3;
        if (temp_v0_3 & 0x800000) {
            var_v0_2 += 7;
        }
        temp_s5 = var_v0_2 >> 3;
        var_s0_4 = 0;
        var_s4 = 0;
        xbuild_80047758((var_s7 * temp_s6) + 0x40, ((s32) (sp68 * temp_s5) >> 8) + 0x13, 0x227, 1);
        do {
            var_s3 = 0;
            var_s2 = 0;
            var_s1 = var_s0_4;
            var_a2 = var_s1 + 0x229;
loop_32:
            temp_a1 = (var_s2 >> 8) + 0x14;
            var_s2 += temp_s5;
            var_s1 += 8;
            var_s3 += 1;
            xbuild_80047758(var_s4 + (((s32) (temp_s6 - H(0x80101D90+var_a2*20+14)) >> 1) + 0x40), temp_a1, var_a2, 1);
            var_a2 = var_s1 + 0x229;
            if (var_s3 < 4) {
                goto loop_32;
            }
            var_s0_4 += 1;
            var_s4 += temp_s6;
        } while (var_s0_4 < 8);
        var_s0_5 = 0;
        var_s2_2 = 0;
        var_s1_2 = 0x2DB4;
        do {
            temp_a2 = var_s0_5 + 0x249;
            temp_v0_4 = var_s1_2 + 0x80101D90;
            var_s1_2 += 0x14;
            var_s0_5 += 1;
            xbuild_80047758(var_s2_2 + (((s32) (temp_s6 - H((u32)temp_v0_4+0xE)) >> 1) + 0x40), (temp_s5 >> 6) + 0x15, temp_a2, 1);
            var_s2_2 += temp_s6;
        } while (var_s0_5 < 4);
        temp_v0_5 = I(0x8009E78C);
        temp_v0_6 = I((u32)temp_v0_5+0x94) - 0x28;
        var_a1 = temp_v0_6 << 7;
        temp_s6_2 = (I((u32)temp_v0_5+0x98) - 0x40) / 10;
        if (temp_v0_6 & 0x01000000) {
            var_a1 += 7;
        }
        temp_s5_2 = var_a1 >> 3;
        var_s1_3 = 0x20;
        var_s0_6 = spB8;
        do {
            temp_v0_7 = (s16) SH((u32)var_s0_6+0x0);
            if (temp_v0_7 < 0) {
                var_a2_2 = 0x228;
            } else {
                var_a2_2 = (temp_v0_7 & 0x1F) + 0x229;
            }
            xbuild_80047758(var_s1_3, ((s32) (temp_s5_2 * 0xB) >> 8) + 0x10, var_a2_2, 1);
            temp_v0_8 = SH((u32)var_s0_6+0x14);
            if (temp_v0_8 < 0) {
                var_a2_3 = 0x228;
            } else {
                var_a2_3 = (temp_v0_8 & 0x1F) + 0x229;
            }
            xbuild_80047758(var_s1_3, ((s32) (temp_s5_2 * 0xD) >> 8) + 0x10, var_a2_3, 1);
            var_s0_6++;
            var_s1_3 += temp_s6_2;
        } while ((s32) var_s0_6 < (s32) (spB8 + 10));
        var_v0_3 = 0;
        if (sp70 >= 0xA) {
            var_v0_3 = 2;
            var_a0_3 = sp70 - 0xA;
        } else {
            var_a0_3 = sp70;
        }
        xbuild_80047758((var_a0_3 * temp_s6_2) + 0x20, ((s32) (temp_s5_2 * (var_v0_3 + 0xB)) >> 8) + 0xE, 0x227, 1);
        auto_func_80048c94();
        auto_func_800488d8();
        if (H(0x80176218) & 0x40F0) {
            sp60 = W(0x800ED114);
        }
        if (H(0x80176218) & 0x1000) {
            if (sp78 == 0) {
                sp78 = 1;
                if (sp68 > 0) {
                    sp68 -= 1;
                    auto_func_8006849c(4, 0xE0);
                }
            }
        } else {
            sp78 = 0;
        }
        if (H(0x80176218) & 0x4000) {
            if ((sp80 == 0) && ((sp68 < 3) || (var_s7 < 3) || ((var_s7 == 3) && (sp70 == 0x13) && (((s16)sp10[19]) >= 0)))) {
                sp80 = 1;
                if (sp68 < 4) {
                    sp68 += 1;
                    auto_func_8006849c(4, 0xE0);
                }
            }
        } else {
            sp80 = 0;
        }
        if (H(0x80176218) & 0x8000) {
            if (sp88 == 0) {
                sp88 = 1;
                if (var_s7 > 0) {
                    var_s7 -= 1;
                    auto_func_8006849c(4, 0xE0);
                }
            }
        } else {
            sp88 = 0;
        }
        if (H(0x80176218) & 0x2000) {
            if ((sp90 == 0) && ((sp68 < 4) || (var_s7 < 2) || ((var_s7 == 2) && (sp70 == 0x13) && (((s16)sp10[19]) >= 0)))) {
                sp90 = 1;
                if (var_s7 < 7) {
                    var_s7 += 1;
                    auto_func_8006849c(4, 0xE0);
                }
            }
        } else {
            sp90 = 0;
        }
        if (H(0x80176218) & 0x40) {
            if (spA0 != 0) {
                goto block_85;
            }
            goto block_101;
        }
        spA0 = 0;
block_85:
        if (H(0x80176218) & 0x20) {
            if (sp98 == 0) {
                sp98 = 1;
                if (sp68 < 4) {
                    spB8[sp70] = var_s7 + (sp68 * 8);
                    auto_func_8006849c(0x10, 0xE0);
                    if (sp70 < 0x13) {
                        sp70 += 1;
                    }
                    if ((sp70 == 0x13) && (((s16)sp10[19]) >= 0)) {
                        var_s7 = 3;
                        sp68 = 4;
                    }
                    goto loop_19;
                }
                if (var_s7 != sp98) {
                    switch (var_s7) {               /* irregular */
                    case 0:
                        auto_func_8006849c(0x10, 0xE0);
                        goto block_101;
                    case 2:
                        var_t0 = sp70;
                        if (var_t0 > 0) {
                            auto_func_8006849c(0x26, 0xE0);
                            if (sp70 >= 0x13) {
                                var_v0_4 = sp70 * 2;
                                if (((s16)sp10[19]) == -1) {
                                    goto block_107;
                                }
                            } else {
block_107:
                                temp_t0 = sp70 - 1;
                                sp70 = temp_t0;
                                var_t0 = temp_t0;
                                goto block_108;
                            }
                        } else {
block_108:
                            var_v0_4 = var_t0 * 2;
                        }
                        spB8[var_v0_4/2] = -1;
                        goto loop_19;
                    case 3:
                        if ((sp70 == 0x13) && (((s16)sp10[19]) >= 0)) {
                            auto_func_8006849c(0x10, 0xE0);
                            var_s0_7 = 0;
                            xbuild_8001d5c0();
                            xbuild_8001d204(1);
                            var_a0_4 = sp50;
                            var_v1_3 = spB8;
                            do {
                                temp_v0_9 = *var_v1_3;
                                var_v1_3++;
                                var_s0_7 += 1;
                                *var_a0_4 = temp_v0_9 & 0x1F;
                                var_a0_4++;
                            } while (var_s0_7 < 0x20);
                            return 1;
                        }
                        goto loop_19;
                    }
                } else {
                    func_8006A1B0(sp10);
                    var_s7 = 0;
                    sp70 = 0;
                    sp68 = 0;
                    auto_func_8006849c(0x10, 0xE0);
                    goto loop_19;
                }
            } else {
                goto loop_19;
            }
        } else {
            sp98 = 0;
            goto loop_19;
        }
    } else {
block_101:
        xbuild_8001d5c0();
        xbuild_8001d204(1);
        return 0;
    }
}
