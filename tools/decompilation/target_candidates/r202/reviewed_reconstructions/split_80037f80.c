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
extern s32 auto_func_800445e8();
extern M2C_UNK auto_func_80069e04();
extern s32 game_rand16();
extern M2C_UNK split_8003779c();
extern s32 xbuild_8004446c();
extern s16 xbuild_8009d5b4();

void split_80037f80(void *arg0, s16 arg1, s32 arg2) {
    s16 temp_s4;
    s16 temp_v0_3;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s2;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    u16 temp_a0;
    u8 temp_v1_4;
    u8 temp_v1_6;
    u8 var_s0;
    u8 var_s0_2;
    void *temp_v1_3;
    void *temp_v1_5;
    void *temp_v1_7;
    void *var_a1;

    var_s2 = arg2;
    if (M2C_FIELD((s16 *)0x800EE318, s16 *, 0) <= 0) {
        goto block_55;
    }
    temp_v0 = auto_func_800445e8(M2C_FIELD((s16 *)0x800EE2E4, s16 *, 0) - M2C_FIELD(arg0, s16 *, 0x14), M2C_FIELD((s16 *)0x800EE2E6, s16 *, 0) - M2C_FIELD(arg0, s16 *, 0x16));
    var_v0 = temp_v0 < 0x831;
    if (temp_v0 < 0x401) {
        goto block_3;
    }
    var_s2 = (s32) (arg2 << 0x10) >> 0x11;
    var_v0 = temp_v0 < 0x831;
block_3:
    var_v0_2 = temp_v0 < 0xC01;
    if (var_v0 != 0) {
        goto block_5;
    }
    var_s2 = (s32) (var_s2 << 0x10) >> 0x11;
    var_v0_2 = temp_v0 < 0xC01;
block_5:
    var_v0_3 = temp_v0 < 0x1001;
    if (var_v0_2 != 0) {
        goto block_7;
    }
    var_s2 = (s32) (var_s2 << 0x10) >> 0x11;
    var_v0_3 = temp_v0 < 0x1001;
block_7:
    if (var_v0_3 != 0) {
        goto block_9;
    }
    var_s2 = (s32) (var_s2 << 0x10) >> 0x11;
block_9:
    temp_a0 = M2C_FIELD(arg0, u16 *, 0x1E);
    temp_v1 = ((((s8) M2C_FIELD(arg0, u8 *, 0x77) + xbuild_8009d5b4(M2C_FIELD((void *)0x800EE2E4, s16 *, 0) - M2C_FIELD(arg0, s16 *, 0x14), M2C_FIELD((void *)0x800EE2E6, s16 *, 0) - M2C_FIELD(arg0, s16 *, 0x16))) & 0xFFF) - temp_a0) & 0xFFF;
    var_s4 = temp_v1;
    if (temp_v1 < 0x801) {
        goto block_11;
    }
    var_s4 = 0x1000 - temp_v1;
block_11:
    var_v0_4 = (s32) (M2C_FIELD(((((s32) (var_s4 << 0x10) >> 0x11) * 4) + 0x80090000), s32 *, -0x6E4) * temp_v0) >> 0x10;
    if (var_v0_4 >= 0) {
        goto block_13;
    }
    var_v0_4 = 0 - var_v0_4;
block_13:
    if (M2C_FIELD((s16 *)0x800EE2EC, s16 *, 0) < var_v0_4) {
        goto block_55;
    }
    temp_s4 = ((var_s4 + temp_a0) - (M2C_FIELD((u16 *)0x800EE2EE, u16 *, 0) - 0x800)) & 0xFFF;
    temp_v1_2 = M2C_FIELD((s32 *)0x80156DE0, s32 *, 0);
    if ((0x02000000 / (s32) (temp_v0 + 0x300)) < ((game_rand16(temp_a0) & 0x3FFF) + temp_v1_2)) {
        goto block_19;
    }
    temp_s0 = (M2C_FIELD((s16 *)0x800EE320, s16 *, 0) << 7) + temp_v1_2;
    if ((game_rand16() & 0xFFF) < temp_s0) {
        goto block_19;
    }
    if (M2C_FIELD((s16 *)0x8009E764, s16 *, 0) != 0) {
        goto block_18;
    }
    if ((game_rand16() & 0xFFF) < 0x1F4) {
        goto block_19;
    }
block_18:
    temp_s0_2 = ((0x1F4 - M2C_FIELD((void *)0x800EE2D0, s16 *, 0x48)) - (M2C_FIELD((void *)0x8009E764, s16 *, 0) << 7)) - M2C_FIELD((void *)0x800EE2D0, s16 *, 0x4A);
    if ((game_rand16() & 0x7FF) >= temp_s0_2) {
        goto block_21;
    }
block_19:
    if (!(M2C_FIELD(arg0, s32 *, 4) & 0x1000)) {
        goto block_55;
    }
    auto_func_80069e04(M2C_FIELD((s16 *)0x8009E8CE, s16 *, 0), 9, 0);
    return;
block_21:
    temp_v1_3 = (M2C_FIELD((void *)0x800EE2D0, s16 *, 0x12) * 0x68) + 0x801575A0;
    var_s0 = M2C_FIELD(temp_v1_3, u8 *, 0x38);
    if (M2C_FIELD(temp_v1_3, s8 *, 0x2F) == 0) {
        goto block_24;
    }
    temp_v1_4 = M2C_FIELD(temp_v1_3, u8 *, 0x2E);
    if ((s32) var_s0 >= (s32) temp_v1_4) {
        goto block_24;
    }
    var_s0 = temp_v1_4;
block_24:
    if (arg0 == NULL) {
        goto block_31;
    }
    temp_v0_2 = auto_func_800445e8(M2C_FIELD(arg0, s16 *, 0x14) - M2C_FIELD((void *)0x800EE2D0, s16 *, 0x14), M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD((void *)0x800EE2D0, s16 *, 0x16));
    if (temp_v0_2 < 0x801) {
        goto block_27;
    }
    var_s0 = (u8) ((s32) var_s0 >> 1);
block_27:
    var_v0_5 = (s32) var_s0 < 0xFA1;
    if (temp_v0_2 < 0xBB9) {
        goto block_29;
    }
    var_s0 = (u8) ((s32) var_s0 >> 1);
    var_v0_5 = (s32) var_s0 < 0xFA1;
block_29:
    if (var_v0_5 != 0) {
        goto block_31;
    }
    var_s0 = (u8) ((s32) var_s0 >> 1);
block_31:
    temp_s0_3 = var_s0 + (M2C_FIELD((void *)0x8009E764, s16 *, 0) * 4);
    if (temp_s0_3 < (game_rand16() & 0x3F)) {
        goto block_55;
    }
    temp_v1_5 = (M2C_FIELD(arg0, s16 *, 0x12) * 0x68) + 0x801575A0;
    var_s0_2 = M2C_FIELD(temp_v1_5, u8 *, 0x38);
    if (M2C_FIELD(temp_v1_5, s8 *, 0x2F) == 0) {
        goto block_35;
    }
    temp_v1_6 = M2C_FIELD(temp_v1_5, u8 *, 0x2E);
    if ((s32) var_s0_2 >= (s32) temp_v1_6) {
        goto block_35;
    }
    var_s0_2 = temp_v1_6;
block_35:
    var_v0_6 = (s32) var_s0_2 < 0x14;
    if (M2C_FIELD((s32 *)0x80156D9C, s32 *, 0) == 0) {
        goto block_37;
    }
    var_v0_6 = (var_s0_2 + 0xA) < 0x14;
block_37:
    if (var_v0_6 != 0) {
        goto block_39;
    }
    var_v0_7 = temp_v0 < 0x200;
    if (xbuild_8004446c(0xC00, 0x400, (temp_s4 << 0x10) == 0) == 0) {
        goto block_40;
    }
block_39:
    var_s2 = (u16) M2C_FIELD((void *)0x8009E764, s16 *, 0) + (var_s2 + 2);
    var_v0_7 = temp_v0 < 0x200;
block_40:
    if (var_v0_7 == 0) {
        goto block_42;
    }
    var_s2 += (s32) (var_s2 << 0x10) >> 0x11;
block_42:
    if (temp_s4 >= 0x200) {
        goto block_44;
    }
    M2C_FIELD((s32 *)0x80156EB4, s32 *, 0) = 0x28;
    M2C_FIELD((s32 *)0x80156EAC, s32 *, 0) = 0x28;
block_44:
    if (temp_s4 >= 0x556) {
        goto block_46;
    }
    M2C_FIELD((void *)0x80156EB4, s32 *, 0) = 0x28;
    var_a1 = arg0;
    goto block_51;
block_46:
    if (temp_s4 >= 0xAAC) {
        goto block_48;
    }
    M2C_FIELD((s32 *)0x80156EB0, s32 *, 0) = 0x28;
    var_a1 = arg0;
    goto block_51;
block_48:
    if (temp_s4 < 0xE00) {
        goto block_50;
    }
    M2C_FIELD((void *)0x80156EB4, s32 *, 0) = 0x28;
block_50:
    M2C_FIELD((void *)0x80156EAC, s32 *, 0) = 0x28;
    var_a1 = arg0;
block_51:
    temp_v1_7 = M2C_FIELD(var_a1, void **, 0x24);
    if (temp_v1_7 == NULL) {
        goto block_54;
    }
    if (M2C_FIELD(temp_v1_7, s32 *, 4) == 0) {
        goto block_54;
    }
    var_a1 = temp_v1_7;
block_54:
    temp_v0_3 = xbuild_8009d5b4(M2C_FIELD((void *)0x800EE2D0, s16 *, 0x14) - M2C_FIELD(var_a1, s16 *, 0x14), M2C_FIELD((void *)0x800EE2D0, s16 *, 0x16) - M2C_FIELD(var_a1, s16 *, 0x16));
    temp_lo = (s16) M2C_FIELD(((arg1 * 0x2C) + 0x80090000), s16 *, -0x695E) / (s32) M2C_FIELD((s32 *)0x80156E94, s32 *, 0);
    M2C_FIELD((void *)0x80156EE0, s32 *, 0) = (s32) (M2C_FIELD((s32 *)0x80156EE0, s32 *, 0) + ((s32) (M2C_FIELD(((temp_v0_3 * 4) + 0x80090000), s32 *, -0x6E4) * temp_lo) >> 0x10));
    temp_lo_2 = M2C_FIELD(((((0x400 - temp_v0_3) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4) * temp_lo;
    M2C_FIELD((void *)0x80156EE4, s32 *, 0) = (s32) (M2C_FIELD((s32 *)0x80156EE4, s32 *, 0) + (temp_lo_2 >> 0x10));
    split_8003779c((s16) var_s2, arg1, 0, temp_lo_2);
block_55:
    return;
}
