/* Unverified M2C draft; not matching C. */
? auto_func_80020840(?);                            /* extern */
? auto_func_80024078(?);                            /* extern */
? auto_func_80024340();                             /* extern */
s32 auto_func_800445e8(s32, s32);                   /* extern */
? auto_func_80062d78(?);                            /* extern */
? auto_func_800685cc(s32, s16, s16, s16);           /* extern */
? auto_func_80069e04(s16, ?, ?, ?);                 /* extern */
? auto_leaf_80024f94(s32, s16);                     /* extern */
s16 auto_leaf_80044584(s16, s32, s32);              /* extern */
? auto_leaf_80067f2c(?);                            /* extern */
void *auto_trap_80062e08(?, u16 *, s16, s32);       /* extern */
? ecd_alloc(?, s16, s16, s16, s32, s32, s32, s32);  /* extern */
? ecd_relink_room(?, s16);                          /* extern */
? libapi_printf(?, s32, s16, s32, s32, s32, s32);   /* extern */
? player_collect_nearby_pickups(?);                 /* extern */
s16 recovered_func_8002225c(?, ?, s16);             /* extern */
? spatial_helpers_post(?, ?, ?, ?);                 /* extern */
? split_80033a90(s32, s16, s16, s16);               /* extern */
? split_8003779c(?, ?, ?);                          /* extern */
? split_80037c18(?, s32);                           /* extern */
? split_80056c04(s16, s32, ?);                      /* extern */
s32 split_80056cbc();                               /* extern */
s32 weapon_find_auto_select_candidate(s32, s8);     /* extern */
? weapon_fire(s16, s8);                             /* extern */
? weapon_reload(s16);                               /* extern */
? xbuild_8002065c(?);                               /* extern */
s32 xbuild_8002104c(?);                             /* extern */
s16 xbuild_8009d5b4(s32, s32);                      /* extern */

