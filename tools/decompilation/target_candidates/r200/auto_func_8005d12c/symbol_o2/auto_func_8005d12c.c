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

extern u8 data_800ed114[];
extern u8 data_800ed0e8[];
extern u8 data_8009e96c[];
extern u8 data_8008cd58[];
extern u8 data_800ed0d4[];
extern u8 data_8008cd44[];
extern u8 data_80176218[];
extern s32 auto_func_80046328();
extern s32 auto_func_80046c08();
extern s32 auto_func_800488d8();
extern s32 auto_func_80048c94();
extern s32 auto_func_8004c03c();
extern s32 auto_func_8005b9d8();
extern s32 auto_func_8006849c();
extern s32 auto_leaf_8004990c();
extern s32 vsync();
extern s32 xbuild_8001d204();
extern s32 xbuild_8001d5c0();
extern s16 xbuild_80049920();
s32 auto_func_8005d12c(void) {
    s32 sp10;
    s32 sp18;
    s32 sp20;
    s32 sp28;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_a0;
    s16 var_a1;
    s16 var_a2;
    s16 var_fp;
    s16 var_s0;
    s16 var_s0_2;
    s16 var_s3;
    s16 var_v0;
    s32 temp_v1;
    s32 var_a3;
    s32 var_s1;
    s32 var_v0_2;
    u32 var_s6, timer_start;

    sp28 = 1;
    sp20 = 1;
    sp18 = 1;
    sp10 = 1;
    auto_func_80046328(1);
    auto_func_80046c08(1);
    var_fp = 0x20;
    auto_leaf_8004990c();
    var_s0 = 0;
    do {
        vsync(0);
        temp_v0 = var_s0 + 1;
        var_s0 = temp_v0;
    } while (temp_v0 < 0xF);
    timer_start=(*(volatile u32 *)((u32)data_800ed114));
    var_s6 = 0xC;
    if (I(((u32)data_800ed0e8)) == 0) {
        var_s6 = 0xB;
        if (I(((u32)data_8009e96c)) == 0x1F) {
            var_s6 = 0xC;
            goto block_5;
        }
        var_v0 = 0x274;
    } else {
block_5:
        var_v0 = 0x273;
    }
    SH(((u32)data_8008cd58)) = var_v0;
    var_s1 = 1;
loop_8:
    if ((*(volatile u32 *)((u32)data_800ed114))<timer_start) timer_start=(*(volatile u32 *)((u32)data_800ed114));
    if ((((*(volatile u32 *)((u32)data_800ed114))-timer_start) / 960) >= 0x21) {
        xbuild_8001d5c0();
        xbuild_8001d204(1);
        return -2;
    }
    if (var_fp < 0xFF) {
        var_fp += 8;
    }
    var_s3 = xbuild_80049920();
    if (var_fp < var_s3) {
        var_s3 = var_fp;
    }
    auto_func_80046c08(0);
    if ((*(volatile s32 *)((u32)data_800ed0d4)) != 0) {
        auto_func_8005b9d8(0, 1);
    }
    var_s0_2 = 1;
    auto_func_8004c03c(SH(((u32)data_8008cd44)), 0x14, var_s3, 0);
    if (var_s6 > 1U) {
        var_v0_2 = 1 << 0x10;
        do {
            temp_v1 = var_v0_2 >> 0x10;
            if (temp_v1 == var_s1) {
                var_a0 = SH(((u32)data_8008cd44)+var_s1*2);
                var_a1 = (var_s1 * 0x11) + 0x1A;
                var_a2 = var_s3;
                var_a3 = 1;
            } else {
                var_a0 = SH(((u32)data_8008cd44)+temp_v1*2);
                var_a1 = (temp_v1 * 0x11) + 0x1A;
                var_a2 = var_fp;
                var_a3 = var_fp < 0x80;
            }
            auto_func_8004c03c(var_a0, var_a1, var_a2, var_a3);
            temp_v0_2 = var_s0_2 + 1;
            var_s0_2 = temp_v0_2;
            var_v0_2 = var_s0_2 << 0x10;
        } while ((u32) temp_v0_2 < var_s6);
    }
    auto_func_80048c94();
    auto_func_800488d8();
    if ((*(volatile u16 *)((u32)data_80176218))&0x50E0) timer_start=(*(volatile u32 *)((u32)data_800ed114));
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x1000) {
        if (sp10 == 0) {
            sp10 = 1;
            auto_func_8006849c(4, 0xE0);
            var_s1 -= 1;
            auto_leaf_8004990c();
            if (var_s1 == 0) {
                var_s1 = var_s6 - 1;
            }
        }
    } else {
        sp10 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x4000) {
        if (sp18 == 0) {
            sp18 = 1;
            auto_func_8006849c(4, 0xE0);
            var_s1 += 1;
            auto_leaf_8004990c();
            if (var_s1 == var_s6) {
                var_s1 = 1;
            }
        }
    } else {
        sp18 = 0;
    }
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x40) {
        if (sp28 == 0) {
            auto_func_8006849c(0x10, 0xE0);
            return -1;
        }
        sp28 = 0;
        goto block_40;
    }
block_40:
    if ((*(volatile u16 *)((u32)data_80176218)) & 0x20) {
        if (sp20 == 0) {
            timer_start=(*(volatile u32 *)((u32)data_800ed114));
            auto_func_8006849c(0x10, 0xE0);
            xbuild_8001d5c0();
            xbuild_8001d204(1);
            if (var_s1 == (var_s6 - 1)) {
                return -1;
            }
            return var_s1 - 1;
        }
        goto loop_8;
    }
    sp20 = 0;
    goto loop_8;
}
