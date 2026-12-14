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
extern M2C_UNK auto_func_80044acc();
extern M2C_UNK auto_func_80045ed0();
extern M2C_UNK auto_leaf_80045064();
extern M2C_UNK auto_unusual_80045fc0();
extern M2C_UNK xbuild_80044e74();
extern M2C_UNK xbuild_80044fa8();

void auto_func_8005b9d8(s32 arg1) {
    s32 sp20;
    M2C_UNK var_a3;
    s16 temp_v0;
    s32 temp_s4;
    u16 temp_v1;
    u32 temp_a0_3;
    u32 temp_a1;
    u32 temp_s0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a2;

    temp_a1 = M2C_FIELD((u32 *)0x8009E888, u32 *, 0);
    if (temp_a1 >= (u32) M2C_FIELD((u32 *)0x8009E860, u32 *, 0)) {
        goto block_11;
    }
    temp_s4 = M2C_FIELD(((M2C_FIELD((s32 *)0x8009D204, s32 *, 0) * 4) + 0x800A0000), s32 *, -0x2D48);
    if (arg1 == 0) {
        goto block_11;
    }
    if (!(M2C_FIELD((s32 *)0x800ED114, s32 *, 0) & 0x100)) {
        goto block_6;
    }
    if (M2C_FIELD(M2C_FIELD((void **)0x8009E78C, void **, 0), s32 *, 0x98) != 0x140) {
        goto block_5;
    }
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a1 + 0x14);
    M2C_FIELD(temp_a1, s8 *, 3) = 4;
    M2C_FIELD(temp_a1, s8 *, 7) = 0x65;
    M2C_FIELD(temp_a1, s16 *, 8) = 0xA8;
    M2C_FIELD(temp_a1, s16 *, 0xA) = 0x1A;
    M2C_FIELD(temp_a1, u16 *, 0x10) = (u16) M2C_FIELD(saved_reg_gp, u16 *, 0x1608);
    M2C_FIELD(temp_a1, u16 *, 0x12) = (u16) M2C_FIELD(saved_reg_gp, u16 *, 0x160C);
    M2C_FIELD(temp_a1, s8 *, 0xC) = (s8) M2C_FIELD(saved_reg_gp, u16 *, 0x1600);
    M2C_FIELD(temp_a1, s8 *, 0xD) = (s8) M2C_FIELD(saved_reg_gp, u16 *, 0x1604);
    M2C_FIELD(temp_a1, u16 *, 0xE) = (u16) M2C_FIELD(saved_reg_gp, u16 *, 0x15F8);
    temp_a0 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a1, s32 *, 0) = (s32) ((M2C_FIELD(temp_a1, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0, s32 *, 0x80) & 0xFF000000) | (temp_a1 & 0xFFFFFF));
    temp_s0 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_s0 + 0xC);
    SetDrawMode(temp_s0, 0, 1, M2C_FIELD(saved_reg_gp, s16 *, 0x15FC), 0);
    temp_a0_2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_s0, s32 *, 0) = (s32) ((M2C_FIELD(temp_s0, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_2, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFF000000) | (temp_s0 & 0xFFFFFF));
    goto block_6;
block_5:
    temp_a0_3 = M2C_FIELD((void *)0x8009E888, u32 *, 0);
    M2C_FIELD((void *)0x8009E888, u32 *, 0) = (u32) (temp_a0_3 + 0x28);
    M2C_FIELD(temp_a0_3, s8 *, 3) = 9;
    M2C_FIELD(temp_a0_3, s8 *, 7) = 0x2D;
    M2C_FIELD(temp_a0_3, s16 *, 8) = 0x150;
    M2C_FIELD(temp_a0_3, s16 *, 0xA) = 0x1A;
    temp_v1 = (M2C_FIELD(saved_reg_gp, u16 *, 0x1608) * 2) + 0x150;
    M2C_FIELD(temp_a0_3, u16 *, 0x10) = temp_v1;
    M2C_FIELD(temp_a0_3, u16 *, 0x12) = 0x1AU;
    M2C_FIELD(temp_a0_3, s16 *, 0x18) = 0x150;
    temp_v0 = M2C_FIELD(saved_reg_gp, u16 *, 0x160C) + 0x1A;
    M2C_FIELD(temp_a0_3, s16 *, 0x1A) = temp_v0;
    M2C_FIELD(temp_a0_3, u16 *, 0x20) = temp_v1;
    M2C_FIELD(temp_a0_3, s16 *, 0x22) = temp_v0;
    M2C_FIELD(temp_a0_3, s8 *, 0xC) = (s8) M2C_FIELD(saved_reg_gp, u16 *, 0x1600);
    M2C_FIELD(temp_a0_3, s8 *, 0xD) = (s8) M2C_FIELD(saved_reg_gp, u16 *, 0x1604);
    M2C_FIELD(temp_a0_3, s8 *, 0x14) = (s8) ((u8) M2C_FIELD(saved_reg_gp, u16 *, 0x1600) + ((u8) M2C_FIELD(saved_reg_gp, u16 *, 0x1608) - 1));
    M2C_FIELD(temp_a0_3, s8 *, 0x15) = (s8) M2C_FIELD(saved_reg_gp, u16 *, 0x1604);
    M2C_FIELD(temp_a0_3, s8 *, 0x1C) = (s8) M2C_FIELD(saved_reg_gp, u16 *, 0x1600);
    M2C_FIELD(temp_a0_3, s8 *, 0x1D) = (s8) ((u8) M2C_FIELD(saved_reg_gp, u16 *, 0x1604) + (u8) M2C_FIELD(saved_reg_gp, u16 *, 0x160C));
    M2C_FIELD(temp_a0_3, s8 *, 0x24) = (s8) ((u8) M2C_FIELD(saved_reg_gp, u16 *, 0x1600) + ((u8) M2C_FIELD(saved_reg_gp, u16 *, 0x1608) - 1));
    M2C_FIELD(temp_a0_3, s8 *, 0x25) = (s8) ((u8) M2C_FIELD(saved_reg_gp, u16 *, 0x1604) + (u8) M2C_FIELD(saved_reg_gp, u16 *, 0x160C));
    M2C_FIELD(temp_a0_3, u16 *, 0xE) = (u16) M2C_FIELD(saved_reg_gp, u16 *, 0x15F8);
    M2C_FIELD(temp_a0_3, u16 *, 0x16) = (u16) M2C_FIELD(saved_reg_gp, s16 *, 0x15FC);
    temp_a2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a0_3, s32 *, 0) = (s32) ((M2C_FIELD(temp_a0_3, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a2, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a2, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a2, s32 *, 0x80) & 0xFF000000) | (temp_a0_3 & 0xFFFFFF));
block_6:
    if (arg1 == 0) {
        goto block_11;
    }
    if (0 == 0) {
        goto block_11;
    }
    xbuild_80044fa8(temp_s4);
    auto_leaf_80045064(0x40, 0x80, 0xA0);
    auto_unusual_80045fc0(&sp20, 0);
    xbuild_80044e74((M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x98) - sp20) - 0x18, 0x48);
    auto_func_80045ed0();
    var_a3 = 0x10;
    if (M2C_FIELD((s32 *)0x8009E738, s32 *, 0) == 0) {
        goto block_10;
    }
    var_a3 = 0x14;
block_10:
    auto_func_80044acc((s16) ((M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x98) - sp20) - 0x1E), 0x45, (s16) (sp20 + 0xC), var_a3, 0x20, 0x20, 0x20, 0);
block_11:
    return;
}
