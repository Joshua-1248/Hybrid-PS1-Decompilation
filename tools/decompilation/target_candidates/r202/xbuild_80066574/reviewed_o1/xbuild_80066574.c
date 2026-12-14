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


void xbuild_80066574(s32 arg0, s16 arg1) {
    s16 temp_a0_2;
    s16 temp_a0_4;
    s16 temp_a0_6;
    s16 temp_t0;
    s16 temp_t0_2;
    s16 temp_t0_3;
    s16 temp_t0_4;
    s16 temp_t2;
    s16 temp_t2_2;
    s16 temp_t2_3;
    s16 temp_t2_4;
    s16 temp_t3;
    s16 temp_v1;
    s16 temp_v1_3;
    s16 temp_v1_5;
    s16 temp_v1_7;
    s16 temp_v1_9;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a3_2;
    s32 temp_t1;
    s32 temp_t1_2;
    s32 temp_t1_3;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a3;

    temp_a3 = (arg0 * 0x68) + 0x801575A0;
    temp_t3 = M2C_FIELD(temp_a3, s16 *, 0x22);
    temp_v1 = M2C_FIELD(temp_a3, s16 *, 0x30);
    M2C_FIELD(temp_a3, s16 *, 0x20) = arg1;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) & ~3);
    if (temp_v1 == -1) {
        goto block_19;
    }
    temp_a2 = (temp_v1 * 0x68) + 0x801575A0;
    temp_t0 = M2C_FIELD(temp_a2, s16 *, 0x22);
    temp_t2 = M2C_FIELD(temp_a2, s16 *, 0x20);
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) & ~4);
    if (temp_t0 >= arg1) {
        goto block_11;
    }
    if (M2C_FIELD(temp_a3, s16 *, 0x22) >= temp_t0) {
        goto block_4;
    }
    M2C_FIELD(temp_a3, s16 *, 6) = temp_t0;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x10100);
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) & 0xFFFBFFFF);
block_4:
    if (arg1 >= temp_t2) {
        goto block_8;
    }
    temp_v1_2 = M2C_FIELD(temp_a3, s32 *, 0x40) & ~0x1000;
    M2C_FIELD(temp_a3, s32 *, 0x40) = temp_v1_2;
    if (temp_v1_2 & 0x10000) {
        goto block_7;
    }
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (temp_v1_2 & ~0x100);
block_7:
    M2C_FIELD(temp_a2, s16 *, 0x12) = arg1;
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) | 0x4400);
    goto block_23;
block_8:
    if (arg1 != temp_t2) {
        goto block_10;
    }
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) & ~0x4000);
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) & ~0x1000);
    goto block_23;
block_10:
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) & ~0x4000);
    M2C_FIELD(temp_a3, s16 *, 2) = temp_t2;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x1100);
    goto block_23;
block_11:
    var_a0 = arg1 - temp_t0;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_a3, s32 *, 0x40) & 0xFFFEFFFF) | 0x1100);
    M2C_FIELD(temp_a3, s16 *, 2) = (s16) (u16) M2C_FIELD(temp_a3, s16 *, 0x22);
    if (var_a0 >= 0) {
        goto block_13;
    }
    var_a0 += 0xFF;
block_13:
    temp_v1_3 = arg1 - (((var_a0 >> 8) - 1) << 8);
    temp_t1 = M2C_FIELD(temp_a2, s32 *, 0x40);
    temp_a0 = temp_t1 | 0x400;
    M2C_FIELD(temp_a2, s32 *, 0x40) = temp_a0;
    if (temp_v1_3 >= temp_t2) {
        goto block_15;
    }
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (temp_t1 | 0x4400);
    M2C_FIELD(temp_a2, s16 *, 0x12) = temp_v1_3;
    goto block_16;
block_15:
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (temp_a0 & ~0x4000);
block_16:
    if (temp_t0 >= temp_v1_3) {
        goto block_18;
    }
    M2C_FIELD(temp_a2, s16 *, 0x16) = temp_v1_3;
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) | 0x40000);
    goto block_23;
block_18:
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) & 0xFFFBFFFF);
    goto block_23;
block_19:
    if (M2C_FIELD(temp_a3, s16 *, 2) < arg1) {
        goto block_21;
    }
    M2C_FIELD(temp_a3, s16 *, 2) = temp_t3;
block_21:
    if (arg1 >= M2C_FIELD(temp_a3, s16 *, 6)) {
        goto block_23;
    }
    M2C_FIELD(temp_a3, s16 *, 6) = arg1;
