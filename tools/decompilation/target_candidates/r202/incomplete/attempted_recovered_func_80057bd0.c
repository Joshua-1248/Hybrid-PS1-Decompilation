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
extern M2C_UNK SetDrawMode();
extern M2C_UNK auto_func_800448cc();
extern M2C_UNK auto_func_80044acc();
extern M2C_UNK auto_func_80057a8c();
extern M2C_UNK auto_leaf_80045064();
extern M2C_UNK auto_switch_80045968();
extern M2C_UNK sprintf();
extern M2C_UNK xbuild_80044e74();
extern M2C_UNK xbuild_80044fa8();
extern M2C_UNK xbuild_80047638();

void recovered_func_80057bd0(void) {
    M2C_UNK sp20;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 var_a2_2;
    s16 var_a2_3;
    s16 var_a3;
    s16 var_s5;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 temp_lo_4;
    s32 temp_lo_5;
    s32 temp_lo_6;
    s32 temp_v0;
    s32 var_a2;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    s32 var_v1;
    s8 temp_a0;
    s8 temp_a3_8;
    s8 temp_s0_4;
    s8 temp_t1;
    s8 temp_t5;
    s8 temp_v1;
    u16 temp_a0_6;
    u16 temp_t2;
    u32 temp_a1_7;
    u32 temp_a1_8;
    u32 temp_a3;
    u32 temp_a3_2;
    u32 temp_a3_3;
    u32 temp_a3_4;
    u32 temp_a3_5;
    u32 temp_a3_6;
    u32 temp_a3_7;
    u32 temp_s0_2;
    u32 temp_s0_3;
    u32 temp_t8;
    u32 temp_t8_2;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_a0_7;
    void *temp_a0_8;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_a1_4;
    void *temp_a1_5;
    void *temp_a1_6;
    void *temp_a1_9;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v1_2;

    if ((u32) M2C_FIELD((u32 *)0x8009E888, u32 *, 0) >= (u32) M2C_FIELD((u32 *)0x8009E860, u32 *, 0)) {
        goto block_72;
    }
    var_s5 = M2C_FIELD((s16 *)0x800EE318, s16 *, 0);
    if (var_s5 >= 0) {
        goto block_3;
    }
    var_s5 = 0;
block_3:
    if (M2C_FIELD((s32 *)0x800ED10C, s32 *, 0) == 0) {
        goto block_5;
    }
    xbuild_80047638(0x118, 0xD2, 0x121);
block_5:
    if (M2C_FIELD((void *)0x80156ED8, s32 *, 0) == 0) {
        goto block_7;
    }
    auto_leaf_80045064(0xFF, 0x40, 0x40);
    xbuild_80044e74(0x118, 0x14);
    sprintf(&sp20, 0x80015010, M2C_FIELD((void *)0x80156ED8, s32 *, -0x1C), M2C_FIELD((void *)0x80156ED8, s32 *, -0x18));
    xbuild_80044fa8(&sp20);
    auto_switch_80045968(1);
block_7:
    var_s2 = 0x28;
    var_s1 = 1;
    var_a2 = 1 * 2;
loop_8:
    if (M2C_FIELD((0x800DBED0 + var_a2), s16 *, 0) != 0) {
        goto block_10;
    }
    temp_a2 = M2C_FIELD((var_a2 + 0x80090000), s16 *, -0x3350);
    temp_s0 = (temp_a2 * 0x14) + 0x80101D90;
    xbuild_80047638(0x11C - ((u16) M2C_FIELD(temp_s0, u16 *, 0xE) >> 1), var_s2, temp_a2);
    var_s2 = var_s2 + 3 + M2C_FIELD(temp_s0, u16 *, 0x10);
block_10:
    var_s1 += 1;
    var_a2 = var_s1 * 2;
    if (var_s1 < 0xF) {
        goto loop_8;
    }
    if (var_s2 == 0x28) {
        goto block_13;
    }
    auto_func_80044acc(0x10F, 0x25, 0x1A, (s16) (var_s2 - 0x25), 0x20, 0x20, 0x20, 0x80);
block_13:
    if (!(M2C_FIELD((s32 *)0x80156E40, s32 *, 0) & 1)) {
        goto block_15;
    }
    xbuild_80047638(0x10, 0xB4, 0x127);
block_15:
    if (!(M2C_FIELD((void *)0x80156E40, s32 *, 0) & 2)) {
        goto block_17;
    }
    xbuild_80047638(0x10, 0xBF, 0x12B);
block_17:
    if (!(M2C_FIELD((void *)0x80156E40, s32 *, 0) & 4)) {
        goto block_19;
    }
    xbuild_80047638(0x10, 0xCA, 0x129);
block_19:
    if (!(M2C_FIELD((void *)0x80156E40, s32 *, 0) & 8)) {
        goto block_21;
    }
    xbuild_80047638(0x10, 0xD5, 0x152);
block_21:
    if (M2C_FIELD((s32 *)0x80156EAC, s32 *, 0) == 0) {
        goto block_23;
    }
    xbuild_80047638(0xF, 0xAD, 0x140);
block_23:
    if (M2C_FIELD((s32 *)0x80156EB0, s32 *, 0) == 0) {
        goto block_25;
    }
    xbuild_80047638(0x22, 0xAD, 0x13E);
block_25:
    if (M2C_FIELD((s32 *)0x80156EB4, s32 *, 0) == 0) {
        goto block_27;
    }
    xbuild_80047638(0x2A, 0xAD, 0x13F);
block_27:
    if (M2C_FIELD((void *)0x80156E80, s32 *, 0) <= 0) {
        goto block_30;
    }
    temp_v0 = M2C_FIELD((void *)0x80156E80, s32 *, 4);
    if (temp_v0 == 0) {
        goto block_30;
    }
    temp_a2_2 = M2C_FIELD(((temp_v0 * 2) + 0x80090000), s16 *, -0x3350);
    temp_v0_2 = (temp_a2_2 * 0x14) + 0x80101D90;
    xbuild_80047638(((s32) (0x10 - M2C_FIELD(temp_v0_2, u16 *, 0xE)) >> 1) + 0x40, ((s32) (0x10 - M2C_FIELD(temp_v0_2, u16 *, 0x10)) >> 1) + 0xA3, temp_a2_2);
    auto_func_80044acc(0x3E, 0xA2, 0x13, 0x13, 0x20, 0x20, 0x20, 0x80);
block_30:
    if (M2C_FIELD((void *)0x80156D80, s32 *, 0) == 0) {
        goto block_32;
    }
    var_v1 = M2C_FIELD((void *)0x80156D80, s32 *, 0x184);
    var_v0 = var_v1 * 2;
    goto block_33;
block_32:
    var_v1 = M2C_FIELD((s32 *)0x80156DBC, s32 *, 0);
    var_v0 = var_v1 * 2;
block_33:
    temp_v1 = M2C_FIELD((((((var_v0 + var_v1) * 4) - var_v1) * 4) + 0x80090000), s8 *, -0x6964);
    if (temp_v1 == -1) {
        goto block_36;
    }
    if (M2C_FIELD((s32 *)0x80156D78, s32 *, 0) != 0) {
        goto block_36;
    }
    auto_func_800448cc(0x1A, (temp_v1 * 5) + 0xC1, 0x2B, 3, 0xB4, 0xB4, 0xB4);
block_36:
    temp_v1_2 = (M2C_FIELD((void *)0x80156DBC, s32 *, 0) * 0x2C) + 0x8008968C;
    temp_a0 = M2C_FIELD(temp_v1_2, s8 *, 0x10);
    if (temp_a0 == -1) {
        goto block_41;
    }
    if (M2C_FIELD(temp_v1_2, s8 *, 0xB) > 0) {
        goto block_39;
    }
    var_a3 = M2C_FIELD(((temp_a0 * 2) + 0x800E0000), s16 *, -0x49C8);
    goto block_40;
block_39:
    var_a3 = (s16) M2C_FIELD(((M2C_FIELD((void *)0x80156DBC, s32 *, 0) * 0x2C) + 0x80090000), s8 *, -0x696B);
block_40:
    auto_func_80057a8c(0x1E, 0xB4, 3, var_a3);
block_41:
    auto_func_80057a8c(0x3C, 0xB4, 2, M2C_FIELD((s16 *)0x800DB644, s16 *, 0));
    if (M2C_FIELD((s16 *)0x800DB644, s16 *, 0) == 0) {
        goto block_43;
    }
    xbuild_80047638(0x2E, 0xB3, 0x11B);
block_43:
    temp_lo = (s32) (M2C_FIELD((s16 *)0x800DB638, s16 *, 0) * 0x2A) / (s16) M2C_FIELD((s16 *)0x80089C0C, s16 *, 0);
    if (temp_lo == 0) {
        goto block_45;
    }
    temp_a3 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a3 + 0x18);
    M2C_FIELD(temp_a3, s8 *, 3) = 5;
    M2C_FIELD(temp_a3, s8 *, 7) = 0x28;
    M2C_FIELD(temp_a3, u16 *, 8) = 0x1BU;
    M2C_FIELD(temp_a3, s16 *, 0xA) = 0xC2;
    temp_v1_3 = temp_lo + 0x1B;
    M2C_FIELD(temp_a3, s16 *, 0xC) = temp_v1_3;
    M2C_FIELD(temp_a3, u16 *, 0xE) = 0xC2U;
    M2C_FIELD(temp_a3, u16 *, 0x10) = 0x1BU;
    M2C_FIELD(temp_a3, u16 *, 0x12) = 0xC4U;
    M2C_FIELD(temp_a3, s16 *, 0x14) = temp_v1_3;
    M2C_FIELD(temp_a3, s16 *, 0x16) = 0xC4;
    M2C_FIELD(temp_a3, s8 *, 4) = 0x80;
    M2C_FIELD(temp_a3, s8 *, 5) = 0x80;
    M2C_FIELD(temp_a3, s8 *, 6) = 0x80;
    temp_a1 = M2C_FIELD((void **)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1, s32 *, 0x80) & 0xFF000000) | (temp_a3 & 0xFFFFFF));
