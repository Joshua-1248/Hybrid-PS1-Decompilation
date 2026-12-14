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

extern s32 auto_func_8004cf20();
extern s32 auto_large_800285b4();
extern s32 libapi_printf();
extern s32 stream_read_le32_1();
extern s16 stream_read_s16le();
extern s8 stream_read_s8();
extern s32 stream_read_u16le();
extern s8 stream_read_u8();
s32 load_level_map(s16 arg0) {
    s32 sp10;
    s16 *var_s0_2;
    s16 *var_s1_4;
    s16 *var_s1_6;
    s16 *var_s2_2;
    s16 *var_s3_2;
    s16 *var_s6;
    s16 temp_v0_2;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_8;
    s32 var_s4_2;
    s32 var_s4_3;
    s16 var_s5_2;
    s16 var_s5_3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s0_4;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_5;
    s32 var_s5;
    s32 var_s5_4;
    s32 var_v0;
    s8 temp_v0_4;
    u8 *temp_s0;
    u8 *var_s0;
    u8 *var_s0_3;
    u8 *var_s2;
    u8 *var_s2_3;
    u32 var_s3;
    u32 var_s4;

    temp_v0 = auto_func_8004cf20();
    sp10 = temp_v0;
    if (temp_v0 == 0) {
        libapi_printf(0x80015408, arg0);
        return -1;
    }
    var_v0 = -2;
    if ((stream_read_u16le(&sp10) & 0xFFFF) == 0x7001) {
        temp_v0_2 = stream_read_s16le(&sp10);
        I(GP(0x1924)) = (s32) temp_v0_2;
        if (temp_v0_2 >= 0x401) {
            auto_large_800285b4(0x80015428, temp_v0_2);
        }
        temp_v0_3 = I(GP(0x1924));
        if (temp_v0_3 <= 0) {
            return -3;
        }
        var_s5 = 0;
        if (temp_v0_3 > 0) {
            var_s2 = (u8 *)0x801575A0;
            var_s4 = 0;
            do {
                B((u32)var_s2+0x2F) = 0;
                var_s1 = 0;
                var_s3 = var_s4;
loop_10:
                temp_s0 = var_s3 + 0x801575A0;
                SH(0x801575A0+var_s3) = stream_read_s16le(&sp10);
                SH((u32)temp_s0+0x2) = stream_read_s16le(&sp10);
                SH((u32)temp_s0+0x4) = stream_read_s16le(&sp10);
                var_s1 += 1;
                SH((u32)temp_s0+0x6) = stream_read_s16le(&sp10);
                var_s3 += 8;
                if (var_s1 < 4) {
                    goto loop_10;
                }
                SH((u32)var_s2+0x20) = stream_read_s16le(&sp10);
                SH((u32)var_s2+0x22) = stream_read_s16le(&sp10);
                B((u32)var_s2+0x39) = stream_read_u8(&sp10);
                B((u32)var_s2+0x3B) = stream_read_u8(&sp10);
                B((u32)var_s2+0x3A) = stream_read_u8(&sp10);
                temp_v0_4 = stream_read_u8(&sp10);
                B((u32)var_s2+0x38) = temp_v0_4;
                B((u32)var_s2+0x2E) = temp_v0_4;
                B((u32)var_s2+0x3C) = stream_read_u8(&sp10);
                B((u32)var_s2+0x3D) = stream_read_u8(&sp10);
                var_s1_2 = 0;
                B((u32)var_s2+0x3E) = stream_read_u8(&sp10);
                B((u32)var_s2+0x2F) = 0;
loop_12:
                B(var_s2+var_s1_2+0x24) = stream_read_s8(&sp10);
                var_s1_2 += 1;
                if (var_s1_2 < 0xA) {
                    goto loop_12;
                }
                var_s1_3 = 0;
                var_s0 = var_s2;
loop_14:
                SH((u32)var_s0+0x30) = stream_read_s16le(&sp10);
                var_s1_3 += 1;
                var_s0 += 2;
                if (var_s1_3 < 4) {
                    goto loop_14;
                }
                W((u32)var_s2+0x40) = stream_read_le32_1(&sp10);
                var_s2 += 0x68;
                var_s5 += 1;
                var_s4 += 0x68;
            } while (var_s5 < I(GP(0x1924)));
        }
        var_s5_2 = 0;
        var_s4_2 = 0;
        if (I(GP(0x1924)) > 0) {
            var_s2_2 = (s16 *)0x800A6088;
            var_s1_4 = (s16 *)0x800A6888;
            do {
                *var_s2_2 = var_s4_2;
                *var_s1_4 = var_s5_2;
                var_s1_4++;
                var_s4_2 += 1;
                var_s0_2 = (var_s4_2 * 2) + 0x800A6888;
loop_19:
                temp_v0_5 = stream_read_s16le(&sp10);
                *var_s0_2 = temp_v0_5;
                var_s0_2++;
                var_s1_4++;
                var_s4_2 += 1;
                if (temp_v0_5 >= 0) {
                    goto loop_19;
                }
                var_s5_2 += 1;
                var_s2_2++;
            } while (var_s5_2 < I(GP(0x1924)));
        }
        if (var_s4_2 > 0xDBFF) {
            auto_large_800285b4(0x80015440, var_s4_2);
        }
        if (stream_read_s16le(&sp10) != -2) {
            auto_large_800285b4(0x80015458, 0);
        }
        I(GP(0x1794)) = 0;
        I(GP(0x16FC)) = 0;
        temp_v0_6 = stream_read_s16le(&sp10);
        I(GP(0x1664)) = (s32) temp_v0_6;
        if (temp_v0_6 >= 0x11) {
            auto_large_800285b4(0x80015474, temp_v0_6);
        }
        var_s5_3 = 0;
        if (I(GP(0x1664)) > 0) {
            var_s2_3 = (u8 *)0x800C2088;
            do {
                SH((u32)var_s2_3+0x0) = 0;
                temp_v0_7 = stream_read_s16le(&sp10);
                SH((u32)var_s2_3+0x2) = temp_v0_7;
                if (temp_v0_7 >= 0x11) {
                    I(0x800F7D80) = (s32) temp_v0_7;
                    libapi_printf(0x80015488, var_s5_3, SH((u32)var_s2_3+0x2));
                    auto_large_800285b4(0x80015498, var_s5_3);
                }
                var_s1_5 = 0;
                if (SH((u32)var_s2_3+0x2) > 0) {
                    var_s0_3 = var_s2_3;
                    do {
                        SH((u32)var_s0_3+0x4) = stream_read_s16le(&sp10);
                        var_s1_5 += 1;
                        var_s0_3 += 2;
                    } while (var_s1_5 < SH((u32)var_s2_3+0x2));
                }
                temp_v1 = var_s5_3 * 2;
                var_s5_3 += 1;
                H(0x8010103A+temp_v1) = (u16) SH((u32)var_s2_3+0x4);
                var_s2_3 += 0x24;
            } while (var_s5_3 < I(GP(0x1664)));
        }
        var_s1_6 = (s16 *)0x800DBF8A;
        var_s4_3 = 0;
        var_s5_4 = 0;
        var_s6 = (s16 *)0x800F8FF8;
        do {
            var_s3_2 = var_s6;
loop_37:
            temp_v0_8 = stream_read_s16le(&sp10);
            if (temp_v0_8 != 0) {
                *var_s3_2 = (s16) ((s32) ((u32)var_s1_6 - 0x800DBF88) >> 1);
                var_s0_4 = 0;
                if (temp_v0_8 > 0) {
                    do {
                        *var_s1_6 = stream_read_s16le(&sp10);
                        var_s1_6++;
                        var_s0_4 += 1;
                        var_s4_3 += 1;
                    } while (var_s0_4 < temp_v0_8);
                }
                *var_s1_6 = -1;
                var_s1_6++;
            } else {
                *var_s3_2 = 0;
            }
            var_s3_2++;
            if ((s32) var_s3_2 < (s32) (var_s6 + 0x80)) {
                goto loop_37;
            }
            var_s5_4 += 1;
            var_s6 += 0x80;
        } while (var_s5_4 < 0x80);
        var_v0 = 0;
        if (var_s4_3 >= 0x7800) {
            auto_large_800285b4(0x800154A8, var_s4_3);
            var_v0 = 0;
        }
        /* Duplicate return node #46. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
