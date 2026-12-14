/* Unverified M2C draft; not matching C. */
? auto_trap_80054f74();                             /* extern */
s32 game_rand16(?);                                 /* extern */
? split_8003a9dc(s16);                              /* extern */
? split_8003ab1c(s16);                              /* extern */
s32 split_8003acc4(s16, s32, s16);                  /* extern */
? xbuild_80066574(s16, s16);                        /* extern */
? xbuild_80066d98(s16, s16);                        /* extern */

void split_8003b71c(void) {
    s16 *var_s1;
    s16 temp_v0_10;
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
    u16 temp_v0_11;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u16 temp_v0_7;
    u32 temp_v0_4;
    u8 temp_v1_2;
    void *temp_v0_12;
    void *var_s0;
    void *var_s0_2;
    void *var_v1_2;

    temp_v0 = saved_reg_gp->unk17C0 + 1;
    saved_reg_gp->unk17C0 = temp_v0;
    if (temp_v0 >= 0xC) {
        saved_reg_gp->unk17C0 = 0;
        temp_v0_2 = *(s32 *)0x8009E97C + 1;
        *(void *)0x8009E97C = temp_v0_2;
        if (temp_v0_2 >= 5) {
            *(void *)0x8009E97C = 1;
        }
    }
    temp_v1 = *(s32 *)0x8009E7E8;
    if (temp_v1 >= 6) {
        *(void *)0x8009E7E8 = 0;
        *(void *)0x8009E750 = (s32) (*(s32 *)0x8009E750 + 1);
    } else {
        *(void *)0x8009E7E8 = (s32) (temp_v1 + 1);
    }
    temp_v0_3 = *(u16 *)0x80101068;
    temp_v1_2 = temp_v0_3 + (void *)0x80101000->unk4;
    (void *)0x80101000->unk4 = temp_v1_2;
    if ((s16) temp_v0_3 == 0) {
        if ((game_rand16(0x80101000) & 0x3F) == 0x3F) {
            *(u16 *)0x80101068 = -2U;
        }
    } else {
        temp_v0_4 = temp_v1_2 & 0xFF;
        if ((s16) temp_v0_3 < 0) {
            if (temp_v0_4 < 0x20U) {
                *(u16 *)0x80101068 = 4;
            }
        } else if (temp_v0_4 >= 0x80U) {
            (void *)0x80101000->unk4 = 0x80U;
            *(u16 *)0x80101068 = 0;
        }
    }
    temp_v0_5 = (*(u16 *)0x8010106A + 0x10) & 0x3FF;
    *(void *)0x8010106A = temp_v0_5;
    temp_v0_6 = ((s32) ((temp_v0_5 * 0x10) + 0x80090000)->unk-6E4 >> 0xA) + 0x40;
    *(s8 *)0x80101005 = temp_v0_6;
    if ((u32) (temp_v0_6 & 0xFF) < 9U) {
        *(void *)0x80101005 = 9;
    }
    temp_v0_7 = (*(u16 *)0x8010106C + 0x20) & 0x3FF;
    *(void *)0x8010106C = temp_v0_7;
    temp_v0_8 = ((s32) *(0x8008F91C + (temp_v0_7 * 0x10)) >> 0xA) + 0x40;
    *(s8 *)0x80101006 = temp_v0_8;
    if ((u32) (temp_v0_8 & 0xFF) < 9U) {
        *(void *)0x80101006 = 9;
    }
    temp_a0 = (void *)0x80101060->unk14 - 1;
    *(void *)0x8010106E = (u16) (*(u16 *)0x8010106E - 1);
    *(void *)0x80101070 = (u16) (*(u16 *)0x80101070 - 1);
    (void *)0x80101060->unk14 = temp_a0;
    if ((temp_a0 << 0x10) == 0) {
        if ((void *)0x80101000->unkA != 0) {
            (void *)0x80101060->unk14 = 0xAU;
            (void *)0x80101000->unkA = 0U;
        } else {
            (void *)0x80101060->unk14 = 0x32U;
            (void *)0x80101000->unkA = 1U;
        }
    }
    var_s1 = (s16 *)0x80101A88;
    var_s4 = 0;
    if (saved_reg_gp->unk1790 > 0) {
        var_s0 = (void *)0x80101A8A;
        do {
            temp_v0_10 = *var_s1;
            if (temp_v0_10 >= 0) {
                temp_v0_11 = var_s0->unk0 + var_s0->unk4;
                var_s0->unk0 = temp_v0_11;
                if ((s16) var_s0->unk4 < 0) {
                    temp_v1_3 = var_s0->unk2;
                    var_v1 = temp_v0_10 << 0x10;
                    if (temp_v1_3 >= (s16) temp_v0_11) {
                        var_s0->unk0 = (u16) temp_v1_3;
                        goto block_30;
                    }
                } else {
                    temp_v1_4 = var_s0->unk2;
                    if ((s16) temp_v0_11 >= temp_v1_4) {
                        var_s0->unk0 = (u16) temp_v1_4;
block_30:
                        temp_v0_12 = (*var_s1 * 0x68) + 0x801575A0;
                        temp_v0_12->unk46 = (u16) (temp_v0_12->unk46 & ~0x800);
                        split_8003ab1c(var_s4);
                    }
                    var_v1 = temp_v0_10 << 0x10;
                }
                (((var_v1 >> 0x10) * 0x68) + 0x801575A0)->unk38 = (s8) ((u16) var_s0->unk0 >> 7);
            }
            temp_v0_9 = var_s4 + 1;
            var_s4 = temp_v0_9;
            var_s0 += 8;
            var_s1 += 8;
        } while (temp_v0_9 < saved_reg_gp->unk1790);
    }
    var_s3 = (u16 *)0x80175F18;
    var_s4_2 = 0;
    if (saved_reg_gp->unk1818 > 0) {
        var_s0_2 = (void *)0x80175F20;
        do {
            var_v0 = var_s4_2 + 1;
            if (*var_s3 & 1) {
                var_v0 = var_s4_2 + 1;
                if (!(((var_s0_2->unk-6 * 0x68) + 0x80150000)->unk75E6 & 0x2000)) {
                    var_s2 = 0;
                    temp_s1 = var_s0_2->unk0;
                    temp_v0_13 = temp_s1 + var_s0_2->unk4;
                    var_s0_2->unk0 = temp_v0_13;
                    if (var_s0_2->unk4 < 0) {
                        var_v0_2 = var_s0_2->unk-4 < temp_v0_13;
                    } else {
                        var_v0_2 = temp_v0_13 < var_s0_2->unk-4;
                    }
                    if (var_v0_2 == 0) {
                        var_s2 = 1;
                        var_s0_2->unk0 = var_s0_2->unk-4;
                    }
                    temp_a1 = *var_s3;
                    if ((temp_a1 & 0x10) && ((split_8003acc4(var_s0_2->unk-6, temp_a1 & 2, var_s0_2->unk2) << 0x10) != 0)) {
                        var_s0_2->unk0 = temp_s1;
                        goto block_55;
                    }
                    if (!(*var_s3 & 2)) {
                        var_v1_2 = ((var_s0_2->unk-6 * 0x68) + 0x80150000)->unk7600;
                        if (var_v1_2 != NULL) {
                            do {
                                if (var_v1_2->unk4 & 0x420) {
                                    var_v1_2->unk34 = (s32) var_s0_2->unk0;
                                    var_v1_2->unk18 = (s16) var_s0_2->unk2;
                                }
                                var_v1_2 = var_v1_2->unk20;
                            } while (var_v1_2 != NULL);
                        }
                        xbuild_80066574(var_s0_2->unk-6, var_s0_2->unk2);
                    } else {
                        xbuild_80066d98(var_s0_2->unk-6, var_s0_2->unk2);
                    }
                    var_v0 = var_s4_2 + 1;
                    if (var_s2 != 0) {
                        split_8003a9dc(var_s4_2);
block_55:
                        var_v0 = var_s4_2 + 1;
                    }
                }
            }
            var_s4_2 = var_v0;
            var_s0_2 += 0x10;
            var_s3 += 0x10;
        } while (var_v0 < saved_reg_gp->unk1818);
    }
    auto_trap_80054f74();
}
