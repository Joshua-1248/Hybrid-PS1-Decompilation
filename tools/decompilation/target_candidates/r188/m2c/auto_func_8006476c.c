/* Unverified M2C draft; not matching C. */
s32 xbuild_80064358(s16 *, s16 *, void *, void *);  /* extern */

s32 auto_func_8006476c(void *arg0) {
    s16 sp10;
    s16 sp14;
    s16 sp18;
    s16 sp1C;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a0_4;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a0_7;
    s16 temp_a0_8;
    s16 temp_a0_9;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_a1_3;
    s16 temp_a1_4;
    s16 temp_a1_5;
    s16 temp_a1_6;
    s16 temp_a1_7;
    s16 temp_a1_8;
    s16 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a2_5;
    void *temp_a2_6;
    void *temp_a2_7;
    void *temp_a2_8;
    void *temp_a3;
    void *temp_a3_10;
    void *temp_a3_11;
    void *temp_a3_12;
    void *temp_a3_2;
    void *temp_a3_3;
    void *temp_a3_4;
    void *temp_a3_5;
    void *temp_a3_6;
    void *temp_a3_7;
    void *temp_a3_8;
    void *temp_a3_9;

    var_v0 = 1;
    if (arg0->unk12 != saved_reg_gp->unk163C) {
        temp_v0 = arg0->unk14;
        temp_a0 = arg0->unk1C;
        var_v0_2 = temp_v0 - saved_reg_gp->unk1640;
        if (var_v0_2 < 0) {
            var_v0_2 = 0 - var_v0_2;
        }
        if ((saved_reg_gp->unk1658 + temp_a0) >= var_v0_2) {
            var_v0_3 = arg0->unk16 - saved_reg_gp->unk1644;
            if (var_v0_3 < 0) {
                var_v0_3 = 0 - var_v0_3;
            }
            var_v0 = 0;
            if ((saved_reg_gp->unk165C + temp_a0) >= var_v0_3) {
                sp10 = temp_v0 - temp_a0;
                sp14 = (u16) arg0->unk16 + temp_a0;
                temp_a2 = saved_reg_gp->unk1660;
                sp18 = (u16) arg0->unk14 + temp_a0;
                sp1C = (u16) arg0->unk16 + temp_a0;
                var_v0 = 1;
                if (xbuild_80064358(&sp10, &sp18, temp_a2, temp_a2 + 8) == 0) {
                    temp_a3 = saved_reg_gp->unk1660;
                    var_v0 = 1;
                    if (xbuild_80064358(&sp10, &sp18, temp_a3 + 8, temp_a3 + 0x18) == 0) {
                        temp_a3_2 = saved_reg_gp->unk1660;
                        var_v0 = 1;
                        if (xbuild_80064358(&sp10, &sp18, temp_a3_2 + 0x18, temp_a3_2 + 0x10) == 0) {
                            temp_a3_3 = saved_reg_gp->unk1660;
                            var_v0 = 1;
                            if (xbuild_80064358(&sp10, &sp18, temp_a3_3 + 0x10, temp_a3_3) == 0) {
                                temp_a2_2 = saved_reg_gp->unk1660;
                                sp10 = (u16) arg0->unk14 + temp_a0;
                                sp14 = (u16) arg0->unk16 - temp_a0;
                                var_v0 = 1;
                                if (xbuild_80064358(&sp18, &sp10, temp_a2_2, temp_a2_2 + 8) == 0) {
                                    temp_a3_4 = saved_reg_gp->unk1660;
                                    var_v0 = 1;
                                    if (xbuild_80064358(&sp18, &sp10, temp_a3_4 + 8, temp_a3_4 + 0x18) == 0) {
                                        temp_a3_5 = saved_reg_gp->unk1660;
                                        var_v0 = 1;
                                        if (xbuild_80064358(&sp18, &sp10, temp_a3_5 + 0x18, temp_a3_5 + 0x10) == 0) {
                                            temp_a3_6 = saved_reg_gp->unk1660;
                                            var_v0 = 1;
                                            if (xbuild_80064358(&sp18, &sp10, temp_a3_6 + 0x10, temp_a3_6) == 0) {
                                                temp_a2_3 = saved_reg_gp->unk1660;
                                                sp18 = (u16) arg0->unk14 - temp_a0;
                                                sp1C = (u16) arg0->unk16 - temp_a0;
                                                var_v0 = 1;
                                                if (xbuild_80064358(&sp10, &sp18, temp_a2_3, temp_a2_3 + 8) == 0) {
                                                    temp_a3_7 = saved_reg_gp->unk1660;
                                                    var_v0 = 1;
                                                    if (xbuild_80064358(&sp10, &sp18, temp_a3_7 + 8, temp_a3_7 + 0x18) == 0) {
                                                        temp_a3_8 = saved_reg_gp->unk1660;
                                                        var_v0 = 1;
                                                        if (xbuild_80064358(&sp10, &sp18, temp_a3_8 + 0x18, temp_a3_8 + 0x10) == 0) {
                                                            temp_a3_9 = saved_reg_gp->unk1660;
                                                            var_v0 = 1;
                                                            if (xbuild_80064358(&sp10, &sp18, temp_a3_9 + 0x10, temp_a3_9) == 0) {
                                                                temp_a2_4 = saved_reg_gp->unk1660;
                                                                sp10 = (u16) arg0->unk14 - temp_a0;
                                                                sp14 = (u16) arg0->unk16 + temp_a0;
                                                                var_v0 = 1;
                                                                if (xbuild_80064358(&sp18, &sp10, temp_a2_4, temp_a2_4 + 8) == 0) {
                                                                    temp_a3_10 = saved_reg_gp->unk1660;
                                                                    var_v0 = 1;
                                                                    if (xbuild_80064358(&sp18, &sp10, temp_a3_10 + 8, temp_a3_10 + 0x18) == 0) {
                                                                        temp_a3_11 = saved_reg_gp->unk1660;
                                                                        var_v0 = 1;
                                                                        if (xbuild_80064358(&sp18, &sp10, temp_a3_11 + 0x18, temp_a3_11 + 0x10) == 0) {
                                                                            temp_a3_12 = saved_reg_gp->unk1660;
                                                                            var_v0 = 1;
                                                                            if ((xbuild_80064358(&sp18, &sp10, temp_a3_12 + 0x10, temp_a3_12) == 0) && (((temp_a2_5 = saved_reg_gp->unk1660, temp_a1 = arg0->unk14, temp_a0_2 = temp_a2_5->unk0, var_v0_4 = temp_a0 << 0x10, ((temp_a0_2 < (temp_a1 - temp_a0)) == 0)) && (var_v0_4 = temp_a0 << 0x10, (((temp_a1 + temp_a0) < temp_a0_2) == 0)) && (temp_a1_2 = arg0->unk16, temp_a0_3 = temp_a2_5->unk4, var_v0_4 = temp_a0 << 0x10, ((temp_a0_3 < (temp_a1_2 - temp_a0)) == 0)) && (var_v0_4 = temp_a0 << 0x10, (((temp_a1_2 + temp_a0) < temp_a0_3) == 0))) || ((temp_v1 = var_v0_4 >> 0x10, temp_a2_6 = saved_reg_gp->unk1660, temp_a1_3 = arg0->unk14, temp_a0_4 = temp_a2_6->unk8, var_v0_5 = temp_a0 << 0x10, ((temp_a0_4 < (temp_a1_3 - temp_v1)) == 0)) && (var_v0_5 = temp_a0 << 0x10, (((temp_a1_3 + temp_v1) < temp_a0_4) == 0)) && (temp_a1_4 = arg0->unk16, temp_a0_5 = temp_a2_6->unkC, var_v0_5 = temp_a0 << 0x10, ((temp_a0_5 < (temp_a1_4 - temp_v1)) == 0)) && (var_v0_5 = temp_a0 << 0x10, (((temp_a1_4 + temp_v1) < temp_a0_5) == 0))) || ((temp_v1_2 = var_v0_5 >> 0x10, temp_a2_7 = saved_reg_gp->unk1660, temp_a1_5 = arg0->unk14, temp_a0_6 = temp_a2_7->unk10, var_v0_6 = temp_a0 << 0x10, ((temp_a0_6 < (temp_a1_5 - temp_v1_2)) == 0)) && (var_v0_6 = temp_a0 << 0x10, (((temp_a1_5 + temp_v1_2) < temp_a0_6) == 0)) && (temp_a1_6 = arg0->unk16, temp_a0_7 = temp_a2_7->unk14, var_v0_6 = temp_a0 << 0x10, ((temp_a0_7 < (temp_a1_6 - temp_v1_2)) == 0)) && (var_v0_6 = temp_a0 << 0x10, (((temp_a1_6 + temp_v1_2) < temp_a0_7) == 0))) || ((temp_v1_3 = var_v0_6 >> 0x10, temp_a2_8 = saved_reg_gp->unk1660, temp_a1_7 = arg0->unk14, temp_a0_8 = temp_a2_8->unk18, var_v0 = 0, ((temp_a0_8 < (temp_a1_7 - temp_v1_3)) == 0)) && (var_v0 = 0, (((temp_a1_7 + temp_v1_3) < temp_a0_8) == 0)) && (temp_a0_9 = arg0->unk16, temp_a1_8 = temp_a2_8->unk1C, var_v0 = 0, ((temp_a1_8 < (temp_a0_9 - temp_v1_3)) == 0)) && (var_v0 = 0, (((temp_a0_9 + temp_v1_3) < temp_a1_8) == 0))))) {
                                                                                return 1;
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            /* Duplicate return node #41. Try simplifying control flow for better match */
            return var_v0;
        }
        var_v0 = 0;
        /* Duplicate return node #41. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