block_45:
    temp_lo_2 = (s32) (M2C_FIELD((s16 *)0x800DB63A, s16 *, 0) * 0x2A) / (s16) M2C_FIELD((s16 *)0x80089C0E, s16 *, 0);
    if (temp_lo_2 == 0) {
        goto block_47;
    }
    temp_a3_2 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a3_2 + 0x18);
    M2C_FIELD(temp_a3_2, s8 *, 3) = 5;
    M2C_FIELD(temp_a3_2, s8 *, 7) = 0x28;
    M2C_FIELD(temp_a3_2, u16 *, 8) = 0x1BU;
    M2C_FIELD(temp_a3_2, s16 *, 0xA) = 0xC7;
    temp_v1_4 = temp_lo_2 + 0x1B;
    M2C_FIELD(temp_a3_2, s16 *, 0xC) = temp_v1_4;
    M2C_FIELD(temp_a3_2, u16 *, 0xE) = 0xC7U;
    M2C_FIELD(temp_a3_2, u16 *, 0x10) = 0x1BU;
    M2C_FIELD(temp_a3_2, u16 *, 0x12) = 0xC9U;
    M2C_FIELD(temp_a3_2, s16 *, 0x14) = temp_v1_4;
    M2C_FIELD(temp_a3_2, s16 *, 0x16) = 0xC9;
    M2C_FIELD(temp_a3_2, s8 *, 4) = 0xA2;
    M2C_FIELD(temp_a3_2, s8 *, 5) = 0x5A;
    M2C_FIELD(temp_a3_2, s8 *, 6) = 0x30;
    temp_a1_2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3_2, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_2, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1_2, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1_2, s32 *, 0x80) & 0xFF000000) | (temp_a3_2 & 0xFFFFFF));
