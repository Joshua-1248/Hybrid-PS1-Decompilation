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
extern u8 auto_leaf_8006e238();
extern s32 get_dx();
extern M2C_UNK libapi_memcpy();

void *putdispenv(void *arg0) {
    s16 temp_a0;
    s16 temp_a1;
    s16 temp_v0_2;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    u8 temp_v0;
    u8 temp_v0_3;
    void *temp_a1_2;
    void *temp_a1_3;

    var_s3 = 0x08000000;
    if ((u8) M2C_FIELD((u8 *)0x8009C172, u8 *, 0) < 2U) {
        goto block_2;
    }
    M2C_FIELD((M2C_UNK (**)())0x8009C16C, M2C_UNK (**)(), 0)(0x80015D2C, arg0);
block_2:
    if ((u32) (M2C_FIELD((u8 *)0x8009C170, u8 *, 0) - 1) >= 2U) {
        goto block_4;
    }
    var_v1 = ((M2C_FIELD(arg0, u16 *, 2) & 0xFFF) << 0xC) | (get_dx(arg0) & 0xFFF);
    var_v0 = 0x05000000;
    goto block_5;
block_4:
    var_v0 = ((M2C_FIELD(arg0, u16 *, 2) & 0x3FF) << 0xA) | (M2C_FIELD(arg0, u16 *, 0) & 0x3FF);
    var_v1 = 0x05000000;
block_5:
    M2C_FIELD(M2C_FIELD((void **)0x8009C168, void **, 0), M2C_UNK (**)(), 0x10)(var_v0 | var_v1);
    if ((s16) M2C_FIELD((u16 *)0x8009C1E4, u16 *, 0) != M2C_FIELD(arg0, s16 *, 8)) {
        goto block_9;
    }
    if ((s16) M2C_FIELD((u16 *)0x8009C1E6, u16 *, 0) != M2C_FIELD(arg0, s16 *, 0xA)) {
        goto block_9;
    }
    if ((s16) M2C_FIELD((u16 *)0x8009C1E8, u16 *, 0) != M2C_FIELD(arg0, s16 *, 0xC)) {
        goto block_9;
    }
    if ((s16) M2C_FIELD((u16 *)0x8009C1EA, u16 *, 0) == M2C_FIELD(arg0, s16 *, 0xE)) {
        goto block_43;
    }
block_9:
    temp_v0 = auto_leaf_8006e238();
    M2C_FIELD(arg0, u8 *, 0x12) = temp_v0;
    temp_a0 = M2C_FIELD(arg0, s16 *, 0xA);
    temp_v1 = (M2C_FIELD(arg0, s16 *, 8) * 0xA) + 0x260;
    if (!(temp_v0 & 0xFF)) {
        goto block_11;
    }
    var_s1 = temp_a0 + 0x13;
    goto block_12;
block_11:
    var_s1 = temp_a0 + 0x10;
block_12:
    temp_a1 = M2C_FIELD(arg0, s16 *, 0xC);
    if (temp_a1 == 0) {
        goto block_14;
    }
    var_a2 = temp_v1 + (temp_a1 * 0xA);
    goto block_15;
block_14:
    var_a2 = temp_v1 + 0xA00;
block_15:
    temp_v0_2 = M2C_FIELD(arg0, s16 *, 0xE);
    var_s2 = var_s1 + temp_v0_2;
    if (temp_v0_2 != 0) {
        goto block_17;
    }
    var_s2 = var_s1 + 0xF0;
block_17:
    if (temp_v1 < 0x1F4) {
        goto block_20;
    }
    var_a1 = 0xCDA;
    if (temp_v1 >= 0xCDB) {
        goto block_21;
    }
    var_a1 = temp_v1;
    goto block_21;
block_20:
    var_a1 = 0x1F4;
block_21:
    var_a1_2 = var_a1 + 0x50;
    var_v0_2 = var_s1 < 0x10;
    if (var_a2 < var_a1_2) {
        goto block_25;
    }
    var_a1_2 = 0xCDA;
    if (var_a2 >= 0xCDB) {
        goto block_24;
    }
    var_a1_2 = var_a2;
block_24:
    var_v0_2 = var_s1 < 0x10;
block_25:
    if (var_v0_2 != 0) {
        goto block_33;
    }
    if (M2C_FIELD(arg0, u8 *, 0x12) == 0) {
        goto block_29;
    }
    if (var_s1 >= 0x137) {
        goto block_30;
    }
    var_a0 = var_s1;
    goto block_34;
block_29:
    if (var_s1 < 0x101) {
        goto block_32;
    }
block_30:
    var_a0 = 0x100;
    if (M2C_FIELD(arg0, u8 *, 0x12) == 0) {
        goto block_34;
    }
    var_a0 = 0x136;
    goto block_34;
block_32:
    var_a0 = var_s1;
    goto block_34;
block_33:
    var_a0 = 0x10;
block_34:
    var_a1_3 = var_a0 + 2;
    if (var_s2 < var_a1_3) {
        goto block_42;
    }
    if (M2C_FIELD(arg0, u8 *, 0x12) == 0) {
        goto block_38;
    }
    if (var_s2 >= 0x139) {
        goto block_39;
    }
    var_a1_3 = var_s2;
    goto block_42;
block_38:
    if (var_s2 < 0x103) {
        goto block_41;
    }
block_39:
    var_a1_3 = 0x102;
    if (M2C_FIELD(arg0, u8 *, 0x12) == 0) {
        goto block_42;
    }
    var_a1_3 = 0x138;
    goto block_42;
block_41:
    var_a1_3 = var_s2;
block_42:
    temp_a1_2 = M2C_FIELD((void *)0x8009C168, void **, 0);
    M2C_FIELD(temp_a1_2, M2C_UNK (**)(), 0x10)(((var_a1_2 & 0xFFF) << 0xC) | ((var_a1 & 0xFFF) | 0x06000000), temp_a1_2, var_a1_2);
    temp_a1_3 = M2C_FIELD((void *)0x8009C168, void **, 0);
    M2C_FIELD(temp_a1_3, M2C_UNK (**)(), 0x10)(((var_a1_3 & 0x3FF) << 0xA) | ((var_a0 & 0x3FF) | 0x07000000), temp_a1_3);
block_43:
    if (M2C_FIELD((s32 *)0x8009C1EC, s32 *, 0) != M2C_FIELD(arg0, s32 *, 0x10)) {
        goto block_48;
    }
    if ((s16) M2C_FIELD((u16 *)0x8009C1DC, u16 *, 0) != (s16) M2C_FIELD(arg0, u16 *, 0)) {
        goto block_48;
    }
    if ((s16) M2C_FIELD((u16 *)0x8009C1DE, u16 *, 0) != (s16) M2C_FIELD(arg0, u16 *, 2)) {
        goto block_48;
    }
    if ((s16) M2C_FIELD((u16 *)0x8009C1E0, u16 *, 0) != M2C_FIELD(arg0, s16 *, 4)) {
        goto block_48;
    }
    if ((s16) M2C_FIELD((u16 *)0x8009C1E2, u16 *, 0) == M2C_FIELD(arg0, s16 *, 6)) {
        goto block_69;
    }
block_48:
    temp_v0_3 = auto_leaf_8006e238();
    M2C_FIELD(arg0, u8 *, 0x12) = temp_v0_3;
    if ((temp_v0_3 & 0xFF) != 1) {
        goto block_50;
    }
    var_s3 = 0x08000008;
block_50:
    if (M2C_FIELD(arg0, u8 *, 0x11) == 0) {
        goto block_52;
    }
    var_s3 |= 0x10;
block_52:
    if ((u8) M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        goto block_54;
    }
    var_s3 |= 0x20;
block_54:
    if (M2C_FIELD((u8 *)0x8009C173, u8 *, 0) == 0) {
        goto block_56;
    }
    var_s3 |= 0x80;
block_56:
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 4);
    if (temp_v1_2 < 0x119) {
        goto block_64;
    }
    if (temp_v1_2 >= 0x161) {
        goto block_59;
    }
    var_s3 |= 1;
    goto block_64;
block_59:
    if (temp_v1_2 >= 0x191) {
        goto block_61;
    }
    var_s3 |= 0x40;
    goto block_64;
block_61:
    if (temp_v1_2 >= 0x231) {
        goto block_63;
    }
    var_s3 |= 2;
    goto block_64;
block_63:
    var_s3 |= 3;
block_64:
    temp_v1_3 = M2C_FIELD(arg0, s16 *, 6);
    var_v0_3 = temp_v1_3 < 0x121;
    if (M2C_FIELD(arg0, u8 *, 0x12) != 0) {
        goto block_66;
    }
    var_v0_3 = temp_v1_3 < 0x101;
block_66:
    if (var_v0_3 != 0) {
        goto block_68;
    }
    var_s3 |= 0x24;
block_68:
    M2C_FIELD(M2C_FIELD((void *)0x8009C168, void **, 0), M2C_UNK (**)(), 0x10)(var_s3);
block_69:
    libapi_memcpy(0x8009C1DC, arg0, 0x14);
    return arg0;
}
