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

extern u8 data_80105838[];
extern u8 data_8009e8c4[];
extern u8 data_8009e8ca[];
extern u8 data_80155560[];
extern u8 data_800f5430[];
extern u8 data_8008ced8[];
extern u8 data_800f8fd8[];
extern u8 data_800ee2e4[];
extern u8 data_800ee2e6[];
extern s32 auto_func_800445e8();
extern s32 auto_func_8007c18c();
extern s32 auto_trap_80068a30();
extern s32 game_rand16();
s32 auto_func_800692e4(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, s32 arg5, void *arg6, u32 arg7, s32 arg8, s32 arg9) {
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s8 temp_a0;
    u16 var_v0_5;
    u8 temp_v0;
    u8 *var_s0;

    if (arg2 & 0x80) {
        var_s0 = PTR(((u32)data_80105838))+((arg7 & 0x3F)*0x24);
        var_v0 = 0;
        if (H((u32)var_s0+0x12) == (arg7 >> 6)) {
            var_v0 = 0;
            if (H((u32)var_s0+0x8) != 0) {
                if (B((u32)var_s0+0x4) != arg1) {
                    goto block_4;
                }
                goto block_30;
            }
        }
        /* Duplicate return node #48. Try simplifying control flow for better match */
        return var_v0;
    }
    if (arg6 != 0) {
        var_v0_2 = arg2 & 0x10;
        if (!(arg2 & 1)) {
            var_v0_3 = SH((u32)arg6+0x14) - SH(((u32)data_8009e8c4));
            if (var_v0_3 < 0) {
                var_v0_3 = 0 - var_v0_3;
            }
            var_v0 = 0;
            if (var_v0_3 < 0xBB9) {
                var_v0_4 = SH((u32)arg6+0x16) - SH(((u32)data_8009e8ca));
                if (var_v0_4 < 0) {
                    var_v0_4 = 0 - var_v0_4;
                }
                var_v0 = 0;
                if (var_v0_4 < 0xBB9) {
                    goto block_13;
                }
                /* Duplicate return node #48. Try simplifying control flow for better match */
                return var_v0;
            }
            /* Duplicate return node #48. Try simplifying control flow for better match */
            return var_v0;
        }
        goto block_14;
    }
block_13:
    var_v0_2 = arg2 & 0x10;
block_14:
    if (var_v0_2 != 0) {
        var_s0 = PTR(((u32)data_80105838));
        goto block_29;
    }
    var_v1 = 0x40;
    if (!(arg2 & 4) && (arg1 != 0)) {
        var_v0 = 0;
        if (B(((u32)data_80155560)+arg1) == 0) {
            var_v1 = 0x40;
            if ((u8) B(((u32)data_800f5430)+arg1) < (u8) B(((u32)data_8008ced8)+arg1)) {
                goto block_20;
            }
            goto block_4;
        }
        /* Duplicate return node #48. Try simplifying control flow for better match */
        return var_v0;
    }
block_20:
    var_s0 = PTR(((u32)data_80105838));
loop_21:
    if (H((u32)var_s0+0x8) != 0) {
        var_v1 -= 1;
        var_s0 += 0x24;
        if (var_v1 != 0) {
            goto loop_21;
        }
    }
    if (var_v1 == 0) {
        var_v1_2 = 0x40;
        if (arg2 & 4) {
            var_s0 = PTR(((u32)data_80105838));
loop_26:
            if (B((u32)var_s0+0x4) != arg1) {
                var_v1_2 -= 1;
                var_s0 += 0x24;
                if (var_v1_2 != 0) {
                    goto loop_26;
                }
            }
            var_v0 = 0;
            if (var_v1_2 != 0) {
                goto block_29;
            }
            /* Duplicate return node #48. Try simplifying control flow for better match */
            return var_v0;
        }
block_4:
        return 0;
    }
block_29:
    H((u32)var_s0+0x12) = (u16) (H((u32)var_s0+0x12) + 1);
block_30:
    if (H((u32)var_s0+0x8) != 0) {
        temp_a0 = SB((u32)var_s0+0x5);
        if (temp_a0 >= 0) {
            B(((u32)data_800f8fd8)+temp_a0) = 0;
            auto_func_8007c18c(temp_a0, arg7);
            SB((u32)var_s0+0x5) = -1;
        }
        temp_v0 = B((u32)var_s0+0x4);
        B(((u32)data_800f5430) + temp_v0) = (u8) (B(((u32)data_800f5430) + temp_v0) - 1);
    }
    var_v0_5 = arg2 | 0x40;
    if (arg1 != 0) {
        B(((u32)data_800f5430) + (s32) arg1) = (u8) (B(((u32)data_800f5430) + (s32) arg1) + 1);
        var_v0_5 = arg2 | 0x40;
        if (arg2 & 8) {
            B(((u32)data_80155560) + (s32) arg1) = (u8) (B(((u32)data_80155560) + (s32) arg1) + 1);
            var_v0_5 = arg2 | 0x40;
        }
    }
    H((u32)var_s0+0x8) = var_v0_5;
    if (arg2 & 2) {
        W((u32)var_s0+0x0) = 0;
    } else {
        W((u32)var_s0+0x0) = (s32) (arg0 + 8);
    }
    SH((u32)var_s0+0x14) = (s16) arg8;
    SH((u32)var_s0+0x16) = (s16) arg9;
    B((u32)var_s0+0x4) = (u8) arg1;
    W((u32)var_s0+0x1C) = (u32)arg6;
    SH((u32)var_s0+0x18) = arg3;
    H((u32)var_s0+0x1A) = arg4;
    W((u32)var_s0+0x20) = arg5;
    if (arg2 & 0x120) {
        SB((u32)var_s0+0x5) = -1;
        SB((u32)var_s0+0x6) = -3;
        W((u32)var_s0+0x0) = arg0;
        H((u32)var_s0+0xA) = 0;
        H((u32)var_s0+0xE) = 0;
        if (arg2 & 0x20) {
            SH((u32)var_s0+0x10) = (s16) ((game_rand16() & 0xF) + 2);
        } else {
            var_v1_3 = (s32) ((auto_func_800445e8(SH((u32)arg6+0x14) - SH(((u32)data_800ee2e4)), SH((u32)arg6+0x16) - SH(((u32)data_800ee2e6))) >> 6) * 0x2E8C) >> 0x10;
            if (var_v1_3 > 0) {
                var_v1_3 -= 1;
            }
            SH((u32)var_s0+0x10) = (s16) var_v1_3;
        }
    } else {
        auto_trap_80068a30(var_s0, arg0);
    }
    var_v0 = (H((u32)var_s0+0x12) << 6) | ((s32) ((u32)((u32)var_s0 - ((u32)data_80105838)) * 0x38E38E39U) >> 2);
    return var_v0;
}
