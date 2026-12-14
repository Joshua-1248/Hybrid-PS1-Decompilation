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

extern s32 auto_func_800692e4();
extern s32 game_rand16();
extern s32 xbuild_8001dc38();
void split_8003779c(s16 arg0, s32 arg1, s16 arg2) {
    s32 var_a0;
    s32 var_a2;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_s1;
    s16 var_v1_2;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1_3;
    s32 var_v0;
    s32 var_v1;
    u16 var_s2;
    u16 var_v0_2;
    u16 var_v0_3;

    var_s1 = arg0;
    if (((arg2 == 2) || !(I(0x800EE2D4) & 0x20000000)) && (SH(0x800EE318) > 0)) {
        var_v0 = arg2 << 0x10;
        if (SH(0x8009E764) == 0) {
            temp_v0 = arg0 << 0x10;
            if (temp_v0 > 0) {
                temp_v0_2 = arg0 - (temp_v0 >> 0x12);
                var_s1 = temp_v0_2;
                var_v0 = arg2 << 0x10;
                if ((temp_v0_2 << 0x10) <= 0) {
                    var_s1 = 1;
                    goto block_7;
                }
            } else {
block_7:
                var_v0 = arg2 << 0x10;
            }
        }
        if (var_v0 != 0) {
            if ((SH(0x800EE2D0+0x4A) > 0) && ((game_rand16() & 0x3FF) < 0x17C)) {
                temp_v1 = (u16) SH(0x800EE2D0+0x4A) - var_s1;
                SH(0x800EE2D0+0x4A) = temp_v1;
                if (temp_v1 & 0x8000) {
                    SH(0x800EE2D0+0x4A) = 0;
                    var_v0_2 = SH(0x800EE2D0+0x48) + temp_v1;
                    goto block_14;
                }
            } else {
                var_v0_2 = SH(0x800EE2D0+0x48) - var_s1;
block_14:
                SH(0x800EE2D0+0x48) = var_v0_2;
            }
            var_s2 = 0;
        } else {
            temp_v0_3 = var_s1 - 2;
            if (SH(0x8009E8CE) == 2) {
                var_s1 = temp_v0_3;
                var_v1 = arg1 << 0x10;
                if (temp_v0_3 & 0x8000) {
                    var_s1 = 0;
                    goto block_19;
                }
            } else {
block_19:
                var_v1 = arg1 << 0x10;
            }
            var_s2 = H(0x8008968E +(var_v1>>16)*44);
            temp_v1_2 = ((u16) SH(0x800EE2D0+0x4A) - var_s2) - ((s32) (var_s1 << 0x10) >> 0x13);
            SH(0x800EE2D0+0x4A) = temp_v1_2;
            if (temp_v1_2 & 0x8000) {
                SH(0x800EE2D0+0x4A) = 0;
                var_v0_3 = SH(0x800EE2D0+0x48) - var_s1;
            } else {
                var_v0_3 = SH(0x800EE2D0+0x48) - 1;
            }
            SH(0x800EE2D0+0x48) = var_v0_3;
        }
        if ((I(0x800ED26C) == 0) || ((I(0x800ED26C) != 0) && (I(0x801014E8) != 1))) {
            if ((I(0x800ED26C) != 0) && (I(0x801014E8) & 0x10)) {
                xbuild_8001dc38();
            }
            if ((s16) SH(0x800EE2D0+0x48) >= 0x1E) {
                if (var_s1 < 0xF) {
                    if ((game_rand16() & 0xFF) < 0xBE) {
                        var_a0 = 0x8009D31C;
                        var_a2 = 3;
                    } else {
                        var_a0 = 0x8009D324;
                        var_a2 = 3;
                    }
                } else if (var_s1 < 0x19) {
                    if ((game_rand16() & 0xFF) < 0xBE) {
                        var_a0 = 0x8009D324;
                        var_a2 = 3;
                    } else {
                        var_a0 = 0x8009D32C;
                        var_a2 = 3;
                    }
                } else if (var_s1 < 0x32) {
                    if ((game_rand16() & 0xFF) < 0xBE) {
                        var_a0 = 0x8009D32C;
                        var_a2 = 3;
                    } else {
                        var_a0 = 0x8009D334;
                        var_a2 = 3;
                    }
                } else {
                    goto block_43;
                }
            } else {
block_43:
                var_a0 = 0x8009D334;
                var_a2 = 7;
            }
            auto_func_800692e4(var_a0, 2, var_a2, 0, 0, 0, 0, 0, ((var_s1 >= 25) || SH(0x800EE318)<30) ? 0x180 : 0x100, 0x100);
        }
        temp_a0 = var_s1 + var_s2;
        if ((s16) SH(0x800EE2D0+0x48) < 0) {
            SH(0x800EE2D0+0x48) = 0U;
        }
        I(0x80156EE8) = I(0x8009E980);
        temp_v1_3 = temp_a0 * 2;
        if ((arg2 << 0x10) != 0) {
            var_v1_2 = temp_v1_3 + 0xE;
            if ((s16) (temp_a0 * 2) < 0x14) {
                var_v1_2 = 0;
            }
        } else {
            var_v1_2 = temp_v1_3 + 0xE;
        }
        if (((s16) SH(0x800EE2D0+0x48) < 0xA) && (var_v1_2 < 0x3C)) {
            var_v1_2 += 0x3C;
        }
        I(0x80156D70+0x148) = (s32) (I(0x80156D70+0x148) + (var_v1_2 + ((s32) (var_v1_2 << 0x10) >> 0x11)));
        if ((s16) SH(0x800EE2D0+0x48) == 0) {
            I(0x80156D70+0x148) = 0xC8;
        }
        if (I(0x80156D70+0x148) >= 0xC9) {
            I(0x80156D70+0x148) = 0xC8;
        }
    }
}
