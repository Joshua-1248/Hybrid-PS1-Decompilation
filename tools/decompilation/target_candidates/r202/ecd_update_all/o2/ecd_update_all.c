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
extern s16 auto_func_8009d834();
extern s16 auto_func_8009d874();
extern M2C_UNK ecd_free();
extern M2C_UNK ecd_pool_maintenance();
extern M2C_UNK ecd_relink_room();
extern M2C_UNK ecd_update_by_type();
extern M2C_UNK entity_script_interpreter();
extern M2C_UNK libapi_printf();
extern M2C_UNK split_8003352c();
extern M2C_UNK split_80033dd0();
extern M2C_UNK xbuild_8002065c();
extern s16 xbuild_80064090();
extern M2C_UNK xbuild_8006990c();

void ecd_update_all(void *arg0, s16 arg1, s32 arg2, M2C_UNK arg3) {
    M2C_UNK var_a3;
    M2C_UNK var_s5;
    M2C_UNK var_s6;
    s16 temp_a0;
    s16 temp_a1;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_v0_5;
    s16 temp_v1_5;
    s16 var_a1;
    s16 var_s1;
    s16 var_s4;
    s32 temp_a1_2;
    s32 temp_v0;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1_2;
    u16 *temp_v0_4;
    u32 temp_v0_2;
    u32 temp_v0_3;
    u32 temp_v1_2;
    u8 *temp_v1;
    void *var_a0;
    void *var_s0;
    void *var_s3_2;
    void *var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    temp_v1 = M2C_FIELD(saved_reg_gp, u8 **, 0x98);
    M2C_FIELD(temp_v1, u8 *, 0) = M2C_FIELD(temp_v1, u8 *, 0);
    temp_v1_2 = M2C_FIELD(saved_reg_gp, u32 *, 0x1568) + 1;
    M2C_FIELD(saved_reg_gp, u32 *, 0x1568) = temp_v1_2;
    M2C_FIELD(saved_reg_gp, u16 *, 0x1768) = (u16) ((M2C_FIELD(saved_reg_gp, u16 *, 0x1768) + 0x10) & 0x3FF);
    if (temp_v1_2 < 0x3DU) {
        goto block_13;
    }
    M2C_FIELD(saved_reg_gp, u32 *, 0x1568) = 0U;
    var_v1 = (void *)0x800EE2D0;
    var_a1 = 0;
    var_a2 = 0xEA;
    var_a0 = (void *)0x80000;
loop_2:
    temp_v0 = var_a2 - 1;
    if (!(M2C_FIELD(var_v1, s32 *, 4) & 0x80000)) {
        goto block_4;
    }
    var_a1 += 1;
block_4:
    var_a2 = temp_v0;
    var_v1 += 0x7C;
    if ((temp_v0 << 0x10) != 0) {
        goto loop_2;
    }
    if (var_a1 >= 5) {
        goto block_13;
    }
    var_a2 = 0xEA;
    var_a3 = 0x180008;
    var_a0 = (void *)0x800EE2D4;
loop_7:
    if (var_a1 >= 7) {
        goto block_13;
    }
    temp_v1_3 = M2C_FIELD(var_a0, s32 *, 0);
    var_v0 = var_a2 - 1;
    if ((temp_v1_3 & 0x180008) != 8) {
        goto block_12;
    }
    if (M2C_FIELD(var_a0, s16 *, 0x16) == 0x66) {
        goto block_11;
    }
    M2C_FIELD(var_a0, s32 *, 0) = (s32) (temp_v1_3 | 0x80000);
    var_a1 += 1;
block_11:
    var_v0 = var_a2 - 1;
block_12:
    var_a2 = var_v0;
    var_a0 += 0x7C;
    if ((var_v0 << 0x10) != 0) {
        goto loop_7;
    }
block_13:
    temp_v0_2 = M2C_FIELD(saved_reg_gp, u32 *, 0x156C) + 1;
    M2C_FIELD(saved_reg_gp, u32 *, 0x156C) = temp_v0_2;
    if (temp_v0_2 < 0x189DU) {
        goto block_19;
    }
    var_a1 = 1;
    var_a3 = 0xFF;
    var_a2 = 0x800A09C0;
    var_a0 = (void *)0x800EE34C;
    M2C_FIELD(saved_reg_gp, u32 *, 0x156C) = 0U;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1574) = 0;
