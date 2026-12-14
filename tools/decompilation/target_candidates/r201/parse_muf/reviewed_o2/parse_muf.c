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

extern s32 auto_large_800285b4();
extern s16 getclut();
extern s16 material_compute_tpage();
extern s32 parse_muf_fragment();
extern u16 stream_read_u16le();
extern u8 stream_read_u8();
extern s32 xbuild_800490d4();
s32 parse_muf(s32 arg0, s16 arg1) {
    u16 rect[4];
    s32 sp18;
    u16 sp20;
    s32 sp28;
    s32 var_a0;
    s16 temp_s1_2;
    s16 temp_s2_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 var_s5;
    s16 var_s6;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_4;
    s32 temp_v0_2;
    s32 temp_v0_5;
    s32 var_a1;
    s32 var_fp;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u16 temp_a1;
    u16 temp_s0_3;
    u16 temp_s1;
    u16 temp_s4;
    u16 temp_v0;
    u8 temp_s3;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 *temp_s0_5;
    u8 *temp_s2;
    u8 *temp_v0_6;
    u8 *temp_v1_3;
    u8 *temp_v1_4;

    var_s6 = 0x300;
    var_s5 = 0x198;
    sp18 = arg0;
    stream_read_u8(&sp18);
    temp_v0 = stream_read_u16le(&sp18);
    sp20 = temp_v0;
    var_fp = 0;
    if ((s32) temp_v0 > 0) {
        sp28 = (s32) arg1;
loop_2:
        temp_s3 = stream_read_u8(&sp18);
        temp_s4 = stream_read_u16le(&sp18);
        if (temp_s3 & 3) {
            var_s1 = 0x100;
            if (temp_s3 & 2) {
                var_s1 = 0x10;
            }
            temp_v0_2 = temp_s4 & 0xFFFF;
            B(0x80176220+temp_v0_2) = (s8) (temp_s3 & 3);
            W(0x80156F18 + (temp_v0_2 * 4)) = sp18;
            var_s0 = 0;
            if (var_s1 != 0) {
                do {
                    stream_read_u16le(&sp18);
                    var_s0 += 1;
                } while (var_s0 < var_s1);
            }
            if (sp28 != 0) {
                if (B(0x80176220+(temp_s4 & 0xFFFF)) == 1) {
                    if (var_s6 != 0x300) {
                        var_s6 = 0x300;
                        var_s5 += 1;
                    }
                    rect[0] = var_s6;
                    rect[1] = var_s5;
                    rect[2] = 0x100;
                    rect[3] = 1;
                    temp_s0 = temp_s4 & 0xFFFF;
                    xbuild_800490d4((s16) temp_s4, -1U, &rect[0], W(0x80156F18 + (temp_s0 * 4)));
                    H(0x801014F0+temp_s0*2) = getclut(var_s6, var_s5);
                    temp_v0_3 = var_s5 + 1;
                    var_s5 = temp_v0_3;
                    var_a1 = 0;
                    if (temp_v0_3 >= 0x200) {
                        var_a0 = 0x800148F8;
                        goto block_33;
                    }
                } else {
                    temp_s0_2 = temp_s4 & 0xFFFF;
                    if (B(0x80176220+temp_s0_2) == 2) {
                        rect[0] = var_s6;
                        rect[1] = var_s5;
                        rect[2] = 0x10;
                        rect[3] = 1;
                        xbuild_800490d4((s16) temp_s4, -2U, &rect[0], W(0x80156F18 + (temp_s0_2 * 4)));
                        H(0x801014F0+temp_s0_2*2) = getclut(var_s6, var_s5);
                        temp_v0_4 = var_s6 + 0x40;
                        var_s6 = temp_v0_4;
                        var_v0_2 = var_s5 << 0x10;
                        if (temp_v0_4 == 0x400) {
                            var_s6 = 0x300;
                            var_s5 += 1;
                            var_v0_2 = var_s5 << 0x10;
                        }
                        var_a1 = 0;
                        if ((var_v0_2 >> 0x10) == 0x200) {
                            var_a0 = 0x8001490C;
                            goto block_33;
                        }
                    }
                }
            }
            goto block_34;
        }
        temp_s1 = stream_read_u16le(&sp18);
        temp_s0_3 = stream_read_u16le(&sp18);
        temp_a1 = stream_read_u16le(&sp18);
        temp_v0_5 = (temp_s4 & 0xFFFF) * 0x14;
        temp_s2 = temp_v0_5 + 0x80101D90;
        H((u32)temp_s2+0xE) = temp_s1;
        H((u32)temp_s2+0x10) = temp_s0_3;
        B((u32)temp_s2+0x5) = (s8) temp_a1;
        B((u32)temp_s2+0x4) = temp_s3;
        if ((temp_a1 & 0xFFFF) == 1) {
            var_v0 = parse_muf_fragment(&sp18, temp_a1);
            if (var_v0 >= 0) {
                W(0x80101D90 + temp_v0_5) = (s32) W(GP(0x15F4));
                H((u32)temp_s2+0x6) = (u16) H(0x800A5E36+0x0);
                H((u32)temp_s2+0xA) = (u16) H(0x800A5E36-0x6);
                H((u32)temp_s2+0xC) = (u16) H(0x800A5E36-0x4);
                B((u32)temp_s2+0x4) = (u8) B(0x800A5E36-0x12);
                if (sp28 != 0) {
                    temp_v0_6 = ((temp_s4 & 0xFFFF) * 0x14) + 0x80101D90;
                    rect[0] = H((u32)temp_v0_6+0xA);
                    rect[1] = H((u32)temp_v0_6+0xC);
                    rect[2] = H((u32)temp_v0_6+0xE);
                    temp_v1 = B((u32)temp_v0_6+0x4);
                    switch (temp_v1) {              /* switch 1; irregular */
                    case 0:                         /* switch 1 */
                        var_v0_3 = (s32) ((rect[2] + 3) << 0x10) >> 0x12;
block_26:
                        rect[2] = (u16) var_v0_3;
                        break;
                    case 1:                         /* switch 1 */
                        var_v0_3 = (s32) ((rect[2] + 1) << 0x10) >> 0x11;
                        goto block_26;
                    }
                    temp_s0_4 = (temp_s4 & 0xFFFF) * 0x14;
                    temp_s0_5 = temp_s0_4 + 0x80101D90;
                    rect[3] = H((u32)temp_s0_5+0x10);
                    W(0x80101D90 + temp_s0_4) = xbuild_800490d4((s16) temp_s4, B((u32)temp_s0_5+0x4), (s16 *) &rect[0], W(0x80101D90 + temp_s0_4));
                    temp_s1_2 = rect[0] & 0xFFC0;
                    temp_s2_2 = rect[1] & 0xFF00;
                    H((u32)temp_s0_5+0x8) = material_compute_tpage(B((u32)temp_s0_5+0x4), (s16) temp_s4, temp_s1_2, temp_s2_2);
                    H((u32)temp_s0_5+0xA) = (u16) (H((u32)temp_s0_5+0xA) - temp_s1_2);
                    H((u32)temp_s0_5+0xC) = (u16) (H((u32)temp_s0_5+0xC) - temp_s2_2);
                    temp_v1_2 = B((u32)temp_s0_5+0x4);
                    switch (temp_v1_2) {            /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        temp_v1_3 = ((temp_s4 & 0xFFFF) * 0x14) + 0x80101D90;
                        H((u32)temp_v1_3+0xA) = (u16) (H((u32)temp_v1_3+0xA) * 4);
                        break;
                    case 1:                         /* switch 2 */
                        temp_v1_4 = ((temp_s4 & 0xFFFF) * 0x14) + 0x80101D90;
                        H((u32)temp_v1_4+0xA) = (u16) (H((u32)temp_v1_4+0xA) * 2);
                        break;
                    }
                }
                goto block_34;
            }
        } else {
            var_a0 = 0x80014920;
            var_a1 = temp_a1 & 0xFFFF;
block_33:
            auto_large_800285b4(var_a0, var_a1);
block_34:
            var_fp += 1;
            if (var_fp >= (s32) sp20) {
                goto block_35;
            }
            goto loop_2;
        }
    } else {
block_35:
        var_v0 = 0;
    }
    return var_v0;
}
