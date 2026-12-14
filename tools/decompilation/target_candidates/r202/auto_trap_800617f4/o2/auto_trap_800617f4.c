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
extern s32 auto_func_800445e8();
extern s32 recovered_func_8005e444();
extern M2C_UNK xbuild_80063f44();
extern s16 xbuild_800642a8();

s32 auto_trap_800617f4(void *arg0, void **arg1) {
    s16 hit_xyz[4];
    s16 projected_points[8];
    s32 sp60;
    M2C_UNK sp64;
    M2C_UNK sp68;
    void *sp6C;
    s32 sp70;
    M2C_UNK *var_a0_2;
    M2C_UNK *var_a3;
    s16 *var_t3;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_s3_2;
    s16 temp_s4;
    s16 temp_s5;
    s16 temp_s6;
    s16 temp_s7;
    s16 temp_v0;
    s16 temp_v1_4;
    s16 var_a0;
    s16 var_a1;
    s16 var_t0;
    s16 var_v1;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_lo;
    s32 temp_s3;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_v1_3;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s1;
    s32 var_s2;
    s32 var_t0_2;
    s32 var_t2;
    s32 var_t2_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    u16 temp_v1;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1_2;

    M2C_FIELD(arg1, void **, 0) = NULL;
    temp_v1 = M2C_FIELD(arg0, u16 *, 0x44);
    temp_s5 = M2C_FIELD(arg0, s16 *, 0x14);
    temp_s6 = M2C_FIELD(arg0, s16 *, 0x16);
    temp_s7 = M2C_FIELD(arg0, s16 *, 0x18);
    temp_s2 = M2C_FIELD(arg0, s16 *, 0x3A);
    temp_s4 = M2C_FIELD(arg0, s16 *, 0x3E);
    temp_s1 = M2C_FIELD(arg0, s16 *, 0x42);
    if (temp_v1 & 0xF) {
        goto block_7;
    }
    var_v0_2 = temp_s5 < temp_s2;
    if (temp_v1 == 0) {
        goto block_8;
    }
    temp_s3 = M2C_FIELD(arg0, s16 *, 0x6E) - M2C_FIELD(arg0, s16 *, 0x6A);
    var_v0 = 1;
    if (temp_s3 < 0) {
        goto block_53;
    }
    temp_t0 = (s32) (temp_s3 * M2C_FIELD(arg0, s16 *, 0x50)) >> 7;
    if (temp_t0 <= 0) {
        goto block_21;
    }
    temp_lo = (s32) (((s32) ((M2C_FIELD(arg0, s16 *, 0x4E) << 9) * temp_s3) >> 0x10) << 0x10) / temp_t0;
    temp_a0 = M2C_FIELD(arg0, s16 *, 0x52);
    sp60 = temp_lo;
    if (recovered_func_8005e444(temp_s2, temp_s4, temp_s2 + ((s32) (M2C_FIELD(((temp_a0 * 4) + 0x80090000), s32 *, -0x6E4) * temp_t0) >> 0x10), temp_s4 + ((s32) (M2C_FIELD(((((0x400 - temp_a0) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4) * temp_t0) >> 0x10), (s32) temp_s1, temp_s1 + ((s32) (temp_lo * temp_t0) >> 0x10), (s32) M2C_FIELD(arg0, s16 *, 0x12), M2C_FIELD(arg0, s32 *, 0x24), &sp60, temp_t0, 0, 0, 0, &sp64, &sp68, hit_xyz, 0, &sp6C) != 1) {
        goto block_6;
    }
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) ((s32) (auto_func_800445e8(hit_xyz[0] - temp_s2, hit_xyz[2] - temp_s4) << 7) / (s16) M2C_FIELD(arg0, s16 *, 0x50));
    goto block_7;
block_6:
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) temp_s3;
block_7:
    var_v0_2 = temp_s5 < temp_s2;
block_8:
    var_a0 = temp_s5;
    if (var_v0_2 == 0) {
        goto block_10;
    }
    var_a1 = temp_s2;
    goto block_11;
block_10:
    var_a0 = temp_s2;
    var_a1 = temp_s5;
block_11:
    var_v1 = temp_s6;
    if (temp_s6 >= temp_s4) {
        goto block_13;
    }
    var_t0 = temp_s4;
    goto block_14;
block_13:
    var_v1 = temp_s4;
    var_t0 = temp_s6;
block_14:
    temp_s3_2 = M2C_FIELD(arg0, s16 *, 0x1C);
    var_s2 = temp_s7 - temp_s3_2;
    if (temp_s7 >= temp_s1) {
        goto block_16;
    }
    var_s1 = temp_s1 + temp_s3_2;
    goto block_17;
block_16:
    var_s2 = temp_s1 - temp_s3_2;
    var_s1 = temp_s7 + temp_s3_2;
block_17:
    xbuild_80063f44((s32) (var_a0 + 0x7E4B) >> 9, (s32) (var_a1 + 0xB4 + 0x80FF) >> 9, (s32) (0x7FB3 - var_v1) >> 9, (s32) (0x80FF - (var_t0 + 0xB4)) >> 9, 0x80106138, &sp70);
    if (sp70 <= 0) {
        goto block_21;
    }
    temp_v0 = xbuild_800642a8(temp_s5, temp_s6, 0x80106138, sp70);
    if (temp_v0 == -1) {
        goto block_21;
    }
    temp_v1_2 = (temp_v0 * 0x68) + 0x801575A0;
    temp_a0_2 = M2C_FIELD(arg0, s16 *, 0x18);
    var_v0 = 1;
    if (M2C_FIELD(temp_v1_2, s16 *, 0x20) < temp_a0_2) {
        goto block_53;
    }
    var_t2 = 0;
    if (temp_a0_2 >= M2C_FIELD(temp_v1_2, s16 *, 0x22)) {
        goto block_22;
    }
block_21:
    return 1;
block_22:
    var_a0_2 = projected_points;
    var_a1_2 = M2C_FIELD(arg0, s32 *, 0x38);
    var_a2 = M2C_FIELD(arg0, s32 *, 0x3C);
    temp_v1_3 = (s32) (M2C_FIELD(arg0, s32 *, 0x2C) - var_a1_2) >> 2;
    temp_a3 = (s32) (M2C_FIELD(arg0, s32 *, 0x30) - var_a2) >> 2;
loop_23:
    var_a1_2 += temp_v1_3;
    var_a2 += temp_a3;
    M2C_FIELD(var_a0_2, s16 *, 0) = (s16) (var_a1_2 >> 0x10);
    M2C_FIELD(var_a0_2, s16 *, 2) = (s16) (var_a2 >> 0x10);
    var_t2 += 1;
    var_a0_2 = (void *)((u8 *)var_a0_2 + 4);
    if (var_t2 < 4) {
        goto loop_23;
    }
    var_t3 = (s16 *)0x80106138;
    var_t2_2 = 0;
    if (sp70 <= 0) {
        goto block_50;
    }
loop_26:
    temp_v0_2 = M2C_FIELD(((M2C_FIELD(var_t3, s16 *, 0) * 0x68) + 0x80150000), void **, 0x7600);
    var_t3 += 1;
    sp6C = temp_v0_2;
    if (temp_v0_2 == NULL) {
        goto block_49;
    }
loop_27:
    if ((M2C_FIELD(sp6C, s32 *, 4) & 0x800010) != 0x10) {
        goto block_48;
    }
    if (sp6C == arg0) {
        goto block_48;
    }
    if (sp6C == M2C_FIELD(arg0, s32 *, 0x24)) {
        goto block_48;
    }
    var_t0_2 = 0;
    var_a3 = projected_points;
    temp_t1 = temp_s3_2 + M2C_FIELD(sp6C, s16 *, 0x1C);
loop_31:
    var_v0_3 = M2C_FIELD(var_a3, s16 *, 0) - M2C_FIELD(sp6C, s16 *, 0x14);
    if (var_v0_3 >= 0) {
        goto block_33;
    }
    var_v0_3 = 0 - var_v0_3;
block_33:
    if (temp_t1 < var_v0_3) {
        goto block_46;
    }
    var_v0_4 = M2C_FIELD(var_a3, s16 *, 2) - M2C_FIELD(sp6C, s16 *, 0x16);
    if (var_v0_4 >= 0) {
        goto block_36;
    }
    var_v0_4 = 0 - var_v0_4;
block_36:
    if (temp_t1 < var_v0_4) {
        goto block_46;
    }
    temp_v1_4 = M2C_FIELD(sp6C, s16 *, 0x18);
    temp_a1 = temp_v1_4 < var_s2;
    temp_a0_3 = temp_v1_4 - M2C_FIELD(sp6C, s16 *, 0x56);
    if (temp_a1 != 0) {
        goto block_39;
    }
    if (var_s1 >= temp_v1_4) {
        goto block_45;
    }
block_39:
    if (temp_a0_3 < var_s2) {
        goto block_41;
    }
    if (var_s1 >= temp_a0_3) {
        goto block_45;
    }
block_41:
    var_v0_5 = temp_v1_4 < var_s1;
    if (temp_a1 != 0) {
        goto block_43;
    }
    var_v0_5 = temp_v1_4 < var_s1;
    if (var_s2 >= temp_a0_3) {
        goto block_45;
    }
block_43:
    if (var_v0_5 != 0) {
        goto block_46;
    }
    var_t0_2 += 1;
    if (var_s1 < temp_a0_3) {
        goto block_47;
    }
block_45:
    M2C_FIELD(arg1, void **, 0) = sp6C;
    return 1;
block_46:
    var_t0_2 += 1;
block_47:
    var_a3 = (void *)((u8 *)var_a3 + 4);
    if (var_t0_2 < 4) {
        goto loop_31;
    }
block_48:
    temp_v0_3 = M2C_FIELD(sp6C, void **, 0x20);
    sp6C = temp_v0_3;
    if (temp_v0_3 != NULL) {
        goto loop_27;
    }
block_49:
    var_t2_2 += 1;
    if (var_t2_2 < sp70) {
        goto loop_26;
    }
block_50:
    var_v0 = -1;
    if (temp_v0 != M2C_FIELD(arg0, s16 *, 0x12)) {
        goto block_52;
    }
    return 0;
block_52:
    M2C_FIELD(arg0, s16 *, 0x12) = temp_v0;
block_53:
    return var_v0;
}