loop_15:
    if (M2C_FIELD(var_a0, s32 *, 4) == 0) {
        goto block_17;
    }
    if (M2C_FIELD(var_a0, s16 *, 0x1A) != 0xFF) {
        goto block_18;
    }
block_17:
    temp_v1_4 = M2C_FIELD(saved_reg_gp, s32 *, 0x1574);
    M2C_FIELD((0x800A09C0 + (temp_v1_4 * 2)), s16 *, 0) = var_a1;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1574) = (s32) (temp_v1_4 + 1);
block_18:
    var_a1 += 1;
    var_a0 += 0x7C;
    if (var_a1 < 0xEA) {
        goto loop_15;
    }
block_19:
    temp_v0_3 = M2C_FIELD(saved_reg_gp, u32 *, 0x1570) + 1;
    M2C_FIELD(saved_reg_gp, u32 *, 0x1570) = temp_v0_3;
    if (temp_v0_3 < 0x20D1U) {
        goto block_21;
    }
    M2C_FIELD(saved_reg_gp, u32 *, 0x1570) = 0U;
    ecd_pool_maintenance(var_a0, var_a1, var_a2, var_a3);
block_21:
    M2C_FIELD(saved_reg_gp, s32 *, 0x1580) = (s32) M2C_FIELD((s32 *)0x800ED114, s32 *, 0);
    var_a1_2 = 0;
    if (M2C_FIELD((s32 *)0x8009D068, s32 *, 0) < 5) {
        goto block_23;
    }
    var_a1_2 = M2C_FIELD((s32 *)0x8009E980, s32 *, 0) & 1;
block_23:
    var_s4 = 0xE9;
    var_s3 = 0x800EE34C;
    var_s0 = (u16 *)0x800EE2E4 + 0xA8;
    M2C_FIELD(saved_reg_gp, s32 *, 0x157C) = var_a1_2;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1584) = 0;
    M2C_FIELD(saved_reg_gp, u16 *, 0x1588) = (u16) M2C_FIELD((u16 *)0x800EE2E4, u16 *, 0);
    M2C_FIELD(saved_reg_gp, u16 *, 0x158C) = (u16) M2C_FIELD((u16 *)0x800EE2E6, u16 *, 0);
loop_24:
    if (M2C_FIELD(var_s0, s32 *, -0x3C) == 0) {
        goto block_78;
    }
    temp_v1_5 = M2C_FIELD(var_s0, s16 *, -0x26);
    if (temp_v1_5 == 0) {
        goto block_78;
    }
    if (temp_v1_5 != 0xFF) {
        goto block_28;
    }
    libapi_printf(0x80011E38);
    M2C_FIELD(var_s0, s32 *, -0x3C) = 0;
    split_80033dd0();
block_28:
    temp_v1_6 = M2C_FIELD(var_s0, s32 *, -0x3C);
    if (!(temp_v1_6 & 0x80)) {
        goto block_30;
    }
    ecd_free((s32) ((0 - ((var_s3 - 0x800EE2D0) * 0x42108421)) << 0xE) >> 0x10);
    var_s4 -= 1;
    goto block_79;
block_30:
    if (!(temp_v1_6 & 0xE)) {
        goto block_78;
    }
    if (M2C_FIELD((s32 *)0x8009E774, s32 *, 0) == 0) {
        goto block_44;
    }
    var_v0_2 = 1;
    if (temp_v1_6 & 0x180000) {
        goto block_45;
    }
    var_v0_2 = 0;
    if (M2C_FIELD(saved_reg_gp, s32 *, 0x157C) != 0) {
        goto block_45;
    }
    var_v0_2 = 1;
    if (temp_v1_6 & 0x1000) {
        goto block_45;
    }
    var_v1_2 = M2C_FIELD(var_s0, s16 *, -0x2C) - (s16) M2C_FIELD(saved_reg_gp, u16 *, 0x1588);
    if (var_v1_2 >= 0) {
        goto block_37;
    }
    var_v1_2 = 0 - var_v1_2;
