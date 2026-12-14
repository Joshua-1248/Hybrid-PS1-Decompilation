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
extern s32 xbuild_80064358();

s32 auto_func_8006476c(void *arg0) {
    s16 sp10;
    s16 sp14;
    s16 sp18;
    s16 sp1C;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a0_4;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a0_7;
    s16 temp_a0_8;
    s16 temp_a0_9;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_a1_3;
    s16 temp_a1_4;
    s16 temp_a1_5;
    s16 temp_a1_6;
    s16 temp_a1_7;
    s16 temp_a1_8;
    s16 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a2_5;
    void *temp_a2_6;
    void *temp_a2_7;
    void *temp_a2_8;
    void *temp_a3;
    void *temp_a3_10;
    void *temp_a3_11;
    void *temp_a3_12;
    void *temp_a3_2;
    void *temp_a3_3;
    void *temp_a3_4;
    void *temp_a3_5;
    void *temp_a3_6;
    void *temp_a3_7;
    void *temp_a3_8;
    void *temp_a3_9;

    var_v0 = 1;
    if (M2C_FIELD(arg0, s16 *, 0x12) == M2C_FIELD(saved_reg_gp, s16 *, 0x163C)) {
        goto block_41;
    }
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x14);
    temp_a0 = M2C_FIELD(arg0, s16 *, 0x1C);
    var_v0_2 = temp_v0 - M2C_FIELD(saved_reg_gp, s16 *, 0x1640);
    if (var_v0_2 >= 0) {
        goto block_3;
    }
    var_v0_2 = 0 - var_v0_2;
block_3:
    if ((M2C_FIELD(saved_reg_gp, s16 *, 0x1658) + temp_a0) < var_v0_2) {
        goto block_40;
    }
    var_v0_3 = M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD(saved_reg_gp, s16 *, 0x1644);
    if (var_v0_3 >= 0) {
        goto block_6;
    }
    var_v0_3 = 0 - var_v0_3;
block_6:
    var_v0 = 0;
    if ((M2C_FIELD(saved_reg_gp, s16 *, 0x165C) + temp_a0) < var_v0_3) {
        goto block_41;
    }
    sp10 = temp_v0 - temp_a0;
    sp14 = (u16) M2C_FIELD(arg0, s16 *, 0x16) + temp_a0;
    temp_a2 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    sp18 = (u16) M2C_FIELD(arg0, s16 *, 0x14) + temp_a0;
    sp1C = (u16) M2C_FIELD(arg0, s16 *, 0x16) + temp_a0;
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a2, temp_a2 + 8) != 0) {
        goto block_41;
    }
    temp_a3 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a3 + 8, temp_a3 + 0x18) != 0) {
        goto block_41;
    }
    temp_a3_2 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a3_2 + 0x18, temp_a3_2 + 0x10) != 0) {
        goto block_41;
    }
    temp_a3_3 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a3_3 + 0x10, temp_a3_3) != 0) {
        goto block_41;
    }
    temp_a2_2 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    sp10 = (u16) M2C_FIELD(arg0, s16 *, 0x14) + temp_a0;
    sp14 = (u16) M2C_FIELD(arg0, s16 *, 0x16) - temp_a0;
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a2_2, temp_a2_2 + 8) != 0) {
        goto block_41;
    }
    temp_a3_4 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a3_4 + 8, temp_a3_4 + 0x18) != 0) {
        goto block_41;
    }
    temp_a3_5 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a3_5 + 0x18, temp_a3_5 + 0x10) != 0) {
        goto block_41;
    }
    temp_a3_6 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a3_6 + 0x10, temp_a3_6) != 0) {
        goto block_41;
    }
    temp_a2_3 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    sp18 = (u16) M2C_FIELD(arg0, s16 *, 0x14) - temp_a0;
    sp1C = (u16) M2C_FIELD(arg0, s16 *, 0x16) - temp_a0;
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a2_3, temp_a2_3 + 8) != 0) {
        goto block_41;
    }
    temp_a3_7 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a3_7 + 8, temp_a3_7 + 0x18) != 0) {
        goto block_41;
    }
    temp_a3_8 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a3_8 + 0x18, temp_a3_8 + 0x10) != 0) {
        goto block_41;
    }
    temp_a3_9 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp10, &sp18, temp_a3_9 + 0x10, temp_a3_9) != 0) {
        goto block_41;
    }
    temp_a2_4 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    sp10 = (u16) M2C_FIELD(arg0, s16 *, 0x14) - temp_a0;
    sp14 = (u16) M2C_FIELD(arg0, s16 *, 0x16) + temp_a0;
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a2_4, temp_a2_4 + 8) != 0) {
        goto block_41;
    }
    temp_a3_10 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a3_10 + 8, temp_a3_10 + 0x18) != 0) {
        goto block_41;
    }
    temp_a3_11 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a3_11 + 0x18, temp_a3_11 + 0x10) != 0) {
        goto block_41;
    }
    temp_a3_12 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    var_v0 = 1;
    if (xbuild_80064358(&sp18, &sp10, temp_a3_12 + 0x10, temp_a3_12) != 0) {
        goto block_41;
    }
    temp_a2_5 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    temp_a1 = M2C_FIELD(arg0, s16 *, 0x14);
    temp_a0_2 = M2C_FIELD(temp_a2_5, s16 *, 0);
    var_v0_4 = temp_a0 << 0x10;
    if (temp_a0_2 < (temp_a1 - temp_a0)) {
        goto block_27;
    }
    var_v0_4 = temp_a0 << 0x10;
    if ((temp_a1 + temp_a0) < temp_a0_2) {
        goto block_27;
    }
    temp_a1_2 = M2C_FIELD(arg0, s16 *, 0x16);
    temp_a0_3 = M2C_FIELD(temp_a2_5, s16 *, 4);
    var_v0_4 = temp_a0 << 0x10;
    if (temp_a0_3 < (temp_a1_2 - temp_a0)) {
        goto block_27;
    }
    var_v0_4 = temp_a0 << 0x10;
    if ((temp_a1_2 + temp_a0) >= temp_a0_3) {
        goto block_39;
    }
