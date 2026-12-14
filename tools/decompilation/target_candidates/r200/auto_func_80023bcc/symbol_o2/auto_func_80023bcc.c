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

extern u8 data_800dbed2[];
extern u8 data_80156e50[];
extern u8 data_80156e88[];
extern u8 data_80156ed0[];
extern u8 data_80156e40[];
extern u8 data_80156e48[];
extern u8 data_80156e4c[];
extern u8 data_80156e54[];
extern u8 data_80156e44[];
extern u8 data_80156e58[];
extern u8 data_80156e5c[];
extern u8 data_80156e60[];
extern u8 data_80156e64[];
extern u8 data_80156e68[];
extern u8 data_80156e6c[];
extern u8 data_80156e70[];
extern u8 data_80156e74[];
extern u8 data_80156e78[];
extern u8 data_80156e7c[];
extern u8 data_80156e8c[];
extern u8 data_80156e90[];
extern u8 data_80156e98[];
extern u8 data_80156e84[];
extern u8 data_80156e80[];
extern u8 data_80156ea8[];
extern u8 data_80156e9c[];
extern u8 data_80156dc0[];
extern u8 data_80156ecc[];
extern u8 data_80156ed4[];
extern u8 data_80156ea4[];
extern u8 data_80156ec8[];
extern u8 data_80156ed8[];
extern u8 data_80156ee8[];
extern u8 data_8009e824[];
extern u8 data_8009e764[];
extern u8 data_80156ebc[];
extern u8 data_80156ec0[];
extern u8 data_80156ec4[];
extern u8 data_800ee2ee[];
extern u8 data_80156ee0[];
extern u8 data_80156ee4[];
extern u8 data_8009e90c[];
extern u8 data_8009e91c[];
extern u8 data_80156eac[];
extern u8 data_80156eb0[];
extern u8 data_80156eb4[];
extern u8 data_80156eb8[];
extern u8 data_8008973c[];
extern u8 data_80089c94[];
extern u8 data_80156dbc[];
extern u8 data_800ee2fc[];
extern u8 data_8008f91c[];
extern u8 data_80156eec[];
extern u8 data_80156ef4[];
extern u8 data_800ee300[];
extern u8 data_80156ef0[];
extern u8 data_80156ef8[];
extern u8 data_80156efc[];
extern u8 data_800db638[];
extern u8 data_80089c0c[];
extern u8 data_80089aac[];
extern u8 data_8008968c[];
extern u32 gp_w_1758 __asm__("5976($gp)");
extern u32 gp_w_18ac __asm__("6316($gp)");
extern u32 gp_w_18a0 __asm__("6304($gp)");
extern u32 gp_w_1820 __asm__("6176($gp)");
extern u32 gp_w_1920 __asm__("6432($gp)");
extern u32 gp_w_1934 __asm__("6452($gp)");
extern u32 gp_w_170c __asm__("5900($gp)");
extern u32 gp_w_176c __asm__("5996($gp)");
extern u32 gp_w_187c __asm__("6268($gp)");
extern u32 gp_w_1824 __asm__("6180($gp)");
extern u16 gp_h_14e4 __asm__("5348($gp)");
extern u16 gp_h_14e0 __asm__("5344($gp)");
extern u16 gp_h_18b0 __asm__("6320($gp)");
extern u16 gp_h_17a2 __asm__("6050($gp)");
extern u16 gp_h_1850 __asm__("6224($gp)");
extern u16 gp_h_1730 __asm__("5936($gp)");
extern u16 gp_h_1704 __asm__("5892($gp)");
extern u16 gp_h_18ec __asm__("6380($gp)");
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
    split_8003308c(SH(((u32)data_800dbed2)));
    I(((u32)data_80156e50)) = -1;
    I(((u32)data_80156e88)) = -1;
    I(((u32)data_80156ed0)) = 0x100;
    I(((u32)data_80156e40)) = 0;
    I(((u32)data_80156e48)) = 0;
    I(((u32)data_80156e4c)) = 0;
    I(((u32)data_80156e54)) = 0;
    I(((u32)data_80156e44)) = 0;
    I(((u32)data_80156e58)) = 0;
    I(((u32)data_80156e5c)) = 0;
    I(((u32)data_80156e60)) = 0;
    I(((u32)data_80156e64)) = 0;
    I(((u32)data_80156e68)) = 0;
    I(((u32)data_80156e6c)) = 0;
    I(((u32)data_80156e70)) = 0;
    I(((u32)data_80156e74)) = 0;
    I(((u32)data_80156e78)) = 0;
    I(((u32)data_80156e7c)) = 0;
    I(((u32)data_80156e8c)) = 0;
    I(((u32)data_80156e90)) = 0;
    I(((u32)data_80156e98)) = 0;
    I(((u32)data_80156e84)) = 0;
    I(((u32)data_80156e80)) = 0;
    I(((u32)data_80156ea8)) = 0;
    I(((u32)data_80156e9c)) = 0;
    I(((u32)data_80156dc0)) = 0;
    I(((u32)data_80156ecc)) = 0;
    I(((u32)data_80156ed4)) = 0;
    I(((u32)data_80156ea4)) = 0;
    I(((u32)data_80156ec8)) = 0;
    I(((u32)data_80156ed8)) = 0;
    I(((u32)data_80156ee8)) = 0;
    var_t3 = 4;
    if (SH(((u32)data_8009e824)) == 8) {
        I(((u32)data_80156ed8)) = 1;
        var_v0 = 0xF;
        if (SH(((u32)data_8009e764)) == 0) {
            var_v0 = 0x14;
        }
        I(((u32)data_80156ebc)) = var_v0;
        I(((u32)data_80156ec0)) = 0x3B;
        I(((u32)data_80156ec4)) = 0x3B;
        var_t3 = 4;
    }
    temp_a0 = SH(((u32)data_800ee2ee));
    gp_w_1758 = 8;
    I(((u32)data_80156ee0)) = 0;
    I(((u32)data_80156ee4)) = 0;
    I(((u32)data_8009e90c)) = 0;
    I(((u32)data_8009e91c)) = 0;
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
    I(((u32)data_80156eac)) = 0;
    I(((u32)data_80156eb0)) = 0;
    I(((u32)data_80156eb4)) = 0;
    I(((u32)data_80156eb8)) = 0;
    var_a1 = (u8 *)((u32)data_8008973c);
    gp_h_1850 = 0;
    gp_h_1730 = 0;
    gp_h_1704 = 0;
    gp_h_18ec = B(((u32)data_80089c94)+I(((u32)data_80156dbc))*64);
    temp_v1 = I(((u32)data_800ee2fc)) + (I(((u32)data_8008f91c)+temp_a0*4) << 7);
    I(((u32)data_80156eec)) = temp_v1;
    I(((u32)data_80156ef4)) = temp_v1;
    temp_v1_2 = I(((u32)data_800ee300)) + (I(((u32)data_8008f91c)+((0x400-temp_a0)&0xFFF)*4) << 7);
    I(((u32)data_80156ef0)) = temp_v1_2;
    I(((u32)data_80156ef8)) = temp_v1_2;
    I(((u32)data_80156efc)) = 0;
    do {
        if ((H((u32)var_a1+0x12) != 0) && (SB((u32)var_a1+0xB) > 0)) {
            temp_a0_2 = SB((u32)var_a1+0x10) * 2;
            SH(((u32)data_800db638)+temp_a0_2) = (u16) (SH(((u32)data_800db638)+temp_a0_2) + (s8) SB((u32)var_a1+0x9));
        }
        var_t3 += 1;
        var_a1 += 0x2C;
    } while (var_t3 < 0x18);
    var_t3_2 = 0;
    var_t2 = (s16 *)((u32)data_80089c0c);
    var_t1 = (s16 *)((u32)data_800db638);
    do {
        if (*var_t2 < *var_t1) {
            var_t0 = 0x18;
            var_a1_2 = (u8 *)((u32)data_80089aac);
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
    temp_a0_4 = PTR(((u32)data_8008968c))+I(((u32)data_80156dbc))*0x2C;
    temp_a1 = SB((u32)temp_a0_4+0xB);
    if (temp_a1 > 0) {
        temp_v0_2 = SB((u32)temp_a0_4+0x10) * 2;
        temp_a0_5 = SH(((u32)data_800db638)+temp_v0_2);
        var_a2_2 = temp_a1 - SB((u32)temp_a0_4+0x9);
        if (temp_a0_5 < var_a2_2) {
            var_a2_2 = temp_a0_5;
        }
        SH(((u32)data_800db638)+temp_v0_2) = (s16) (temp_a0_5 - var_a2_2);
        temp_v0_3 = PTR(((u32)data_8008968c))+I(((u32)data_80156dbc))*0x2C;
        SB((u32)temp_v0_3+0x9) = (u8) (SB((u32)temp_v0_3+0x9) + var_a2_2);
    }
}
