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
extern s32 xbuild_800490d4();
void muf_postprocess(s32 arg0) {
    u16 rect[4];
    s16 *var_s4;
    s16 *var_s4_2;
    s16 temp_s0_2;
    s16 temp_s1;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_s3_2;
    s16 var_s3_3;
    s32 *var_s2;
    s32 *var_s2_2;
    s32 temp_s0;
    s32 var_s0_2;
    s32 var_s3;
    s32 var_s3_4;
    s32 var_v0;
    u16 temp_a0;
    u16 var_s0;
    u16 var_s1;
    u16 var_v0_2;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 *var_s2_3;
    u8 *var_v1;

    if ((arg0 << 0x10) != 0) {
        var_s3 = 0;
        var_v1 = (u8 *)0x80101D90;
        do {
            var_s3 += 1;
            H((u32)var_v1+0x6) = (u16) H(0x801014F0+H((u32)var_v1+0x6)*2);
            var_v1 += 0x14;
        } while (var_s3 < 0x2DA);
        return;
    }
    var_s1 = 0x300;
    var_s0 = 0x198;
    var_s3_2 = 0;
    var_s4 = (s16 *)0x801014F0;
    var_s2 = (s32 *)0x80156F18;
    do {
        if (B(0x80176220+var_s3_2) == 1) {
            rect[0] = 0x300;
            rect[1] = var_s0;
            rect[2] = 0x100;
            rect[3] = 1;
            xbuild_800490d4(var_s3_2, -1U, &rect[0], *var_s2);
            temp_v0 = getclut(0x300U, var_s0);
            var_s0 += 1;
            *var_s4 = temp_v0;
        }
        if (var_s0 == 0x1FC) {
            auto_large_800285b4(0x80012BF8, 0);
        }
        var_s4++;
        var_s3_2 += 1;
        var_s2++;
    } while (var_s3_2 < 0x1A0);
    var_s3_3 = 0;
    var_s4_2 = (s16 *)0x801014F0;
    var_s2_2 = (s32 *)0x80156F18;
    do {
        if (B(0x80176220+var_s3_3) == 2) {
            rect[2] = 0x10;
            rect[0] = var_s1;
            rect[1] = var_s0;
            rect[3] = 1;
            xbuild_800490d4(var_s3_3, -2U, &rect[0], *var_s2_2);
            temp_v0_2 = getclut(var_s1, var_s0);
            var_s1 += 0x40;
            *var_s4_2 = temp_v0_2;
            if (var_s1 == 0x400) {
                var_s1 = 0x300;
                var_s0 += 1;
            }
            if (var_s0 == 0x1FC) {
                auto_large_800285b4(0x80012C0C, 0);
            }
        }
        var_s4_2++;
        var_s3_3 += 1;
        var_s2_2++;
    } while (var_s3_3 < 0x1A0);
    var_s3_4 = 0;
    var_s2_3 = (u8 *)0x80101D90;
    do {
        if (W((u32)var_s2_3+0x0) != 0) {
            rect[0] = H((u32)var_s2_3+0xA);
            rect[1] = H((u32)var_s2_3+0xC);
            var_s0_2 = var_s3_4 << 16;
            temp_a0 = H((u32)var_s2_3+0xE);
            rect[2] = temp_a0;
            temp_v1 = B((u32)var_s2_3+0x4);
            if (temp_v1 != 1) {
                if ((s32) temp_v1 < 2) {
                    var_s0_2 = var_s3_4 << 0x10;
                    if (temp_v1 == 0) {
                        var_v0 = (s32) (temp_a0 << 0x10) >> 0x12;
                        goto block_24;
                    }
                } else {
                    goto block_25;
                }
            } else {
                var_v0 = (s32) (temp_a0 << 0x10) >> 0x11;
block_24:
                rect[2] = (u16) var_v0;
block_25:
                var_s0_2 = var_s3_4 << 0x10;
            }
            temp_s0 = var_s0_2 >> 0x10;
            rect[3] = H((u32)var_s2_3+0x10);
            W((u32)var_s2_3+0x0) = xbuild_800490d4((s16) temp_s0, B((u32)var_s2_3+0x4), &rect[0], W((u32)var_s2_3+0x0));
            temp_s0_2 = rect[0] & 0xFFC0;
            temp_s1 = rect[1] & 0xFF00;
            H((u32)var_s2_3+0x8) = material_compute_tpage(B((u32)var_s2_3+0x4), temp_s0, temp_s0_2, temp_s1);
            H((u32)var_s2_3+0xA) = (u16) (H((u32)var_s2_3+0xA) - temp_s0_2);
            temp_v1_2 = B((u32)var_s2_3+0x4);
            H((u32)var_s2_3+0xC) = (u16) (H((u32)var_s2_3+0xC) - temp_s1);
            switch (temp_v1_2) {                    /* irregular */
            case 0:
                var_v0_2 = H((u32)var_s2_3+0xA) * 4;
block_31:
                H((u32)var_s2_3+0xA) = var_v0_2;
                break;
            case 1:
                var_v0_2 = H((u32)var_s2_3+0xA) * 2;
                goto block_31;
            }
            H((u32)var_s2_3+0x6) = (u16) H(0x801014F0+H((u32)var_s2_3+0x6)*2);
        }
        var_s3_4 += 1;
        var_s2_3 += 0x14;
    } while (var_s3_4 < 0x2DA);
}
