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

extern s32 auto_func_80046328();
extern s32 auto_func_80046c08();
extern s32 auto_func_800488d8();
extern s32 auto_func_80048c94();
extern s32 auto_func_8004c03c();
extern s32 auto_func_8004c2d4();
extern s32 auto_func_8005b9d8();
extern s32 auto_func_8006849c();
extern s32 auto_leaf_8004990c();
extern s32 vsync();
extern s16 xbuild_80049920();
extern s32 xbuild_80055b70();
s32 auto_func_80041a80(void) {
    s32 sp18;
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s32 sp40;
    u32 sp48;
    s32 sp50;
    s16 *sp58;
    s16 temp_s0;
    s16 temp_v0;
    s16 var_a0;
    s16 var_a1;
    s16 var_a2;
    s16 var_a2_2;
    s16 var_a3;
    s16 var_fp;
    s16 var_s7;
    s32 temp_s3;
    s32 temp_t1;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 var_a3_2;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_s5;
    u16 temp_v0_3;
    u16 temp_v0_5;

    var_s5 = 0;
    sp38 = 1;
    sp30 = 1;
    sp40 = 1;
    sp28 = 1;
    sp20 = 1;
    sp18 = 1;
    auto_func_80046328(1);
    auto_func_80046c08(1);
    var_fp = 0x20;
    auto_leaf_8004990c();
    var_s4 = 0;
    do {
        vsync(0);
        var_s4 += 1;
    } while (var_s4 < 0xF);
    sp48 = W(0x800ED114);
loop_3:
    if ((u32) W(0x800ED114) < sp48) {
        sp48 = W(0x800ED114);
    }
    if (((W(0x800ED114) - sp48) / 960) >= 0x21) {
        return 1;
    }
    if (var_fp < 0xFF) {
        var_fp += 8;
    }
    var_s7 = xbuild_80049920();
    if (var_fp < var_s7) {
        var_s7 = var_fp;
    }
    auto_func_80046c08(0);
    if (I(0x800ED0D4) != 0) {
        auto_func_8005b9d8(0, 1);
    }
    auto_func_8004c03c(0xEC, 0x22, var_s7, 0);
    var_s4_2 = 0;
    temp_t1 = var_s5 * 2;
    sp50 = temp_t1;
    sp58 = temp_t1 + 0x8008AB94;
    temp_v0 = (var_s5 * 0x15) + 0x3E;
    do {
        temp_s3 = var_s4_2 * 2;
        if (var_s4_2 == var_s5) {
            auto_func_8004c03c(*sp58, temp_v0, var_s7, 1);
            var_a0 = SH(0x8008C074 + sp50);
            var_a2 = temp_v0;
            var_a3 = var_s7;
        } else {
            temp_s0 = (var_s4_2 * 0x15) + 0x3E;
            auto_func_8004c03c(SH(0x8008AB94 + temp_s3), temp_s0, var_fp, var_fp < 0x80);
            var_a0 = SH(0x8008C074 + temp_s3);
            var_a2 = temp_s0;
            var_a3 = var_fp;
        }
        var_s4_2 += 1;
        auto_func_8004c2d4(var_a0, 0x17C, var_a2, var_a3);
    } while (var_s4_2 < 7);
    if (var_s4_2 == var_s5) {
        var_a1 = (var_s5 * 0x15) + 0x3E;
        var_a2_2 = var_s7;
        var_a3_2 = 1;
    } else {
        var_a1 = (var_s4_2 * 0x15) + 0x3E;
        var_a2_2 = var_fp;
        var_a3_2 = var_fp < 0x80;
    }
    auto_func_8004c03c(0xEA, var_a1, var_a2_2, var_a3_2);
    auto_func_80048c94();
    auto_func_800488d8();
    if (H(0x80176218) & 0x1000) {
        if (sp18 == 0) {
            var_s5 -= 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            if (var_s5 < 0) {
                var_s5 = 7;
            }
            sp18 = 1;
            sp48 = W(0x800ED114);
        }
    } else {
        sp18 = 0;
    }
    if (H(0x80176218) & 0x4000) {
        if (sp20 == 0) {
            var_s5 += 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            if (var_s5 >= 8) {
                var_s5 = 0;
            }
            sp20 = 1;
            sp48 = W(0x800ED114);
        }
    } else {
        sp20 = 0;
    }
    if (H(0x80176218) & 0x40) {
        if (sp40 == 0) {
            goto block_41;
        }
        goto block_37;
    }
    sp40 = 0;
block_37:
    if (var_s5 == 7) {
        if (H(0x80176218) & 0x20) {
            if (sp28 == 0) {
block_41:
                auto_func_8006849c(0x10, 0xE0);
                xbuild_80055b70();
                return 0;
            }
            goto loop_3;
        }
        sp28 = 0;
        goto loop_3;
    }
    if (H(0x80176218) & 0x8000) {
        if (sp30 == 0) {
            sp30 = 1;
            auto_func_8006849c(0x26, 0xE0);
            temp_v0_2 = var_s5 * 2;
            temp_v0_3 = SH(0x8008C074 + temp_v0_2) - 1;
            SH(0x8008C074 + temp_v0_2) = temp_v0_3;
            if (temp_v0_3 & 0x8000) {
                SH(0x8008C074 + temp_v0_2) = 6U;
            }
            sp48 = W(0x800ED114);
        }
    } else {
        sp30 = 0;
    }
    if (H(0x80176218) & 0x2000) {
        if (sp38 == 0) {
            sp38 = 1;
            auto_func_8006849c(0x26, 0xE0);
            temp_v0_4 = var_s5 * 2;
            temp_v0_5 = SH(0x8008C074 + temp_v0_4) + 1;
            SH(0x8008C074 + temp_v0_4) = temp_v0_5;
            if ((s16) temp_v0_5 == 7) {
                SH(0x8008C074 + temp_v0_4) = 0U;
            }
            sp48 = W(0x800ED114);
        }
    } else {
        sp38 = 0;
    }
    goto loop_3;
}
