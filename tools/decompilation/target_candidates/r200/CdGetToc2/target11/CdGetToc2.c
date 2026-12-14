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

extern u8 data_8009ccf8[];
extern u8 data_80015ff8[];
extern u8 data_80016008[];
extern u8 data_80016024[];
extern s32 auto_func_80081f6c();
extern s32 auto_leaf_80081cd8();
extern s32 libapi_printf();
s32 CdGetToc2(s32 arg0, u8 *arg1) {
    struct { u8 param[8]; u8 result[8]; } frame;
    register s32 temp_s1 __asm__("$17");
    s32 temp_s3;
    s32 temp_s5;
    s32 var_s0;
    s32 var_s2;
    register s32 var_s2_2 __asm__("$18");
    s8 temp_a3;
    s32 status;
    u8 byte2;
    u8 temp_a1;
    u8 temp_a2;
    u8 *var_s0_2;
    u8 *var_s1;

    frame.param[0] = 1;
    temp_s5 = auto_leaf_80081cd8(0);
    if (auto_func_80081f6c(0x13, 0, frame.result) != 0) {
        var_s0 = ((frame.result[1] >> 4) * 0xA) + (frame.result[1] & 0xF);
        temp_s3 = ((frame.result[2] >> 4) * 0xA) + (frame.result[2] & 0xF);
        if (I(((u32)data_8009ccf8)) >= 2) {
            libapi_printf(((u32)data_80015ff8), var_s0, temp_s3);
        }
        frame.param[0] = 0;
        if (auto_func_80081f6c(0x14, &frame.param[0], frame.result) != 0) {
            arg1[0] = frame.result[1];
            byte2=frame.result[2];
            arg1[2] = 0;
            arg1[1] = byte2;
            var_s2 = 1;
            if (temp_s3 >= var_s0) {
                var_s1 = arg1 + 4;
loop_6:
                temp_a3 = ((var_s0 / 10) * 0x10) + (var_s0 % 10);
                frame.param[0] = temp_a3;
                status=auto_func_80081f6c(0x14, &frame.param[0], frame.result);
                var_s2 += 1;
                if (status != 0) {
                    var_s1[0] = frame.result[1];
                    var_s0 += 1;
                    byte2=frame.result[2];
                    var_s1[2] = 0;
                    var_s1[1] = byte2;
                    var_s1 += 4;
                    if (temp_s3 < var_s0) {
                        goto block_8;
                    }
                    goto loop_6;
                }
                goto block_13;
            }
block_8:
            temp_s1 = var_s2 - 1;
            __asm__ volatile("" : "=r"(temp_s1) : "0"(temp_s1));
            if (I(((u32)data_8009ccf8)) >= 2) {
                var_s2_2 = 0;
                __asm__ volatile("" : "=r"(var_s2_2) : "0"(var_s2_2));
                if (temp_s1 >= 0) {
                    var_s0_2 = arg1;
                    do {
                        temp_a1 = var_s0_2[0];
                        temp_a2 = var_s0_2[1];
                        var_s0_2 += 4;
                        libapi_printf(((u32)data_80016008), (s32) temp_a1, (s32) temp_a2);
                        var_s2_2++;
                    } while (temp_s1 >= var_s2_2);
                }
            }
            auto_leaf_80081cd8(temp_s5);
            return temp_s1;
        }
        goto block_13;
    }
block_13:
    if (I(((u32)data_8009ccf8)) != 0) {
        libapi_printf(((u32)data_80016024));
    }
    auto_leaf_80081cd8(temp_s5);
    return 0;
}
