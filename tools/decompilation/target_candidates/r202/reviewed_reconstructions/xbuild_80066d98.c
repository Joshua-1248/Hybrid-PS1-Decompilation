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


void xbuild_80066d98(s32 arg0, s16 arg1) {
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a0_4;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a0_7;
    s16 temp_a3;
    s16 temp_a3_2;
    s16 temp_a3_3;
    s16 temp_a3_4;
    s16 temp_t1;
    s16 temp_t1_2;
    s16 temp_t1_3;
    s16 temp_t1_4;
    s16 temp_t2;
    s16 temp_v1;
    s16 var_a1;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a3_3;
    s32 var_a3_4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_t0;

    var_a1 = arg1;
    temp_t0 = (arg0 * 0x68) + 0x801575A0;
    temp_t2 = M2C_FIELD(temp_t0, s16 *, 0x20);
    M2C_FIELD(temp_t0, s16 *, 0x22) = var_a1;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & ~3);
    if (var_a1 < temp_t2) {
        goto block_2;
    }
    var_a1 = temp_t2 - 1;
block_2:
    temp_v1 = M2C_FIELD(temp_t0, s16 *, 0x30);
    if (temp_v1 == -1) {
        goto block_18;
    }
    temp_a2 = (temp_v1 * 0x68) + 0x801575A0;
    temp_a3 = M2C_FIELD(temp_a2, s16 *, 0x20);
    temp_t1 = M2C_FIELD(temp_a2, s16 *, 0x22);
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) & ~4);
    if (var_a1 >= temp_a3) {
        goto block_15;
    }
    if (temp_a3 >= temp_t2) {
        goto block_6;
    }
    M2C_FIELD(temp_t0, s16 *, 2) = temp_a3;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) | 0x1100);
    var_v0 = M2C_FIELD(temp_a2, s32 *, 0x40) & ~0x4000;
    goto block_9;
block_6:
    if (temp_t2 != temp_a3) {
        goto block_8;
    }
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x1000);
    var_v0 = M2C_FIELD(temp_a2, s32 *, 0x40) & ~0x4000;
    goto block_9;
block_8:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x1000);
    M2C_FIELD(temp_a2, s16 *, 2) = temp_t2;
    var_v0 = M2C_FIELD(temp_a2, s32 *, 0x40) | 0x4400;
block_9:
    M2C_FIELD(temp_a2, s32 *, 0x40) = var_v0;
    if (var_a1 >= temp_t1) {
        goto block_11;
    }
    M2C_FIELD(temp_t0, s16 *, 6) = temp_t1;
    var_v0_2 = M2C_FIELD(temp_t0, s32 *, 0x40) | 0x10100;
    goto block_13;
block_11:
    if (var_a1 != temp_t1) {
        goto block_14;
    }
    var_v0_2 = M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFEFFFF;
block_13:
    M2C_FIELD(temp_t0, s32 *, 0x40) = var_v0_2;
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) & 0xFFFBFFFF);
    goto block_22;
block_14:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFEFFFF);
    M2C_FIELD(temp_a2, s16 *, 0x16) = var_a1;
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) | 0x40400);
    goto block_22;
block_15:
    var_a3 = var_a1 - temp_a3;
    M2C_FIELD(temp_t0, s16 *, 6) = temp_t2;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x1000) | 0x10100);
    if (var_a3 >= 0) {
        goto block_17;
    }
    var_a3 += 0xFF;
block_17:
    temp_a0 = var_a1 - (((var_a3 >> 8) + 1) << 8);
    M2C_FIELD(temp_a2, s16 *, 0x12) = temp_a0;
    M2C_FIELD(temp_a2, s16 *, 0x16) = temp_a0;
    M2C_FIELD(temp_a2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2, s32 *, 0x40) | 0x44400);
    goto block_22;
block_18:
    if (M2C_FIELD(temp_t0, s16 *, 2) >= var_a1) {
        goto block_20;
    }
    M2C_FIELD(temp_t0, s16 *, 2) = var_a1;
block_20:
    if (var_a1 < M2C_FIELD(temp_t0, s16 *, 6)) {
        goto block_22;
    }
    M2C_FIELD(temp_t0, s16 *, 6) = temp_t2;
block_22:
    temp_a0_2 = M2C_FIELD(temp_t0, s16 *, 0x32);
    if (temp_a0_2 == -1) {
        goto block_38;
    }
    temp_a2_2 = (temp_a0_2 * 0x68) + 0x801575A0;
    temp_a3_2 = M2C_FIELD(temp_a2_2, s16 *, 0x20);
    temp_t1_2 = M2C_FIELD(temp_a2_2, s16 *, 0x22);
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) & ~8);
    if (var_a1 >= temp_a3_2) {
        goto block_35;
    }
    if (temp_a3_2 >= temp_t2) {
        goto block_26;
    }
    M2C_FIELD(temp_t0, s16 *, 0xA) = temp_a3_2;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) | 0x2200);
    var_v0_3 = M2C_FIELD(temp_a2_2, s32 *, 0x40) & 0xFFFF7FFF;
    goto block_29;