block_47:
    temp_lo_3 = (s32) (M2C_FIELD((s16 *)0x800DB63C, s16 *, 0) * 0x2A) / (s16) M2C_FIELD((s16 *)0x80089C10, s16 *, 0);
    if (temp_lo_3 == 0) {
        goto block_49;
    }
    temp_a3_3 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a3_3 + 0x18);
    M2C_FIELD(temp_a3_3, s8 *, 3) = 5;
    M2C_FIELD(temp_a3_3, s8 *, 7) = 0x28;
    M2C_FIELD(temp_a3_3, u16 *, 8) = 0x1BU;
    M2C_FIELD(temp_a3_3, s16 *, 0xA) = 0xCC;
    temp_v1_5 = temp_lo_3 + 0x1B;
    M2C_FIELD(temp_a3_3, s16 *, 0xC) = temp_v1_5;
    M2C_FIELD(temp_a3_3, u16 *, 0xE) = 0xCCU;
    M2C_FIELD(temp_a3_3, u16 *, 0x10) = 0x1BU;
    M2C_FIELD(temp_a3_3, u16 *, 0x12) = 0xCEU;
    M2C_FIELD(temp_a3_3, s16 *, 0x14) = temp_v1_5;
    M2C_FIELD(temp_a3_3, s16 *, 0x16) = 0xCE;
    M2C_FIELD(temp_a3_3, s8 *, 4) = 0xA2;
    M2C_FIELD(temp_a3_3, s8 *, 5) = 0xA8;
    M2C_FIELD(temp_a3_3, s8 *, 6) = 0x20;
    temp_a1_3 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3_3, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3_3, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_3, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1_3, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1_3, s32 *, 0x80) & 0xFF000000) | (temp_a3_3 & 0xFFFFFF));
