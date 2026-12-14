/* R202: preliminary typed C reconstruction. Not a runtime replacement.
 * Field widths/types inferred by M2C; unresolved calling conventions,
 * stack aliases, delay-slot effects, and arithmetic still need review.
 */
typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef signed short s16;
typedef unsigned int u32; typedef signed int s32;
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))
#define NULL ((void *)0)
#define saved_reg_gp ((void *)0x8009D054U)
extern M2C_UNK SetDrawMode();

void auto_trap_8005647c(s32 arg0, s32 arg1, s32 arg2, u16 arg3) {
    u16 sp18;
    s16 temp_a2_2;
    s16 temp_a2_3;
    s16 temp_fp;
    s16 temp_s6;
    s16 temp_v0_3;
    s16 temp_v1_2;
    s16 var_s3;
    s32 temp_a2;
    s32 temp_lo;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_t3;
    u16 temp_a1;
    u16 temp_a1_3;
    u8 temp_s1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a1_2;
    void *temp_a1_4;
    void *temp_a3;
    void *temp_a3_2;
    void *temp_s4;
    void *temp_s4_2;
    void *temp_v0_2;

    temp_v0 = arg0 * 0xC;
    temp_v0_2 = temp_v0 + 0x8008C0A4;
    temp_s1 = M2C_FIELD(temp_v0_2, u8 *, 8);
    var_s3 = M2C_FIELD((0x8008C0A4 + temp_v0), s16 *, 0);
    temp_s2 = M2C_FIELD(temp_v0_2, s32 *, 4);
    temp_fp = M2C_FIELD(temp_v0_2, s16 *, 2);
    temp_s6 = M2C_FIELD(temp_v0_2, s16 *, 0xA);
    temp_s4 = M2C_FIELD((void **)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_s4 + 0xC);
    SetDrawMode(temp_s4, 1, 1, 0, 0);
    temp_a0 = M2C_FIELD((void **)0x8009E78C, void **, 0);
    M2C_FIELD(temp_s4, s32 *, 0) = (s32) ((M2C_FIELD(temp_s4, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0, s32 *, 0x7C) & 0xFFFFFF));
    M2C_FIELD(temp_a0, s32 *, 0x7C) = (s32) ((M2C_FIELD(temp_a0, s32 *, 0x7C) & 0xFF000000) | ((s32) temp_s4 & 0xFFFFFF));
    temp_a2 = arg2 >> 1;
    temp_v1 = (s32) (arg2 * temp_s6) >> 9;
    temp_a0_2 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a0_2 + 0x28);
    M2C_FIELD(temp_a0_2, s8 *, 3) = 9;
    M2C_FIELD(temp_a0_2, s32 *, 4) = (s32) M2C_FIELD(((arg1 * 4) + 0x80090000), s32 *, 0x6C3C);
    temp_v0_3 = 0xA0 - temp_a2;
    M2C_FIELD(temp_a0_2, s16 *, 8) = temp_v0_3;
    temp_a1 = arg3 - temp_v1;
    M2C_FIELD(temp_a0_2, u16 *, 0xA) = temp_a1;
    temp_a2_2 = temp_a2 + 0xA0;
    M2C_FIELD(temp_a0_2, s16 *, 0x10) = temp_a2_2;
    M2C_FIELD(temp_a0_2, u16 *, 0x12) = temp_a1;
    M2C_FIELD(temp_a0_2, s16 *, 0x18) = temp_v0_3;
    temp_v1_2 = arg3 + temp_v1;
    M2C_FIELD(temp_a0_2, s16 *, 0x1A) = temp_v1_2;
    M2C_FIELD(temp_a0_2, s16 *, 0x20) = temp_a2_2;
    M2C_FIELD(temp_a0_2, s16 *, 0x22) = temp_v1_2;
    M2C_FIELD(temp_a0_2, s8 *, 0xC) = (s8) M2C_FIELD((void *)0x801031AE, u16 *, 0);
    M2C_FIELD(temp_a0_2, s8 *, 0xD) = (s8) M2C_FIELD((void *)0x801031AE, u16 *, 2);
    M2C_FIELD(temp_a0_2, s8 *, 0x14) = (s8) (((u8) M2C_FIELD((void *)0x801031AE, u16 *, 0) + M2C_FIELD((void *)0x801031AE, u8 *, 4)) - 1);
    M2C_FIELD(temp_a0_2, s8 *, 0x15) = (s8) M2C_FIELD((void *)0x801031AE, u16 *, 2);
    M2C_FIELD(temp_a0_2, s8 *, 0x1C) = (s8) M2C_FIELD((void *)0x801031AE, u16 *, 0);
    M2C_FIELD(temp_a0_2, s8 *, 0x1D) = (s8) (((u8) M2C_FIELD((void *)0x801031AE, u16 *, 2) + M2C_FIELD((void *)0x801031AE, u8 *, 6)) - 1);
    M2C_FIELD(temp_a0_2, s8 *, 0x24) = (s8) (((u8) M2C_FIELD((void *)0x801031AE, u16 *, 0) + M2C_FIELD((void *)0x801031AE, u8 *, 4)) - 1);
    M2C_FIELD(temp_a0_2, s8 *, 0x25) = (s8) (((u8) M2C_FIELD((void *)0x801031AE, u16 *, 2) + M2C_FIELD((void *)0x801031AE, u8 *, 6)) - 1);
    M2C_FIELD(temp_a0_2, s8 *, 7) = 0x2E;
    M2C_FIELD(temp_a0_2, s16 *, 0x16) = (s16) ((M2C_FIELD((void *)0x801031AE, u16 *, -2) & 0xFF9F) | 0x20);
    M2C_FIELD(temp_a0_2, u16 *, 0xE) = (u16) M2C_FIELD((void *)0x801031AE, u16 *, -4);
    temp_a1_2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a0_2, s32 *, 0) = (s32) ((M2C_FIELD(temp_a0_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_2, s32 *, 0x7C) & 0xFFFFFF));
    M2C_FIELD(temp_a1_2, s32 *, 0x7C) = (s32) ((M2C_FIELD(temp_a1_2, s32 *, 0x7C) & 0xFF000000) | ((s32) temp_a0_2 & 0xFFFFFF));
    temp_lo = 0x1000 / (s32) temp_s1;
    temp_s2_2 = (s32) (temp_s2 * arg2) >> 0x10;
    var_t3 = 0;
    temp_s0 = arg1 * 4;
    sp18 = arg3;