void recovered_func_80025a58(s16 arg0) {
    u16 sp20;
    s16 sp22;
    u16 sp24;
    s16 temp_a0_10;
    s16 temp_a0_11;
    s16 temp_a0_15;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_a3;
    s16 temp_s1_2;
    s16 temp_s3_2;
    s16 temp_v0_15;
    s16 temp_v0_19;
    s16 temp_v0_21;
    s16 temp_v0_34;
    s16 temp_v0_36;
    s16 temp_v0_38;
    s16 temp_v0_39;
    s16 temp_v0_42;
    s16 temp_v0_45;
    s16 temp_v0_46;
    s16 temp_v0_47;
    s16 temp_v0_49;
    s16 temp_v1_14;
    s16 temp_v1_24;
    s16 temp_v1_25;
    s16 temp_v1_4;
    s16 var_a1;
    s16 var_a1_2;
    s16 var_s0;
    s16 var_s3;
    s16 var_v1_3;
    s16 var_v1_6;
    s32 temp_a0_12;
    s32 temp_a0_13;
    s32 temp_a0_14;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_t2;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_17;
    s32 temp_v0_18;
    s32 temp_v0_22;
    s32 temp_v0_24;
    s32 temp_v0_25;
    s32 temp_v0_26;
    s32 temp_v0_27;
    s32 temp_v0_28;
    s32 temp_v0_2;
    s32 temp_v0_31;
    s32 temp_v0_32;
    s32 temp_v0_33;
    s32 temp_v0_35;
    s32 temp_v0_3;
    s32 temp_v0_41;
    s32 temp_v0_43;
    s32 temp_v0_44;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_19;
    s32 temp_v1_20;
    s32 temp_v1_21;
    s32 temp_v1_22;
    s32 temp_v1_23;
    s32 temp_v1_26;
    s32 temp_v1_28;
    s32 temp_v1_29;
    s32 temp_v1_2;
    s32 temp_v1_30;
    s32 temp_v1_3;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_4;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_4;
    s32 var_v1_5;
    s8 temp_a1_3;
    u16 temp_v0_14;
    u16 temp_v0_16;
    u16 temp_v0_20;
    u16 temp_v0_37;
    u16 temp_v0_40;
    u16 temp_v0_48;
    u16 temp_v1_27;
    u16 temp_v1_9;
    u16 var_v0_2;
    u8 temp_a0;
    void *temp_a0_5;
    void *temp_a1_2;
    void *temp_s0;
    void *temp_v0_13;
    void *temp_v0_23;
    void *temp_v0_29;
    void *temp_v0_30;
    void *temp_v1_10;
    void *temp_v1_11;
    void *temp_v1_5;
    void *var_a0_2;
    void *var_a0_3;

    var_s3 = arg0;
    temp_v1 = *(s32 *)0x80156ED0;
    if (temp_v1 < 0x7FFE) {
        *(s32 *)0x80156ED0 = temp_v1 + 1;
    }
    temp_v0 = *(s32 *)0x80156ECC;
    if (temp_v0 != 0) {
        *(void *)0x80156ECC = (s32) (temp_v0 - 1);
    }
    temp_v0_2 = *(s32 *)0x80156D90;
    if (temp_v0_2 != 0) {
        *(void *)0x80156D90 = (s32) (temp_v0_2 - 1);
    }
    temp_v0_3 = *(s32 *)0x80156DA4;
    if (temp_v0_3 != 0) {
        *(void *)0x80156DA4 = (s32) (temp_v0_3 - 1);
    } else {
        *(s32 *)0x80156D9C = 0;
    }
    temp_v0_4 = *(s32 *)0x80156DB0;
    if (temp_v0_4 != 0) {
        *(s32 *)0x80156DB0 = temp_v0_4 - 1;
    } else {
        *(s32 *)0x80156DAC = 0;
    }
    temp_v0_5 = *(s32 *)0x80156DB8;
    if (temp_v0_5 != 0) {
        *(s32 *)0x80156DB8 = temp_v0_5 - 1;
    } else {
        *(s32 *)0x80156DB4 = 0;
    }
    temp_v0_6 = *(s32 *)0x80156DA8;
    if (temp_v0_6 != 0) {
        *(s32 *)0x80156DA8 = temp_v0_6 - 1;
    } else {
        *(s32 *)0x80156DA0 = 0;
    }
    temp_v0_7 = *(s32 *)0x80156DC0;
    if (temp_v0_7 != 0) {
        *(s32 *)0x80156DC0 = temp_v0_7 - 1;
    } else if (*(s32 *)0x800ED0E8 == 0) {
        *(void *)0x800EE2D4 = (s32) (*(s32 *)0x800EE2D4 & 0xDFFFFFFF);
    }
    temp_v0_8 = *(s32 *)0x80156EAC;
    if (temp_v0_8 != 0) {
        *(s32 *)0x80156EAC = temp_v0_8 - 1;
    }
    temp_v0_9 = *(s32 *)0x80156EB0;
    if (temp_v0_9 != 0) {
        *(void *)0x80156EB0 = (s32) (temp_v0_9 - 1);
    }
    temp_v0_10 = *(s32 *)0x80156EB4;
    if (temp_v0_10 != 0) {
        *(void *)0x80156EB4 = (s32) (temp_v0_10 - 1);
    }
    temp_v0_11 = *(s32 *)0x80156EB8;
    if (temp_v0_11 != 0) {
        *(void *)0x80156EB8 = (s32) (temp_v0_11 - 1);
    }
    temp_v0_12 = *(s32 *)0x80156E4C;
    if (temp_v0_12 != 0) {
        *(void *)0x80156E4C = (s32) (temp_v0_12 - 1);
    }
    if ((u32) ((void *)0x800EE2D0->unk48 - 1) < 0x1DU) {
        auto_func_80069e04(*(s16 *)0x8009E8CE, 0xA, 0);
    }
    var_v0 = var_s3 & 0x100;
    if (!((void *)0x800EE2D0->unk4 & 0x20000000)) {
        temp_v0_13 = (*(s16 *)0x800EE2E2 * 0x68) + 0x801575A0;
        temp_a0 = temp_v0_13->unk46;
        if ((s16) ((void *)0x800EE2D0->unk18 - temp_v0_13->unk20) >= -0x1F) {
            if (temp_a0 == 0x43) {
                if (!(*(s32 *)0x8009E980 & 0x1F)) {
                    split_8003779c(4, 0, 1);
                    auto_func_80069e04(*(void *)0x8009E8CE, 0xA, 0);
                }
            }
            if ((temp_a0 == 0x44) && !(*(void *)0x8009E980 & 0xF)) {
                split_8003779c(6, 0, 1);
                auto_func_80069e04(*(void *)0x8009E8CE, 0xA, 0);
            }
            var_v0 = var_s3 & 0x100;
            if (*(void *)0x80156DAC == 0) {
                if ((temp_a0 == 0x29) && !(*(void *)0x8009E980 & 0x1F)) {
                    split_8003779c(4, 0, 1);
                    auto_func_80069e04(*(void *)0x8009E8CE, 0xA, 0);
                }
                var_v0 = var_s3 & 0x100;
                if (temp_a0 == 0x2A) {
                    var_v0 = var_s3 & 0x100;
                    if (!(*(void *)0x8009E980 & 0xF)) {
                        split_8003779c(6, 0, 1);
                        auto_func_80069e04(*(void *)0x8009E8CE, 0xA, 0);
                        goto block_50;
                    }
                }
            }
        } else {
block_50:
            var_v0 = var_s3 & 0x100;
        }
    }
    if (var_v0 != 0) {
        temp_v0_14 = saved_reg_gp->unk1850 + 1;
        saved_reg_gp->unk1850 = temp_v0_14;
        if ((s16) temp_v0_14 == 0x1E) {
            *(void *)0x8009E8CC = (u16) (*(u16 *)0x8009E8CC ^ 1);
        }
    } else {
        if ((s16) *(void *)0x8009E8CC != 0) {
            temp_v0_15 = (s16) saved_reg_gp->unk1850;
            if ((temp_v0_15 != 0) && (temp_v0_15 < 0x1E)) {
                temp_v0_16 = saved_reg_gp->unk18B0 + 1;
                saved_reg_gp->unk18B0 = temp_v0_16;
                if ((s16) temp_v0_16 == 9) {
                    saved_reg_gp->unk18B0 = 4U;
                }
            }
        }
        saved_reg_gp->unk1850 = 0U;
    }
    if (*(s32 *)0x8009E7E0 != 0) {
        if ((*(u16 *)0x8017621A & 0x8000) && (saved_reg_gp->unk1824 < 0)) {
            temp_v0_17 = *(s32 *)0x8009E820 - 1;
            *(void *)0x8009E820 = temp_v0_17;
            if (temp_v0_17 < 0) {
                *(void *)0x8009E820 = 0xE9;
            }
            temp_v1_2 = *(void *)0x8009E820;
            if (temp_v1_2 > 0) {
                if (((temp_v1_2 * 0x7C) + 0x800F0000)->unk-1D2C == 0) {
                    var_v1 = temp_v1_2 - 1;
loop_68:
                    *(void *)0x8009E820 = var_v1;
                    if (var_v1 > 0) {
                        var_v1 -= 1;
                        if (((var_v1 * 0x7C) + 0x800EE2D0)->unk4 != 0) {

                        } else {
                            goto loop_68;
                        }
                    }
                }
            }
            saved_reg_gp->unk1824 = 0x14;
        }
        if ((*(void *)0x8017621A & 0x2000) && (saved_reg_gp->unk1824 < 0)) {
            temp_v0_18 = *(void *)0x8009E820 + 1;
            *(void *)0x8009E820 = temp_v0_18;
            if (temp_v0_18 >= 0xEA) {
                *(void *)0x8009E820 = 0;
            }
            temp_v1_3 = *(void *)0x8009E820;
            if (temp_v1_3 < 0xE9) {
                if (((temp_v1_3 * 0x7C) + 0x800F0000)->unk-1D2C == 0) {
                    var_v1_2 = temp_v1_3 + 1;
loop_80:
                    *(void *)0x8009E820 = var_v1_2;
                    if (var_v1_2 < 0xE9) {
                        var_v1_2 += 1;
                        if (((var_v1_2 * 0x7C) + 0x800EE2D0)->unk4 == 0) {
                            goto loop_80;
                        }
                    }
                }
            }
            saved_reg_gp->unk1824 = 0x14;
        }
        temp_t2 = *(void *)0x8009E820;
        temp_s0 = (temp_t2 * 0x7C) + 0x800EE2D0;
        temp_a0_2 = temp_s0->unk4;
        temp_a1 = temp_s0->unk14;
        temp_a2 = temp_s0->unk18;
        temp_a3 = temp_s0->unk16;
        *(s32 *)0x8009E728 = (s32) temp_s0->unk1A;
        *(s32 *)0x8009E854 = temp_a0_2;
        *(s32 *)0x8009E910 = (s32) temp_a1;
        *(s32 *)0x8009E914 = (s32) temp_a2;
        *(s32 *)0x8009E918 = (s32) temp_a3;
        *(s32 *)0x8009E88C = (s32) temp_s0->unk58;
        *(s32 *)0x8009E890 = (s32) temp_s0->unk5A;
        if (*(void *)0x8017621A & 0x800) {
            if (*(u16 *)0x80176218 & 0x10) {
                auto_func_800685cc(temp_a0_2, temp_a1, temp_a2, temp_a3);
            } else if (*(void *)0x80176218 & 0x40) {
                split_80033a90(temp_a0_2, temp_a1, temp_a2, temp_a3);
            } else {
                libapi_printf(0x800113D0, temp_t2, temp_s0->unk1A, temp_s0->unk4, (s32) temp_s0->unk4A, (s32) temp_s0->unk48);
                libapi_printf(0x80011418, (s32) temp_s0->unk14, temp_s0->unk16, (s32) temp_s0->unk18, (s32) temp_s0->unk12, (s32) temp_s0->unk58, (s32) temp_s0->unk5A);
                libapi_printf(0x80011450, (s32) temp_s0->unk1E, temp_s0->unk52, (s32) temp_s0->unk77, (s32) temp_s0->unk1C, (s32) temp_s0->unk56, (s32) temp_s0->unk54);
                libapi_printf(0x80011490, (s32) temp_s0->unk50, temp_s0->unk4E, temp_s0->unk8, (s32) temp_s0->unk5C, (s32) ((temp_s0->unk12 * 0x68) + 0x80150000)->unk75C0, (s32) ((temp_s0->unk12 * 0x68) + 0x80150000)->unk75C2);
                libapi_printf(0x800114D8, (s32) temp_s0->unk44, (s16) temp_s0->unk60, (s32) temp_s0->unk5E, (s32) temp_s0->unk61, (s32) temp_s0->unk62, (s32) temp_s0->unk63);
                libapi_printf(0x80011520, (s32) temp_s0->unk70, temp_s0->unk6C, (s32) temp_s0->unk6E, (s32) temp_s0->unk72);
                libapi_printf(0x8001155C, (s32) temp_s0->unk74, (s16) temp_s0->unk75, (s32) temp_s0->unk6A, (s32) temp_s0->unk76);
            }
        }
        if ((*(void *)0x8017621A & 1) && (saved_reg_gp->unk1824 < 0)) {
            saved_reg_gp->unk1824 = 0x14;
            *(void *)0x800ED0F4 = (s32) (*(s32 *)0x800ED0F4 ^ 1);
        }
        if ((*(void *)0x8017621A & 2) && (saved_reg_gp->unk1824 < 0)) {
            saved_reg_gp->unk1824 = 0x14;
            *(s32 *)0x800ED0E0 ^= 1;
            spatial_helpers_post(0x800EE2D0, 0xE31A0000, 0x0F080000, 0x14);
        }
        if (*(void *)0x8017621A & 8) {
            var_a1 = 0;
            *(void *)0x80156E40 = (s32) (*(s32 *)0x80156E40 | 0xF);
            do {
                temp_a0_3 = var_a1 << 0x10;
                temp_v1_4 = var_a1 + 1;
                var_a1 = temp_v1_4;
                temp_a0_4 = temp_a0_3 >> 0xF;
                *(0x800DB638 + temp_a0_4) = (u16) *(0x80089C0C + temp_a0_4);
            } while (temp_v1_4 < 8);
            var_a1_2 = 0;
            do {
                temp_v1_5 = (var_a1_2 * 0x2C) + 0x8008968C;
                temp_v0_19 = var_a1_2 + 1;
                var_a1_2 = temp_v0_19;
                temp_v1_5->unk12 = 1;
            } while (temp_v0_19 < 0x18);
        }
        if ((*(void *)0x8017621A & 4) && (saved_reg_gp->unk1824 < 0)) {
            auto_leaf_80067f2c(1);
            (void *)0x800EE2D0->unk4A = 0xC8;
            saved_reg_gp->unk1824 = 0x14;
            (void *)0x800EE2D0->unk48 = (u16) (*(s32 *)0x80156DDC + 0x64);
        }
        if ((*(void *)0x8017621A & 0x10) && (saved_reg_gp->unk1824 < 0)) {
            *(void *)0x800ED0F8 = (s32) (*(s32 *)0x800ED0F8 ^ 1);
            *(void *)0x800ED0FC = (s32) (*(s32 *)0x800ED0FC ^ 1);
            saved_reg_gp->unk1824 = 0x14;
            *(void *)0x800ED0E8 = (s32) (*(void *)0x800ED0E8 ^ 1);
        }
        var_v0_2 = 0x4000;
        if (*(void *)0x800ED0FC == 0) {
            var_v0_2 = *(u16 *)0x8008790C;
        }
        *(u16 *)0x800EE324 = var_v0_2;
        if (*(void *)0x800ED0E8 != 0) {
            var_v0_3 = *(void *)0x800EE2D4 | 0x20000000;
            goto block_113;
        }
        if (*(void *)0x80156DC0 == 0) {
            var_v0_3 = *(void *)0x800EE2D4 & 0xDFFFFFFF;
block_113:
            *(void *)0x800EE2D4 = var_v0_3;
        }
        if ((*(void *)0x8017621A & 0x40) && (saved_reg_gp->unk1824 < 0)) {
            saved_reg_gp->unk1824 = 0x14;
            *(void *)0x800ED100 = (s32) (*(s32 *)0x800ED100 ^ 1);
        }
        if ((*(void *)0x8017621A & 0x80) && (saved_reg_gp->unk1824 < 0)) {
            saved_reg_gp->unk1824 = 0x14;
            *(void *)0x800ED10C = (s32) (*(s32 *)0x800ED10C ^ 1);
        }
    }
    temp_v1_6 = *(s32 *)0x80156D88;
    if (temp_v1_6 != 0) {
        *(s32 *)0x80156E88 = -1;
        *(s32 *)0x80156E80 = 0;
        *(s32 *)0x80156E84 = 0;
        *(s32 *)0x80156E5C = 0;
        *(s32 *)0x80156E6C = 0;
        *(s32 *)0x80156E8C = 0;
        *(s32 *)0x80156D80 = 0;
        if (temp_v1_6 >= 2) {
            (void *)0x800EE2D0->unk1E = (u16) (((void *)0x800EE2D0->unk1E + 0x80) & 0xFFF);
            temp_v1_7 = *(s32 *)0x80156D88;
            var_v0_4 = temp_v1_7 + 1;
            if (temp_v1_7 == 0x20) {
                *(s16 *)0x8009E964 = 1;
                var_v0_4 = temp_v1_7 + 1;
            }
            *(s32 *)0x80156D88 = var_v0_4;
        } else {
            *(s32 *)0x80156D88 = 2;
            temp_v0_20 = (void *)0x800EE2D0->unk1E & 0xFFF;
            (void *)0x800EE2D0->unk1E = temp_v0_20;
            (void *)0x800EE2D0->unk52 = temp_v0_20;
            auto_func_80069e04(*(void *)0x8009E8CE, 1, 1, 0x80156D88);
        }
        var_s3 = 0;
    } else if ((s16) (void *)0x800EE2D0->unk48 <= 0) {
        if (*(void *)0x800ED10C != 0) {
            (void *)0x800EE2D0->unk48 = 0x64U;
            *(void *)0x80156DE4 = (s32) (*(s32 *)0x80156DE4 + 1);
        } else {
            (void *)0x800EE2D0->unk48 = 0U;
            *(s32 *)0x80156D88 = 1;
        }
    }
    if (((var_s3 & *(u16 *)0x8009E798) || ((var_s3 & *(u16 *)0x8009E926) && (var_s3 & *(u16 *)0x8009E908))) && (*(s32 *)0x80156E64 == 0)) {
        temp_v0_21 = *(s16 *)0x800DB644;
        if (temp_v0_21 > 0) {
            *(s32 *)0x80156E64 = 0x1E;
            *(s16 *)0x800DB644 = temp_v0_21 - 1;
            *(s32 *)0x80156E50 = 0x47;
            ecd_alloc(0xC4, (void *)0x800EE2D0->unk14, (void *)0x800EE2D0->unk16, (s16) (void *)0x800EE2D0->unk18, (s32) (void *)0x800EE2D0->unk12, 0, 0, -2);
        }
    }
    var_a0 = 0;
    if ((*(void *)0x80156DA0 != 0) || (temp_v1_8 = *(s32 *)0x80156DBC, (temp_v1_8 == 0x17)) || ((*(void *)0x8009E8CE == 0) && ((temp_v1_8 == 4) || (temp_v1_8 == 0x10)))) {
        var_a0 = 1;
    }
    saved_reg_gp->unk18AC = var_a0;
    temp_v0_22 = saved_reg_gp->unk1820 + 1;
    saved_reg_gp->unk1820 = temp_v0_22;
    saved_reg_gp->unk18A0 = (s32) (saved_reg_gp->unk18A0 + 1);
    if (saved_reg_gp->unk1758 < temp_v0_22) {
        saved_reg_gp->unk1820 = 0;
        sp20 = *(u16 *)0x800EE2E4;
        sp24 = *(u16 *)0x800EE2E6;
        sp22 = *(u16 *)0x8009E8C6 + 0x20;
        temp_v0_23 = auto_trap_80062e08(0x800EE2D0, &sp20, *(s16 *)0x800EE2EE, *(void *)0x80156DBC);
        saved_reg_gp->unk170C = temp_v0_23;
        if (temp_v0_23 != saved_reg_gp->unk1934) {
            saved_reg_gp->unk1934 = temp_v0_23;
            if (temp_v0_23 != NULL) {
                saved_reg_gp->unk18A0 = 0;
            }
        }
    }
    if (!(var_s3 & *(void *)0x8009E926)) {
        temp_a1_2 = saved_reg_gp->unk1934;
        if (temp_a1_2 != NULL) {
            *(s32 *)0x80156E78 = 1;
            temp_a0_5 = saved_reg_gp->unk1934;
            temp_v1_9 = temp_a0_5->unk56;
            var_v1_3 = xbuild_8009d5b4(((temp_a0_5->unk18 - (s16) temp_v1_9) + (((s32) (temp_v1_9 << 0x10) >> 0x13) + 0x20)) - (s16) *(void *)0x8009E8C6, auto_func_800445e8(temp_a1_2->unk14 - (s16) *(void *)0x800EE2E4, temp_a1_2->unk16 - (s16) *(void *)0x800EE2E6));
            var_v0_5 = var_v1_3 < 0x155;
            if (var_v1_3 >= 0x801) {
                var_v1_3 -= 0x1000;
                var_v0_5 = var_v1_3 < 0x155;
            }
            var_v0_6 = var_v1_3 < -0x154;
            if (var_v0_5 == 0) {
                var_v1_3 = 0x154;
                var_v0_6 = 0x154 < -0x154;
            }
            if (var_v0_6 != 0) {
                var_v1_3 = -0x154;
            }
            var_v0_7 = (void *)0x80156D70->unk10C - var_v1_3;
            if (var_v0_7 < 0) {
                var_v0_7 = 0 - var_v0_7;
            }
            if (var_v0_7 < 0x10) {
                (void *)0x80156D70->unk10C = (s32) var_v1_3;
            }
            temp_a0_6 = (void *)0x80156D70->unk10C;
            if (temp_a0_6 < var_v1_3) {
                (void *)0x80156D70->unk10C = (s32) (temp_a0_6 + 0x10);
            }
            if (var_v1_3 < (void *)0x80156D70->unk10C) {
                (void *)0x80156D70->unk10C = (s32) ((void *)0x80156D70->unk10C - 0x10);
            }
        } else if (*(void *)0x80156E78 != 0) {
            var_v0_8 = *(s32 *)0x80156E7C;
            if (var_v0_8 < 0) {
                var_v0_8 = 0 - var_v0_8;
            }
            if (var_v0_8 < 0xC) {
                *(void *)0x80156E7C = 0;
            }
            temp_v0_24 = *(void *)0x80156E7C;
            if (temp_v0_24 < 0) {
                *(void *)0x80156E7C = (s32) (temp_v0_24 + 0xC);
            }
            if (*(void *)0x80156E7C > 0) {
                *(void *)0x80156E7C = (s32) (*(void *)0x80156E7C - 0xC);
            }
        }
        if (var_s3 & *(void *)0x8009E926) {
            goto block_173;
        }
    } else {
block_173:
        var_v0_9 = var_s3 & 0x4000;
        if (var_s3 & 0x1000) {
            *(void *)0x80156E78 = 0;
            temp_v0_25 = *(void *)0x80156E7C - 0x10;
            *(void *)0x80156E7C = temp_v0_25;
            if (temp_v0_25 < -0x154) {
                *(void *)0x80156E7C = -0x154;
            }
            var_v0_9 = var_s3 & 0x4000;
        }
        if (var_v0_9 != 0) {
            *(void *)0x80156E78 = 0;
            temp_v0_26 = *(void *)0x80156E7C + 0x10;
            *(void *)0x80156E7C = temp_v0_26;
            if (temp_v0_26 >= 0x155) {
                *(void *)0x80156E7C = 0x154;
            }
        }
        var_s3 &= ~(*(void *)0x8009E908 | 0x5000);
    }
    auto_func_80024340();
    if (*(s32 *)0x800ED0E4 == 0) {
        auto_func_80062d78(0x800EE2D0);
    }
    player_collect_nearby_pickups(0x800EE2D0);
    temp_v0_27 = *(void *)0x80156E64;
    if (temp_v0_27 > 0) {
        *(void *)0x80156E64 = (s32) (temp_v0_27 - 1);
    }
    temp_v0_28 = (void *)0x80156D70->unk0;
    *(void *)0x80156E8C = 0;
    if (temp_v0_28 != 0) {
        (void *)0x80156D70->unk0 = (s32) (temp_v0_28 - 1);
    } else {
        temp_v1_10 = (*(void *)0x80156DBC * 0x2C) + 0x8008968C;
        if ((temp_v1_10->unkB <= 0) || (temp_v1_10->unk9 >= (s32) temp_v1_10->unkA)) {
            if ((*(s32 *)0x80156D78 == 0) && (var_s3 & *(void *)0x8009E908)) {
                temp_a0_7 = *(void *)0x80156DBC;
                temp_v1_11 = (temp_a0_7 * 0x2C) + 0x8008968C;
                if (temp_v1_11->unkB < 0) {
                    temp_a1_3 = temp_v1_11->unk10;
                    if (temp_a1_3 == -1) {
                        weapon_fire((s16) temp_a0_7, temp_a1_3);
                    } else if (((temp_a1_3 * 2) + 0x800E0000)->unk-49C8 >= (s32) temp_v1_11->unkA) {
                        weapon_fire((s16) temp_a0_7, temp_a1_3);
                        if (*(s32 *)0x800ED0EC == 0) {
                            temp_v0_29 = (*(void *)0x80156DBC * 0x2C) + 0x8008968C;
                            temp_v1_12 = temp_v0_29->unk10 * 2;
                            *(0x800DB638 + temp_v1_12) = (u16) (*(0x800DB638 + temp_v1_12) - temp_v0_29->unkA);
                        }
                    } else {
                        *(s32 *)0x80156D74 = weapon_find_auto_select_candidate(temp_a0_7 << 0x10, temp_a1_3);
                    }
                } else if (temp_v1_11->unk9 >= (s32) temp_v1_11->unkA) {
                    weapon_fire((s16) temp_a0_7);
                    temp_v0_30 = (*(void *)0x80156DBC * 0x2C) + 0x8008968C;
                    temp_v0_30->unk9 = (u8) (temp_v0_30->unk9 - temp_v0_30->unkA);
                } else {
                    goto block_200;
                }
            }
        } else {
block_200:
            weapon_reload((s16) *(void *)0x80156DBC);
        }
    }
    temp_a1_4 = *(void *)0x80156D74;
    if (temp_a1_4 >= 0) {
        temp_a0_8 = *(void *)0x80156DBC;
        saved_reg_gp->unk14E4 = 0;
        saved_reg_gp->unk14E0 = 0;
        saved_reg_gp->unk1730 = 0;
        saved_reg_gp->unk1704 = 0;
        saved_reg_gp->unk18EC = (s16) ((temp_a0_8 << 6) + 0x80090000)->unk-636C;
        if (*(void *)0x80156D78 == 0) {
            *(void *)0x80156D78 = -2;
        }
        temp_v0_31 = *(void *)0x80156D78;
        temp_v1_13 = temp_v0_31 - 2;
        if (temp_v0_31 < 0) {
            *(void *)0x80156D78 = temp_v1_13;
            if (temp_v1_13 < -0x1E) {
                if (temp_v1_13 == -0x20) {
                    *(void *)0x80156DBC = temp_a1_4;
                    *(s32 *)0x80156ED4 = 0;
                    *(void *)0x80156ED0 = 0x100;
                    split_80056c04((s16) temp_a1_4, temp_a1_4, 0x80156D74);
                    *(s32 *)0x80156F00 = 0;
                }
                if ((split_80056cbc() << 0x10) != 0) {
                    *(void *)0x80156D78 = 0x1E;
                }
            }
        } else {
            temp_v0_32 = temp_v0_31 - 2;
            if (temp_v0_31 > 0) {
                *(void *)0x80156D78 = temp_v0_32;
                if (temp_v0_32 == 0) {
                    *(void *)0x80156D74 = -1;
                    (void *)0x80156D70->unk0 = 0;
                    if (temp_a0_8 < 0) {
                        *(void *)0x80156F00 = 0;
                    } else {
                        temp_v0_33 = temp_a0_8 * 0x2C;
                        temp_v1_14 = *(0x8008968C + temp_v0_33);
                        *(void *)0x80156F00 = (s32) temp_v1_14;
                        temp_v1_15 = temp_v1_14 + (temp_v0_33 + 0x8008968C)->unk2;
                        *(void *)0x80156F00 = temp_v1_15;
                        if ((u32) (temp_a0_8 - 0xC) < 4U) {
                            *(void *)0x80156F00 = (s32) (temp_v1_15 * 2);
                        }
                    }
                }
            }
        }
    }
    temp_v1_16 = saved_reg_gp->unk1824;
    if (temp_v1_16 >= -0x257) {
        saved_reg_gp->unk1824 = (s32) (temp_v1_16 - 1);
    }
    if ((var_s3 & *(u16 *)0x8009E8E0) && (saved_reg_gp->unk1824 < 0)) {
        *(void *)0x80156E84 = 0;
        *(void *)0x80156E88 = 0;
        saved_reg_gp->unk1824 = 0x32;
    }
    temp_v0_34 = var_s3 & *(u16 *)0x8009E8AC;
    if ((temp_v0_34 != 0) || (temp_v1_17 = *(void *)0x80156D80, ((temp_v1_17 < 2) == 0))) {
        temp_v1_18 = *(void *)0x80156D80;
        if (temp_v1_18 == 0) {
            *(void *)0x80156F04 = (s32) *(void *)0x80156DBC;
        }
        var_v0_10 = 8;
        if (temp_v0_34 == 0) {
            var_v0_10 = temp_v1_18 - 1;
        }
        *(void *)0x80156D80 = var_v0_10;
        var_v0_11 = var_s3 & 0x2000;
        if (var_s3 & 0x8000) {
            var_v0_11 = var_s3 & 0x2000;
            if (saved_reg_gp->unk1824 < 0) {
                temp_v1_19 = *(void *)0x80156F04;
                saved_reg_gp->unk1824 = 0xC;
                var_a0_2 = (temp_v1_19 * 0x2C) + 0x8008968C;
                var_v1_4 = temp_v1_19 - 1;
                do {
                    var_a0_2 -= 0x2C;
                    if (var_v1_4 < 0) {
                        var_a0_2 = (void *)0x80089A80;
                        var_v1_4 = 0x17;
                    }
                    if (var_v1_4 == 0x18) {
                        var_a0_2 = (void *)0x8008968C;
                        var_v1_4 = 0;
                    }
                    var_v1_4 -= 1;
                } while (var_a0_2->unk12 == 0);
                *(void *)0x80156F04 = (s32) (var_v1_4 + 1);
                var_v0_11 = var_s3 & 0x2000;
            }
        }
        var_s0 = 0;
        if ((var_v0_11 != 0) && (saved_reg_gp->unk1824 < 0)) {
            temp_v1_20 = *(void *)0x80156F04;
            saved_reg_gp->unk1824 = 0xC;
            var_a0_3 = (temp_v1_20 * 0x2C) + 0x8008968C;
            var_v1_5 = temp_v1_20 + 1;
            do {
                var_a0_3 += 0x2C;
                if (var_v1_5 < 0) {
                    var_a0_3 = (void *)0x80089A80;
                    var_v1_5 = 0x17;
                }
                if (var_v1_5 == 0x18) {
                    var_a0_3 = (void *)0x8008968C;
                    var_v1_5 = 0;
                }
                var_v1_5 += 1;
            } while (var_a0_3->unk12 == 0);
            *(void *)0x80156F04 = (s32) (var_v1_5 - 1);
            var_s0 = 0;
        }
    } else {
        if (temp_v1_17 != 0) {
            temp_v1_21 = *(s32 *)0x80156F04;
            if ((temp_v1_21 != *(void *)0x80156DBC) && (*(void *)0x80156D78 == 0)) {
                *(void *)0x80156D74 = temp_v1_21;
            }
            *(void *)0x80156D80 = 0;
        }
        if (*(void *)0x80156DB4 != 0) {
            var_s0 = (var_s3 * 4) & 0x4000;
            if (var_s3 & 0x4000) {
                var_s0 |= 0x1000;
            }
            if (var_s3 & 0x8000) {
                var_s0 |= 0x2000;
            }
            if (var_s3 & 0x2000) {
                var_s0 |= 0x8000;
            }
            if (var_s3 & 4) {
                var_s0 |= 8;
            }
            if (var_s3 & 8) {
                var_s0 |= 4;
            }
        } else {
            var_s0 = var_s3;
        }
    }
    temp_v1_22 = *(s32 *)0x80156E44;
    temp_a0_9 = temp_v1_22 >> 4;
    var_a0_4 = temp_a0_9 >> 1;
    if (temp_a0_9 >= 0x31) {
        var_a0_4 = 0x30 >> 1;
    }
    temp_v0_35 = (*(s32 *)0x80156E74 + var_a0_4) & 0x3FF;
    *(void *)0x80156E74 = temp_v0_35;
    temp_v1_23 = (void *)0x800EE2D0->unk34 + ((void *)0x800EE2D0->unk4E << 9);
    (void *)0x800EE2D0->unk34 = temp_v1_23;
    (void *)0x800EE2D0->unk40 = temp_v1_23;
    temp_v1_24 = (void *)0x800EE2D0->unk56;
    temp_a0_10 = (void *)0x800EE2D0->unk36;
    (void *)0x800EE2D0->unk18 = (u16) temp_a0_10;
    *(s32 *)0x80156E70 = (s32) ((((temp_v0_35 << 5) & 0x3FE0) + 0x80090000)->unk-6E4 * ((temp_v1_22 >> 4) + 0x80)) >> 0x14;
    temp_v0_36 = (void *)0x800EE2D0->unk5A;
    if ((temp_a0_10 - temp_v1_24) < temp_v0_36) {
        temp_v0_37 = temp_v0_36 + temp_v1_24;
        (void *)0x800EE2D0->unk18 = temp_v0_37;
        (void *)0x800EE2D0->unk34 = (s32) (temp_v0_37 << 0x10);
    }
    temp_v1_25 = (void *)0x800EE2D0->unk58;
    if ((s16) (void *)0x800EE2D0->unk18 >= temp_v1_25) {
        (void *)0x800EE2D0->unk18 = (u16) temp_v1_25;
        temp_v1_26 = *(s32 *)0x80156EA0;
        temp_a1_5 = (void *)0x800EE2D0->unk58 << 0x10;
        (void *)0x800EE2D0->unk34 = temp_a1_5;
        if ((temp_v1_26 < temp_a1_5) && (*(s32 *)0x80156EA8 >= 0x1A)) {
            split_80037c18(0x800EE2D0, (s32) (temp_a1_5 - temp_v1_26) >> 0x17);
        }
        *(void *)0x80156EA8 = 0;
        *(void *)0x80156EA0 = (s32) (void *)0x800EE2D0->unk34;
        if ((void *)0x80156D70->unk16C >= ((void *)0x800EE2D0->unk58 << 0x10)) {
            *(void *)0x80156E9C = (s32) (*(s32 *)0x80156E9C + 1);
        }
        (void *)0x80156D70->unk16C = (s32) (void *)0x800EE2D0->unk34;
    } else {
        *(void *)0x80156E9C = 0;
        *(void *)0x80156EA8 = (s32) (*(void *)0x80156EA8 + 1);
        if (var_s3 & *(u16 *)0x8009E948) {
            temp_v0_38 = (void *)0x800EE2D0->unk4E;
            var_v1_6 = temp_v0_38;
            if (temp_v0_38 < 0) {
                var_v0_12 = (s32) ((*(void *)0x8009E8CE * 4) + 0x80090000)->unk-6984 >> 1;
            } else {
                var_v0_12 = (s32) ((*(void *)0x8009E8CE * 4) + 0x80090000)->unk-6984 >> 2;
            }
        } else {
            var_v1_6 = (s16) ((*(void *)0x8009E8CE * 4) + 0x80090000)->unk-6984;
            var_v0_12 = (s32) (u16) (void *)0x800EE2D0->unk4E;
        }
        (void *)0x800EE2D0->unk4E = (s16) (var_v0_12 + var_v1_6);
        if ((void *)0x800EE2D0->unk4E >= 0x4001) {
            (void *)0x800EE2D0->unk4E = 0x4000;
        }
    }
    if (*(void *)0x80156EA8 >= 2) {
        *(s32 *)0x80156E98 = 1;
    } else {
        *(void *)0x80156E98 = 0;
    }
    if ((*(void *)0x80156E9C >= 0xD) && ((void *)0x800EE2D0->unk4E > 0)) {
        (void *)0x800EE2D0->unk4E = 0;
    }
    temp_v0_39 = (void *)0x800EE2D0->unk56;
    temp_a0_11 = (void *)0x800EE2D0->unk5A;
    if (((s16) (void *)0x800EE2D0->unk18 - temp_v0_39) < temp_a0_11) {
        temp_v0_40 = temp_a0_11 + temp_v0_39 + 1;
        (void *)0x800EE2D0->unk18 = temp_v0_40;
        temp_v0_41 = temp_v0_40 << 0x10;
        (void *)0x800EE2D0->unk34 = temp_v0_41;
        (void *)0x800EE2D0->unk40 = temp_v0_41;
    }
    temp_v0_42 = (void *)0x800EE2D0->unk58;
    if (temp_v0_42 < (s16) (void *)0x800EE2D0->unk18) {
        (void *)0x800EE2D0->unk18 = (u16) temp_v0_42;
        temp_v0_43 = (void *)0x800EE2D0->unk58 << 0x10;
        (void *)0x800EE2D0->unk34 = temp_v0_43;
        (void *)0x800EE2D0->unk40 = temp_v0_43;
    }
    if (*(void *)0x80156E98 != 0) {
        auto_leaf_80024f94(*(s32 *)0x80156EA4, temp_v0_39);
    } else {
        if (((void *)0x800EE2D0->unk4E == 0) && (var_s3 & *(void *)0x8009E948)) {
            (void *)0x800EE2D0->unk4E = -0x680;
        }
        auto_leaf_80024f94((s32) var_s0, temp_v0_39);
        *(void *)0x80156EA4 = (s32) (var_s0 & 0xFFFF5FFF);
    }
    temp_v1_27 = ((void *)0x800EE2D0->unk1E + ((s32) *(s32 *)0x80156E60 >> 4)) & 0xFFF;
    (void *)0x800EE2D0->unk1E = temp_v1_27;
    temp_a0_12 = *(void *)0x80156E5C;
    if (temp_a0_12 != 0) {
        temp_v1_28 = (s32) *(void *)0x80156E44 >> 4;
        temp_v0_44 = ((((0x400 - temp_v1_27) & 0xFFF) * 4) + 0x80090000)->unk-6E4;
        temp_a0_13 = temp_a0_12 >> 4;
        var_s4 = (((temp_v1_27 * 4) + 0x80090000)->unk-6E4 * temp_v1_28) + (temp_v0_44 * temp_a0_13);
        var_s3_2 = (temp_v0_44 * temp_v1_28) + (((((0 - temp_v1_27) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * temp_a0_13);
    } else {
        temp_v1_29 = (s32) *(void *)0x80156E44 >> 4;
        var_s4 = ((temp_v1_27 * 4) + 0x80090000)->unk-6E4 * temp_v1_29;
        var_s3_2 = ((((0x400 - temp_v1_27) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * temp_v1_29;
    }
    temp_a0_14 = *(s32 *)0x80156EE0;
    temp_s4 = var_s4 + (temp_a0_14 << 0xD);
    temp_s3 = var_s3_2 + (*(s32 *)0x80156EE4 << 0xD);
    if (temp_a0_14 < 0) {
        *(s32 *)0x80156EE0 = 0 - ((s32) ((0 - temp_a0_14) * 0xD48) >> 0xC);
    } else {
        *(s32 *)0x80156EE0 = (s32) (temp_a0_14 * 0xD48) >> 0xC;
    }
    temp_v1_30 = *(void *)0x80156EE4;
    if (temp_v1_30 < 0) {
        *(void *)0x80156EE4 = (s32) (0 - ((s32) ((0 - *(void *)0x80156EE0) * 0xD48) >> 0xC));
    } else {
        *(void *)0x80156EE4 = (s32) ((s32) (temp_v1_30 * 0xD48) >> 0xC);
    }
    temp_s1 = temp_s4 >> 0x10;
    temp_s0_2 = temp_s3 >> 0x10;
    temp_v0_45 = xbuild_8009d5b4(temp_s1, temp_s0_2);
    (void *)0x800EE2D0->unk52 = (u16) temp_v0_45;
    temp_v0_46 = auto_leaf_80044584(temp_v0_45, temp_s1, temp_s0_2);
    (void *)0x800EE2D0->unk2C = (s32) ((void *)0x800EE2D0->unk2C + temp_s4);
    (void *)0x800EE2D0->unk30 = (s32) ((void *)0x800EE2D0->unk30 + temp_s3);
    temp_a2_2 = (void *)0x800EE2D0->unk32;
    (void *)0x800EE2D0->unk50 = temp_v0_46;
    *(s32 *)0x80156E90 = 0;
    temp_s3_2 = (void *)0x800EE2D0->unk12;
    (void *)0x800EE2D0->unk14 = (s16) (void *)0x800EE2D0->unk2E;
    (void *)0x800EE2D0->unk16 = temp_a2_2;
    temp_s1_2 = recovered_func_8002225c(0x800EE2D0, 1, temp_a2_2);
    auto_func_80024078(0x800EE2D0);
    temp_s0_3 = (void *)0x800EE2D0->unk40;
    if (xbuild_8002104c(0x800EE2D0) != 0) {
        xbuild_8002065c(0x800EE2D0);
        (void *)0x800EE2D0->unk34 = temp_s0_3;
        (void *)0x800EE2D0->unk40 = temp_s0_3;
        (void *)0x800EE2D0->unk18 = (u16) (temp_s0_3 >> 0x10);
        *(void *)0x80156E44 = 0;
        if (xbuild_8002104c(0x800EE2D0) != 0) {
            auto_func_80020840(0x800EE2D0);
        }
    } else if ((u32) (temp_s1_2 + 2) < 2U) {
        *(void *)0x80156E44 = 0;
    }
    if ((void *)0x800EE2D0->unk12 != temp_s3_2) {
        ecd_relink_room(0x800EE2D0, temp_s3_2);
        *(void *)0x80156E90 = 1;
    }
    temp_v0_47 = (void *)0x800EE2D0->unk56;
    temp_a0_15 = (void *)0x800EE2D0->unk5A;
    if (temp_a0_15 >= ((s16) (void *)0x800EE2D0->unk18 - temp_v0_47)) {
        temp_v0_48 = temp_a0_15 + temp_v0_47 + 1;
        (void *)0x800EE2D0->unk18 = temp_v0_48;
        (void *)0x800EE2D0->unk34 = (s32) (temp_v0_48 << 0x10);
    }
    temp_v0_49 = (void *)0x800EE2D0->unk58;
    if (temp_v0_49 < (s16) (void *)0x800EE2D0->unk18) {
        (void *)0x800EE2D0->unk18 = (u16) temp_v0_49;
        (void *)0x800EE2D0->unk34 = (s32) ((void *)0x800EE2D0->unk58 << 0x10);
    }
    (void *)0x800EE2D0->unk38 = (s32) (void *)0x800EE2D0->unk2C;
    (void *)0x800EE2D0->unk3C = (s32) (void *)0x800EE2D0->unk30;
    (void *)0x800EE2D0->unk40 = (s32) (void *)0x800EE2D0->unk34;
    (void *)0x800EE2D0->unk14 = (s16) (void *)0x800EE2D0->unk2E;
    (void *)0x800EE2D0->unk16 = (s16) (void *)0x800EE2D0->unk32;
    *(void *)0x8009E8C6 = (u16) (((void *)0x800EE2D0->unk18 - *(void *)0x80156E70) + *(s32 *)0x80156E3C);
    *(u16 *)0x8009E826 = (void *)0x800EE2D0->unk1E;
    *(u16 *)0x8009E7B6 = (u16) (void *)0x800EE2D0->unk12;
    *(s32 *)0x8009E7B8 = *(void *)0x80156E7C;
    *(u16 *)0x8009E8C4 = (u16) (void *)0x800EE2D0->unk14;
    *(u16 *)0x8009E8CA = (u16) (void *)0x800EE2D0->unk16;
}