block_26:
    if (temp_t2 != temp_a3_2) {
        goto block_28;
    }
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x2000);
    var_v0_3 = M2C_FIELD(temp_a2_2, s32 *, 0x40) & 0xFFFF7FFF;
    goto block_29;
block_28:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x2000);
    M2C_FIELD(temp_a2_2, s16 *, 2) = temp_t2;
    var_v0_3 = M2C_FIELD(temp_a2_2, s32 *, 0x40) | 0x8800;
block_29:
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = var_v0_3;
    if (var_a1 >= temp_t1_2) {
        goto block_31;
    }
    M2C_FIELD(temp_t0, s16 *, 0xE) = temp_t1_2;
    var_v0_4 = M2C_FIELD(temp_t0, s32 *, 0x40) | 0x20200;
    goto block_33;
block_31:
    if (var_a1 != temp_t1_2) {
        goto block_34;
    }
    var_v0_4 = M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFDFFFF;
block_33:
    M2C_FIELD(temp_t0, s32 *, 0x40) = var_v0_4;
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) & 0xFFF7FFFF);
    goto block_42;
block_34:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFDFFFF);
    M2C_FIELD(temp_a2_2, s16 *, 0x1E) = var_a1;
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) | 0x80800);
    goto block_42;
block_35:
    var_a3_2 = var_a1 - temp_a3_2;
    M2C_FIELD(temp_t0, s16 *, 0xE) = temp_t2;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x2000) | 0x20200);
    if (var_a3_2 >= 0) {
        goto block_37;
    }
    var_a3_2 += 0xFF;
block_37:
    temp_a0_3 = var_a1 - (((var_a3_2 >> 8) + 1) << 8);
    M2C_FIELD(temp_a2_2, s16 *, 0x1A) = temp_a0_3;
    M2C_FIELD(temp_a2_2, s16 *, 0x1E) = temp_a0_3;
    M2C_FIELD(temp_a2_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_2, s32 *, 0x40) | 0x88800);
    goto block_42;
block_38:
    if (M2C_FIELD(temp_t0, s16 *, 0xA) >= var_a1) {
        goto block_40;
    }
    M2C_FIELD(temp_t0, s16 *, 0xA) = var_a1;
block_40:
    if (var_a1 < M2C_FIELD(temp_t0, s16 *, 0xE)) {
        goto block_42;
    }
    M2C_FIELD(temp_t0, s16 *, 0xE) = temp_t2;
block_42:
    temp_a0_4 = M2C_FIELD(temp_t0, s16 *, 0x34);
    if (temp_a0_4 == -1) {
        goto block_58;
    }
    temp_a2_3 = (temp_a0_4 * 0x68) + 0x801575A0;
    temp_a3_3 = M2C_FIELD(temp_a2_3, s16 *, 0x20);
    temp_t1_3 = M2C_FIELD(temp_a2_3, s16 *, 0x22);
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) & ~1);
    if (var_a1 >= temp_a3_3) {
        goto block_55;
    }
    if (temp_a3_3 >= temp_t2) {
        goto block_46;
    }
    M2C_FIELD(temp_t0, s16 *, 0x12) = temp_a3_3;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) | 0x4400);
    var_v0_5 = M2C_FIELD(temp_a2_3, s32 *, 0x40) & ~0x1000;
    goto block_49;
block_46:
    if (temp_t2 != temp_a3_3) {
        goto block_48;
    }
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x4000);
    var_v0_5 = M2C_FIELD(temp_a2_3, s32 *, 0x40) & ~0x1000;
    goto block_49;
block_48:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x4000);
    M2C_FIELD(temp_a2_3, s16 *, 2) = temp_t2;
    var_v0_5 = M2C_FIELD(temp_a2_3, s32 *, 0x40) | 0x1100;
block_49:
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = var_v0_5;
    if (var_a1 >= temp_t1_3) {
        goto block_51;
    }
    M2C_FIELD(temp_t0, s16 *, 0x16) = temp_a3_3;
    var_v0_6 = M2C_FIELD(temp_t0, s32 *, 0x40) | 0x40400;
    goto block_53;
block_51:
    if (var_a1 != temp_t1_3) {
        goto block_54;
    }
    var_v0_6 = M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFBFFFF;
block_53:
    M2C_FIELD(temp_t0, s32 *, 0x40) = var_v0_6;
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) & 0xFFFEFFFF);
    goto block_62;
