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
extern M2C_UNK libapi_printf();
extern s32 xbuild_80064be8();

s32 auto_func_800209cc(void *arg0, s16 arg1, s32 arg2, s16 *arg3) {
    s16 *sp10;
    s16 *var_a3;
    s16 *var_s6;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_s4;
    s16 temp_t0;
    s16 temp_t2;
    s16 temp_v0_11;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_9;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 var_s4;
    s16 var_s5;
    s16 var_v0_6;
    s16 var_v0_7;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_s3;
    s32 temp_v0_10;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 var_s7;
    s32 var_s7_2;
    s32 var_t4;
    s32 var_t5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *var_t1;

    var_s7 = 0;
    temp_v0 = (arg1 * 0x68) + 0x801575A0;
    var_s5 = M2C_FIELD(temp_v0, s16 *, 0x20);
    var_s4 = M2C_FIELD(temp_v0, s16 *, 0x22);
    sp10 = arg3;
    if (arg2 <= 0) {
        goto block_13;
    }
    var_s6 = sp10;
loop_2:
    temp_a1 = M2C_FIELD(var_s6, s16 *, 0);
    temp_v0_2 = (temp_a1 * 0x68) + 0x801575A0;
    temp_s1 = M2C_FIELD(temp_v0_2, s16 *, 0x20);
    temp_s2 = M2C_FIELD(temp_v0_2, s16 *, 0x22);
    temp_s3 = temp_s1 < var_s5;
    if (temp_s3 != 0) {
        goto block_4;
    }
    if (var_s4 >= temp_s2) {
        goto block_12;
    }
block_4:
    if ((temp_s1 - temp_s2) < M2C_FIELD(arg0, s16 *, 0x56)) {
        goto block_12;
    }
    if (xbuild_80064be8(arg0, temp_a1) == 0) {
        goto block_12;
    }
    var_v0 = var_s4 < temp_s2;
    if (temp_s3 == 0) {
        goto block_9;
    }
    var_v0 = var_s4 < temp_s2;
    if (temp_s1 < (M2C_FIELD(arg0, s16 *, 0x18) - M2C_FIELD(arg0, s16 *, 0x54))) {
        goto block_9;
    }
    var_s5 = temp_s1;
block_9:
    if (var_v0 == 0) {
        goto block_12;
    }
    if ((M2C_FIELD(arg0, s16 *, 0x18) - M2C_FIELD(arg0, s16 *, 0x56)) < temp_s2) {
        goto block_12;
    }
    var_s4 = temp_s2;
block_12:
    var_s7 += 1;
    var_s6 += 2;
    if (var_s7 < arg2) {
        goto loop_2;
    }
block_13:
    M2C_FIELD(arg0, s16 *, 0x5A) = var_s4;
    if (M2C_FIELD(arg0, s16 *, 0x1A) == 0) {
        goto block_15;
    }
    if (!(M2C_FIELD(arg0, s32 *, 4) & 0x04000000)) {
        goto block_17;
    }
block_15:
    temp_s4 = var_s4 + 1 + M2C_FIELD(arg0, s16 *, 0x56);
    temp_v0_3 = temp_s4 << 0x10;
    if (M2C_FIELD(arg0, s16 *, 0x18) >= temp_s4) {
        goto block_17;
    }
    M2C_FIELD(arg0, s16 *, 0x18) = temp_s4;
    M2C_FIELD(arg0, s32 *, 0x34) = temp_v0_3;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_v0_3;
block_17:
    M2C_FIELD(arg0, s16 *, 0x58) = var_s5;
    if (var_s5 >= M2C_FIELD(arg0, s16 *, 0x18)) {
        goto block_19;
    }
    temp_v0_4 = var_s5 << 0x10;
    M2C_FIELD(arg0, s16 *, 0x18) = var_s5;
    M2C_FIELD(arg0, s32 *, 0x34) = temp_v0_4;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_v0_4;
block_19:
    if (M2C_FIELD(arg0, s16 *, 0x1A) == 0) {
        goto block_21;
    }
    if (!(M2C_FIELD(arg0, s32 *, 4) & 0x04000000)) {
        goto block_75;
    }
block_21:
    var_t5 = 0;
    temp_v0_5 = M2C_FIELD(arg0, s16 *, 0x56);
    temp_a0 = M2C_FIELD(arg0, s16 *, 0x5A);
    var_t4 = 0;
    if (temp_a0 < (M2C_FIELD(arg0, s16 *, 0x18) - temp_v0_5)) {
        goto block_23;
    }
    temp_v0_6 = temp_a0 + temp_v0_5 + 1;
    M2C_FIELD(arg0, s16 *, 0x18) = temp_v0_6;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_v0_6 << 0x10);
