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

extern u8 data_8009e738[];
extern u8 data_8008b110[];
extern u8 data_80015098[];
extern u8 data_800150ac[];
extern u8 data_800150bc[];
extern u8 data_800f7db8[];
extern u8 data_8009e78c[];
extern u8 data_80176218[];
extern s32 auto_func_80045ed0();
extern s32 auto_func_80046274();
extern s32 auto_func_80046328();
extern s32 auto_func_80046c08();
extern s32 auto_func_800488d8();
extern s32 auto_func_80048b30();
extern s32 auto_func_80048c94();
extern s32 auto_func_800491ac();
extern s32 auto_func_8005b754();
extern s32 auto_leaf_80045064();
extern s32 func_80046bcc();
extern s32 muf_loader();
extern s32 split_80047238();
extern s32 vsync();
extern s32 xbuild_80044f14();
extern s32 xbuild_8004507c();
extern s32 xbuild_800458b4();
extern s32 xbuild_80046d44();
extern s32 xbuild_80046dcc();
extern s32 xbuild_8004849c();
extern s32 xbuild_800485dc();
extern s32 xbuild_8005a1e0();
void auto_func_8005a27c(s32 arg0, s32 arg1) {
    s16 rect[4];
    u16 *sp18;
    s32 var_s6;
    s16 var_v0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s7;
    u16 *temp_a0;
    u16 *var_fp;
    u16 *var_s1;
    u16 temp_s0;
    u16 temp_v0;
    u16 var_v1;

    if (I(((u32)data_8009e738)) != 0) {
        var_s7 = 0x14;
        xbuild_8004507c(I(((u32)data_8008b110)), 0x12);
    } else {
        var_s7 = 0xE;
    }
loop_3:
    muf_loader();
    if (split_80047238(((u32)data_80015098)) != 0) {
        auto_func_8005b754(1, ((u32)data_800150ac));
        goto loop_3;
    }
loop_5:
    if ((func_80046bcc(arg0) << 0x10) != 0) {
        auto_func_8005b754(1, ((u32)data_800150bc));
        goto loop_5;
    }
    auto_func_80046328(1);
    vsync(0);
    xbuild_800485dc(0x280);
    auto_func_800491ac(0x280);
    var_s4 = 0x100;
    auto_func_800488d8();
    xbuild_8005a1e0(arg1);
    auto_leaf_80045064(0xFF, 0xFF, 0xFF);
    var_fp = (u16 *)((u32)data_800f7db8);
    var_s5 = 1;
    var_s6 = 2;
    xbuild_8004849c(0, 0, 0);
    auto_func_800491ac(0x280);
    sp18 = 0;
loop_8:
    auto_func_80046c08(0);
    rect[0] = 0;
    rect[2] = 0x280;
    if (I(W(((u32)data_8009e78c))+0x94) == 0xF0) {
        rect[1] = 0xBD;
        var_v0 = 0x33;
    } else {
        rect[1] = 0xC5;
        var_v0 = 0x3B;
    }
    rect[3] = var_v0;
    if (I(((u32)data_8009e738)) != 0) {
        xbuild_80046d44(&rect[0]);
        var_s1 = var_fp;
        auto_func_80048c94();
        var_s3 = 0;
    } else {
        var_s1 = var_fp;
        xbuild_80046dcc();
        var_s3 = 0;
    }
    var_s2 = var_s4;
    if (*var_fp != 0) {
loop_16:
        if (var_s3 == 1) {
            sp18 = var_s1;
        }
        var_s3 += 1;
        temp_a0 = var_s1;
        temp_v0 = *var_s1;
        var_v1 = temp_v0;
        if (temp_v0 != 0) {
loop_20:
            if (var_v1 != 0xA) {
                var_s1++;
                var_v1 = *var_s1;
                if (var_v1 != 0) {
                    goto loop_20;
                }
            }
        }
        temp_s0 = *var_s1;
        *var_s1 = 0;
        xbuild_80044f14(temp_a0);
        auto_func_80046274(var_s2);
        auto_func_80045ed0();
        if (temp_s0 != 0) {
            *var_s1 = 0xA;
            var_s1++;
        }
        var_s2 += var_s7;
        if ((var_s2 < 0x101) && (*var_s1 != 0)) {
            goto loop_16;
        }
    }
    var_s4 -= var_s5;
    xbuild_800458b4();
    if (var_s4 < 0xA6) {
        if (var_s3 != 1) {
            var_s4 += var_s7;
        }
        var_fp = sp18;
    }
    if (I(((u32)data_8009e738)) != 0) {
        xbuild_80046dcc();
        auto_func_80048c94();
    } else {
        xbuild_80046d44(&rect[0]);
    }
    auto_func_80048c94();
    auto_func_80048b30(var_s6);
    if (((var_s7 + 0xA6) < var_s2) && !((*(volatile u16 *)((u32)data_80176218)) & 0x8F0)) {
        var_s5 = 4;
        if ((*(volatile u16 *)((u32)data_80176218)) & 0x1000) {
            var_s6 = 0;
        } else {
            var_s5 = 1;
            if ((*(volatile u16 *)((u32)data_80176218)) & 0x4000) {
                var_s6 = 8;
            } else {
                var_s6 = 4;
            }
        }
        goto loop_8;
    }
}
