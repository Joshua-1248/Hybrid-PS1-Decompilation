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
extern s32 auto_leaf_80044584();
extern s32 auto_leaf_8006a008();
extern void * ecd_alloc();
extern M2C_UNK split_80037e1c();
extern M2C_UNK split_80038544();
extern M2C_UNK split_8003c518();
extern M2C_UNK xbuild_80063f44();
extern s16 xbuild_8009d5b4();

void split_8003c638(void *arg0) {
    s16 room_ids[256];
    s32 sp220;
    s32 sp228;
    s32 sp230;
    s32 sp238;
    s32 sp240;
    s16 temp_t0_2;
    s16 temp_t0_3;
    s16 temp_t0_4;
    s16 temp_v0_14;
    s32 temp_a3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_fp;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s8 temp_t0;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_11;
    void *temp_v0_12;
    void *temp_v0_13;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *var_s2;

    temp_t0 = M2C_FIELD(arg0, s8 *, 0x76);
    temp_v0 = (temp_t0 * 0x2C) + 0x8008968C;
    sp240 = (s32) temp_t0;
    temp_t0_2 = M2C_FIELD(temp_v0, s16 *, 0x1C);
    sp238 = (s32) temp_t0_2;
    if (temp_t0_2 <= 0) {
        goto block_43;
    }
    temp_s6 = M2C_FIELD(temp_v0, s32 *, 0x18);
    if (temp_s6 <= 0) {
        goto block_43;
    }
    temp_t0_3 = M2C_FIELD(arg0, s16 *, 0x14);
    sp228 = (s32) temp_t0_3;
    temp_t0_4 = M2C_FIELD(arg0, s16 *, 0x16);
    sp230 = (s32) temp_t0_4;
    var_fp = (s32) (M2C_FIELD(arg0, u16 *, 0x56) << 0x10) >> 0x11;
    temp_s0 = (M2C_FIELD(arg0, s16 *, 0x18) - var_fp) - 8;
    temp_a3 = 0 - temp_t0_4;
    xbuild_80063f44((s32) (temp_t0_3 + 0x7EFF) >> 9, (s32) (temp_t0_3 + 0x80FF) >> 9, (s32) (temp_a3 + 0x7EFF) >> 9, (s32) (temp_a3 + 0x80FF) >> 9, room_ids, &sp220);
    if (sp220 <= 0) {
        goto block_43;
    }
    temp_s1 = temp_s6 >> 2;
    temp_v0_2 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0, 0, -2);
    if (temp_v0_2 == NULL) {
        goto block_5;
    }
    M2C_FIELD(temp_v0_2, s16 *, 0x44) = (s16) temp_s1;
block_5:
    temp_v0_3 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0x2A6, 0, -2);
    if (temp_v0_3 == NULL) {
        goto block_7;
    }
    M2C_FIELD(temp_v0_3, s16 *, 0x44) = (s16) temp_s1;
block_7:
    temp_v0_4 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0x54C, 0, -2);
    if (temp_v0_4 == NULL) {
        goto block_9;
    }
    M2C_FIELD(temp_v0_4, s16 *, 0x44) = (s16) temp_s1;
block_9:
    temp_v0_5 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0x7F2, 0, -2);
    if (temp_v0_5 == NULL) {
        goto block_11;
    }
    M2C_FIELD(temp_v0_5, s16 *, 0x44) = (s16) temp_s1;
block_11:
    temp_v0_6 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0xA98, 0, -2);
    if (temp_v0_6 == NULL) {
        goto block_13;
    }
    M2C_FIELD(temp_v0_6, s16 *, 0x44) = (s16) temp_s1;
block_13:
    temp_v0_7 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0xD3E, 0, -2);
    if (temp_v0_7 == NULL) {
        goto block_15;
    }
    M2C_FIELD(temp_v0_7, s16 *, 0x44) = (s16) temp_s1;
block_15:
    if (var_fp >= 0x10) {
        goto block_17;
    }
    var_fp = 0x10;