block_23:
    temp_a0_2 = M2C_FIELD(temp_a3, s16 *, 0x32);
    if (temp_a0_2 == -1) {
        goto block_42;
    }
    temp_a2_2 = (temp_a0_2 * 0x68) + 0x801575A0;
    temp_t0_2 = M2C_FIELD(temp_a2_2, s16 *, 0x22);
    temp_t2_2 = M2C_FIELD(temp_a2_2, s16 *, 0x20);
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) & ~8);
    if (temp_t0_2 >= arg1) {
        goto block_34;
    }
    if (M2C_FIELD(temp_a3, s16 *, 0x22) >= temp_t0_2) {
        goto block_27;
    }
    M2C_FIELD(temp_a3, s16 *, 0xE) = temp_t0_2;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x20200);
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) & 0xFFF7FFFF);
block_27:
    if (arg1 >= temp_t2_2) {
        goto block_31;
    }
    temp_v1_4 = M2C_FIELD(temp_a3, s32 *, 0x40) & ~0x2000;
    M2C_FIELD(temp_a3, s32 *, 0x40) = temp_v1_4;
    if (temp_v1_4 & 0x20000) {
        goto block_30;
    }
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (temp_v1_4 & ~0x200);
block_30:
    M2C_FIELD(temp_a2_2, s16 *, 0x1A) = arg1;
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) | 0x8800);
    goto block_46;
block_31:
    if (arg1 != temp_t2_2) {
        goto block_33;
    }
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) & 0xFFFF7FFF);
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) & ~0x2000);
    goto block_46;
block_33:
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) & 0xFFFF7FFF);
    M2C_FIELD(temp_a3, s16 *, 0xA) = temp_t2_2;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x2200);
    goto block_46;
block_34:
    var_a0_2 = arg1 - temp_t0_2;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_a3, s32 *, 0x40) & 0xFFFDFFFF) | 0x2200);
    M2C_FIELD(temp_a3, s16 *, 0xA) = (s16) (u16) M2C_FIELD(temp_a3, s16 *, 0x22);
    if (var_a0_2 >= 0) {
        goto block_36;
    }
    var_a0_2 += 0xFF;
block_36:
    temp_v1_5 = arg1 - (((var_a0_2 >> 8) - 1) << 8);
    temp_a0_3 = M2C_FIELD(temp_a2_2, s32 *, 0x40);
    temp_t1_2 = temp_a0_3 | 0x800;
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = temp_t1_2;
    if (temp_v1_5 >= temp_t2_2) {
        goto block_38;
    }
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (temp_a0_3 | 0x8800);
    M2C_FIELD(temp_a2_2, s16 *, 0x1A) = temp_v1_5;
    goto block_39;
block_38:
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (temp_t1_2 & 0xFFFF7FFF);
block_39:
    if (temp_t0_2 >= temp_v1_5) {
        goto block_41;
    }
    M2C_FIELD(temp_a2_2, s16 *, 0x1E) = temp_v1_5;
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) | 0x80000);
    goto block_46;
block_41:
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) & 0xFFF7FFFF);
    goto block_46;
block_42:
    if (M2C_FIELD(temp_a3, s16 *, 0xA) < arg1) {
        goto block_44;
    }
    M2C_FIELD(temp_a3, s16 *, 0xA) = temp_t3;
block_44:
    if (arg1 >= M2C_FIELD(temp_a3, s16 *, 0xE)) {
        goto block_46;
    }
    M2C_FIELD(temp_a3, s16 *, 0xE) = arg1;
block_46:
    temp_a0_4 = M2C_FIELD(temp_a3, s16 *, 0x34);
    if (temp_a0_4 == -1) {
        goto block_65;
    }
    temp_a2_3 = (temp_a0_4 * 0x68) + 0x801575A0;
    temp_t0_3 = M2C_FIELD(temp_a2_3, s16 *, 0x22);
    temp_t2_3 = M2C_FIELD(temp_a2_3, s16 *, 0x20);
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) & ~1);
    if (temp_t0_3 >= arg1) {
        goto block_57;
    }
    if (M2C_FIELD(temp_a3, s16 *, 0x22) >= temp_t0_3) {
        goto block_50;
    }
    M2C_FIELD(temp_a3, s16 *, 0x16) = temp_t0_3;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x40400);
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) & 0xFFFEFFFF);
block_50:
    if (arg1 >= temp_t2_3) {
        goto block_54;
    }
    temp_v1_6 = M2C_FIELD(temp_a3, s32 *, 0x40) & ~0x4000;
    M2C_FIELD(temp_a3, s32 *, 0x40) = temp_v1_6;
    if (temp_v1_6 & 0x40000) {
        goto block_53;
    }
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (temp_v1_6 & ~0x400);
block_53:
    M2C_FIELD(temp_a2_3, s16 *, 2) = arg1;
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) | 0x1100);
    goto block_69;
block_54:
    if (arg1 != temp_t2_3) {
        goto block_56;
    }
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) & ~0x1000);
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) & ~0x4000);
    goto block_69;
block_56:
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) & ~0x1000);
    M2C_FIELD(temp_a3, s16 *, 0x12) = temp_t2_3;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x4400);
    goto block_69;
block_57:
    var_a0_3 = arg1 - temp_t0_3;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_a3, s32 *, 0x40) & 0xFFFBFFFF) | 0x4400);
    M2C_FIELD(temp_a3, s16 *, 0x12) = (s16) (u16) M2C_FIELD(temp_a3, s16 *, 0x22);
    if (var_a0_3 >= 0) {
        goto block_59;
    }
    var_a0_3 += 0xFF;