block_37:
    var_v0_3 = M2C_FIELD(var_s0, s16 *, -0x2A) - (s16) M2C_FIELD(saved_reg_gp, u16 *, 0x158C);
    if (var_v0_3 >= 0) {
        goto block_39;
    }
    var_v0_3 = 0 - var_v0_3;
block_39:
    if (var_v1_2 >= 0x300) {
        goto block_41;
    }
    var_v0_2 = 1;
    if (var_v0_3 < 0x300) {
        goto block_45;
    }
block_41:
    var_v0_2 = 0;
    if (M2C_FIELD(saved_reg_gp, s32 *, 0x1584) != 0) {
        goto block_45;
    }
    if ((u32) (M2C_FIELD((void *)0x800ED114, s32 *, 0) - M2C_FIELD(saved_reg_gp, s32 *, 0x1580)) < 7U) {
        goto block_44;
    }
    M2C_FIELD(saved_reg_gp, s32 *, 0x1584) = 1;
    var_v0_2 = 0;
    goto block_45;
block_44:
    var_v0_2 = 1;
block_45:
    if (var_v0_2 == 0) {
        goto block_78;
    }
    var_s6 = 0;
    var_s5 = 0;
    if (!(temp_v1_6 & 4)) {
        goto block_61;
    }
    if (M2C_FIELD(var_s0, s16 *, -0x30) != 0) {
        goto block_60;
    }
    var_s6 = 1;
    M2C_FIELD(var_s0, u16 **, -0x34) = (u16 *) (M2C_FIELD(var_s0, u16 **, -0x34) + 4);
loop_49:
    temp_s1 = M2C_FIELD(M2C_FIELD(var_s0, u16 **, -0x34), s16 *, 0);
    if (temp_s1 >= 0) {
        goto block_59;
    }
    if (temp_s1 != -1) {
        goto block_52;
    }
    var_s5 = 1;
    M2C_FIELD(var_s0, u16 **, -0x34) = (u16 *) M2C_FIELD(var_s0, u16 **, -0x18);
block_52:
    if (temp_s1 != -2) {
        goto block_54;
    }
    entity_script_interpreter(var_s3);
    temp_v0_4 = M2C_FIELD(var_s0, u16 **, -0x34);
    M2C_FIELD(var_s0, u16 **, -0x34) = (u16 *) (temp_v0_4 + 4);
    if (M2C_FIELD(temp_v0_4, s16 *, 4) < 0) {
        goto loop_49;
    }
block_54:
    if (temp_s1 != -3) {
        goto block_56;
    }
    M2C_FIELD(var_s0, s32 *, -0x3C) = (s32) (temp_v1_6 | 0x80);
    M2C_FIELD(var_s0, u16 **, -0x34) = (u16 *) (M2C_FIELD(var_s0, u16 **, -0x34) + 4);
block_56:
    if (temp_s1 != -4) {
        goto block_58;
    }
    M2C_FIELD(var_s0, u16 **, -0x34) = (u16 *) (M2C_FIELD(var_s0, u16 **, -0x34) - 4);
block_58:
block_59:
    M2C_FIELD(var_s0, u16 *, 0xC) = (u16) M2C_FIELD(M2C_FIELD(var_s0, u16 **, -0x34), u16 *, 0);
    M2C_FIELD(var_s0, s16 *, -0x30) = (s16) M2C_FIELD(M2C_FIELD(var_s0, u16 **, -0x34), u16 *, 2);
block_60:
    M2C_FIELD(var_s0, s16 *, -0x30) = (s16) ((u16) M2C_FIELD(var_s0, s16 *, -0x30) - 1);