block_49:
    temp_lo_4 = (s32) (M2C_FIELD((s16 *)0x800DB63E, s16 *, 0) * 0x2A) / (s16) M2C_FIELD((s16 *)0x80089C12, s16 *, 0);
    if (temp_lo_4 == 0) {
        goto block_51;
    }
    temp_a3_4 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a3_4 + 0x18);
    M2C_FIELD(temp_a3_4, s8 *, 3) = 5;
    M2C_FIELD(temp_a3_4, s8 *, 7) = 0x28;
    M2C_FIELD(temp_a3_4, u16 *, 8) = 0x1BU;
    M2C_FIELD(temp_a3_4, s16 *, 0xA) = 0xD1;
    temp_v1_6 = temp_lo_4 + 0x1B;
    M2C_FIELD(temp_a3_4, s16 *, 0xC) = temp_v1_6;
    M2C_FIELD(temp_a3_4, u16 *, 0xE) = 0xD1U;
    M2C_FIELD(temp_a3_4, u16 *, 0x10) = 0x1BU;
    M2C_FIELD(temp_a3_4, u16 *, 0x12) = 0xD3U;
    M2C_FIELD(temp_a3_4, s16 *, 0x14) = temp_v1_6;
    M2C_FIELD(temp_a3_4, s16 *, 0x16) = 0xD3;
    M2C_FIELD(temp_a3_4, s8 *, 4) = 0x40;
    M2C_FIELD(temp_a3_4, s8 *, 5) = 0x10;
    M2C_FIELD(temp_a3_4, s8 *, 6) = 0xC4;
    temp_a1_4 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3_4, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3_4, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_4, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1_4, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1_4, s32 *, 0x80) & 0xFF000000) | (temp_a3_4 & 0xFFFFFF));