loop_1:
    temp_s3 = var_s3 & 0xFFF;
    temp_v1_3 = (temp_s3 + temp_fp) & 0xFFF;
    temp_a3 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a3 + 0x1C);
    M2C_FIELD(temp_a3, s8 *, 3) = 6;
    M2C_FIELD(temp_a3, s32 *, 4) = (s32) M2C_FIELD((0x80096C3C + temp_s0), s32 *, 0);
    M2C_FIELD(temp_a3, s8 *, 0xC) = (s32) M2C_FIELD((0x80096C50 + temp_s0), s32 *, 0);
    M2C_FIELD(temp_a3, s8 *, 0x14) = (s32) M2C_FIELD((0x80096C64 + temp_s0), s32 *, 0);
    M2C_FIELD(temp_a3, s8 *, 7) = 0x32;
    M2C_FIELD(temp_a3, s16 *, 8) = 0xA0;
    M2C_FIELD(temp_a3, u16 *, 0xA) = arg3;
    temp_a2_3 = ((s32) (arg2 * M2C_FIELD((0x8008F91C + (temp_s3 * 4)), s32 *, 0)) >> 0x10) + 0xA0;
    M2C_FIELD(temp_a3, s16 *, 0x10) = temp_a2_3;
    temp_a1_3 = arg3 + ((s32) (((s32) (arg2 * M2C_FIELD((0x8008F91C + (((0x400 - temp_s3) & 0xFFF) * 4)), s32 *, 0)) >> 0x10) * temp_s6) >> 8);
    M2C_FIELD(temp_a3, u16 *, 0x12) = temp_a1_3;
    M2C_FIELD(temp_a3, s16 *, 0x18) = (s16) (((s32) (temp_s2_2 * M2C_FIELD((0x8008F91C + (temp_v1_3 * 4)), s32 *, 0)) >> 0x10) + 0xA0);
    M2C_FIELD(temp_a3, s16 *, 0x1A) = (s16) (arg3 + ((s32) (((s32) (temp_s2_2 * M2C_FIELD((0x8008F91C + (((0x400 - temp_v1_3) & 0xFFF) * 4)), s32 *, 0)) >> 0x10) * temp_s6) >> 8));
    temp_a0_3 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_3, s32 *, 0x7C) & 0xFFFFFF));
    M2C_FIELD(temp_a0_3, s32 *, 0x7C) = (s32) ((M2C_FIELD(temp_a0_3, s32 *, 0x7C) & 0xFF000000) | ((s32) temp_a3 & 0xFFFFFF));
    temp_v1_4 = (temp_s3 - temp_fp) & 0xFFF;
    temp_a3_2 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a3_2 + 0x1C);
    M2C_FIELD(temp_a3_2, s8 *, 3) = 6;
    M2C_FIELD(temp_a3_2, s32 *, 4) = (s32) M2C_FIELD((0x80096C3C + temp_s0), s32 *, 0);
    M2C_FIELD(temp_a3_2, s8 *, 0xC) = (s32) M2C_FIELD((0x80096C50 + temp_s0), s32 *, 0);
    M2C_FIELD(temp_a3_2, s8 *, 0x14) = (s32) M2C_FIELD((0x80096C64 + temp_s0), s32 *, 0);
    M2C_FIELD(temp_a3_2, s8 *, 7) = 0x32;
    M2C_FIELD(temp_a3_2, s16 *, 8) = 0xA0;
    M2C_FIELD(temp_a3_2, u16 *, 0xA) = sp18;
    M2C_FIELD(temp_a3_2, s16 *, 0x10) = temp_a2_3;
    M2C_FIELD(temp_a3_2, u16 *, 0x12) = temp_a1_3;
    M2C_FIELD(temp_a3_2, s16 *, 0x18) = (s16) (((s32) (temp_s2_2 * M2C_FIELD((0x8008F91C + (temp_v1_4 * 4)), s32 *, 0)) >> 0x10) + 0xA0);
    M2C_FIELD(temp_a3_2, s16 *, 0x1A) = (s16) (arg3 + ((s32) (((s32) (temp_s2_2 * M2C_FIELD((0x8008F91C + (((0x400 - temp_v1_4) & 0xFFF) * 4)), s32 *, 0)) >> 0x10) * temp_s6) >> 8));
    temp_a0_4 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3_2, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_4, s32 *, 0x7C) & 0xFFFFFF));
    M2C_FIELD(temp_a0_4, s32 *, 0x7C) = (s32) ((M2C_FIELD(temp_a0_4, s32 *, 0x7C) & 0xFF000000) | ((s32) temp_a3_2 & 0xFFFFFF));
    var_t3 += temp_lo;
    var_s3 = temp_s3 + temp_lo;
    if (var_t3 < 0x1000) {
        goto loop_1;
    }
    temp_s4_2 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_s4_2 + 0xC);
    SetDrawMode(temp_s4_2, 1, 1, 0x20, 0);
    temp_a1_4 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_s4_2, s32 *, 0) = (s32) ((M2C_FIELD(temp_s4_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_4, s32 *, 0x7C) & 0xFFFFFF));
    M2C_FIELD(temp_a1_4, s32 *, 0x7C) = (s32) ((M2C_FIELD(temp_a1_4, s32 *, 0x7C) & 0xFF000000) | ((s32) temp_s4_2 & 0xFFFFFF));
    return;
}
