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

extern u8 data_8008b110[];
extern u8 data_80013934[];
extern u8 data_80013958[];
extern u8 data_800874d0[];
extern u8 data_800874c4[];
extern u8 data_800874c8[];
extern u8 data_80013964[];
extern u8 data_8001397c[];
extern u8 data_800139a0[];
extern u8 data_80013990[];
extern u8 data_800139ac[];
extern u8 data_800139c0[];
extern s32 auto_func_800194bc();
extern s32 auto_func_800199d8();
extern s32 auto_func_80019ac8();
extern s32 auto_func_8001a85c();
extern s32 auto_func_8001af18();
extern s32 auto_func_80051980();
extern s32 auto_func_80052260();
extern s32 auto_func_80052358();
extern s32 auto_func_80052448();
extern s32 auto_func_800524e8();
extern s32 auto_func_8005258c();
extern s32 auto_func_800525bc();
extern s32 auto_func_80055a50();
extern s32 auto_func_80055a88();
extern s32 auto_func_8005b754();
extern s32 func_80046bcc();
extern s32 xbuild_8004507c();
s32 auto_func_80052668(s32 arg0) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0_2;
    u32 var_s0;

    xbuild_8004507c(I(((u32)data_8008b110)), 0x12);
loop_1:
    if ((func_80046bcc(((u32)data_80013934)) << 0x10) != 0) {
        auto_func_8005b754(0, ((u32)data_80013958));
        goto loop_1;
    }
loop_3:
    (*(volatile s32 *)((u32)data_800874d0)) = 0;
    var_s0 = 0;
    auto_func_80055a50();
    auto_func_80052260(0, 1);
    auto_func_80052358();
loop_4:
    if (auto_func_80019ac8(0, 0, 1) != 0) {
        var_s0 += 1;
        if (var_s0 < 0xB5U) {
            goto loop_4;
        }
    }
    (*(volatile s32 *)((u32)data_800874d0)) = 0;
    if ((*(volatile s32 *)((u32)data_800874c4)) == 0) {
        var_a1 = 2;
        goto block_8;
    }
    if ((*(volatile s32 *)((u32)data_800874c8)) == 0) {
        auto_func_80052260(0, 1);
        auto_func_8005258c();
        auto_func_80052358();
        temp_s0 = auto_func_8001a85c(1) > 0;
        auto_func_800194bc(((u32)data_80013964));
        if ((auto_func_80019ac8(0, 0, 0) == 0) && ((*(volatile s32 *)((u32)data_800874d0)) == 0)) {
            if (temp_s0 == 0) {
                var_a1 = 4;
block_8:
                auto_func_80052260(0, var_a1);
                auto_func_80052260(1, 0);
                auto_func_80052358();
                auto_func_80052448();
                goto block_43;
            }
            auto_func_80055a88(0);
            var_s0_2 = auto_func_80051980(0);
            auto_func_80055a50();
            if (var_s0_2 >= 0) {
                auto_func_800194bc(((u32)data_8001397c));
                temp_a0 = auto_func_80019ac8(0, 0, 0);
                if ((*(volatile s32 *)((u32)data_800874c4)) == 0) {
                    var_s0_2 = -3;
                } else if ((*(volatile s32 *)((u32)data_800874d0)) != 0) {
                    var_s0_2 = -4;
                } else if (temp_a0 != 0) {
                    var_s0_2 = -2;
                }
            }
            if (var_s0_2 != -2) {
                if (var_s0_2 == -3) {
                    var_a0 = -2;
                    goto block_26;
                }
                var_a0 = -1;
                if (var_s0_2 == -4) {
block_26:
                    auto_func_800524e8(var_a0, 7);
                    goto loop_3;
                }
                if (var_s0_2 >= 0) {
                    auto_func_80052260(0, 8);
                    auto_func_8005258c();
                    auto_func_80052358();
                    temp_v0 = auto_func_8001af18(var_s0_2, arg0);
                    var_a0_2 = ((u32)data_800139a0);
                    if (temp_v0 < 0) {
                        var_a0_2 = ((u32)data_80013990);
                    }
                    auto_func_800194bc(var_a0_2);
                    auto_func_800194bc(((u32)data_800139ac));
                    temp_a0_2 = auto_func_80019ac8(0, 0, 0);
                    if ((temp_v0 < 0) || (temp_a0_2 != 0) || ((*(volatile s32 *)((u32)data_800874c4)) == 0) || ((*(volatile s32 *)((u32)data_800874d0)) != 0)) {
                        auto_func_800525bc(0xA);
                        goto block_43;
                    }
                    auto_func_80055a88(temp_a0_2);
                    return 0;
                }
                goto block_43;
            }
            goto block_36;
        }
        goto loop_3;
    }
block_36:
    auto_func_80019ac8(0, 0, 0);
    var_a0_3 = -2;
    if ((*(volatile s32 *)((u32)data_800874c4)) != 0) {
        var_a0_3 = -1;
        if ((*(volatile s32 *)((u32)data_800874d0)) == 0) {
            temp_v0_2 = auto_func_800199d8(0, 0);
            if (temp_v0_2 == 0) {
                var_a0_3 = -1;
            } else {
                var_a0_3 = -2;
                if (temp_v0_2 != -2) {
                    auto_func_800194bc(((u32)data_800139c0));
                    var_a0_3 = -3;
                }
            }
        }
    }
    auto_func_800524e8(var_a0_3, 0);
block_43:
    auto_func_80055a88();
    return -1;
}
