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


void auto_leaf_80024f94(s32 arg0) {
    s16 temp_v0;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_19;
    s32 temp_v1_20;
    s32 temp_v1_21;
    s32 temp_v1_22;
    s32 temp_v1_23;
    s32 temp_v1_24;
    s32 temp_v1_25;
    s32 temp_v1_26;
    s32 temp_v1_27;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_v0;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    temp_v0 = M2C_FIELD((s16 *)0x8009E8F0, s16 *, 0);
    if (temp_v0 == 0) {
        goto block_117;
    }
    if (!(arg0 & temp_v0)) {
        goto block_54;
    }
    if (!(arg0 & 0x1000)) {
        goto block_10;
    }
    temp_v1 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    if (temp_v1 >= 0) {
        goto block_6;
    }
    temp_v0_2 = temp_v1 + 0x30;
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_2;
    if (temp_v0_2 <= 0) {
        goto block_24;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_24;
block_6:
    if (temp_v1 >= 0x10) {
        goto block_8;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0x10;
    goto block_24;
block_8:
    var_v0 = arg0 & 0xA000;
    if (temp_v1 >= M2C_FIELD((s32 *)0x80156E04, s32 *, 0)) {
        goto block_25;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (temp_v1 + M2C_FIELD((s32 *)0x80156E08, s32 *, 0));
    goto block_24;
block_10:
    if (!(arg0 & 0x4000)) {
        goto block_18;
    }
    temp_v1_2 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    temp_v0_3 = temp_v1_2 - 0x30;
    if (temp_v1_2 <= 0) {
        goto block_14;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_3;
    if (temp_v0_3 >= 0) {
        goto block_24;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_24;
block_14:
    if (temp_v1_2 < 9) {
        goto block_16;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 8;
    goto block_24;
block_16:
    var_v0 = arg0 & 0xA000;
    if (M2C_FIELD((s32 *)0x80156E0C, s32 *, 0) >= temp_v1_2) {
        goto block_25;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (temp_v1_2 - M2C_FIELD((void *)0x80156E08, s32 *, 0));
    goto block_24;
block_18:
    temp_v0_4 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    if (temp_v0_4 <= 0) {
        goto block_21;
    }
    temp_v0_5 = temp_v0_4 - 0x10;
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_5;
    if (temp_v0_5 >= 0) {
        goto block_24;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_24;
block_21:
    temp_v0_6 = temp_v0_4 + 0x10;
    if (temp_v0_4 >= 0) {
        goto block_24;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_6;
    if (temp_v0_6 <= 0) {
        goto block_24;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
block_24:
    var_v0 = arg0 & 0xA000;
block_25:
    if (var_v0 == 0) {
        goto block_32;
    }
    if (!(arg0 & 0x8000)) {
        goto block_29;
    }
    temp_v1_3 = M2C_FIELD((s32 *)0x80156E60, s32 *, 0);
    if ((0 - M2C_FIELD((s32 *)0x80156E10, s32 *, 0)) >= temp_v1_3) {
        goto block_33;
    }
    M2C_FIELD((s32 *)0x80156E60, s32 *, 0) = temp_v1_3 - M2C_FIELD((s32 *)0x80156E14, s32 *, 0);
    goto block_33;
block_29:
    var_v1 = arg0 & 0xC;
    if (!(arg0 & 0x2000)) {
        goto block_34;
    }
    temp_v1_4 = M2C_FIELD((void *)0x80156E60, s32 *, 0);
    if (temp_v1_4 >= M2C_FIELD((void *)0x80156E10, s32 *, 0)) {
        goto block_33;
    }
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = (s32) (temp_v1_4 + M2C_FIELD((void *)0x80156E14, s32 *, 0));
    goto block_33;
block_32:
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = 0;
block_33:
    var_v1 = arg0 & 0xC;
block_34:
    if (var_v1 != 0xC) {
        goto block_44;
    }
    if (M2C_FIELD((s32 *)0x80156E58, s32 *, 0) == 0) {
        goto block_40;
    }
    if (M2C_FIELD((s32 *)0x80156E5C, s32 *, 0) >= 0) {
        goto block_38;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_38:
    temp_v1_5 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if (temp_v1_5 >= M2C_FIELD((s32 *)0x80156E18, s32 *, 0)) {
        goto block_176;
    }
    var_v0_2 = temp_v1_5 + M2C_FIELD((s32 *)0x80156E1C, s32 *, 0);
    goto block_155;
block_40:
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) <= 0) {
        goto block_42;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_42:
    temp_v1_6 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if ((0 - M2C_FIELD((void *)0x80156E18, s32 *, 0)) >= temp_v1_6) {
        goto block_176;
    }
    var_v0_3 = temp_v1_6 - M2C_FIELD((void *)0x80156E1C, s32 *, 0);
    goto block_160;
block_44:
    if (!(arg0 & 4)) {
        goto block_49;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) <= 0) {
        goto block_47;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_47:
    temp_v1_7 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if ((0 - M2C_FIELD((void *)0x80156E18, s32 *, 0)) >= temp_v1_7) {
        goto block_167;
    }
    var_v0_4 = temp_v1_7 - M2C_FIELD((void *)0x80156E1C, s32 *, 0);
    goto block_166;
block_49:
    if (!(arg0 & 8)) {
        goto block_175;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) >= 0) {
        goto block_52;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_52:
    temp_v1_8 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if (temp_v1_8 >= M2C_FIELD((void *)0x80156E18, s32 *, 0)) {
        goto block_174;
    }
    var_v0_5 = temp_v1_8 + M2C_FIELD((void *)0x80156E1C, s32 *, 0);
    goto block_173;
block_54:
    temp_v1_9 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    temp_t0 = M2C_FIELD((s32 *)0x80156E20, s32 *, 0);
    if (temp_t0 >= temp_v1_9) {
        goto block_56;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (temp_v1_9 - 0x30);
block_56:
    temp_a3 = M2C_FIELD((s32 *)0x80156E28, s32 *, 0);
    if (M2C_FIELD((void *)0x80156E44, s32 *, 0) >= temp_a3) {
        goto block_58;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (M2C_FIELD((void *)0x80156E44, s32 *, 0) + 0x30);
block_58:
    temp_v1_10 = M2C_FIELD((void *)0x80156E60, s32 *, 0);
    temp_a2 = M2C_FIELD((s32 *)0x80156E2C, s32 *, 0);
    var_v0_6 = 0 - temp_a2;
    if (temp_a2 >= temp_v1_10) {
        goto block_60;
    }
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = (s32) (temp_v1_10 - M2C_FIELD((s32 *)0x80156E30, s32 *, 0));
    var_v0_6 = 0 - temp_a2;
block_60:
    if (M2C_FIELD((void *)0x80156E60, s32 *, 0) >= var_v0_6) {
        goto block_62;
    }
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = (s32) (M2C_FIELD((void *)0x80156E60, s32 *, 0) + M2C_FIELD((void *)0x80156E30, s32 *, 0));
block_62:
    temp_v1_11 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    temp_a2_2 = M2C_FIELD((s32 *)0x80156E34, s32 *, 0);
    var_v0_7 = 0 - temp_a2_2;
    if (temp_a2_2 >= temp_v1_11) {
        goto block_64;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = (s32) (temp_v1_11 - M2C_FIELD((s32 *)0x80156E38, s32 *, 0));
    var_v0_7 = 0 - temp_a2_2;
block_64:
    var_v0_8 = arg0 & 0x1000;
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) >= var_v0_7) {
        goto block_66;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = (s32) (M2C_FIELD((void *)0x80156E5C, s32 *, 0) + M2C_FIELD((void *)0x80156E38, s32 *, 0));
    var_v0_8 = arg0 & 0x1000;
block_66:
    if (var_v0_8 == 0) {
        goto block_73;
    }
    temp_v1_12 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    if (temp_v1_12 >= 0) {
        goto block_69;
    }
    var_v0_9 = temp_v1_12 + 0x30;
    goto block_85;
block_69:
    if (temp_v1_12 >= 0x10) {
        goto block_71;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0x10;
    goto block_87;
block_71:
    var_v0_10 = arg0 & 0xA000;
    if (temp_v1_12 >= temp_t0) {
        goto block_88;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (temp_v1_12 + M2C_FIELD((s32 *)0x80156E24, s32 *, 0));
    goto block_87;
block_73:
    if (!(arg0 & 0x4000)) {
        goto block_81;
    }
    temp_v1_13 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    temp_v0_7 = temp_v1_13 - 0x30;
    if (temp_v1_13 <= 0) {
        goto block_77;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_7;
    if (temp_v0_7 >= 0) {
        goto block_87;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_87;
block_77:
    if (temp_v1_13 < 9) {
        goto block_79;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 8;
    goto block_87;
block_79:
    var_v0_10 = arg0 & 0xA000;
    if (temp_a3 >= temp_v1_13) {
        goto block_88;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (temp_v1_13 - M2C_FIELD((void *)0x80156E44, s32 *, -0x20));
    goto block_87;
block_81:
    temp_v0_8 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    if (temp_v0_8 <= 0) {
        goto block_84;
    }
    temp_v0_9 = temp_v0_8 - 0x10;
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_9;
    if (temp_v0_9 >= 0) {
        goto block_87;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_87;
block_84:
    var_v0_9 = temp_v0_8 + 0x10;
    if (temp_v0_8 >= 0) {
        goto block_87;
    }
block_85:
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = var_v0_9;
    if (var_v0_9 <= 0) {
        goto block_87;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
block_87:
    var_v0_10 = arg0 & 0xA000;
block_88:
    if (var_v0_10 == 0) {
        goto block_95;
    }
    if (!(arg0 & 0x8000)) {
        goto block_92;
    }
    temp_v1_14 = M2C_FIELD((void *)0x80156E60, s32 *, 0);
    if ((0 - M2C_FIELD((void *)0x80156E2C, s32 *, 0)) >= temp_v1_14) {
        goto block_96;
    }
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = (s32) (temp_v1_14 - M2C_FIELD((void *)0x80156E30, s32 *, 0));
    goto block_96;
block_92:
    var_v1_2 = arg0 & 0xC;
    if (!(arg0 & 0x2000)) {
        goto block_97;
    }
    temp_v1_15 = M2C_FIELD((void *)0x80156E60, s32 *, 0);
    if (temp_v1_15 >= M2C_FIELD((void *)0x80156E2C, s32 *, 0)) {
        goto block_96;
    }
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = (s32) (temp_v1_15 + M2C_FIELD((void *)0x80156E30, s32 *, 0));
    goto block_96;
block_95:
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = 0;
block_96:
    var_v1_2 = arg0 & 0xC;
block_97:
    if (var_v1_2 != 0xC) {
        goto block_107;
    }
    if (M2C_FIELD((void *)0x80156E58, s32 *, 0) == 0) {
        goto block_103;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) >= 0) {
        goto block_101;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_101:
    temp_v1_16 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if (temp_v1_16 >= M2C_FIELD((void *)0x80156E34, s32 *, 0)) {
        goto block_176;
    }
    var_v0_2 = temp_v1_16 + M2C_FIELD((void *)0x80156E38, s32 *, 0);
    goto block_155;
block_103:
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) <= 0) {
        goto block_105;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_105:
    temp_v1_17 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if ((0 - M2C_FIELD((void *)0x80156E34, s32 *, 0)) >= temp_v1_17) {
        goto block_176;
    }
    var_v0_3 = temp_v1_17 - M2C_FIELD((void *)0x80156E38, s32 *, 0);
    goto block_160;
block_107:
    if (!(arg0 & 4)) {
        goto block_112;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) <= 0) {
        goto block_110;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_110:
    temp_v1_18 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if ((0 - M2C_FIELD((void *)0x80156E34, s32 *, 0)) >= temp_v1_18) {
        goto block_167;
    }
    var_v0_4 = temp_v1_18 - M2C_FIELD((void *)0x80156E38, s32 *, 0);
    goto block_166;
block_112:
    if (!(arg0 & 8)) {
        goto block_175;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) >= 0) {
        goto block_115;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_115:
    temp_v1_19 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if (temp_v1_19 >= M2C_FIELD((void *)0x80156E34, s32 *, 0)) {
        goto block_174;
    }
    var_v0_5 = temp_v1_19 + M2C_FIELD((void *)0x80156E38, s32 *, 0);
    goto block_173;
block_117:
    if (!(arg0 & 0x1000)) {
        goto block_125;
    }
    temp_v1_20 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    if (temp_v1_20 >= 0) {
        goto block_121;
    }
    temp_v0_10 = temp_v1_20 + 0x30;
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_10;
    if (temp_v0_10 <= 0) {
        goto block_139;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_139;
block_121:
    if (temp_v1_20 >= 0x10) {
        goto block_123;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0x10;
    goto block_139;
block_123:
    var_v0_11 = arg0 & 0xA000;
    if (temp_v1_20 >= M2C_FIELD((s32 *)0x80156DE8, s32 *, 0)) {
        goto block_140;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (temp_v1_20 + M2C_FIELD((s32 *)0x80156DEC, s32 *, 0));
    goto block_139;
block_125:
    if (!(arg0 & 0x4000)) {
        goto block_133;
    }
    temp_v1_21 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    temp_v0_11 = temp_v1_21 - 0x30;
    if (temp_v1_21 <= 0) {
        goto block_129;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_11;
    if (temp_v0_11 >= 0) {
        goto block_139;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_139;
block_129:
    if (temp_v1_21 < 9) {
        goto block_131;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 8;
    goto block_139;
block_131:
    var_v0_11 = arg0 & 0xA000;
    if (M2C_FIELD((s32 *)0x80156DF0, s32 *, 0) >= temp_v1_21) {
        goto block_140;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = (s32) (temp_v1_21 - M2C_FIELD((void *)0x80156DEC, s32 *, 0));
    goto block_139;
block_133:
    temp_v0_12 = M2C_FIELD((void *)0x80156E44, s32 *, 0);
    if (temp_v0_12 <= 0) {
        goto block_136;
    }
    temp_v0_13 = temp_v0_12 - 0x10;
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_13;
    if (temp_v0_13 >= 0) {
        goto block_139;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
    goto block_139;
block_136:
    temp_v0_14 = temp_v0_12 + 0x10;
    if (temp_v0_12 >= 0) {
        goto block_139;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = temp_v0_14;
    if (temp_v0_14 <= 0) {
        goto block_139;
    }
    M2C_FIELD((void *)0x80156E44, s32 *, 0) = 0;
block_139:
    var_v0_11 = arg0 & 0xA000;
block_140:
    if (var_v0_11 == 0) {
        goto block_147;
    }
    if (!(arg0 & 0x8000)) {
        goto block_144;
    }
    temp_v1_22 = M2C_FIELD((void *)0x80156E60, s32 *, 0);
    if ((0 - M2C_FIELD((s32 *)0x80156DF4, s32 *, 0)) >= temp_v1_22) {
        goto block_148;
    }
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = (s32) (temp_v1_22 - M2C_FIELD((s32 *)0x80156DF8, s32 *, 0));
    goto block_148;
block_144:
    var_v1_3 = arg0 & 0xC;
    if (!(arg0 & 0x2000)) {
        goto block_149;
    }
    temp_v1_23 = M2C_FIELD((void *)0x80156E60, s32 *, 0);
    if (temp_v1_23 >= M2C_FIELD((void *)0x80156DF4, s32 *, 0)) {
        goto block_148;
    }
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = (s32) (temp_v1_23 + M2C_FIELD((void *)0x80156DF8, s32 *, 0));
    goto block_148;
block_147:
    M2C_FIELD((void *)0x80156E60, s32 *, 0) = 0;
block_148:
    var_v1_3 = arg0 & 0xC;
block_149:
    if (var_v1_3 != 0xC) {
        goto block_161;
    }
    if (M2C_FIELD((void *)0x80156E58, s32 *, 0) == 0) {
        goto block_156;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) >= 0) {
        goto block_153;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_153:
    temp_v1_24 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if (temp_v1_24 >= M2C_FIELD((s32 *)0x80156DFC, s32 *, 0)) {
        goto block_176;
    }
    var_v0_2 = temp_v1_24 + M2C_FIELD((s32 *)0x80156E00, s32 *, 0);
block_155:
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = var_v0_2;
    return;
block_156:
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) <= 0) {
        goto block_158;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_158:
    temp_v1_25 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if ((0 - M2C_FIELD((void *)0x80156DFC, s32 *, 0)) >= temp_v1_25) {
        goto block_176;
    }
    var_v0_3 = temp_v1_25 - M2C_FIELD((void *)0x80156E00, s32 *, 0);
block_160:
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = var_v0_3;
    return;
block_161:
    if (!(arg0 & 4)) {
        goto block_168;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) <= 0) {
        goto block_164;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_164:
    temp_v1_26 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if ((0 - M2C_FIELD((void *)0x80156DFC, s32 *, 0)) >= temp_v1_26) {
        goto block_167;
    }
    var_v0_4 = temp_v1_26 - M2C_FIELD((void *)0x80156E00, s32 *, 0);
block_166:
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = var_v0_4;
block_167:
    M2C_FIELD((void *)0x80156E58, s32 *, 0) = 1;
    return;
block_168:
    if (!(arg0 & 8)) {
        goto block_175;
    }
    if (M2C_FIELD((void *)0x80156E5C, s32 *, 0) >= 0) {
        goto block_171;
    }
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_171:
    temp_v1_27 = M2C_FIELD((void *)0x80156E5C, s32 *, 0);
    if (temp_v1_27 >= M2C_FIELD((void *)0x80156DFC, s32 *, 0)) {
        goto block_174;
    }
    var_v0_5 = temp_v1_27 + M2C_FIELD((void *)0x80156E00, s32 *, 0);
block_173:
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = var_v0_5;
block_174:
    M2C_FIELD((void *)0x80156E58, s32 *, 0) = 0;
    return;
block_175:
    M2C_FIELD((void *)0x80156E5C, s32 *, 0) = 0;
block_176:
    return;
}
