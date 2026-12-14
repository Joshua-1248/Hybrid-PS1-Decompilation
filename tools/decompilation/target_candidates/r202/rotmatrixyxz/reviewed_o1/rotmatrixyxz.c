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


void *rotmatrixyxz(void *arg0, void *arg1) {
    s16 temp_t7;
    s16 temp_t7_3;
    s16 temp_t7_5;
    s16 var_t3;
    s16 var_t4;
    s16 var_t5;
    s16 var_t6;
    s32 temp_lo;
    s32 temp_t7_2;
    s32 temp_t7_4;
    s32 temp_t7_6;
    s32 temp_t8;
    s32 temp_t8_2;
    s32 temp_t9;
    s32 temp_t9_2;
    s32 temp_t9_3;
    s32 temp_t9_4;
    s32 temp_t9_5;
    s32 temp_t9_6;
    s32 var_t0;
    s32 var_t1;
    s32 var_t2;

    temp_t7 = M2C_FIELD(arg0, s16 *, 0);
    if (temp_t7 >= 0) {
        goto block_3;
    }
    temp_t7_2 = 0 - temp_t7;
    if (temp_t7_2 >= 0) {
        goto block_2;
    }
block_2:
    temp_t9 = M2C_FIELD((((temp_t7_2 & 0xFFF) * 4) + 0x800A0000), s32 *, -0x7EE0);
    var_t6 = (s16) temp_t9;
    var_t3 = 0 - var_t6;
    var_t0 = temp_t9 >> 0x10;
    goto block_4;
block_3:
    temp_t9_2 = M2C_FIELD((((temp_t7 & 0xFFF) * 4) + 0x800A0000), s32 *, -0x7EE0);
    var_t3 = (s16) temp_t9_2;
    var_t6 = 0 - var_t3;
    var_t0 = temp_t9_2 >> 0x10;
block_4:
    temp_t7_3 = M2C_FIELD(arg0, s16 *, 2);
    if (temp_t7_3 >= 0) {
        goto block_7;
    }
    temp_t7_4 = 0 - temp_t7_3;
    if (temp_t7_4 >= 0) {
        goto block_6;
    }
block_6:
    temp_t9_3 = M2C_FIELD((((temp_t7_4 & 0xFFF) * 4) + 0x800A0000), s32 *, -0x7EE0);
    var_t4 = 0 - (s16) temp_t9_3;
    var_t1 = temp_t9_3 >> 0x10;
    goto block_8;
block_7:
    temp_t9_4 = M2C_FIELD((((temp_t7_3 & 0xFFF) * 4) + 0x800A0000), s32 *, -0x7EE0);
    var_t4 = (s16) temp_t9_4;
    var_t1 = temp_t9_4 >> 0x10;
block_8:
    temp_t7_5 = M2C_FIELD(arg0, s16 *, 4);
    M2C_FIELD(arg1, s16 *, 0xA) = var_t6;
    temp_lo = var_t1 * var_t0;
    M2C_FIELD(arg1, s16 *, 4) = (s16) ((s32) (var_t4 * var_t0) >> 0xC);
    if (temp_t7_5 >= 0) {
        goto block_11;
    }
    M2C_FIELD(arg1, s16 *, 0x10) = (s16) (temp_lo >> 0xC);
    temp_t7_6 = 0 - temp_t7_5;
    if (temp_t7_6 >= 0) {
        goto block_10;
    }
block_10:
    temp_t9_5 = M2C_FIELD((((temp_t7_6 & 0xFFF) * 4) + 0x800A0000), s32 *, -0x7EE0);
    var_t5 = 0 - (s16) temp_t9_5;
    var_t2 = temp_t9_5 >> 0x10;
    goto block_12;
block_11:
    M2C_FIELD(arg1, s16 *, 0x10) = (s16) (temp_lo >> 0xC);
    temp_t9_6 = M2C_FIELD((((temp_t7_5 & 0xFFF) * 4) + 0x800A0000), s32 *, -0x7EE0);
    var_t5 = (s16) temp_t9_6;
    var_t2 = temp_t9_6 >> 0x10;
block_12:
    M2C_FIELD(arg1, s16 *, 6) = (s16) ((s32) (var_t5 * var_t0) >> 0xC);
    M2C_FIELD(arg1, s16 *, 8) = (s16) ((s32) (var_t2 * var_t0) >> 0xC);
    temp_t8 = (s32) (var_t4 * var_t3) >> 0xC;
    M2C_FIELD(arg1, s16 *, 0) = (s16) (((s32) (var_t1 * var_t2) >> 0xC) + ((s32) (temp_t8 * var_t5) >> 0xC));
    M2C_FIELD(arg1, s16 *, 2) = (s16) ((0 - ((s32) (var_t1 * var_t5) >> 0xC)) + ((s32) (temp_t8 * var_t2) >> 0xC));
    temp_t8_2 = (s32) (var_t1 * var_t3) >> 0xC;
    M2C_FIELD(arg1, s16 *, 0xE) = (s16) (((s32) (var_t4 * var_t5) >> 0xC) + ((s32) (temp_t8_2 * var_t2) >> 0xC));
    M2C_FIELD(arg1, s16 *, 0xC) = (s16) ((0 - ((s32) (var_t4 * var_t2) >> 0xC)) + ((s32) (temp_t8_2 * var_t5) >> 0xC));
    return arg1;
}