block_51:
    temp_lo_5 = (s32) (M2C_FIELD((s16 *)0x800DB640, s16 *, 0) * 0x2A) / (s16) M2C_FIELD((s16 *)0x80089C14, s16 *, 0);
    if (temp_lo_5 == 0) {
        goto block_53;
    }
    temp_a3_5 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a3_5 + 0x18);
    M2C_FIELD(temp_a3_5, s8 *, 3) = 5;
    M2C_FIELD(temp_a3_5, s8 *, 7) = 0x28;
    M2C_FIELD(temp_a3_5, u16 *, 8) = 0x1BU;
    M2C_FIELD(temp_a3_5, s16 *, 0xA) = 0xD6;
    temp_v1_7 = temp_lo_5 + 0x1B;
    M2C_FIELD(temp_a3_5, s16 *, 0xC) = temp_v1_7;
    M2C_FIELD(temp_a3_5, u16 *, 0xE) = 0xD6U;
    M2C_FIELD(temp_a3_5, u16 *, 0x10) = 0x1BU;
    M2C_FIELD(temp_a3_5, u16 *, 0x12) = 0xD8U;
    M2C_FIELD(temp_a3_5, s16 *, 0x14) = temp_v1_7;
    M2C_FIELD(temp_a3_5, s16 *, 0x16) = 0xD8;
    M2C_FIELD(temp_a3_5, s8 *, 4) = 0x40;
    M2C_FIELD(temp_a3_5, s8 *, 5) = 0x94;
    M2C_FIELD(temp_a3_5, s8 *, 6) = 0x94;
    temp_a1_5 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3_5, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3_5, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_5, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1_5, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1_5, s32 *, 0x80) & 0xFF000000) | (temp_a3_5 & 0xFFFFFF));
block_53:
    temp_lo_6 = (s32) (M2C_FIELD((s16 *)0x800DB642, s16 *, 0) * 0x2A) / (s16) M2C_FIELD((s16 *)0x80089C16, s16 *, 0);
    if (temp_lo_6 == 0) {
        goto block_55;
    }
    temp_a3_6 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a3_6 + 0x18);
    M2C_FIELD(temp_a3_6, s8 *, 3) = 5;
    M2C_FIELD(temp_a3_6, s8 *, 7) = 0x28;
    M2C_FIELD(temp_a3_6, u16 *, 8) = 0x1BU;
    M2C_FIELD(temp_a3_6, s16 *, 0xA) = 0xDB;
    temp_v1_8 = temp_lo_6 + 0x1B;
    M2C_FIELD(temp_a3_6, s16 *, 0xC) = temp_v1_8;
    M2C_FIELD(temp_a3_6, u16 *, 0xE) = 0xDBU;
    M2C_FIELD(temp_a3_6, u16 *, 0x10) = 0x1BU;
    M2C_FIELD(temp_a3_6, u16 *, 0x12) = 0xDDU;
    M2C_FIELD(temp_a3_6, s16 *, 0x14) = temp_v1_8;
    M2C_FIELD(temp_a3_6, s16 *, 0x16) = 0xDD;
    M2C_FIELD(temp_a3_6, s8 *, 4) = 0x20;
    M2C_FIELD(temp_a3_6, s8 *, 5) = 0x80;
    M2C_FIELD(temp_a3_6, s8 *, 6) = 8;
    temp_a1_6 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3_6, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3_6, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_6, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1_6, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1_6, s32 *, 0x80) & 0xFF000000) | (temp_a3_6 & 0xFFFFFF));
