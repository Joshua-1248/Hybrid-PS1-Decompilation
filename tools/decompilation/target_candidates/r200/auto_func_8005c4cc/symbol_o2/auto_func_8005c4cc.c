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
extern u8 data_8009d300[];
extern u8 data_80176218[];
extern s32 auto_func_80045ed0();
extern s32 auto_func_800488d8();
extern s32 auto_leaf_80045064();
extern s32 sprintf();
extern s32 xbuild_80044e74();
extern s32 xbuild_80044fa8();
extern s32 xbuild_8004805c();
void auto_func_8005c4cc(u8 *arg0) {
    u8 *lines[512];
    char number[16];
    s32 temp_s7;
    s32 temp_v1;
    s32 var_a2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    u8 **temp_v0_2;
    u8 *var_a0;
    u8 temp_v0;
    u8 var_v1;

    var_a0 = arg0;
    temp_s7 = I(((u32)data_8009e738));
    I(((u32)data_8009e738)) = 0;
    lines[0] = var_a0;
    var_s4 = 1;
    temp_v0 = *var_a0;
    var_v1 = temp_v0;
    if (temp_v0 != 0) {
loop_2:
        if (var_v1 == 0xD) {
            *var_a0 = 0;
        }
        if ((*var_a0 == 0xA) && (*var_a0 = 0, temp_v0_2 = &lines[var_s4], var_s4 += 1, *temp_v0_2 = var_a0 + 1, (var_s4 == 0x200))) {
            *var_a0 = 0;
        } else {
            var_a0 += 1;
            var_v1 = *var_a0;
            if (var_v1 != 0) {
                goto loop_2;
            }
        }
    }
    var_s3 = 0x28;
    var_s2 = -0x14;
    auto_leaf_80045064(0x80, 0x80, 0x80);
    do {
        if (var_s2 > 0) {
            var_a2 = var_s2 / 14;
            var_s1 = (var_a2 * 0xE) - var_s2;
        } else {
            var_a2 = 0;
            var_s1 = 0 - var_s2;
        }
        var_s0 = var_a2;
        if (var_s0 < var_s4) {
loop_13:
            sprintf(number, ((u32)data_8009d300), var_s0);
            xbuild_80044fa8(number);
            xbuild_80044e74(var_s3 - 0x18, var_s1);
            auto_func_80045ed0();
            xbuild_80044fa8(lines[var_s0]);
            xbuild_80044e74(var_s3, var_s1);
            var_s1 += 0xE;
            auto_func_80045ed0();
            if (var_s1 < 0xF1) {
                var_s0 += 1;
                if (var_s0 >= var_s4) {

                } else {
                    goto loop_13;
                }
            }
        }
        xbuild_8004805c(0, 0, 0);
        auto_func_800488d8();
        if ((*(volatile u16 *)((u32)data_80176218)) & 0x8000) {
            var_s3 -= 1;
            if (var_s3 < -0x140) {
                var_s3 = -0x140;
            }
        }
        if ((*(volatile u16 *)((u32)data_80176218)) & 0x2000) {
            var_s3 += 1;
            if (var_s3 >= 0x155) {
                var_s3 = 0x154;
            }
        }
        if ((*(volatile u16 *)((u32)data_80176218)) & 0x1000) {
            if ((*(volatile u16 *)((u32)data_80176218)) & 0x80) {
                var_s2 -= 1;
            } else {
                var_s2 -= 4;
            }
            if (var_s2 < -0x28) {
                var_s2 = -0x28;
            }
        }
        if ((*(volatile u16 *)((u32)data_80176218)) & 0x4000) {
            if ((*(volatile u16 *)((u32)data_80176218)) & 0x80) {
                var_s2 += 1;
            } else {
                var_s2 += 4;
            }
            temp_v1 = (var_s4 * 0xE) + 0x28;
            if (temp_v1 < var_s2) {
                var_s2 = temp_v1;
            }
        }
    } while (!((*(volatile u16 *)((u32)data_80176218)) & 0x10));
    I(((u32)data_8009e738)) = temp_s7;
}
