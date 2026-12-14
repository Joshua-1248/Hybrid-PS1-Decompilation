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
extern M2C_UNK auto_func_8001d658();
extern M2C_UNK auto_func_80044acc();
extern M2C_UNK auto_func_80046328();
extern M2C_UNK auto_func_80046c08();
extern M2C_UNK auto_func_800488d8();
extern M2C_UNK auto_func_80048c94();
extern M2C_UNK auto_func_800595b8();
extern M2C_UNK auto_func_8005b754();
extern M2C_UNK auto_func_8005b9d8();
extern M2C_UNK auto_func_8006849c();
extern s32 func_80046bcc();
extern M2C_UNK gpu_set_material_draw_mode();
extern M2C_UNK muf_loader();
extern s32 split_80047238();
extern M2C_UNK xbuild_8001d204();
extern M2C_UNK xbuild_8001d5c0();
extern M2C_UNK xbuild_80046d44();
extern M2C_UNK xbuild_80046dcc();
extern M2C_UNK xbuild_80047448();
extern M2C_UNK xbuild_800474f0();
extern M2C_UNK xbuild_80047638();

s16 auto_func_800596dc(s32 arg0) {
    s16 sp20;
    s16 sp22;
    s16 sp24;
    s16 sp26;
    s16 sp28;
    u16 sp30;
    u16 sp38;
    s32 sp40;
    s32 sp48;
    s32 sp50;
    s32 sp58;
    s32 sp60;
    u32 sp68;
    s16 temp_a1;
    s16 temp_a2_2;
    s16 temp_s2;
    s16 temp_s2_2;
    s16 temp_s7;
    s16 temp_v0_10;
    s16 temp_v0_11;
    s16 temp_v0_12;
    s16 temp_v0_13;
    s16 temp_v0_14;
    s16 temp_v0_3;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_9;
    s16 temp_v1;
    s16 var_s0_3;
    s16 var_s0_4;
    s16 var_s1;
    s16 var_s1_2;
    s16 var_s1_3;
    s16 var_s1_4;
    s16 var_s6;
    s16 var_v0;
    s16 var_v0_5;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 var_a1;
    s32 var_fp;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s5;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_6;
    s32 var_v0_7;
    u16 temp_s3;
    u16 temp_s3_2;
    u16 temp_s4;
    u16 temp_s4_2;
    void *temp_v0;
    void *temp_v0_4;
    void *temp_v0_8;

    sp40 = 0;
    sp48 = 0;
    sp50 = 0;
    sp58 = 0;
    var_fp = arg0 & 0xF;
    sp60 = 0;
    if (var_fp != 0xF) {
        goto block_2;
    }
    var_fp = 0;
block_2:
    sp30 = 0;
    var_s6 = 0;
    if (!(var_fp & 1)) {
        goto block_5;
    }
    var_v0 = 1;
loop_4:
    var_s6 = var_v0;
    var_v0 = var_s6 + 1;
    if (var_fp & (1 << var_v0)) {
        goto loop_4;
    }
block_5:
    if (M2C_FIELD(M2C_FIELD((void **)0x8009E78C, void **, 0), s32 *, 0x94) != 0xF0) {
        goto block_7;
    }
    var_s0 = M2C_FIELD(saved_reg_gp, s32 *, 0x28C);
    goto loop_8;
block_7:
    var_s0 = M2C_FIELD(saved_reg_gp, s32 *, 0x290);
loop_8:
    if (split_80047238(var_s0) == 0) {
        goto loop_10;
    }
    auto_func_8005b754(1, 0x80015040);
    muf_loader();
    goto loop_8;
loop_10:
    if ((func_80046bcc(0x80015058) << 0x10) == 0) {
        goto block_12;
    }
    auto_func_8005b754(1, 0x8001506C);
    goto loop_10;
block_12:
    xbuild_8001d204(0);
    auto_func_8001d658(4);
    auto_func_80046328(1);
    sp68 = M2C_FIELD((u32 *)0x800ED114, u32 *, 0);
loop_13:
    sp38 = 0x6C - ((s32) (0x100 - M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x94)) >> 1);
    auto_func_80046c08(0);
    if (!(M2C_FIELD((u16 *)0x80176218, u16 *, 0) & 0x40)) {
        goto block_15;
    }
    auto_func_8006849c(0x10, 0xE0);
    xbuild_8001d5c0();
    xbuild_8001d204(1);
    return -1;
block_15:
    if (var_s6 == -1) {
        goto block_18;
    }
    if (!(M2C_FIELD((void *)0x80176218, u16 *, 0) & 0x20)) {
        goto block_18;
    }
    auto_func_8006849c(0x10, 0xE0);
    xbuild_8001d5c0();
    xbuild_8001d204(1);
    return var_s6;