block_55:
    if (M2C_FIELD((s16 *)0x800EE31A, s16 *, 0) == 0) {
        goto block_59;
    }
    temp_a1_7 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a1_7 + 0x14);
    M2C_FIELD(temp_a1_7, s8 *, 3) = 4;
    M2C_FIELD(temp_a1_7, s8 *, 7) = 0x65;
    M2C_FIELD(temp_a1_7, u16 *, 8) = 0xBU;
    M2C_FIELD(temp_a1_7, s16 *, 0xA) = 0x1A;
    M2C_FIELD(temp_a1_7, u16 *, 0x10) = (u16) M2C_FIELD((s16 *)0x800EE31A, s16 *, 0);
    M2C_FIELD(temp_a1_7, u16 *, 0x12) = (u16) M2C_FIELD((void *)0x80103574, u16 *, 0);
    M2C_FIELD(temp_a1_7, s16 *, 0xC) = (s8) M2C_FIELD((void *)0x80103574, u16 *, -6);
    M2C_FIELD(temp_a1_7, s8 *, 0xD) = (s8) M2C_FIELD((void *)0x80103574, u16 *, -4);
    M2C_FIELD(temp_a1_7, u16 *, 0xE) = (u16) M2C_FIELD((void *)0x80103574, u16 *, -0xA);
    temp_a0_2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a1_7, s32 *, 0) = (s32) ((M2C_FIELD(temp_a1_7, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_2, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFF000000) | (temp_a1_7 & 0xFFFFFF));
    temp_s0_2 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_s0_2 + 0xC);
    SetDrawMode(temp_s0_2, 0, 1, M2C_FIELD((void *)0x80103574, u16 *, -8), 0);
    temp_a0_3 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_s0_2, s32 *, 0) = (s32) ((M2C_FIELD(temp_s0_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_3, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_3, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_3, s32 *, 0x80) & 0xFF000000) | (temp_s0_2 & 0xFFFFFF));
    if (M2C_FIELD((s16 *)0x800EE31A, s16 *, 0) >= 0xC8) {
        goto block_58;
    }
    temp_a1_8 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a1_8 + 0x14);
    M2C_FIELD(temp_a1_8, s8 *, 3) = 4;
    M2C_FIELD(temp_a1_8, s8 *, 7) = 0x64;
    M2C_FIELD(temp_a1_8, s8 *, 4) = 0x60;
    M2C_FIELD(temp_a1_8, s8 *, 5) = 0x60;
    M2C_FIELD(temp_a1_8, s8 *, 6) = 0x60;
    M2C_FIELD(temp_a1_8, u16 *, 8) = (u16) ((u16) M2C_FIELD((s16 *)0x800EE31A, s16 *, 0) + 0xB);
    M2C_FIELD(temp_a1_8, s16 *, 0xA) = 0x1A;
    M2C_FIELD(temp_a1_8, u16 *, 0x10) = (u16) (0xC8 - (u16) M2C_FIELD((s16 *)0x800EE31A, s16 *, 0));
    M2C_FIELD(temp_a1_8, u16 *, 0x12) = (u16) M2C_FIELD((void *)0x80103574, u16 *, -0x1CC);
    M2C_FIELD(temp_a1_8, s16 *, 0xC) = (s8) (M2C_FIELD((void *)0x80103574, u8 *, -0x1D2) + (u8) M2C_FIELD((s16 *)0x800EE31A, s16 *, 0));
    M2C_FIELD(temp_a1_8, s8 *, 0xD) = (s8) M2C_FIELD((void *)0x80103574, u16 *, -0x1D0);
    M2C_FIELD(temp_a1_8, u16 *, 0xE) = (u16) M2C_FIELD((void *)0x80103574, u16 *, -0x1D6);
    temp_a0_4 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a1_8, s32 *, 0) = (s32) ((M2C_FIELD(temp_a1_8, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_4, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_4, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_4, s32 *, 0x80) & 0xFF000000) | (temp_a1_8 & 0xFFFFFF));
    temp_s0_3 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_s0_3 + 0xC);
    SetDrawMode(temp_s0_3, 0, 1, M2C_FIELD((void *)0x80103574, u16 *, -0x1D4), 0);
    temp_a0_5 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_s0_3, s32 *, 0) = (s32) ((M2C_FIELD(temp_s0_3, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_5, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_5, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_5, s32 *, 0x80) & 0xFF000000) | (temp_s0_3 & 0xFFFFFF));