block_27:
    temp_v1 = var_v0_4 >> 0x10;
    temp_a2_6 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    temp_a1_3 = M2C_FIELD(arg0, s16 *, 0x14);
    temp_a0_4 = M2C_FIELD(temp_a2_6, s16 *, 8);
    var_v0_5 = temp_a0 << 0x10;
    if (temp_a0_4 < (temp_a1_3 - temp_v1)) {
        goto block_31;
    }
    var_v0_5 = temp_a0 << 0x10;
    if ((temp_a1_3 + temp_v1) < temp_a0_4) {
        goto block_31;
    }
    temp_a1_4 = M2C_FIELD(arg0, s16 *, 0x16);
    temp_a0_5 = M2C_FIELD(temp_a2_6, s16 *, 0xC);
    var_v0_5 = temp_a0 << 0x10;
    if (temp_a0_5 < (temp_a1_4 - temp_v1)) {
        goto block_31;
    }
    var_v0_5 = temp_a0 << 0x10;
    if ((temp_a1_4 + temp_v1) >= temp_a0_5) {
        goto block_39;
    }
block_31:
    temp_v1_2 = var_v0_5 >> 0x10;
    temp_a2_7 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    temp_a1_5 = M2C_FIELD(arg0, s16 *, 0x14);
    temp_a0_6 = M2C_FIELD(temp_a2_7, s16 *, 0x10);
    var_v0_6 = temp_a0 << 0x10;
    if (temp_a0_6 < (temp_a1_5 - temp_v1_2)) {
        goto block_35;
    }
    var_v0_6 = temp_a0 << 0x10;
    if ((temp_a1_5 + temp_v1_2) < temp_a0_6) {
        goto block_35;
    }
    temp_a1_6 = M2C_FIELD(arg0, s16 *, 0x16);
    temp_a0_7 = M2C_FIELD(temp_a2_7, s16 *, 0x14);
    var_v0_6 = temp_a0 << 0x10;
    if (temp_a0_7 < (temp_a1_6 - temp_v1_2)) {
        goto block_35;
    }
    var_v0_6 = temp_a0 << 0x10;
    if ((temp_a1_6 + temp_v1_2) >= temp_a0_7) {
        goto block_39;
    }
block_35:
    temp_v1_3 = var_v0_6 >> 0x10;
    temp_a2_8 = M2C_FIELD(saved_reg_gp, void **, 0x1660);
    temp_a1_7 = M2C_FIELD(arg0, s16 *, 0x14);
    temp_a0_8 = M2C_FIELD(temp_a2_8, s16 *, 0x18);
    var_v0 = 0;
    if (temp_a0_8 < (temp_a1_7 - temp_v1_3)) {
        goto block_41;
    }
    var_v0 = 0;
    if ((temp_a1_7 + temp_v1_3) < temp_a0_8) {
        goto block_41;
    }
    temp_a0_9 = M2C_FIELD(arg0, s16 *, 0x16);
    temp_a1_8 = M2C_FIELD(temp_a2_8, s16 *, 0x1C);
    var_v0 = 0;
    if (temp_a1_8 < (temp_a0_9 - temp_v1_3)) {
        goto block_41;
    }
    var_v0 = 0;
    if ((temp_a0_9 + temp_v1_3) < temp_a1_8) {
        goto block_41;
    }
block_39:
    return 1;
block_40:
    var_v0 = 0;
block_41:
    return var_v0;
}