block_18:
    if ((u32) M2C_FIELD((void *)0x800ED114, u32 *, 0) >= sp68) {
        goto block_20;
    }
    sp68 = M2C_FIELD((void *)0x800ED114, u32 *, 0);
block_20:
    var_s0_2 = (M2C_FIELD((void *)0x800ED114, u32 *, 0) - sp68) / 960;
    if (M2C_FIELD((s32 *)0x800ED0D4, s32 *, 0) == 0) {
        goto block_22;
    }
    auto_func_8005b9d8(0, 1);
    sp68 = M2C_FIELD((void *)0x800ED114, u32 *, 0);
    goto block_23;
block_22:
    auto_func_800595b8(0x21C, 0x18, (s16) (0x1E - var_s0_2));
block_23:
    if (var_s0_2 < 0x1F) {
        goto block_25;
    }
    var_s0_2 = 0x1E;
block_25:
    var_s1 = 0;
    if (var_s0_2 != 0x1E) {
        goto block_27;
    }
    return var_s6;
block_27:
    var_v0_2 = 0 << 0x10;
loop_28:
    var_s5 = 0x20;
    if ((var_v0_2 >> 0x10) != var_s6) {
        goto block_30;
    }
    var_s5 = 0x60;
block_30:
    temp_v1 = var_s1 + 0x218;
    sp28 = temp_v1;
    temp_a2 = var_s1 * 0x88;
    temp_s2 = temp_a2 + 0x3C;
    temp_a1 = M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x94) - sp38;
    temp_v0 = (temp_v1 * 0x14) + 0x80101D90;
    temp_s3 = M2C_FIELD(temp_v0, u16 *, 0xE);
    temp_s4 = M2C_FIELD(temp_v0, u16 *, 0x10);
    if (!(var_fp & (1 << var_s1))) {
        goto block_32;
    }
    auto_func_80044acc((s16) (temp_a2 + 0x39), (s16) (temp_a1 - 2), (s16) (temp_s3 + 4), (s16) (temp_s4 + 3), 0x1A, 0x1A, 0x1A, 1);
block_32:
    xbuild_80047638(temp_s2, temp_a1, (s16) (u16) sp28);
    temp_v0_2 = var_s5 & 0xFF;
    auto_func_80044acc((s16) (temp_s2 - 3), (s16) (temp_a1 - 2), (s16) (temp_s3 + 4), (s16) (temp_s4 + 3), temp_v0_2, temp_v0_2, temp_v0_2, 0);
    temp_v0_3 = var_s1 + 1;
    var_s1 = temp_v0_3;
    var_v0_2 = var_s1 << 0x10;
    if (temp_v0_3 < 4) {
        goto loop_28;
    }
    temp_a2_2 = var_s6 + 0x21C;
    sp28 = temp_a2_2;
    temp_v0_4 = (temp_a2_2 * 0x14) + 0x80101D90;
    xbuild_80047638((s16) ((s32) ((M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x98) - M2C_FIELD(temp_v0_4, s16 *, 0xE)) << 0xF) >> 0x10), (M2C_FIELD(temp_v0_4, s16 *, 0x10) + 0x14) - (u16) M2C_FIELD(temp_v0_4, s16 *, 0x10), temp_a2_2);
    var_s1_2 = 0;
    xbuild_80046dcc();
    temp_s3_2 = M2C_FIELD((u16 *)0x8010486E, u16 *, 0);
    temp_s2_2 = (s16) M2C_FIELD((void *)0x8010486E, u16 *, 0);
    temp_s4_2 = M2C_FIELD((u16 *)0x80104870, u16 *, 0);
    temp_s7 = (s16) M2C_FIELD((void *)0x80104870, u16 *, 0);
loop_34:
    var_s0_3 = 0;
    var_v0_3 = 0 << 0x10;
loop_35:
    xbuild_80047448(((((var_v0_3 >> 0x10) * temp_s2_2) + 0x140) - temp_s2_2) - (sp60 >> 8), ((var_s1_2 * temp_s7) + 0x14) - (sp58 >> 8), 0x224);
    temp_v0_5 = var_s0_3 + 1;
    var_s0_3 = temp_v0_5;
    var_v0_3 = var_s0_3 << 0x10;
    if (temp_v0_5 < 3) {
        goto loop_35;
    }
    temp_v0_6 = var_s1_2 + 1;
    var_s1_2 = temp_v0_6;
    if (temp_v0_6 < 3) {
        goto loop_34;
    }
    sp58 += 0x68;
    sp60 += 0x88;
    if (M2C_FIELD((s16 *)0x8009E74A, s16 *, 0) != 0) {
        goto block_39;
    }
    sp58 += 0x68;
    sp60 += 0x88;
block_39:
    sp58 &= 0x3FFF;
    sp60 &= 0x7FFF;
    var_s1_3 = 0;
    var_v0_4 = 0 << 0x10;
