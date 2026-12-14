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

extern u8 data_8008b850[];
extern u8 data_8009d204[];
extern u8 data_8008b848[];
extern u8 data_8009e738[];
extern u8 data_8009e78c[];
extern u8 data_80176218[];
extern s32 auto_func_80044acc();
extern s32 auto_func_80045ed0();
extern s32 auto_func_80046274();
extern s32 auto_func_80048dc4();
extern s32 auto_func_8006849c();
extern s32 auto_leaf_80045064();
extern s32 auto_leaf_8004990c();
extern s32 auto_unusual_80045fc0();
extern s32 xbuild_80044fa8();
extern s16 xbuild_80049920();
extern s32 xbuild_80055b70();
s32 auto_func_80049984(s32 arg0) {
    s32 sp20;
    s32 var_a1;
    s16 temp_s1;
    s32 temp_s1_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a2;
    s32 var_a3;
    s32 var_fp;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_v0;

    var_s2 = 1;
    var_fp = 1;
    var_s7 = 1;
    var_s3 = 1;
    var_s6 = 1;
    var_s5 = 1;
    W(((u32)data_8008b850)+I(((u32)data_8009d204))*12) = arg0;
    xbuild_80044fa8(arg0);
    auto_unusual_80045fc0(&sp20, 0);
    auto_leaf_8004990c();
loop_1:
    var_s0 = 0;
    temp_s1 = xbuild_80049920();
    auto_leaf_80045064(0xC0, 0x80, 0x80);
    xbuild_80044fa8(W(((u32)data_8008b850)+I(((u32)data_8009d204))*12));
    auto_func_80046274(0x3C);
    auto_func_80045ed0();
    if (2 != 0) {
        temp_s1_2 = temp_s1 & 0xFF;
        do {
            var_a0 = 0x40;
            if (var_s0 == var_s2) {
                var_a0 = temp_s1_2;
                var_a1 = 0xFF;
                var_a2 = temp_s1_2;
            } else {
                var_a1 = 0x80;
                var_a2 = 0xA0;
            }
            auto_leaf_80045064(var_a0, var_a1, var_a2);
            xbuild_80044fa8(W(((u32)data_8008b848)+I(((u32)data_8009d204))*12+var_s0*4));
            temp_v1 = var_s0 + 1;
            if (I(((u32)data_8009e738)) != 0) {
                var_v0 = temp_v1 * 0x10;
            } else {
                var_v0 = temp_v1 * 0xC;
            }
            auto_func_80046274(var_v0 + 0x3C);
            var_s0 += 1;
            auto_func_80045ed0();
        } while (var_s0 < 2);
    }
    if (I(((u32)data_8009e738)) != 0) {
        var_a3 = (3 * 0x10) | 5;
    } else {
        var_a3 = (((3 * 2) + 3) * 4) + 5;
    }
    auto_func_80044acc((s32) (((I(W(((u32)data_8009e78c))+0x98) - 0xA) - sp20) << 0xF) >> 0x10, 0x38, (s16) (sp20 + 7), var_a3, 0x20, 0x20, 0x20, 0);
    auto_func_80048dc4();
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x1000) {
        if (var_s5 == 0) {
            var_s5 = 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s2 -= 1;
            if (var_s2 < 0) {
                var_s2 = 1;
            }
        }
    } else {
        var_s5 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x4000) {
        if (var_s6 == 0) {
            var_s6 = 1;
            auto_leaf_8004990c();
            auto_func_8006849c(4, 0xE0);
            var_s2 += 1;
            if (var_s2 >= 2) {
                var_s2 = 0;
            }
        }
    } else {
        var_s6 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x40) {
        if (var_s7 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            xbuild_80055b70();
            return 0;
        }
        goto block_27;
    }
    var_s7 = 0;
block_27:
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x800) {
        if (var_fp == 0) {
            auto_func_8006849c(0x10, 0xE0);
            xbuild_80055b70();
            return 1;
        }
        goto block_31;
    }
    var_fp = 0;
block_31:
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x20) {
        if (var_s3 == 0) {
            var_s3 = 1;
            switch (var_s2) {                       /* irregular */
            case 0:
                auto_func_8006849c(4, 0xE0);
                return -1;
            case 1:
                auto_func_8006849c(4, 0xE0);
                return 0;
            }
        } else {
            goto loop_1;
        }
    } else {
        var_s3 = 0;
        goto loop_1;
    }
    goto loop_1;
}