block_17:
    temp_s0_2 = temp_s0 - var_fp;
    temp_s1_2 = temp_s6 >> 3;
    temp_v0_8 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0, 0, -2);
    if (temp_v0_8 == NULL) {
        goto block_19;
    }
    M2C_FIELD(temp_v0_8, s16 *, 0x44) = (s16) temp_s1_2;
block_19:
    temp_v0_9 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0x2A6, 0, -2);
    if (temp_v0_9 == NULL) {
        goto block_21;
    }
    M2C_FIELD(temp_v0_9, s16 *, 0x44) = (s16) temp_s1_2;
block_21:
    temp_v0_10 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0x54C, 0, -2);
    if (temp_v0_10 == NULL) {
        goto block_23;
    }
    M2C_FIELD(temp_v0_10, s16 *, 0x44) = (s16) temp_s1_2;
block_23:
    temp_v0_11 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0x7F2, 0, -2);
    if (temp_v0_11 == NULL) {
        goto block_25;
    }
    M2C_FIELD(temp_v0_11, s16 *, 0x44) = (s16) temp_s1_2;
block_25:
    temp_v0_12 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0xA98, 0, -2);
    if (temp_v0_12 == NULL) {
        goto block_27;
    }
    M2C_FIELD(temp_v0_12, s16 *, 0x44) = (s16) temp_s1_2;
block_27:
    temp_v0_13 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) M2C_FIELD(arg0, s16 *, 0x12), 0xD3E, 0, -2);
    if (temp_v0_13 == NULL) {
        goto block_29;
    }
    M2C_FIELD(temp_v0_13, s16 *, 0x44) = (s16) temp_s1_2;
block_29:
    split_8003c518(arg0, M2C_FIELD(((sp240 * 0x2C) + 0x80090000), s16 *, -0x6956), 4);
    var_s4 = 0;
    if (sp220 <= 0) {
        goto block_43;
    }
    var_v0 = 0 * 2;
loop_31:
    var_s2 = M2C_FIELD(((M2C_FIELD(room_ids, s16 *, var_v0) * 0x68) + 0x80150000), void **, 0x7600);
    if (var_s2 == NULL) {
        goto block_42;
    }
loop_32:
    if (var_s2 == arg0) {
        goto block_41;
    }
    if (!(M2C_FIELD(var_s2, s32 *, 4) & 0x10)) {
        goto block_41;
    }
    temp_s1_3 = M2C_FIELD(var_s2, s16 *, 0x14) - sp228;
    temp_s0_3 = M2C_FIELD(var_s2, s16 *, 0x16) - sp230;
    temp_v0_14 = xbuild_8009d5b4(temp_s1_3, temp_s0_3);
    var_v1 = auto_leaf_80044584(temp_v0_14, temp_s1_3, temp_s0_3) - M2C_FIELD(var_s2, s16 *, 0x1C);
    var_v0_2 = var_v1 < temp_s6;
    if (var_v1 >= 0) {
        goto block_36;
    }
    var_v1 = 0;
    var_v0_2 = temp_s6 > 0;
block_36:
    if (var_v0_2 == 0) {
        goto block_41;
    }
    temp_v1 = 0x400 - ((s32) (var_v1 << 0xA) / temp_s6);
    if (temp_v1 <= 0) {
        goto block_41;
    }
    temp_v1_2 = (s32) (temp_v1 * sp238) >> 0xA;
    if (var_s2 != (void *)0x800EE2D0) {
        goto block_40;
    }
    split_80037e1c(arg0, 0x19, (s16) temp_v1_2);
    goto block_41;
block_40:
    split_80038544(temp_v0_14, var_s2, 0x19, (s16) temp_v1_2, 0);
block_41:
    var_s2 = M2C_FIELD(var_s2, void **, 0x20);
    if (var_s2 != NULL) {
        goto loop_32;
    }
block_42:
    var_s4 += 1;
    var_v0 = var_s4 * 2;
    if (var_s4 < sp220) {
        goto loop_31;
    }
block_43:
    return;
}