block_58:
    auto_func_800448cc(0xA, 0x19, 0xC9, 6, 0x80, 0x80, 0x80);
block_59:
    temp_a0_6 = var_s5 + 0xB;
    if (M2C_FIELD((void *)0x800EE318, s16 *, 0) >= M2C_FIELD((s32 *)0x80156DDC, s32 *, 0)) {
        goto block_61;
    }
    temp_a3_7 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a3_7 + 0x18);
    M2C_FIELD(temp_a3_7, s8 *, 3) = 5;
    M2C_FIELD(temp_a3_7, s8 *, 7) = 0x28;
    M2C_FIELD(temp_a3_7, u16 *, 8) = temp_a0_6;
    M2C_FIELD(temp_a3_7, s16 *, 0xA) = 0x14;
    M2C_FIELD(temp_a3_7, s16 *, 0xC) = (s16) (M2C_FIELD((s32 *)0x80156DDC, s32 *, 0) + 0xB);
    M2C_FIELD(temp_a3_7, u16 *, 0xE) = 0x14U;
    M2C_FIELD(temp_a3_7, u16 *, 0x10) = temp_a0_6;
    M2C_FIELD(temp_a3_7, u16 *, 0x12) = 0x19U;
    M2C_FIELD(temp_a3_7, s16 *, 0x14) = (s16) (M2C_FIELD((s32 *)0x80156DDC, s32 *, 0) + 0xB);
    M2C_FIELD(temp_a3_7, s16 *, 0x16) = 0x19;
    M2C_FIELD(temp_a3_7, s8 *, 4) = 0;
    M2C_FIELD(temp_a3_7, s8 *, 5) = 0;
    M2C_FIELD(temp_a3_7, s8 *, 6) = 0;
    temp_a1_9 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a3_7, s32 *, 0) = (s32) ((M2C_FIELD(temp_a3_7, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1_9, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1_9, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1_9, s32 *, 0x80) & 0xFF000000) | (temp_a3_7 & 0xFFFFFF));
    var_a2_2 = M2C_FIELD((s32 *)0x80156DDC, s32 *, 0) + 1;
    goto block_62;
block_61:
    var_a2_2 = var_s5 + 1;
