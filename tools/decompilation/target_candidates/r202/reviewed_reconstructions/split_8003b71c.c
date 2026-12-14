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
extern M2C_UNK auto_trap_80054f74();
extern s32 game_rand16();
extern M2C_UNK split_8003a9dc();
extern M2C_UNK split_8003ab1c();
extern s32 split_8003acc4();
extern M2C_UNK xbuild_80066574();
extern M2C_UNK xbuild_80066d98();

void split_8003b71c(void) {
    s16 *var_s1;
    s16 temp_v0_12;
    s16 temp_v0_9;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 var_s4;
    s16 var_s4_2;
    s16 var_v0;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v0_13;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_s2;
    s32 var_v0_2;
    s32 var_v1;
    s8 temp_v0_6;
    s8 temp_v0_8;
    u16 *var_s3;
    u16 temp_a0;
    u16 temp_a1;
    u16 temp_v0_10;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u16 temp_v0_7;
    u32 temp_v0_4;
    u8 temp_v1_2;
    void *temp_v0_11;
    void *var_s0;
    void *var_s0_2;
    void *var_v1_2;

    temp_v0 = M2C_FIELD(saved_reg_gp, s32 *, 0x17C0) + 1;
    M2C_FIELD(saved_reg_gp, s32 *, 0x17C0) = temp_v0;
    if (temp_v0 < 0xC) {
        goto block_3;
    }
    M2C_FIELD(saved_reg_gp, s32 *, 0x17C0) = 0;
    temp_v0_2 = M2C_FIELD((s32 *)0x8009E97C, s32 *, 0) + 1;
    M2C_FIELD((void *)0x8009E97C, s32 *, 0) = temp_v0_2;
    if (temp_v0_2 < 5) {
        goto block_3;
    }
    M2C_FIELD((void *)0x8009E97C, s32 *, 0) = 1;
block_3:
    temp_v1 = M2C_FIELD((s32 *)0x8009E7E8, s32 *, 0);
    if (temp_v1 < 6) {
        goto block_5;
    }
    M2C_FIELD((void *)0x8009E7E8, s32 *, 0) = 0;
    M2C_FIELD((void *)0x8009E750, s32 *, 0) = (s32) (M2C_FIELD((s32 *)0x8009E750, s32 *, 0) + 1);
    goto block_6;
block_5:
    M2C_FIELD((void *)0x8009E7E8, s32 *, 0) = (s32) (temp_v1 + 1);
block_6:
    temp_v0_3 = M2C_FIELD((u16 *)0x80101068, u16 *, 0);
    temp_v1_2 = temp_v0_3 + M2C_FIELD((void *)0x80101000, u8 *, 4);
    M2C_FIELD((void *)0x80101000, u8 *, 4) = temp_v1_2;
    if ((s16) temp_v0_3 != 0) {
        goto block_9;
    }
    if ((game_rand16(0x80101000) & 0x3F) != 0x3F) {
        goto block_14;
    }
    M2C_FIELD((u16 *)0x80101068, u16 *, 0) = -2U;
    goto block_14;
block_9:
    temp_v0_4 = temp_v1_2 & 0xFF;
    if ((s16) temp_v0_3 >= 0) {
        goto block_12;
    }
    if (temp_v0_4 >= 0x20U) {
        goto block_14;
    }
    M2C_FIELD((u16 *)0x80101068, u16 *, 0) = 4;
    goto block_14;
block_12:
    if (temp_v0_4 < 0x80U) {
        goto block_14;
    }
    M2C_FIELD((void *)0x80101000, u8 *, 4) = 0x80U;
    M2C_FIELD((u16 *)0x80101068, u16 *, 0) = 0;
block_14:
    temp_v0_5 = (M2C_FIELD((u16 *)0x8010106A, u16 *, 0) + 0x10) & 0x3FF;
    M2C_FIELD((void *)0x8010106A, u16 *, 0) = temp_v0_5;
    temp_v0_6 = ((s32) M2C_FIELD(((temp_v0_5 * 0x10) + 0x80090000), s32 *, -0x6E4) >> 0xA) + 0x40;
    M2C_FIELD((s8 *)0x80101005, s8 *, 0) = temp_v0_6;
    if ((u32) (temp_v0_6 & 0xFF) >= 9U) {
        goto block_16;
    }
    M2C_FIELD((void *)0x80101005, s8 *, 0) = 9;
block_16:
    temp_v0_7 = (M2C_FIELD((u16 *)0x8010106C, u16 *, 0) + 0x20) & 0x3FF;
    M2C_FIELD((void *)0x8010106C, u16 *, 0) = temp_v0_7;
    temp_v0_8 = ((s32) M2C_FIELD((0x8008F91C + (temp_v0_7 * 0x10)), s32 *, 0) >> 0xA) + 0x40;
    M2C_FIELD((s8 *)0x80101006, s8 *, 0) = temp_v0_8;
    if ((u32) (temp_v0_8 & 0xFF) >= 9U) {
        goto block_18;
    }
    M2C_FIELD((void *)0x80101006, s8 *, 0) = 9;
block_18:
    temp_a0 = M2C_FIELD((void *)0x80101060, u16 *, 0x14) - 1;
    M2C_FIELD((void *)0x8010106E, u16 *, 0) = (u16) (M2C_FIELD((u16 *)0x8010106E, u16 *, 0) - 1);
    M2C_FIELD((void *)0x80101070, u16 *, 0) = (u16) (M2C_FIELD((u16 *)0x80101070, u16 *, 0) - 1);
    M2C_FIELD((void *)0x80101060, u16 *, 0x14) = temp_a0;
    if ((temp_a0 << 0x10) != 0) {
        goto block_22;
    }
    if (M2C_FIELD((void *)0x80101000, u8 *, 0xA) == 0) {
        goto block_21;
    }
    M2C_FIELD((void *)0x80101060, u16 *, 0x14) = 0xAU;
    M2C_FIELD((void *)0x80101000, u8 *, 0xA) = 0U;
    goto block_22;
block_21:
    M2C_FIELD((void *)0x80101060, u16 *, 0x14) = 0x32U;
    M2C_FIELD((void *)0x80101000, u8 *, 0xA) = 1U;
block_22:
    var_s1 = (s16 *)0x80101A88;
    var_s4 = 0;
    if (M2C_FIELD(saved_reg_gp, s16 *, 0x1790) <= 0) {
        goto block_34;
    }
    var_s0 = (void *)0x80101A8A;
loop_24:
    temp_v0_9 = M2C_FIELD(var_s1, s16 *, 0);
    if (temp_v0_9 < 0) {
        goto block_33;
    }
    temp_v0_10 = M2C_FIELD(var_s0, u16 *, 0) + M2C_FIELD(var_s0, u16 *, 4);
    M2C_FIELD(var_s0, u16 *, 0) = temp_v0_10;
    if ((s16) M2C_FIELD(var_s0, u16 *, 4) >= 0) {
        goto block_28;
    }
    temp_v1_3 = M2C_FIELD(var_s0, s16 *, 2);
    var_v1 = temp_v0_9 << 0x10;
    if (temp_v1_3 < (s16) temp_v0_10) {
        goto block_32;
    }
    M2C_FIELD(var_s0, u16 *, 0) = (u16) temp_v1_3;
    goto block_30;
block_28:
    temp_v1_4 = M2C_FIELD(var_s0, s16 *, 2);
    if ((s16) temp_v0_10 < temp_v1_4) {
        goto block_31;
    }
    M2C_FIELD(var_s0, u16 *, 0) = (u16) temp_v1_4;
block_30:
    temp_v0_11 = (M2C_FIELD(var_s1, s16 *, 0) * 0x68) + 0x801575A0;
    M2C_FIELD(temp_v0_11, u16 *, 0x46) = (u16) (M2C_FIELD(temp_v0_11, u16 *, 0x46) & ~0x800);
    split_8003ab1c(var_s4);
block_31:
    var_v1 = temp_v0_9 << 0x10;
block_32:
    M2C_FIELD((((var_v1 >> 0x10) * 0x68) + 0x801575A0), s8 *, 0x38) = (s8) ((u16) M2C_FIELD(var_s0, u16 *, 0) >> 7);
block_33:
    temp_v0_12 = var_s4 + 1;
    var_s4 = temp_v0_12;
    var_s0 += 8;
    var_s1 += 8;
    if (temp_v0_12 < M2C_FIELD(saved_reg_gp, s16 *, 0x1790)) {
        goto loop_24;
    }
block_34:
    var_s3 = (u16 *)0x80175F18;
    var_s4_2 = 0;
    if (M2C_FIELD(saved_reg_gp, s16 *, 0x1818) <= 0) {
        goto block_57;
    }
    var_s0_2 = (void *)0x80175F20;
loop_36:
    var_v0 = var_s4_2 + 1;
    if (!(M2C_FIELD(var_s3, u16 *, 0) & 1)) {
        goto block_56;
    }
    var_v0 = var_s4_2 + 1;
    if (M2C_FIELD(((M2C_FIELD(var_s0_2, s16 *, -6) * 0x68) + 0x80150000), u16 *, 0x75E6) & 0x2000) {
        goto block_56;
    }
    var_s2 = 0;
    temp_s1 = M2C_FIELD(var_s0_2, s32 *, 0);
    temp_v0_13 = temp_s1 + M2C_FIELD(var_s0_2, s32 *, 4);
    M2C_FIELD(var_s0_2, s32 *, 0) = temp_v0_13;
    if (M2C_FIELD(var_s0_2, s32 *, 4) >= 0) {
        goto block_40;
    }
    var_v0_2 = M2C_FIELD(var_s0_2, s32 *, -4) < temp_v0_13;
    goto block_41;
block_40:
    var_v0_2 = temp_v0_13 < M2C_FIELD(var_s0_2, s32 *, -4);
block_41:
    if (var_v0_2 != 0) {
        goto block_43;
    }
    var_s2 = 1;
    M2C_FIELD(var_s0_2, s32 *, 0) = M2C_FIELD(var_s0_2, s32 *, -4);
block_43:
    temp_a1 = M2C_FIELD(var_s3, u16 *, 0);
    if (!(temp_a1 & 0x10)) {
        goto block_46;
    }
    if ((split_8003acc4(M2C_FIELD(var_s0_2, s16 *, -6), temp_a1 & 2, M2C_FIELD(var_s0_2, s16 *, 2)) << 0x10) == 0) {
        goto block_46;
    }
    M2C_FIELD(var_s0_2, s32 *, 0) = temp_s1;
    goto block_55;
block_46:
    if (M2C_FIELD(var_s3, u16 *, 0) & 2) {
        goto block_52;
    }
    var_v1_2 = M2C_FIELD(((M2C_FIELD(var_s0_2, s16 *, -6) * 0x68) + 0x80150000), void **, 0x7600);
    if (var_v1_2 == NULL) {
        goto block_51;
    }
loop_48:
    if (!(M2C_FIELD(var_v1_2, s32 *, 4) & 0x420)) {
        goto block_50;
    }
    M2C_FIELD(var_v1_2, s32 *, 0x34) = (s32) M2C_FIELD(var_s0_2, s32 *, 0);
    M2C_FIELD(var_v1_2, s16 *, 0x18) = (s16) M2C_FIELD(var_s0_2, s16 *, 2);
block_50:
    var_v1_2 = M2C_FIELD(var_v1_2, void **, 0x20);
    if (var_v1_2 != NULL) {
        goto loop_48;
    }
block_51:
    xbuild_80066574(M2C_FIELD(var_s0_2, s16 *, -6), M2C_FIELD(var_s0_2, s16 *, 2));
    goto block_53;
block_52:
    xbuild_80066d98(M2C_FIELD(var_s0_2, s16 *, -6), M2C_FIELD(var_s0_2, s16 *, 2));
block_53:
    var_v0 = var_s4_2 + 1;
    if (var_s2 == 0) {
        goto block_56;
    }
    split_8003a9dc(var_s4_2);
block_55:
    var_v0 = var_s4_2 + 1;
block_56:
    var_s4_2 = var_v0;
    var_s0_2 += 0x10;
    var_s3 += 0x10;
    if (var_v0 < M2C_FIELD(saved_reg_gp, s16 *, 0x1818)) {
        goto loop_36;
    }
block_57:
    auto_trap_80054f74();
    return;
}
