/* R200 C89 reconstruction candidate; not a verified match. Derived from R188 M2C and retail instruction review. */
/* Japanese 5.877, fixed-address PS1 C89 candidate helpers. Not a portable PC API. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
#define B(a) (*(u8 *)(a))
#define SB(a) (*(s8 *)(a))
#define H(a) (*(u16 *)(a))
#define SH(a) (*(s16 *)(a))
#define W(a) (*(u32 *)(a))
#define I(a) (*(s32 *)(a))
#define GP(o) (0x8009d054U+(o))
#define PTR(a) ((u8 *)(a))
#define MASK24 0xffffffU

extern u8 data_8008c072[];
extern u8 data_8009d2bc[];
extern u8 data_8009d204[];
extern u8 data_8008ad5c[];
extern u8 data_8008b854[];
extern u8 data_8009e78c[];
extern u8 data_80176218[];
extern s32 auto_func_80044acc();
extern s32 auto_func_80045ed0();
extern s32 auto_func_80046274();
extern s32 auto_func_80048dc4();
extern s32 auto_func_8006849c();
extern s32 auto_leaf_80045064();
extern s32 auto_leaf_8004990c();
extern s32 func_80049974();
extern s32 material_position_wrapper();
extern s32 xbuild_80044e74();
extern s32 xbuild_80044fa8();
extern s16 xbuild_80049920();
extern s32 xbuild_80055b70();
s32 auto_func_80049d44(void) {
    s32 sp20;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s32 sp40;
    s16 *var_s4;
    s16 temp_s0;
    s16 var_a2;
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 var_a1;
    s32 var_a3;
    s32 var_fp;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s7;
    u16 temp_v0_2;
    u16 temp_v0_4;

    var_s2 = 0;
    var_s7 = 1;
    sp40 = 1;
    sp38 = 1;
    sp30 = 1;
    sp28 = 1;
    var_fp = 1;
    sp20 = 1;
    auto_leaf_8004990c();
loop_1:
    var_s1 = 0;
    temp_s0 = xbuild_80049920();
    auto_leaf_80045064(0xC0, 0x80, 0x80);
    temp_s0_2 = temp_s0 & 0xFF;
    var_s3 = 0x4A;
    var_s4 = (s16 *)((u32)data_8008c072);
    xbuild_80044fa8(W(((u32)data_8009d2bc)+I(((u32)data_8009d204))*4));
    auto_func_80046274(0x3C);
    auto_func_80045ed0();
    func_80049974(1);
    do {
        if (var_s1 == var_s2) {
            auto_leaf_80045064(temp_s0_2, 0xFF, temp_s0_2);
            if (var_s2 != 0) {
                var_a1 = ((var_s2 + 1) * 0xE) + 0x3C;
                var_a2 = SH(((u32)data_8008ad5c)+SH(((u32)data_8008c072)+var_s2*2)*2);
                var_a3 = temp_s0_2;
                goto block_7;
            }
        } else {
            auto_leaf_80045064(0x40, 0x80, 0xA0);
            if (var_s1 != 0) {
                var_a1 = var_s3;
                var_a3 = 0x80;
                var_a2 = SH(((u32)data_8008ad5c)+*var_s4*2);
block_7:
                material_position_wrapper(0xC1, var_a1, var_a2, var_a3);
            }
        }
        xbuild_80044fa8(W(((u32)data_8008b854)+I(((u32)data_8009d204))*32+var_s1*4));
        if (var_s1 == 0) {
            auto_func_80046274(0x4A);
        } else {
            xbuild_80044e74(0x73, var_s3);
        }
        var_s3 += 0xE;
        auto_func_80045ed0();
        var_s1 += 1;
        var_s4 += 1;
    } while (var_s1 < 8);
    auto_func_80044acc((s32) (((I(W(((u32)data_8009e78c))+0x98) - 0xA) - 0x60) << 0xF) >> 0x10, 0x38, 0x60 | 6, 0x83, 0x20, 0x20, 0x20, 0);
    auto_func_80048dc4();
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x1000) {
        if (var_fp == 0) {
            var_fp = 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s2 -= 1;
            if (var_s2 < 0) {
                var_s2 = 7;
            }
        }
    } else {
        var_fp = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x4000) {
        if (sp20 == 0) {
            sp20 = 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s2 += 1;
            if (var_s2 >= 8) {
                var_s2 = 0;
            }
        }
    } else {
        sp20 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x40) {
        if (sp30 == 0) {
            goto block_34;
        }
        goto block_26;
    }
    sp30 = 0;
block_26:
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x800) {
        if (sp38 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            xbuild_80055b70();
            return 0;
        }
        goto block_30;
    }
    sp38 = 0;
block_30:
    if (var_s2 == 0) {
        if ((*(volatile u16 *)((u32)data_80176218)) & 0x20) {
            if (sp28 == 0) {
block_34:
                auto_func_8006849c(0x10, 0xE0);
                xbuild_80055b70();
                return 1;
            }
            goto loop_1;
        }
        sp28 = 0;
        goto loop_1;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x8000) {
        if (var_s7 == 0) {
            auto_func_8006849c(0x26, 0xE0);
            temp_v0 = var_s2 * 2;
            temp_v0_2 = H(((u32)data_8008c072)+temp_v0) - 1;
            H(((u32)data_8008c072)+temp_v0) = temp_v0_2;
            var_s7 = 1;
            if (temp_v0_2 & 0x8000) {
                H(((u32)data_8008c072)+temp_v0) = 6U;
            }
        }
    } else {
        var_s7 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x2000) {
        if (sp40 == 0) {
            auto_func_8006849c(0x26, 0xE0);
            temp_v0_3 = var_s2 * 2;
            sp40 = 1;
            temp_v0_4 = H(((u32)data_8008c072)+temp_v0_3) + 1;
            H(((u32)data_8008c072)+temp_v0_3) = temp_v0_4;
            if ((s16) temp_v0_4 == 7) {
                H(((u32)data_8008c072)+temp_v0_3) = 0U;
            }
        }
    } else {
        sp40 = 0;
    }
    goto loop_1;
}
