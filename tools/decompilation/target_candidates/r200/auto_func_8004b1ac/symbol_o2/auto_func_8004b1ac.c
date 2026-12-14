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

extern u8 data_8009d2bc[];
extern u8 data_8009d204[];
extern u8 data_8009e78c[];
extern u8 data_8008b8a8[];
extern u8 data_8009e738[];
extern u8 data_80176218[];
extern u8 data_8009e79a[];
extern s32 auto_func_80044acc();
extern s32 auto_func_80045ed0();
extern s32 auto_func_80048dc4();
extern s32 auto_func_8006849c();
extern s32 auto_leaf_80045064();
extern s32 auto_leaf_8004990c();
extern s32 auto_unusual_80045fc0();
extern s32 xbuild_80044e74();
extern s32 xbuild_80044fa8();
extern s16 xbuild_80049920();
void auto_func_8004b1ac(void) {
    s32 sp20;
    s32 sp28;
    s32 var_a1;
    s16 temp_s2;
    s32 temp_s2_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a2;
    s32 var_fp;
    s32 var_s0;
    s32 var_s1;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s7;
    s32 var_v0;
    s32 var_v0_2;

    var_s1 = 0;
    var_fp = 1;
    var_s7 = 1;
    var_s5 = 1;
    var_s4 = 1;
    sp28 = 1;
    auto_leaf_8004990c();
    var_s3 = 0x60;
loop_1:
    temp_s2 = xbuild_80049920();
    auto_leaf_80045064(0xC0, 0x80, 0x80);
    xbuild_80044fa8(W(((u32)data_8009d2bc)+I(((u32)data_8009d204))*4));
    auto_unusual_80045fc0(&sp20, 0);
    xbuild_80044e74((s32) (I(W(((u32)data_8009e78c))+0x98) - sp20) >> 1, 0x3C);
    auto_func_80045ed0();
    if (var_s3 < sp20) {
        var_s3 = sp20;
    }
    var_s0 = 0;
    if (0xB != 0) {
        temp_s2_2 = temp_s2 & 0xFF;
        do {
            var_a0 = 0x40;
            if (var_s0 == var_s1) {
                var_a0 = temp_s2_2;
                var_a1 = 0xFF;
                var_a2 = temp_s2_2;
            } else {
                var_a1 = 0x80;
                var_a2 = 0xA0;
            }
            auto_leaf_80045064(var_a0, var_a1, var_a2);
            xbuild_80044fa8(W(((u32)data_8008b8a8)+I(((u32)data_8009d204))*44+var_s0*4));
            auto_unusual_80045fc0(&sp20, 0);
            temp_v1 = var_s0 + 1;
            if (I(((u32)data_8009e738)) != 0) {
                var_v0 = temp_v1 * 0x10;
            } else {
                var_v0 = temp_v1 * 0xC;
            }
            xbuild_80044e74((s32) (I(W(((u32)data_8009e78c))+0x98) - sp20) >> 1, var_v0 + 0x3C);
            auto_func_80045ed0();
            if (var_s3 < sp20) {
                var_s3 = sp20;
            }
            var_s0 += 1;
        } while (var_s0 < 0xB);
    }
    if (I(((u32)data_8009e738)) != 0) {
        var_v0_2 = 0xC * 0x10;
    } else {
        var_v0_2 = ((0xC * 2) + 0xC) * 4;
    }
    auto_func_80044acc((s32) (((I(W(((u32)data_8009e78c))+0x98) - 0xA) - var_s3) << 0xF) >> 0x10, 0x38, (s16) (var_s3 + 6), var_v0_2 | 5, 0x20, 0x20, 0x20, 0);
    auto_func_80048dc4();
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x1000) {
        if (var_s4 == 0) {
            var_s1 -= 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s4 = 1;
            if (var_s1 < 0) {
                var_s1 = 0xA;
            }
        }
    } else {
        var_s4 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x4000) {
        if (var_s5 == 0) {
            var_s1 += 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s5 = 1;
            if (var_s1 == 0xB) {
                var_s1 = 0;
            }
        }
    } else {
        var_s5 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x40) {
        if (var_fp == 0) {
            goto block_39;
        }
        goto block_31;
    }
    var_fp = 0;
block_31:
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x800) {
        if (sp28 == 0) {
            goto block_39;
        }
        goto block_35;
    }
    sp28 = 0;
block_35:
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x20) {
        if (var_s7 == 0) {
            var_s7 = 1;
            if (var_s1 == 0) {
block_39:
                auto_func_8006849c(0x10, 0xE0);
                return;
            }
            if ((var_s1 >= 0) && (var_s1 < 0xB)) {
                auto_func_8006849c(0x10, 0xE0);
                SH(((u32)data_8009e79a)) = var_s1 - 1;
                return;
            }
            goto loop_1;
        }
        goto loop_1;
    }
    var_s7 = 0;
    goto loop_1;
}