block_59:
    temp_v1_7 = arg1 - (((var_a0_3 >> 8) - 1) << 8);
    temp_t1_3 = M2C_FIELD(temp_a2_3, s32 *, 0x40);
    temp_a0_5 = temp_t1_3 | 0x100;
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = temp_a0_5;
    if (temp_v1_7 >= temp_t2_3) {
        goto block_61;
    }
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (temp_t1_3 | 0x1100);
    M2C_FIELD(temp_a2_3, s16 *, 2) = temp_v1_7;
    goto block_62;
block_61:
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (temp_a0_5 & ~0x1000);
block_62:
    if (temp_t0_3 >= temp_v1_7) {
        goto block_64;
    }
    M2C_FIELD(temp_a2_3, s16 *, 6) = temp_v1_7;
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) | 0x10000);
    goto block_69;
block_64:
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) & 0xFFFEFFFF);
    goto block_69;
block_65:
    if (M2C_FIELD(temp_a3, s16 *, 0x12) < arg1) {
        goto block_67;
    }
    M2C_FIELD(temp_a3, s16 *, 0x12) = temp_t3;
block_67:
    if (arg1 >= M2C_FIELD(temp_a3, s16 *, 0x16)) {
        goto block_69;
    }
    M2C_FIELD(temp_a3, s16 *, 0x16) = arg1;
block_69:
    temp_a0_6 = M2C_FIELD(temp_a3, s16 *, 0x36);
    if (temp_a0_6 == -1) {
        goto block_88;
    }
    temp_a2_4 = (temp_a0_6 * 0x68) + 0x801575A0;
    temp_t0_4 = M2C_FIELD(temp_a2_4, s16 *, 0x22);
    temp_t2_4 = M2C_FIELD(temp_a2_4, s16 *, 0x20);
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) & ~2);
    if (temp_t0_4 >= arg1) {
        goto block_80;
    }
    if (M2C_FIELD(temp_a3, s16 *, 0x22) >= temp_t0_4) {
        goto block_73;
    }
    M2C_FIELD(temp_a3, s16 *, 0x1E) = temp_t0_4;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x80800);
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) & 0xFFFDFFFF);
block_73:
    if (arg1 >= temp_t2_4) {
        goto block_77;
    }
    temp_v1_8 = M2C_FIELD(temp_a3, s32 *, 0x40) & 0xFFFF7FFF;
    M2C_FIELD(temp_a3, s32 *, 0x40) = temp_v1_8;
    if (temp_v1_8 & 0x80000) {
        goto block_76;
    }
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (temp_v1_8 & ~0x800);
block_76:
    M2C_FIELD(temp_a2_4, s16 *, 0xA) = arg1;
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) | 0x2200);
    return;
block_77:
    if (arg1 != temp_t2_4) {
        goto block_79;
    }
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) & ~0x2000);
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) & 0xFFFF7FFF);
    return;
block_79:
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) & ~0x2000);
    M2C_FIELD(temp_a3, s16 *, 0x1A) = temp_t2_4;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a3, s32 *, 0x40) | 0x8800);
    return;
block_80:
    var_a0_4 = arg1 - temp_t0_4;
    M2C_FIELD(temp_a3, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_a3, s32 *, 0x40) & 0xFFF7FFFF) | 0x8800);
    M2C_FIELD(temp_a3, s16 *, 0x1A) = (s16) (u16) M2C_FIELD(temp_a3, s16 *, 0x22);
    if (var_a0_4 >= 0) {
        goto block_82;
    }
    var_a0_4 += 0xFF;
block_82:
    temp_v1_9 = arg1 - (((var_a0_4 >> 8) - 1) << 8);
    temp_a3_2 = M2C_FIELD(temp_a2_4, s32 *, 0x40);
    temp_a0_7 = temp_a3_2 | 0x200;
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = temp_a0_7;
    if (temp_v1_9 >= temp_t2_4) {
        goto block_84;
    }
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (temp_a3_2 | 0x2200);
    M2C_FIELD(temp_a2_4, s16 *, 0xA) = temp_v1_9;
    goto block_85;
block_84:
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (temp_a0_7 & ~0x2000);
block_85:
    if (temp_t0_4 >= temp_v1_9) {
        goto block_87;
    }
    M2C_FIELD(temp_a2_4, s16 *, 0xE) = temp_v1_9;
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) | 0x20000);
    return;
block_87:
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) & 0xFFFDFFFF);
    return;
block_88:
    if (M2C_FIELD(temp_a3, s16 *, 0x1A) < arg1) {
        goto block_90;
    }
    M2C_FIELD(temp_a3, s16 *, 0x1A) = temp_t3;
block_90:
    if (arg1 >= M2C_FIELD(temp_a3, s16 *, 0x1E)) {
        goto block_92;
    }
    M2C_FIELD(temp_a3, s16 *, 0x1E) = arg1;
block_92:
    return;
}