block_62:
    auto_func_800448cc(0xA, 0x13, var_a2_2, 6, 0x80, 0x80, 0x80);
    if (var_s5 <= 0) {
        goto block_64;
    }
    temp_t8 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_t8 + 0x24);
    M2C_FIELD(temp_t8, s8 *, 3) = 8;
    M2C_FIELD(temp_t8, s8 *, 7) = 0x38;
    M2C_FIELD(temp_t8, u16 *, 8) = 0xBU;
    M2C_FIELD(temp_t8, s16 *, 0xA) = 0x14;
    temp_t2 = var_s5 + 0xB;
    M2C_FIELD(temp_t8, u16 *, 0x10) = temp_t2;
    M2C_FIELD(temp_t8, u16 *, 0x12) = 0x14U;
    M2C_FIELD(temp_t8, s16 *, 0x18) = 0xB;
    M2C_FIELD(temp_t8, s16 *, 0x1A) = 0x17;
    M2C_FIELD(temp_t8, u16 *, 0x20) = temp_t2;
    M2C_FIELD(temp_t8, s16 *, 0x22) = 0x17;
    M2C_FIELD(temp_t8, s8 *, 4) = 0x6E;
    M2C_FIELD(temp_t8, s8 *, 5) = 0x10;
    M2C_FIELD(temp_t8, s8 *, 6) = 0x10;
    temp_t1 = -0x38 - var_s5;
    M2C_FIELD(temp_t8, s16 *, 0xC) = temp_t1;
    temp_s0_4 = var_s5 + 0x14;
    M2C_FIELD(temp_t8, s8 *, 0xD) = temp_s0_4;
    M2C_FIELD(temp_t8, u16 *, 0xE) = 0x14;
    M2C_FIELD(temp_t8, s16 *, 0x14) = 0xA0;
    M2C_FIELD(temp_t8, s8 *, 0x15) = 0x60;
    M2C_FIELD(temp_t8, s16 *, 0x16) = 0x60;
    temp_a3_8 = -0x1A - var_s5;
    M2C_FIELD(temp_t8, s8 *, 0x1C) = temp_a3_8;
    temp_t5 = var_s5 + 0x32;
    M2C_FIELD(temp_t8, s8 *, 0x1D) = temp_t5;
    M2C_FIELD(temp_t8, s8 *, 0x1E) = 0x60;
    temp_a0_7 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_t8, s32 *, 0) = (s32) ((M2C_FIELD(temp_t8, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_7, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_7, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_7, s32 *, 0x80) & 0xFF000000) | (temp_t8 & 0xFFFFFF));
    temp_t8_2 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_t8_2 + 0x24);
    M2C_FIELD(temp_t8_2, s8 *, 3) = 8;
    M2C_FIELD(temp_t8_2, s8 *, 7) = 0x38;
    M2C_FIELD(temp_t8_2, u16 *, 8) = 0xBU;
    M2C_FIELD(temp_t8_2, s16 *, 0xA) = 0x16;
    M2C_FIELD(temp_t8_2, u16 *, 0x10) = temp_t2;
    M2C_FIELD(temp_t8_2, u16 *, 0x12) = 0x16U;
    M2C_FIELD(temp_t8_2, s16 *, 0x18) = 0xB;
    M2C_FIELD(temp_t8_2, s16 *, 0x1A) = 0x19;
    M2C_FIELD(temp_t8_2, u16 *, 0x20) = temp_t2;
    M2C_FIELD(temp_t8_2, s16 *, 0x22) = 0x19;
    M2C_FIELD(temp_t8_2, s8 *, 4) = 0xA0;
    M2C_FIELD(temp_t8_2, s8 *, 5) = 0x60;
    M2C_FIELD(temp_t8_2, s8 *, 6) = 0x60;
    M2C_FIELD(temp_t8_2, s16 *, 0xC) = temp_a3_8;
    M2C_FIELD(temp_t8_2, s8 *, 0xD) = temp_t5;
    M2C_FIELD(temp_t8_2, u16 *, 0xE) = 0x60;
    M2C_FIELD(temp_t8_2, s16 *, 0x14) = 0x6E;
    M2C_FIELD(temp_t8_2, s8 *, 0x15) = 0x10;
    M2C_FIELD(temp_t8_2, s16 *, 0x16) = 0x10;
    M2C_FIELD(temp_t8_2, s8 *, 0x1C) = temp_t1;
    M2C_FIELD(temp_t8_2, s8 *, 0x1D) = temp_s0_4;
    M2C_FIELD(temp_t8_2, s8 *, 0x1E) = 0x14;
    temp_a0_8 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_t8_2, s32 *, 0) = (s32) ((M2C_FIELD(temp_t8_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_8, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_8, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_8, s32 *, 0x80) & 0xFF000000) | (temp_t8_2 & 0xFFFFFF));
block_64:
    if (M2C_FIELD((s32 *)0x80156D90, s32 *, 0) < 0x1E1) {
        goto block_66;
    }
    var_a2_3 = 0x10E;
    goto block_71;
block_66:
    if (M2C_FIELD((void *)0x80156D90, s32 *, 0) <= 0) {
        goto block_70;
    }
    if (!(M2C_FIELD((s32 *)0x8009E8DC, s32 *, 0) & 8)) {
        goto block_69;
    }
    var_a2_3 = 0x10E;
    goto block_71;
block_69:
block_70:
    var_a2_3 = 0x10F;
block_71:
    xbuild_80047638(0x48, 0xC2, var_a2_3);
    xbuild_80047638(0xB, 0xAC, 0x11D);
block_72:
    return;
}
