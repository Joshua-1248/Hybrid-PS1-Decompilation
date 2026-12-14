/* Unverified M2C draft; not matching C. */
s32 auto_func_8004cf20(s32, ?, ?);                  /* extern */
? auto_large_800285b4(?, s16);                      /* extern */
? iq_reset_slots();                                 /* extern */
? libapi_printf(?, s16, s16, s32);                  /* extern */
? split_8003a6c8(s32 *);                            /* extern */
? split_8003a6f4(s16, s16, s16);                    /* extern */
? split_8003b60c(s16 *, void *, ?);                 /* extern */
s32 stream_read_le32_0(s32 *);                      /* extern */
s16 stream_read_s16le(s32 *, s16);                  /* extern */
s16 stream_read_u16le(s32 *);                       /* extern */

s32 evt_module_pre_nop_pre_p37_000(s32 arg0) {
    ? sp10;
    s32 sp410;
    s16 sp418;
    s16 sp420;
    ? var_a0_2;
    s16 *var_a0;
    s16 *var_s0;
    s16 temp_a0_10;
    s16 temp_a0_3;
    s16 temp_a3;
    s16 temp_fp;
    s16 temp_s0;
    s16 temp_s2;
    s16 temp_s5;
    s16 temp_s5_2;
    s16 temp_s6;
    s16 temp_s7;
    s16 temp_t1;
    s16 temp_v0;
    s16 temp_v0_14;
    s16 temp_v0_15;
    s16 temp_v0_16;
    s16 temp_v0_17;
    s16 temp_v0_18;
    s16 temp_v0_21;
    s16 temp_v0_22;
    s16 temp_v0_23;
    s16 temp_v0_24;
    s16 temp_v0_25;
    s16 temp_v0_27;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v1_10;
    s16 temp_v1_12;
    s16 temp_v1_13;
    s16 temp_v1_14;
    s16 temp_v1_15;
    s16 temp_v1_4;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s16 var_a1_3;
    s16 var_a1_4;
    s16 var_s1;
    s16 var_s1_2;
    s16 var_s1_3;
    s16 var_s1_4;
    s16 var_s1_5;
    s16 var_s1_6;
    s16 var_s2;
    s16 var_s3;
    s16 var_s3_10;
    s16 var_s3_11;
    s16 var_s3_2;
    s16 var_s3_3;
    s16 var_s3_4;
    s16 var_s3_5;
    s16 var_s3_6;
    s16 var_s3_7;
    s16 var_s3_8;
    s16 var_s3_9;
    s16 var_v0_10;
    s16 var_v1_3;
    s16 var_v1_4;
    s32 *temp_a0_2;
    s32 temp_a0;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_t2;
    s32 temp_v0_10;
    s32 temp_v0_12;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_11;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_v0;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1_2;
    s8 temp_v0_19;
    s8 temp_v0_20;
    u32 temp_s2_2;
    u32 var_v1;
    u8 *temp_v0_26;
    u8 *var_v1_5;
    u8 temp_v1_7;
    void *temp_a0_7;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_t0;
    void *temp_v0_11;
    void *temp_v0_13;
    void *temp_v0_28;
    void *temp_v0_9;
    void *temp_v1_2;
    void *temp_v1_6;
    void *var_a1;
    void *var_v0_4;

    var_s3 = 0;
    var_v0 = 0 << 0x10;
    do {
        *(0x80151548 + (var_v0 >> 0xF)) = 0;
        temp_v0 = var_s3 + 1;
        var_s3 = temp_v0;
        var_v0 = var_s3 << 0x10;
    } while (temp_v0 < 8);
    var_s3_2 = 0;
    var_v0_2 = 0 << 0x10;
    do {
        *(0x800F8FC8 + (var_v0_2 >> 0xF)) = 0x3B;
        temp_v0_2 = var_s3_2 + 1;
        var_s3_2 = temp_v0_2;
        var_v0_2 = var_s3_2 << 0x10;
    } while (temp_v0_2 < 6);
    var_s3_3 = 0;
    var_v0_3 = 0 << 0x10;
    do {
        *(0x800DB648 + (var_v0_3 >> 0x10)) = 0;
        temp_v0_3 = var_s3_3 + 1;
        var_s3_3 = temp_v0_3;
        var_v0_3 = var_s3_3 << 0x10;
    } while (temp_v0_3 < 0x80);
    temp_v1 = *(s16 *)0x8009E824 * 0xC;
    temp_a0 = *(s16 *)0x8009E764 * 4;
    *(s16 *)0x80089474 = (s16) *(temp_a0 + (temp_v1 + 0x8008A4E4));
    *(s16 *)0x80089450 = (s16) *(temp_a0 + (temp_v1 + 0x8008A568));
    *(s16 *)0x8008939C = (s16) *(temp_a0 + (temp_v1 + 0x8008A5EC));
    temp_a0_2 = temp_a0 + (temp_v1 + 0x8008A460);
    *(s16 *)0x8009E7AA = 0;
    *(s16 *)0x8009E74C = 0;
    *(s16 *)0x8008966C = (s16) *temp_a0_2;
    split_8003a6c8(temp_a0_2);
    var_v1 = 0;
    var_a1 = (void *)0x800EE2D0;
    var_a0 = (s16 *)0x800A09C0;
    saved_reg_gp->unk1590 = 0;
    saved_reg_gp->unk1574 = 0xEA;
    do {
        *var_a0 = 0xE9 - var_v1;
        var_a1->unk4 = 0;
        var_a1 += 0x7C;
        var_v1 += 1;
        var_a0 += 2;
    } while (var_v1 < 0xEAU);
    var_v1_2 = 0x8C;
    var_v0_4 = (void *)0x800EBD20;
    do {
        var_v1_2 -= 4;
        var_v0_4->unk4 = 0;
        var_v0_4->unk28 = 0;
        var_v0_4->unk4C = 0;
        var_v0_4->unk70 = 0;
        var_v0_4 += 0x90;
    } while (var_v1_2 != 0);
    var_s3_4 = 0;
    split_8003b60c(var_a0, var_a1, 0xE9);
    iq_reset_slots();
    saved_reg_gp->unk1568 = 0;
    saved_reg_gp->unk156C = 0;
    saved_reg_gp->unk1570 = 0;
    saved_reg_gp->unk1768 = 0;
    do {
        temp_v0_4 = var_s3_4 << 0x10;
        temp_a0_3 = var_s3_4 + 1;
        var_s3_4 = temp_a0_3;
        temp_v1_2 = ((temp_v0_4 >> 0x10) * 0x68) + 0x801575A0;
        temp_v1_2->unk4E = -1;
        temp_v1_2->unk50 = 0;
        temp_v1_2->unk54 = 0;
        temp_v1_2->unk58 = 0;
        temp_v1_2->unk5C = 0;
        temp_v1_2->unk60 = 0;
    } while (temp_a0_3 < 0x400);
    *(s16 *)0x8009E790 = 0;
    saved_reg_gp->unk1578 = 0;
    *(s16 *)0x8009E86C = 0;
    *(s16 *)0x8009E7E4 = 0;
    temp_v0_5 = auto_func_8004cf20(arg0, -1, 0x801575A0);
    sp410 = temp_v0_5;
    if (temp_v0_5 != 0) {
        if (stream_read_s16le(&sp410) != 0x5001) {
            return -1;
        }
        temp_v0_6 = stream_read_s16le(&sp410);
        sp420 = temp_v0_6;
        *(s32 *)0x8009E984 = 0;
        *(s32 *)0x8009E768 = 0;
        *(s32 *)0x8009E8A0 = 0;
        *(s32 *)0x8009E8E8 = 0;
        *(s32 *)0x8009E818 = 0;
        *(s32 *)0x8009E884 = 0;
        *(s32 *)0x8009E898 = 0;
        var_s3_5 = 0;
        if ((temp_v0_6 << 0x10) > 0) {
            do {
                temp_fp = stream_read_s16le(&sp410);
                temp_s0 = stream_read_s16le(&sp410) + 1;
                temp_s6 = stream_read_s16le(&sp410);
                temp_s7 = stream_read_s16le(&sp410);
                temp_s5 = stream_read_s16le(&sp410);
                temp_s2 = stream_read_s16le(&sp410);
                temp_v0_7 = stream_read_s16le(&sp410);
                temp_v1_3 = temp_v0_7 & *(u16 *)0x8009E7D0;
                if (temp_v1_3 & 7) {
                    var_v1_3 = var_s3_5 + 1;
                    if (temp_v1_3 & 0x78) {
                        if (temp_s0 == 0x50) {
                            var_a1_2 = saved_reg_gp->unk1590;
                            if (var_a1_2 < 8) {
                                temp_v0_8 = var_a1_2 * 0xC;
                                temp_v0_9 = temp_v0_8 + 0x800A4884;
                                *(0x800A4884 + temp_v0_8) = temp_s6;
                                temp_v0_9->unk2 = temp_s5;
                                temp_v0_9->unk4 = temp_s2;
                                temp_v0_9->unk6 = 0;
                                temp_v0_9->unk8 = 1;
                                goto block_28;
                            }
                            var_a0_2 = 0x80011ED4;
                            goto block_49;
                        }
                        if (temp_s0 == 0x51) {
                            var_a1_2 = saved_reg_gp->unk1590;
                            if (var_a1_2 < 8) {
                                temp_v0_10 = var_a1_2 * 0xC;
                                temp_v0_11 = temp_v0_10 + 0x800A4884;
                                *(0x800A4884 + temp_v0_10) = temp_s6;
                                temp_v0_11->unk2 = temp_s5;
                                temp_v0_11->unk4 = temp_s2;
                                temp_v0_11->unk6 = 0;
                                temp_v0_11->unk8 = 0;
block_28:
                                saved_reg_gp->unk1590 = (s32) (var_a1_2 + 1);
                                var_v1_3 = var_s3_5 + 1;
                            } else {
                                var_a0_2 = 0x80011ED4;
                                goto block_49;
                            }
                        } else {
                            temp_a0_4 = (s32) (temp_v0_7 << 0x10) >> 0x17;
                            var_a2 = temp_a0_4;
                            if ((((temp_s0 * 0x24) + 0x80080000)->unk78F4 & 0x200) && (temp_s0 != 0x66)) {
                                var_v0_5 = temp_s0 << 0x10;
                                if (!((temp_a0_4 >> 7) & 0x100)) {
                                    *(void *)0x8009E984 = (s32) (*(void *)0x8009E984 + 1);
                                    goto block_34;
                                }
                            } else {
block_34:
                                var_v0_5 = temp_s0 << 0x10;
                            }
                            temp_a1 = var_v0_5 >> 0x10;
                            temp_v0_12 = temp_a1 * 0x24;
                            if (*(0x800878F4 + temp_v0_12) & 0x20) {
                                *(void *)0x8009E8A0 = (s32) (*(void *)0x8009E8A0 + 1);
                            }
                            if (!(*(0x800878F4 + temp_v0_12) & 0x1424000A)) {
                                var_a2 |= 0x200;
                            }
                            if ((temp_a1 == 6) || ((u32) ((temp_s0 - 0x54) & 0xFFFF) < 2U) || (temp_a1 == 0x56) || (temp_a1 == 0xB1)) {
                                var_a2 |= 0x200;
                            }
                            temp_a0_5 = saved_reg_gp->unk1578;
                            var_a1_3 = (s16) temp_a0_5;
                            if (var_a1_3 == 0x514) {
                                libapi_printf(0x80011E70, var_a1_3, (s16) var_a2, temp_a0_5);
                                var_a1_3 = -1;
                            } else {
                                saved_reg_gp->unk1578 = (s32) (temp_a0_5 + 1);
                                temp_a0_6 = var_a1_3 * 0xC;
                                temp_a0_7 = temp_a0_6 + 0x800A0B94;
                                temp_a0_7->unk1 = (s8) ((u32) temp_s2 >> 5);
                                temp_v0_13 = (temp_fp * 0x68) + 0x801575A0;
                                *(0x800A0B94 + temp_a0_6) = (s8) temp_s0;
                                temp_a0_7->unk2 = temp_s6;
                                temp_a0_7->unk6 = temp_s7;
                                temp_a0_7->unk4 = temp_s5;
                                temp_a0_7->unk8 = (s16) var_a2;
                                temp_a0_7->unkA = (u16) temp_v0_13->unk4E;
                                temp_v0_13->unk4E = (u16) temp_a0_5;
                            }
                            var_v1_3 = var_s3_5 + 1;
                            if (var_a1_3 & 0x8000) {
                                var_a0_2 = 0x80011EF4;
                                var_a1_2 = 0;
block_49:
                                auto_large_800285b4(var_a0_2, (s16) var_a1_2);
                                goto block_50;
                            }
                        }
                    }
                } else {
block_50:
                    var_v1_3 = var_s3_5 + 1;
                }
                var_s3_5 = var_v1_3;
            } while (var_v1_3 < (s16) (u16) sp420);
        }
        temp_v0_14 = stream_read_s16le(&sp410);
        sp418 = temp_v0_14;
        var_s3_6 = 0;
        if ((temp_v0_14 << 0x10) > 0) {
            do {
                temp_s0_2 = (var_s3_6 * 0x68) + 0x801575A0;
                temp_s0_2->unk4C = stream_read_s16le(&sp410);
                temp_v0_15 = stream_read_s16le(&sp410) | 0x400;
                temp_v1_5 = temp_v0_15 & 0xFF;
                temp_s0_2->unk46 = temp_v0_15;
                var_v0_6 = var_s3_6 << 0x10;
                if (((u32) (temp_v1_5 - 0x45) < 2U) || (var_v0_6 = var_s3_6 << 0x10, (((u32) (temp_v1_5 - 0x47) < 2U) != 0)) || (var_v0_6 = var_s3_6 << 0x10, (((u32) (temp_v1_5 - 0x49) < 2U) != 0))) {
                    temp_v1_6 = ((var_v0_6 >> 0x10) * 0x68) + 0x801575A0;
                    temp_v1_6->unk46 = (u16) (temp_v1_6->unk46 | 0x4000);
                }
                temp_v1_7 = ((var_s3_6 * 0x68) + 0x801575A0)->unk46;
                if ((temp_v1_7 == 0x38) || (temp_v1_7 == 0x3B)) {
                    *(void *)0x8009E818 = (s32) (*(void *)0x8009E818 + 1);
                }
                temp_s0_3 = (var_s3_6 * 0x68) + 0x801575A0;
                temp_s0_3->unk48 = stream_read_s16le(&sp410);
                temp_s0_3->unk4A = stream_read_s16le(&sp410);
                temp_v0_16 = stream_read_s16le(&sp410);
                var_s1 = 0;
                if (temp_v0_16 > 0) {
                    do {
                        temp_s0_4 = &sp10 + ((s32) (var_s1 << 0x10) >> 0xE);
                        temp_s0_4->unk0 = stream_read_s16le(&sp410);
                        temp_v1_8 = var_s1 + 1;
                        var_s1 = temp_v1_8;
                        temp_s0_4->unk2 = stream_read_s16le(&sp410);
                    } while (temp_v1_8 < temp_v0_16);
                }
                var_s2 = -1;
loop_65:
                var_a1_4 = -1;
                var_s1_2 = 0;
                if ((temp_v0_16 << 0x10) > 0) {
                    var_v0_7 = 0 << 0x10;
                    do {
                        temp_v1_9 = *(&sp10 + (var_v0_7 >> 0xE));
                        if (var_a1_4 < temp_v1_9) {
                            var_a1_4 = temp_v1_9;
                            var_s2 = var_s1_2;
                        }
                        temp_v0_17 = var_s1_2 + 1;
                        var_s1_2 = temp_v0_17;
                        var_v0_7 = var_s1_2 << 0x10;
                    } while (temp_v0_17 < temp_v0_16);
                }
                if (var_a1_4 != -1) {
                    temp_s0_5 = &sp10 + ((s32) (var_s2 << 0x10) >> 0xE);
                    split_8003a6f4(var_s3_6, temp_s0_5->unk2, var_a1_4);
                    temp_s0_5->unk0 = -1;
                    goto loop_65;
                }
                temp_v1_4 = var_s3_6 + 1;
                var_s3_6 = temp_v1_4;
            } while (temp_v1_4 < (s16) (u16) sp418);
        }
        temp_v0_18 = stream_read_s16le(&sp410);
        if (temp_v0_18 >= 0x169) {
            libapi_printf(0x80011F14, temp_v0_18);
            auto_large_800285b4(0x80011F30, temp_v0_18);
        }
        var_s3_7 = 0;
        if (temp_v0_18 > 0) {
            do {
                temp_s5_2 = stream_read_s16le(&sp410);
                temp_v1_11 = temp_s5_2 * 0x2C;
                temp_s0_6 = temp_v1_11 + 0x80171938;
                *(0x80171938 + temp_v1_11) = stream_read_s16le(&sp410);
                temp_s0_6->unk1 = (s8) (stream_read_s16le(&sp410, temp_s5_2) >> 5);
                temp_s0_6->unk2 = (s8) (stream_read_s16le(&sp410) >> 5);
                temp_s0_6->unkC = stream_read_s16le(&sp410);
                temp_s0_6->unkD = stream_read_s16le(&sp410);
                temp_s0_6->unk6 = stream_read_s16le(&sp410);
                temp_s0_6->unk8 = stream_read_s16le(&sp410);
                temp_s0_6->unkA = stream_read_s16le(&sp410);
                if (temp_s0_6->unk6 == -1) {
                    temp_s0_6->unk6 = 0;
                    *(0x80171938 + temp_v1_11) = (u8) (*(0x80171938 + temp_v1_11) | 0x20);
                }
                temp_v0_19 = stream_read_s16le(&sp410);
                temp_s0_6->unkE = temp_v0_19;
                if (temp_v0_19 >= 0) {
                    temp_s0_6->unkE = (s8) *(0x8008A404 + (temp_v0_19 * 2));
                }
                temp_v0_20 = stream_read_s16le(&sp410);
                temp_s0_6->unkF = temp_v0_20;
                if (temp_v0_20 >= 0) {
                    temp_s0_6->unkF = (s8) *(0x8008A404 + (temp_v0_20 * 2));
                }
                var_s1_3 = 0;
loop_84:
                temp_s0_7 = ((s32) (var_s1_3 << 0x10) >> 0xF) + temp_s0_6;
                temp_s0_7->unk10 = stream_read_s16le(&sp410);
                temp_v1_12 = var_s1_3 + 1;
                var_s1_3 = temp_v1_12;
                temp_s0_7->unk18 = stream_read_s16le(&sp410);
                if (temp_v1_12 < 4) {
                    goto loop_84;
                }
                temp_s0_8 = (temp_s5_2 * 0x2C) + 0x80171938;
                temp_s0_8->unk20 = (s32) (((s32) (stream_read_s16le(&sp410) << 0x10) >> 0xE) + 0x80090000)->unk-578C;
                temp_s0_8->unk24 = stream_read_s16le(&sp410);
                temp_s0_8->unk26 = stream_read_s16le(&sp410);
                temp_v1_10 = var_s3_7 + 1;
                var_s3_7 = temp_v1_10;
                temp_s0_8->unk28 = stream_read_le32_0(&sp410);
            } while (temp_v1_10 < temp_v0_18);
        }
        temp_v0_21 = stream_read_s16le(&sp410);
        *(s16 *)0x8009E95C = temp_v0_21;
        var_s0 = (s16 *)0x80151560;
        var_s3_8 = 0;
        if (temp_v0_21 & 0xFFFF) {
loop_88:
            temp_v0_22 = stream_read_u16le(&sp410);
            temp_s2_2 = (u32) (temp_v0_22 & 0x3C00) >> 0xA;
            if (temp_s2_2 != 0) {
                (((s32) (var_s3_8 << 0x10) >> 0xF) + 0x800E0000)->unk-4938 = (s16) ((s32) (var_s0 - 0x80151560) >> 1);
                var_s0->unk0 = temp_v0_22 & 0xC3FF;
                temp_s0_9 = var_s0 + 2;
                var_s0->unk2 = stream_read_s16le(&sp410);
                temp_s0_9->unk2 = stream_read_s16le(&sp410);
                var_s0 = temp_s0_9 + 2 + 2;
                var_s1_4 = 0;
                if (temp_s2_2 != 0) {
                    do {
                        *var_s0 = stream_read_u16le(&sp410);
                        temp_v0_23 = var_s1_4 + 1;
                        var_s1_4 = temp_v0_23;
                        var_s0 += 2;
                    } while (temp_v0_23 < (s32) temp_s2_2);
                }
                temp_v0_24 = var_s3_8 + 1;
                var_s3_8 = temp_v0_24;
                if (temp_v0_24 >= (s32) (u16) *(void *)0x8009E95C) {
                    goto block_92;
                }
                goto loop_88;
            }
            libapi_printf(0x80011F40, var_s3_8);
            goto block_16;
        }
block_92:
        var_s3_9 = 0;
        do {
            temp_a0_8 = (*(s32 *)0x8009D5A8 * 0xDB) % 32749;
            *(void *)0x8009D5A8 = temp_a0_8;
            temp_a1_2 = (*(s32 *)0x8009D5AC * 0xA0) % 32143;
            var_v1_4 = temp_a0_8 - temp_a1_2;
            *(void *)0x8009D5AC = temp_a1_2;
            if (var_v1_4 <= 0) {
                var_v1_4 += 0x7FEC;
            }
            var_s1_5 = 0;
            *(0x8009E920 + var_s3_9) = (s8) (var_v1_4 % 6);
            if (var_s3_9 > 0) {
                var_v1_5 = var_s3_9 + 0x8009E920;
loop_97:
                temp_v0_25 = var_s1_5 + 1;
                if (*var_v1_5 != *(0x8009E920 + var_s1_5)) {
                    var_s1_5 = temp_v0_25;
                    var_v1_5 = var_s3_9 + 0x8009E920;
                    if (temp_v0_25 < var_s3_9) {
                        goto loop_97;
                    }
                }
            }
            var_v0_8 = var_s3_9 << 0x10;
            if (var_s3_9 == var_s1_5) {
                var_s3_9 += 1;
                var_v0_8 = var_s3_9 << 0x10;
            }
        } while ((var_v0_8 >> 0x10) < 6);
        var_s3_10 = 0;
        do {
            temp_v0_26 = var_s3_10 + 0x8009E920;
            temp_v1_13 = var_s3_10 + 1;
            var_s3_10 = temp_v1_13;
            *temp_v0_26 += 5;
        } while (temp_v1_13 < 6);
        if (*(s32 *)0x800ED0E4 != 0) {
            var_s3_11 = 0;
            if (*(s32 *)0x8009E978 > 0) {
                do {
                    var_s1_6 = 0;
                    temp_t0 = (var_s3_11 * 0x68) + 0x801575A0;
                    temp_t0->unk40 = (s32) (temp_t0->unk40 | 0x200000);
                    var_v0_9 = 0 << 0x10;
loop_108:
                    temp_a0_9 = var_v0_9 >> 0x10;
                    var_v0_10 = var_s1_6 + 1;
                    if (temp_t0->unk40 & (0x10 << temp_a0_9)) {
                        temp_v1_14 = ((temp_a0_9 * 2) + temp_t0)->unk30;
                        var_a2_2 = 0;
                        if ((temp_v1_14 != -1) && (temp_t1 = temp_t0->unk22, temp_a3 = temp_t0->unk20, temp_t2 = temp_t1 - temp_a3, ((temp_t2 < -0x20) != 0)) && (temp_v0_28 = (temp_v1_14 * 0x68) + 0x801575A0, temp_a0_10 = temp_v0_28->unk22, temp_v1_15 = temp_v0_28->unk20, temp_a1_3 = temp_a0_10 - temp_v1_15, var_v0_11 = temp_a3 - temp_v1_15, ((temp_a1_3 < -0x20) != 0))) {
                            if (var_v0_11 < 0) {
                                var_v0_11 = 0 - var_v0_11;
                            }
                            var_v0_12 = temp_t1 - temp_a0_10;
                            if (var_v0_11 < 0x42) {
                                if (var_v0_12 < 0) {
                                    var_v0_12 = 0 - var_v0_12;
                                }
                                if ((var_v0_12 >= 0x22) && ((temp_t2 >= -0xC0) || (temp_a1_3 >= -0xC0))) {
                                    goto block_120;
                                }
                            } else {
                                goto block_120;
                            }
                        } else {
block_120:
                            var_a2_2 = 1;
                        }
                        var_v0_10 = var_s1_6 + 1;
                        if (var_a2_2 != 0) {
                            temp_t0->unk40 = (s32) (temp_t0->unk40 | (1 << (var_s1_6 + 0x17)));
                            var_v0_10 = var_s1_6 + 1;
                        }
                    }
                    var_s1_6 = var_v0_10;
                    var_v0_9 = var_s1_6 << 0x10;
                    if (var_v0_10 < 4) {
                        goto loop_108;
                    }
                    temp_v0_27 = var_s3_11 + 1;
                    var_s3_11 = temp_v0_27;
                } while (temp_v0_27 < *(void *)0x8009E978);
            }
        }
        return 0;
    }
block_16:
    return -1;
}