block_23:
    temp_v0_7 = M2C_FIELD(arg0, s16 *, 0x58);
    if (temp_v0_7 >= M2C_FIELD(arg0, s16 *, 0x18)) {
        goto block_25;
    }
    M2C_FIELD(arg0, s16 *, 0x18) = temp_v0_7;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s16 *, 0x58) << 0x10);
block_25:
    var_s7_2 = 0;
    if (arg2 <= 0) {
        goto block_74;
    }
    var_a3 = sp10;
loop_27:
    var_t1 = M2C_FIELD(((M2C_FIELD(var_a3, s16 *, 0) * 0x68) + 0x80150000), void **, 0x7600);
    if (var_t1 == NULL) {
        goto block_73;
    }
loop_29:
    if (!(M2C_FIELD(var_t1, s32 *, 4) & 0x10)) {
        goto block_72;
    }
    if (var_t1 == M2C_FIELD(arg0, s32 *, 0x24)) {
        goto block_72;
    }
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x1C) + M2C_FIELD(var_t1, s16 *, 0x1C);
    var_v0_2 = M2C_FIELD(arg0, s16 *, 0x14) - M2C_FIELD(var_t1, s16 *, 0x14);
    if (var_v0_2 >= 0) {
        goto block_33;
    }
    var_v0_2 = 0 - var_v0_2;
block_33:
    if (temp_v1 < var_v0_2) {
        goto block_72;
    }
    var_v0_3 = M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD(var_t1, s16 *, 0x16);
    if (var_v0_3 >= 0) {
        goto block_36;
    }
    var_v0_3 = 0 - var_v0_3;
block_36:
    if (temp_v1 < var_v0_3) {
        goto block_72;
    }
    if (arg0 == var_t1) {
        goto block_72;
    }
    temp_a0_2 = M2C_FIELD(var_t1, s16 *, 0x18);
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x18);
    temp_a2 = temp_a0_2 - M2C_FIELD(var_t1, s16 *, 0x56);
    temp_a1_2 = temp_a2 - 1;
    if (temp_a1_2 < temp_v1_2) {
        goto block_41;
    }
    if (temp_a1_2 >= M2C_FIELD(arg0, s16 *, 0x58)) {
        goto block_72;
    }
    M2C_FIELD(arg0, s16 *, 0x58) = temp_a1_2;
    goto block_72;
block_41:
    var_v0_4 = temp_a0_2 < temp_v1_2;
    if (temp_v1_2 < temp_a0_2) {
        goto block_43;
    }
    var_v0_4 = temp_a0_2 < temp_v1_2;
    if (temp_a0_2 >= (temp_v1_2 - M2C_FIELD(arg0, s16 *, 0x56))) {
        goto block_45;
    }
block_43:
    if (var_v0_4 != 0) {
        goto block_72;
    }
    if (temp_v1_2 < temp_a2) {
        goto block_72;
    }
block_45:
    temp_a0_3 = M2C_FIELD(var_t1, s16 *, 0x18);
    temp_t0 = M2C_FIELD(arg0, s16 *, 0x18);
    temp_t2 = M2C_FIELD(arg0, s16 *, 0x56);
    temp_a1_3 = (temp_a0_3 - temp_t0) + temp_t2 + 1;
    temp_a2_2 = (temp_a0_3 - M2C_FIELD(var_t1, s16 *, 0x56)) - (temp_t0 + 1);
    var_v0_5 = temp_a2_2;
    if (temp_a2_2 >= 0) {
        goto block_47;
    }
    var_v0_5 = 0 - var_v0_5;