block_54:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFBFFFF);
    M2C_FIELD(temp_a2_3, s16 *, 6) = var_a1;
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) | 0x10100);
    goto block_62;
block_55:
    var_a3_3 = var_a1 - temp_a3_3;
    M2C_FIELD(temp_t0, s16 *, 0x16) = temp_t2;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_t0, s32 *, 0x40) & ~0x4000) | 0x40400);
    if (var_a3_3 >= 0) {
        goto block_57;
    }
    var_a3_3 += 0xFF;
block_57:
    temp_a0_5 = var_a1 - (((var_a3_3 >> 8) + 1) << 8);
    M2C_FIELD(temp_a2_3, s16 *, 2) = temp_a0_5;
    M2C_FIELD(temp_a2_3, s16 *, 6) = temp_a0_5;
    M2C_FIELD(temp_a2_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_3, s32 *, 0x40) | 0x11100);
    goto block_62;
block_58:
    if (M2C_FIELD(temp_t0, s16 *, 0x12) >= var_a1) {
        goto block_60;
    }
    M2C_FIELD(temp_t0, s16 *, 0x12) = var_a1;
block_60:
    if (var_a1 < M2C_FIELD(temp_t0, s16 *, 0x16)) {
        goto block_62;
    }
    M2C_FIELD(temp_t0, s16 *, 0x16) = temp_t2;
block_62:
    temp_a0_6 = M2C_FIELD(temp_t0, s16 *, 0x36);
    if (temp_a0_6 == -1) {
        goto block_78;
    }
    temp_a2_4 = (temp_a0_6 * 0x68) + 0x801575A0;
    temp_a3_4 = M2C_FIELD(temp_a2_4, s16 *, 0x20);
    temp_t1_4 = M2C_FIELD(temp_a2_4, s16 *, 0x22);
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) & ~2);
    if (var_a1 >= temp_a3_4) {
        goto block_75;
    }
    if (temp_a3_4 >= temp_t2) {
        goto block_66;
    }
    M2C_FIELD(temp_t0, s16 *, 0x1A) = temp_a3_4;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) | 0x8800);
    var_v0_7 = M2C_FIELD(temp_a2_4, s32 *, 0x40) & ~0x2000;
    goto block_69;
block_66:
    if (temp_t2 != temp_a3_4) {
        goto block_68;
    }
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFF7FFF);
    var_v0_7 = M2C_FIELD(temp_a2_4, s32 *, 0x40) & ~0x2000;
    goto block_69;
block_68:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFF7FFF);
    M2C_FIELD(temp_a2_4, s16 *, 2) = temp_t2;
    var_v0_7 = M2C_FIELD(temp_a2_4, s32 *, 0x40) | 0x2200;
block_69:
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = var_v0_7;
    if (var_a1 >= temp_t1_4) {
        goto block_71;
    }
    M2C_FIELD(temp_t0, s16 *, 0x1E) = temp_t1_4;
    var_v0_8 = M2C_FIELD(temp_t0, s32 *, 0x40) | 0x80800;
    goto block_73;
block_71:
    if (var_a1 != temp_t1_4) {
        goto block_74;
    }
    var_v0_8 = M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFF7FFFF;
block_73:
    M2C_FIELD(temp_t0, s32 *, 0x40) = var_v0_8;
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) & 0xFFFDFFFF);
    return;
block_74:
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFF7FFFF);
    M2C_FIELD(temp_a2_4, s16 *, 0xE) = var_a1;
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) | 0x20200);
    return;
block_75:
    var_a3_4 = var_a1 - temp_a3_4;
    M2C_FIELD(temp_t0, s16 *, 0x1E) = temp_t2;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_t0, s32 *, 0x40) & 0xFFFF7FFF) | 0x80800);
    if (var_a3_4 >= 0) {
        goto block_77;
    }
    var_a3_4 += 0xFF;
block_77:
    temp_a0_7 = var_a1 - (((var_a3_4 >> 8) + 1) << 8);
    M2C_FIELD(temp_a2_4, s16 *, 0xA) = temp_a0_7;
    M2C_FIELD(temp_a2_4, s16 *, 0xE) = temp_a0_7;
    M2C_FIELD(temp_a2_4, s32 *, 0x40) = (s32) (M2C_FIELD(temp_a2_4, s32 *, 0x40) | 0x22200);
    return;
block_78:
    if (M2C_FIELD(temp_t0, s16 *, 0x1A) >= var_a1) {
        goto block_80;
    }
    M2C_FIELD(temp_t0, s16 *, 0x1A) = var_a1;
block_80:
    if (var_a1 < M2C_FIELD(temp_t0, s16 *, 0x1E)) {
        goto block_82;
    }
    M2C_FIELD(temp_t0, s16 *, 0x1E) = temp_t2;
block_82:
    return;
}