loop_40:
    temp_s0 = (((var_v0_4 >> 0x10) * (s16) temp_s4_2) + 0x14) - (sp50 >> 8);
    xbuild_800474f0(0x140, temp_s0, 0x224);
    xbuild_800474f0(0x140 - (s16) temp_s3_2, temp_s0, 0x224);
    temp_v0_7 = var_s1_3 + 1;
    var_s1_3 = temp_v0_7;
    var_v0_4 = var_s1_3 << 0x10;
    if (temp_v0_7 < 3) {
        goto loop_40;
    }
    sp50 = (sp50 + 0xE0) & 0x3FFF;
    gpu_set_material_draw_mode(0x224);
    sp20 = 0xE5;
    sp22 = 0x14;
    sp24 = 0xB6;
    var_v0_5 = 0x6E;
    if (M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x94) != 0xF0) {
        goto block_43;
    }
    var_v0_5 = 0x6C;
block_43:
    sp26 = var_v0_5;
    xbuild_80046d44(&sp20);
    temp_v0_8 = ((s16) (u16) sp28 * 0x14) + 0x80101D90;
    auto_func_80044acc((s16) (((s32) (M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x98) - (s16) M2C_FIELD(temp_v0_8, u16 *, 0xE)) >> 1) - 3), 0x12, (s16) (M2C_FIELD(temp_v0_8, u16 *, 0xE) + 4), (s16) (M2C_FIELD(temp_v0_8, u16 *, 0x10) + 3), 0x60, 0x60, 0x60, 0);
    if (!(M2C_FIELD((void *)0x80176218, u16 *, 0) & 0x8000)) {
        goto block_49;
    }
    if (sp30 != 0) {
        goto block_49;
    }
    auto_func_8006849c(4, 0xE0);
    temp_v0_9 = (var_s6 - 1) & 3;
    var_s6 = temp_v0_9;
    sp30 = 1;
    if (!(var_fp & (1 << temp_v0_9))) {
        goto block_57;
    }
    var_v0_6 = var_s6 - 1;
loop_47:
    temp_v0_10 = var_v0_6 & 3;
    var_s6 = temp_v0_10;
    var_v0_6 = var_s6 - 1;
    if (var_fp & (1 << temp_v0_10)) {
        goto loop_47;
    }
    goto block_57;
block_49:
    if (!(M2C_FIELD((void *)0x80176218, u16 *, 0) & 0x2000)) {
        goto block_55;
    }
    if (sp30 != 0) {
        goto block_55;
    }
    auto_func_8006849c(4, 0xE0);
    temp_v0_11 = (var_s6 + 1) & 3;
    var_s6 = temp_v0_11;
    sp30 = 1;
    if (!(var_fp & (1 << temp_v0_11))) {
        goto block_57;
    }
    var_v0_7 = var_s6 + 1;
loop_53:
    temp_v0_12 = var_v0_7 & 3;
    var_s6 = temp_v0_12;
    var_v0_7 = var_s6 + 1;
    if (var_fp & (1 << temp_v0_12)) {
        goto loop_53;
    }
    goto block_57;
block_55:
    if (M2C_FIELD((void *)0x80176218, u16 *, 0) & 0xA000) {
        goto block_57;
    }
    sp30 = 0;
block_57:
    var_s1_4 = 0;
    xbuild_80046dcc();
loop_58:
    var_s0_4 = 0;
    var_a1 = 0 << 0x10;
loop_59:
    xbuild_80047448(((s32) (var_s1_4 << 0x10) >> 9) + ((sp48 >> 8) - 0x80), (var_a1 >> 0xA) + ((sp40 >> 8) - 0x40), var_s6 + 0x220);
    temp_v0_13 = var_s0_4 + 1;
    var_s0_4 = temp_v0_13;
    var_a1 = var_s0_4 << 0x10;
    if (temp_v0_13 < 6) {
        goto loop_59;
    }
    temp_v0_14 = var_s1_4 + 1;
    var_s1_4 = temp_v0_14;
    if (temp_v0_14 < 7) {
        goto loop_58;
    }
    gpu_set_material_draw_mode((s16) (var_s6 + 0x220), var_a1);
    sp40 += 0x80;
    sp48 += 0x100;
    if (M2C_FIELD((void *)0x8009E74A, s16 *, 0) != 0) {
        goto block_63;
    }
    sp40 += 0x80;
    sp48 += 0x100;
block_63:
    sp40 &= 0x3FFF;
    sp48 &= 0x7FFF;
    sp20 = 0;
    sp24 = (s16) M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x98);
    sp22 = 0;
    sp26 = 0xF0;
    xbuild_80046d44(&sp20);
    auto_func_80048c94();
    auto_func_800488d8();
    goto loop_13;
}