block_61:
    if (!(temp_v1_6 & 8)) {
        goto block_78;
    }
    var_s1 = 0;
    if (!(temp_v1_6 & 2)) {
        goto block_77;
    }
    temp_a1 = M2C_FIELD(var_s0, s16 *, 0x10);
    if ((temp_a1 | M2C_FIELD(var_s0, s16 *, 0xE)) == 0) {
        goto block_76;
    }
    temp_a0 = M2C_FIELD(var_s0, s16 *, 0x12);
    M2C_FIELD(var_s0, s32 *, -0x14) = (s32) (M2C_FIELD(var_s0, s32 *, -0x14) + ((s32) (M2C_FIELD((0x8008F91C + (temp_a0 * 4)), s32 *, 0) * temp_a1) >> 7));
    temp_s2 = M2C_FIELD(var_s0, s16 *, -0x2E);
    temp_a1_2 = M2C_FIELD(var_s0, s32 *, -0x3C);
    M2C_FIELD(var_s0, s32 *, -0xC) = (s32) (M2C_FIELD(var_s0, s32 *, -0xC) + (M2C_FIELD(var_s0, s16 *, 0xE) << 9));
    M2C_FIELD(var_s0, s32 *, -0x10) = (s32) (M2C_FIELD(var_s0, s32 *, -0x10) + ((s32) (M2C_FIELD((0x8008F91C + (((0x400 - temp_a0) & 0xFFF) * 4)), s32 *, 0) * temp_a1) >> 7));
    M2C_FIELD(var_s0, s16 *, -0x28) = (s16) M2C_FIELD(var_s0, s16 *, -0xA);
    M2C_FIELD(var_s0, s16 *, -0x2C) = (s16) M2C_FIELD(var_s0, s16 *, -0x12);
    M2C_FIELD(var_s0, s16 *, -0x2A) = (s16) M2C_FIELD(var_s0, s16 *, -0xE);
    if (!(temp_a1_2 & 0x8000)) {
        goto block_66;
    }
    var_s1 = auto_func_8009d834(var_s3, temp_a1_2);
    goto block_74;
block_66:
    if (!(temp_a1_2 & 0x10000)) {
        goto block_71;
    }
    if (!(temp_a1_2 & 0x20000)) {
        goto block_70;
    }
    var_s1 = auto_func_8009d874(var_s3, temp_a1_2);
    if ((var_s1 << 0x10) == 0) {
        goto block_74;
    }
    M2C_FIELD(var_s0, s16 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, -0x3C) = (s32) (M2C_FIELD(var_s0, s32 *, -0x3C) & 0xFFFDFFFF);
    goto block_74;
block_70:
    M2C_FIELD(var_s0, s16 *, 0x10) = 0;
    xbuild_8002065c(var_s3, temp_a1_2);
    goto block_74;
block_71:
    temp_v0_5 = xbuild_80064090(M2C_FIELD(var_s0, s16 *, -0x2C), M2C_FIELD(var_s0, s16 *, -0x2A));
    if (!(temp_v0_5 & 0x8000)) {
        goto block_73;
    }
    M2C_FIELD(var_s0, s32 *, -0x3C) = (s32) (M2C_FIELD(var_s0, s32 *, -0x3C) | 0x80);
    goto block_74;
block_73:
    M2C_FIELD(var_s0, s16 *, -0x2E) = temp_v0_5;
block_74:
    if (temp_s2 == M2C_FIELD(var_s0, s16 *, -0x2E)) {
        goto block_76;
    }
    ecd_relink_room(var_s3, temp_s2);
block_76:
    M2C_FIELD(var_s0, s32 *, -8) = (s32) M2C_FIELD(var_s0, s32 *, -0x14);
    M2C_FIELD(var_s0, s32 *, -4) = (s32) M2C_FIELD(var_s0, s32 *, -0x10);
    M2C_FIELD(var_s0, s32 *, 0) = (s32) M2C_FIELD(var_s0, s32 *, -0xC);
block_77:
    ecd_update_by_type(var_s3, var_s5, var_s1, var_s6);
block_78:
    var_s4 -= 1;
block_79:
    var_s0 += 0x7C;
    var_s3 += 0x7C;
    if (var_s4 != 0) {
        goto loop_24;
    }
    xbuild_8006990c();
    var_s3_2 = (void *)0x800EE2D0;
loop_81:
    if (!(M2C_FIELD(var_s3_2, s32 *, 4) & 0x80)) {
        goto block_83;
    }
    ecd_free((s32) var_s4);
block_83:
    var_s4 += 1;
    var_s3_2 += 0x7C;
    if (var_s4 < 0xEA) {
        goto loop_81;
    }
    split_8003352c();
    return;
}
