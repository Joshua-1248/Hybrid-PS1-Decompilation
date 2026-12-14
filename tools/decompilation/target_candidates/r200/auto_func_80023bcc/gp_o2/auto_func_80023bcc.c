/* R200 C89 reconstruction candidate; not a verified match. Derived from R188 M2C and retail instruction review. */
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

extern volatile u32 gp_w_1758 __asm__("5976($gp)");
extern volatile u32 gp_w_18ac __asm__("6316($gp)");
extern volatile u32 gp_w_18a0 __asm__("6304($gp)");
extern volatile u32 gp_w_1820 __asm__("6176($gp)");
extern volatile u32 gp_w_1920 __asm__("6432($gp)");
extern volatile u32 gp_w_1934 __asm__("6452($gp)");
extern volatile u32 gp_w_170c __asm__("5900($gp)");
extern volatile u32 gp_w_176c __asm__("5996($gp)");
extern volatile u32 gp_w_187c __asm__("6268($gp)");
extern volatile u32 gp_w_1824 __asm__("6180($gp)");
extern volatile u16 gp_h_14e4 __asm__("5348($gp)");
extern volatile u16 gp_h_14e0 __asm__("5344($gp)");
extern volatile u16 gp_h_18b0 __asm__("6320($gp)");
extern volatile u16 gp_h_17a2 __asm__("6050($gp)");
extern volatile u16 gp_h_1850 __asm__("6224($gp)");
extern volatile u16 gp_h_1730 __asm__("5936($gp)");
extern volatile u16 gp_h_1704 __asm__("5892($gp)");
extern volatile u16 gp_h_18ec __asm__("6380($gp)");
extern s32 auto_switch_8006b550();
extern s32 split_8003308c();
void auto_func_80023bcc(void) {
    s16 *var_t1;
    s16 *var_t2;
    s16 temp_a0;
    s16 temp_a0_5;
    s16 temp_v0;
    s16 var_a2_2;
    s32 temp_a0_2;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t0;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_v0;
    s8 temp_a0_3;
    s8 temp_a1;
    s8 var_a2;
    u8 *temp_a0_4;
    u8 *temp_v0_3;
    u8 *var_a1;
    u8 *var_a1_2;

    auto_switch_8006b550();
    split_8003308c(SH(0x800DBED2));
    I(0x80156E50) = -1;
    I(0x80156E88) = -1;
    I(0x80156ED0) = 0x100;
    I(0x80156E40) = 0;
    I(0x80156E48) = 0;
    I(0x80156E4C) = 0;
    I(0x80156E54) = 0;
    I(0x80156E44) = 0;
    I(0x80156E58) = 0;
    I(0x80156E5C) = 0;
    I(0x80156E60) = 0;
    I(0x80156E64) = 0;
    I(0x80156E68) = 0;
    I(0x80156E6C) = 0;
    I(0x80156E70) = 0;
    I(0x80156E74) = 0;
    I(0x80156E78) = 0;
    I(0x80156E7C) = 0;
    I(0x80156E8C) = 0;
    I(0x80156E90) = 0;
    I(0x80156E98) = 0;
    I(0x80156E84) = 0;
    I(0x80156E80) = 0;
    I(0x80156EA8) = 0;
    I(0x80156E9C) = 0;
    I(0x80156DC0) = 0;
    I(0x80156ECC) = 0;
    I(0x80156ED4) = 0;
    I(0x80156EA4) = 0;
    I(0x80156EC8) = 0;
    I(0x80156ED8) = 0;
    I(0x80156EE8) = 0;
    var_t3 = 4;
    if (SH(0x8009E824) == 8) {
        I(0x80156ED8) = 1;
        var_v0 = 0xF;
        if (SH(0x8009E764) == 0) {
            var_v0 = 0x14;
        }
        I(0x80156EBC) = var_v0;
        I(0x80156EC0) = 0x3B;
        I(0x80156EC4) = 0x3B;
        var_t3 = 4;
    }
    temp_a0 = SH(0x800EE2EE);
    gp_w_1758 = 8;
    I(0x80156EE0) = 0;
    I(0x80156EE4) = 0;
    I(0x8009E90C) = 0;
    I(0x8009E91C) = 0;
    gp_w_18ac = 0;
    gp_w_18a0 = 0;
    gp_w_1820 = 0;
    gp_w_1920 = 0;
    gp_w_1934 = 0;
    gp_w_170c = 0;
    gp_w_176c = 0;
    gp_w_187c = 0;
    gp_w_1824 = -1;
    gp_h_14e4 = 0;
    gp_h_14e0 = 0;
    gp_h_18b0 = 7;
    gp_h_17a2 = 1;
    I(0x80156EAC) = 0;
    I(0x80156EB0) = 0;
    I(0x80156EB4) = 0;
    I(0x80156EB8) = 0;
    var_a1 = (u8 *)0x8008973C;
    gp_h_1850 = 0;
    gp_h_1730 = 0;
    gp_h_1704 = 0;
    gp_h_18ec = B(0x80089C94+I(0x80156DBC)*64);
    temp_v1 = I(0x800EE2FC) + (I(0x8008F91C+temp_a0*4) << 7);
    I(0x80156EEC) = temp_v1;
    I(0x80156EF4) = temp_v1;
    temp_v1_2 = I(0x800EE300) + (I(0x8008F91C+((0x400-temp_a0)&0xFFF)*4) << 7);
    I(0x80156EF0) = temp_v1_2;
    I(0x80156EF8) = temp_v1_2;
    I(0x80156EFC) = 0;
    do {
        if ((H((u32)var_a1+0x12) != 0) && (SB((u32)var_a1+0xB) > 0)) {
            temp_a0_2 = SB((u32)var_a1+0x10) * 2;
            SH(0x800DB638+temp_a0_2) = (u16) (SH(0x800DB638+temp_a0_2) + (s8) SB((u32)var_a1+0x9));
        }
        var_t3 += 1;
        var_a1 += 0x2C;
    } while (var_t3 < 0x18);
    var_t3_2 = 0;
    var_t2 = (s16 *)0x80089C0C;
    var_t1 = (s16 *)0x800DB638;
    do {
        if (*var_t2 < *var_t1) {
            var_t0 = 0x18;
            var_a1_2 = (u8 *)0x80089AAC;
            do {
                if ((H((u32)var_a1_2+0x12) != 0) && (SB((u32)var_a1_2+0x10) == var_t3_2)) {
                    temp_a0_3 = SB((u32)var_a1_2+0xB);
                    if (temp_a0_3 > 0) {
                        var_a2 = *var_t1 - *var_t2;
                        if (temp_a0_3 < var_a2) {
                            var_a2 = temp_a0_3;
                        }
                        SB((u32)var_a1_2+0x9) = var_a2;
                        *var_t1 = (u16) *var_t1 - var_a2;
                    }
                }
                var_t0 -= 1;
                var_a1_2 -= 0x2C;
            } while (var_t0 >= 4);
            temp_v0 = *var_t2;
            if (temp_v0 < *var_t1) {
                *var_t1 = temp_v0;
            }
        }
        var_t2++;
        var_t3_2 += 1;
        var_t1++;
    } while (var_t3_2 < 8);
    temp_a0_4 = PTR(0x8008968C)+I(0x80156DBC)*0x2C;
    temp_a1 = SB((u32)temp_a0_4+0xB);
    if (temp_a1 > 0) {
        temp_v0_2 = SB((u32)temp_a0_4+0x10) * 2;
        temp_a0_5 = SH(0x800DB638+temp_v0_2);
        var_a2_2 = temp_a1 - SB((u32)temp_a0_4+0x9);
        if (temp_a0_5 < var_a2_2) {
            var_a2_2 = temp_a0_5;
        }
        SH(0x800DB638+temp_v0_2) = (s16) (temp_a0_5 - var_a2_2);
        temp_v0_3 = PTR(0x8008968C)+I(0x80156DBC)*0x2C;
        SB((u32)temp_v0_3+0x9) = (u8) (SB((u32)temp_v0_3+0x9) + var_a2_2);
    }
}