block_47:
    var_v1 = temp_a1_3;
    if (temp_a1_3 >= 0) {
        goto block_49;
    }
    var_v1 = 0 - var_v1;
block_49:
    if (var_v0_5 >= var_v1) {
        goto block_58;
    }
    if (var_t5 != 0) {
        goto block_53;
    }
    var_v0_6 = temp_t0 + temp_a2_2;
    if (((temp_t0 + temp_a2_2) - temp_t2) < M2C_FIELD(arg0, s16 *, 0x5A)) {
        goto block_53;
    }
    var_t4 += temp_a2_2;
    goto block_65;
block_53:
    if (var_t4 != 0) {
        goto block_56;
    }
    temp_v1_3 = M2C_FIELD(arg0, s16 *, 0x18);
    var_t5 += temp_a1_3;
    if (M2C_FIELD(arg0, s16 *, 0x58) < (temp_v1_3 + temp_a1_3)) {
        goto block_56;
    }
    var_v0_7 = temp_v1_3 + temp_a1_3;
    goto block_61;
block_56:
    if (M2C_FIELD(arg0, s32 *, 4) & 0x04200000) {
        goto block_68;
    }
    goto block_69;
block_58:
    if (var_t4 != 0) {
        goto block_62;
    }
    var_v0_7 = temp_t0 + temp_a1_3;
    if (M2C_FIELD(arg0, s16 *, 0x58) < (temp_t0 + temp_a1_3)) {
        goto block_62;
    }
    var_t5 += temp_a1_3;
block_61:
    M2C_FIELD(arg0, s16 *, 0x18) = var_v0_7;
    temp_v0_8 = var_v0_7 << 0x10;
    M2C_FIELD(arg0, s32 *, 0x34) = temp_v0_8;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_v0_8;
    goto block_72;
block_62:
    if (var_t5 != 0) {
        goto block_67;
    }
    temp_v0_9 = M2C_FIELD(arg0, s16 *, 0x18);
    var_t4 += temp_a2_2;
    if (((temp_v0_9 + temp_a2_2) - M2C_FIELD(arg0, s16 *, 0x56)) < M2C_FIELD(arg0, s16 *, 0x5A)) {
        goto block_67;
    }
    var_v0_6 = temp_v0_9 + temp_a2_2;
block_65:
    M2C_FIELD(arg0, s16 *, 0x18) = var_v0_6;
    temp_v0_10 = var_v0_6 << 0x10;
    M2C_FIELD(arg0, s32 *, 0x34) = temp_v0_10;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_v0_10;
    temp_v0_11 = M2C_FIELD(arg0, s16 *, 0x18);
    if (temp_v0_11 >= M2C_FIELD(arg0, s16 *, 0x58)) {
        goto block_72;
    }
    M2C_FIELD(arg0, s16 *, 0x58) = temp_v0_11;
    goto block_72;
block_67:
    if (!(M2C_FIELD(arg0, s32 *, 4) & 0x04200000)) {
        goto block_69;
    }
block_68:
    M2C_FIELD(arg0, s16 *, 0x48) = -1;
    goto block_71;
block_69:
    if (M2C_FIELD(arg0, s16 *, 0x1A) == 0) {
        goto block_71;
    }
    libapi_printf(0x800113B0, (s32) (0 - (((u32)arg0 - 0x800EE2D0U) * 0x42108421)) >> 2, temp_a2_2, var_a3);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0x80);
block_71:
    return -1;
block_72:
    var_t1 = M2C_FIELD(var_t1, void **, 0x20);
    if (var_t1 != NULL) {
        goto loop_29;
    }
block_73:
    var_s7_2 += 1;
    var_a3 += 2;
    if (var_s7_2 < arg2) {
        goto loop_27;
    }
block_74:
block_75:
    return 0;
}
