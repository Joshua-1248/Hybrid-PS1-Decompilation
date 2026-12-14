/* Unverified M2C switch-aware draft. */
s32 auto_func_800445e8(s32, s32, s16);              /* extern */
? auto_func_8004d288(void *, ?);                    /* extern */
s32 auto_func_8004db94(void *);                     /* extern */
? auto_large_800285b4(?, ?);                        /* extern */
s32 auto_leaf_8006a008();                           /* extern */
? ecd_action_core(void *, s8);                      /* extern */
? ecd_ai_runtime(void *, ?);                        /* extern */
s32 entity_fx_runtime_pre_deactivate(s16, ?, ?, ?, s32, s32, s32); /* extern */
? fx_deactivate(s32);                               /* extern */
s32 game_rand16(void *);                            /* extern */
s16 iq_alloc_slot(void *);                          /* extern */
s32 split_80037388(s32);                            /* extern */
? split_80037530(void *);                           /* extern */
s32 split_80038e2c(void *, s32);                    /* extern */
s32 split_80038ee4(void *, s32);                    /* extern */
s32 split_800390c8(void *, s32);                    /* extern */
s32 split_800395f4(void *);                         /* extern */
s16 split_800398ac(void *, s32);                    /* extern */
s32 split_80039b38(void *, s32);                    /* extern */
s32 split_80039dac(void *, s16);                    /* extern */
? xbuild_8002104c(void *);                          /* extern */

void split_8004f838(void *arg0, s32 arg1, s32 arg2) {
    s16 temp_a2;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 temp_v0_13;
    s16 temp_v0_15;
    s16 temp_v0_16;
    s16 temp_v0_18;
    s16 temp_v0_22;
    s16 temp_v0_24;
    s16 temp_v0_7;
    s16 temp_v0_8;
    s16 temp_v1_3;
    s16 temp_v1_9;
    s32 temp_s0_3;
    s32 temp_v0_25;
    s32 temp_v0_26;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_s2;
    s8 temp_a0;
    s8 temp_v0;
    s8 var_a1;
    u16 temp_v0_10;
    u16 temp_v0_12;
    u16 temp_v0_14;
    u16 temp_v0_17;
    u16 temp_v0_20;
    u16 temp_v0_21;
    u16 temp_v0_27;
    u32 temp_v1_4;
    u8 temp_v0_11;
    u8 temp_v0_19;
    u8 temp_v0_23;
    u8 temp_v0_6;
    u8 temp_v0_9;
    u8 var_v0;
    u8 var_v0_2;
    u8 var_v0_3;
    u8 var_v0_4;
    u8 var_v0_5;
    u8 var_v0_6;
    void *temp_s0_4;
    void *var_s0;

    temp_v0 = arg0->unk60 + 3;
    switch (temp_v0) {                              /* switch 1 */
    case 4:                                         /* switch 1 */
    case 4:                                         /* switch 2 */
        temp_v1 = arg0->unk4;
        if (temp_v1 & 0x800) {
            arg0->unk4 = (s32) (temp_v1 & ~0x800);
            if ((u32) (auto_leaf_8006a008() & 0xFF) < 0x80U) {
                temp_s0 = (((auto_leaf_8006a008() & 7) * 2) + 0x80090000)->unk-493C;
                temp_v0_2 = entity_fx_runtime_pre_deactivate(temp_s0, 0, 0, 0, (s32) (0 - ((arg0 - 0x800EE2D0) * 0x42108421)) >> 2, -2, (s32) *(((auto_leaf_8006a008() & 7) * 2) + ((arg0->unk1A * 0x10) + 0x8008B044)));
                if ((temp_v0_2 != 0) && (split_80037388(temp_v0_2) != 0)) {
                    fx_deactivate(temp_v0_2);
                }
                arg0->unk64 = (s32) (arg0->unk64 + 1);
            }
        }
        if (!(game_rand16() & 0xFF)) {
            if (arg0->unk6A == 0) {
                temp_s0_2 = (((auto_leaf_8006a008() & 7) * 2) + 0x80090000)->unk-493C;
                temp_v0_3 = entity_fx_runtime_pre_deactivate(temp_s0_2, 0, 0, 0, (s32) (0 - ((arg0 - 0x800EE2D0) * 0x42108421)) >> 2, -2, (s32) *(((auto_leaf_8006a008() & 7) * 2) + ((arg0->unk1A * 0x10) + 0x8008B044)));
                if ((temp_v0_3 != 0) && (split_80037388(temp_v0_3) != 0)) {
                    fx_deactivate(temp_v0_3);
                }
                temp_v0_4 = arg0->unk64 + 1;
                arg0->unk64 = temp_v0_4;
                if (temp_v0_4 >= 0xD) {
                    var_a1 = 0;
block_231:
                    ecd_action_core(arg0, var_a1);
                }
            } else {
                if ((u32) (auto_leaf_8006a008() & 0xFF) < 0xDCU) {
                    split_80037530(arg0);
                }
                temp_v0_5 = arg0->unk64 - 1;
                arg0->unk64 = temp_v0_5;
                if (temp_v0_5 == 0) {
                    if (arg0->unk1A == 0x64) {
                        arg0->unk56 = (u16) *(u16 *)0x8008871E;
                        xbuild_8002104c(arg0);
                        if ((arg0->unk58 - arg0->unk5A) < (s16) arg0->unk56) {
                            ecd_action_core(arg0, 0);
                        }
                    }
                    arg0->unk64 = 0x800EE2D0;
                    ecd_action_core(arg0, -1);
                    arg0->unk48 = 1;
                    arg0->unk4A = 0;
                    arg0->unk4 = (s32) (arg0->unk4 & ~0x800);
                    return;
                }
            }
        } else {
        default:                                    /* switch 1 */
            return;
        }
        break;
    case 5:                                         /* switch 1 */
    case 5:                                         /* switch 2 */
        if (arg1 != 0) {
            var_a1 = -1;
            arg0->unk4 = (s32) (arg0->unk4 & ~0x2000);
            goto block_231;
        }
        break;
    case 2:                                         /* switch 1 */
    case 2:                                         /* switch 2 */
        auto_large_800285b4(0x80013630, 0);
        return;
    case 6:                                         /* switch 1 */
    case 6:                                         /* switch 2 */
        if (!(arg0->unk4 & 0x02000000)) {
            if (arg1 != 0) {
                goto block_30;
            }
        } else if (arg0->unk62 & 0x40) {
block_30:
            if (split_80038e2c(arg0, arg0->unk64) != 0) {
                var_a1 = 4;
            } else if ((game_rand16(arg0) & 0x3FF) < ((*(s16 *)0x8009E764 + 1) << 6)) {
                var_a1 = 4;
            } else {
                var_a1 = 3;
            }
            goto block_231;
        }
        break;
    case 7:                                         /* switch 1 */
    case 7:                                         /* switch 2 */
        if (arg1 != 0) {
            if (split_80038e2c(arg0, arg0->unk64) != 0) {
                var_a1 = 4;
            } else {
                var_a1 = 3;
            }
            goto block_231;
        }
        break;
    case 8:                                         /* switch 1 */
    case 8:                                         /* switch 2 */
        if (!(arg0->unk4 & 0x02000000)) {
            if (arg1 != 0) {
                goto block_43;
            }
        } else if (arg0->unk62 & 0x40) {
block_43:
            if (split_80038e2c(arg0, arg0->unk64) != 0) {
                var_a1 = 6;
            } else {
                var_a1 = 5;
            }
            goto block_231;
        }
        break;
    case 9:                                         /* switch 1 */
    case 9:                                         /* switch 2 */
        if (arg1 != 0) {
            var_a1 = 8;
            goto block_231;
        }
        break;
    case 10:                                        /* switch 1 */
    case 10:                                        /* switch 2 */
        if (arg2 != 0) {
            var_a1 = 5;
            arg0->unk4E = 0;
            arg0->unk62 = (u8) (arg0->unk62 & 0x7F);
            goto block_231;
        }
        if (arg1 != 0) {
            temp_v0_6 = arg0->unk76 - 1;
            arg0->unk76 = temp_v0_6;
            if ((temp_v0_6 << 0x18) <= 0) {
                var_s2 = 0x60;
                if (split_80038ee4(arg0, arg0->unk64) != 0) {
                    var_s2 = -0x40;
                }
                temp_s0_3 = game_rand16() & 0x3FF;
                temp_v1_2 = arg0->unk64;
                temp_a2 = temp_v1_2->unk14;
                if ((((arg0->unk1A * 2) + 0x80090000)->unk-4F5C + (auto_func_800445e8(temp_a2 - arg0->unk14, temp_v1_2->unk16 - arg0->unk16, temp_a2) >> 3) + var_s2) < temp_s0_3) {
                    var_a1 = 5;
                    arg0->unk4E = 0;
                    arg0->unk62 = (u8) (arg0->unk62 & 0x7F);
                    goto block_231;
                }
                if ((game_rand16(arg0) & 0x3FF) < 0x1F4) {
                    var_a1 = 8;
                    arg0->unk4E = 0;
                    arg0->unk62 = (u8) (arg0->unk62 & 0x7F);
                    goto block_231;
                }
                if (split_80039dac(arg0, arg0->unk1E) == 0) {
                    if (auto_func_8004db94(arg0) == 0) {
                        if (arg0->unk4 & 0x04000000) {
                            temp_v0_7 = arg0->unk6A;
                            temp_v1_3 = arg0->unk18;
                            if (temp_v0_7 != temp_v1_3) {
                                temp_v0_8 = (temp_v0_7 - temp_v1_3) * 0x10;
                                arg0->unk4E = temp_v0_8;
                                if (temp_v0_8 < -0x600) {
                                    arg0->unk4E = -0x600;
                                }
                                if (arg0->unk4E >= 0x601) {
                                    arg0->unk4E = 0x600;
                                }
                                var_v0 = arg0->unk62 | 0x80;
                                goto block_68;
                            }
                        } else {
                            var_v0 = arg0->unk62 & 0x7F;
block_68:
                            arg0->unk62 = var_v0;
                        }
                        goto block_221;
                    }
                } else {
                    var_a1 = 5;
                    arg0->unk4E = 0;
                    arg0->unk62 = (u8) (arg0->unk62 & 0x7F);
                    goto block_231;
                }
            } else {
block_221:
                auto_func_8004d288(arg0, -2);
                return;
            }
        }
        break;
    case 11:                                        /* switch 1 */
    case 11:                                        /* switch 2 */
        if (!(arg0->unk4 & 0x02000000)) {
            if (arg1 == 0) {
                return;
            }
            goto block_74;
        }
        if (arg0->unk62 & 0x40) {
block_74:
            var_a1 = 7;
            goto block_231;
        }
        break;
    case 13:                                        /* switch 1 */
    case 13:                                        /* switch 2 */
        if (!(arg0->unk4 & 0x02000000)) {
            if (arg1 == 0) {
                return;
            }
            goto block_79;
        }
        if (arg0->unk62 & 0x40) {
block_79:
            var_a1 = 0xB;
            goto block_231;
        }
        break;
    case 14:                                        /* switch 1 */
    case 14:                                        /* switch 2 */
        if (arg2 != 0) {
            var_a1 = 0xD;
            goto block_231;
        }
        if (arg1 != 0) {
            if ((arg0->unk5E >= 0) && (split_800395f4(arg0) != 0)) {
                var_a1 = 0x10;
                goto block_231;
            }
            temp_v0_9 = arg0->unk76 - 1;
            arg0->unk76 = temp_v0_9;
            if ((temp_v0_9 << 0x18) == 0) {
                var_a1 = 0xA;
                goto block_231;
            }
            goto block_221;
        }
        break;
    case 15:                                        /* switch 1 */
    case 15:                                        /* switch 2 */
        if ((auto_func_8004db94(arg0) == 0) && (arg0->unk72 >= 0x2D1)) {
            var_a1 = -1;
            goto block_231;
        }
        break;
    case 16:                                        /* switch 1 */
    case 16:                                        /* switch 2 */
        if (!(arg0->unk4 & 0x02000000)) {
            if (arg1 == 0) {
                return;
            }
            goto block_95;
        }
        if (arg0->unk62 & 0x40) {
block_95:
            var_a1 = 0xB;
            goto block_231;
        }
        break;
    case 17:                                        /* switch 1 */
    case 17:                                        /* switch 2 */
        if (!(arg0->unk4 & 0x02000000)) {
            if (arg1 == 0) {
                return;
            }
            goto block_100;
        }
        if (arg0->unk62 & 0x40) {
block_100:
            var_a1 = 0xF;
            goto block_231;
        }
        break;
    case 18:                                        /* switch 1 */
    case 18:                                        /* switch 2 */
        temp_v0_10 = arg0->unk44 - 1;
        arg0->unk44 = temp_v0_10;
        if ((temp_v0_10 << 0x10) <= 0) {
            if (split_80039dac(arg0, arg0->unk1E) == 0) {
                var_a1 = 0xB;
            } else {
                var_a1 = 0xA;
            }
            goto block_231;
        }
        break;
    case 19:                                        /* switch 1 */
    case 19:                                        /* switch 2 */
        if (arg2 != 0) {
            var_a1 = 0xC;
            goto block_231;
        }
        if (arg1 != 0) {
            temp_v0_11 = arg0->unk76 - 1;
            arg0->unk76 = temp_v0_11;
            if ((temp_v0_11 << 0x18) == 0) {
                var_a1 = 0x10;
                goto block_231;
            }
            goto block_221;
        }
        break;
    case 20:                                        /* switch 1 */
    case 20:                                        /* switch 2 */
        temp_v0_12 = arg0->unk44 - 1;
        arg0->unk44 = temp_v0_12;
        if ((temp_v0_12 << 0x10) <= 0) {
            temp_v0_13 = iq_alloc_slot();
            arg0->unk5E = temp_v0_13;
            if (temp_v0_13 & 0x8000) {
                var_a1 = 0x11;
            } else {
                var_a1 = 0xC;
            }
            goto block_231;
        }
        break;
    case 21:                                        /* switch 1 */
    case 22:                                        /* switch 1 */
    case 23:                                        /* switch 1 */
    case 24:                                        /* switch 1 */
    case 25:                                        /* switch 1 */
    case 21:                                        /* switch 2 */
    case 22:                                        /* switch 2 */
    case 23:                                        /* switch 2 */
    case 24:                                        /* switch 2 */
    case 25:                                        /* switch 2 */
        ecd_ai_runtime(arg0, 0);
        return;
    case 26:                                        /* switch 1 */
    case 26:                                        /* switch 2 */
        temp_v0_14 = arg0->unk44 - 1;
        arg0->unk44 = temp_v0_14;
        if ((temp_v0_14 << 0x10) <= 0) {
            temp_v0_15 = arg0->unk5E;
            if (temp_v0_15 < 0) {
                var_a1 = 0x1C;
                goto block_231;
            }
            temp_v1_4 = (u32) (((temp_v0_15 << 7) + 0x800F0000)->unk5443 & 0xE) >> 1;
            if (temp_v1_4 < 6U) {
                switch (((temp_v1_4 * 4) + 0x80010000)->unk37A8) { /* switch 2; unable to parse jump table */
                case 27:                            /* switch 1 */
                case 27:                            /* switch 2 */
                    if (arg0->unk61 & 8) {
                        if (split_800390c8(arg0, arg0->unk64) != 0) {
                            arg0->unk63 = 0xF8;
                            arg0->unk61 = (u8) (arg0->unk61 & 0xF7);
                            var_a1 = -1;
                            if (*(void *)0x8009E764 < 2) {
                                goto block_231;
                            }
                        }
                        goto block_130;
                    }
                    temp_v0_16 = split_800398ac(arg0, arg0->unk64);
                    arg0->unk52 = temp_v0_16;
                    arg0->unk1E = temp_v0_16;
block_130:
                    if (arg1 != 0) {
                        var_a1 = 0x18;
                        goto block_231;
                    }
                    break;
                case 28:                            /* switch 1 */
                case 28:                            /* switch 2 */
                    temp_v0_17 = arg0->unk44 - 1;
                    arg0->unk44 = temp_v0_17;
                    if ((temp_v0_17 << 0x10) <= 0) {
                        if (((split_80039b38(arg0, arg0->unk64) << 0x10) != 0) && ((game_rand16() & 0x3FF) < ((arg0->unk1A * 2) + 0x80090000)->unk-4F44)) {
                            var_a1 = 0x19;
                        } else if (arg0->unk5E < 0) {
                            var_a1 = 0x1C;
                        } else {
                            var_v0_2 = 1;
                            if (!(game_rand16(arg0) & 4)) {
                                var_v0_2 = 3;
                            }
                            arg0->unk61 = var_v0_2;
                            temp_s0_4 = (arg0->unk5E << 7) + 0x800F5440;
                            temp_v1_5 = arg0->unk61 & 3;
                            switch (temp_v1_5) {    /* switch 3; irregular */
                            case 0:                 /* switch 3 */
                                var_v0_3 = (temp_s0_4->unk3 & 0xF1) | 8;
block_152:
                                temp_s0_4->unk3 = var_v0_3;
                                break;
                            case 1:                 /* switch 3 */
                                var_v0_3 = temp_s0_4->unk3 & 0xF1;
                                goto block_152;
                            case 2:                 /* switch 3 */
                                if (arg0->unk70 >= 0) {
                                    var_v0_3 = (temp_s0_4->unk3 & 0xF1) | 2;
                                } else {
                                case 3:             /* switch 3 */
                                    var_v0_3 = (temp_s0_4->unk3 & 0xF1) | 4;
                                }
                                goto block_152;
                            }
                            var_a1 = 0x17;
                        }
                        goto block_231;
                    }
                    break;
                case 29:                            /* switch 1 */
                case 29:                            /* switch 2 */
                    temp_v0_18 = arg0->unk5E;
                    if (temp_v0_18 >= 0) {
                        var_s0 = (temp_v0_18 << 7) + 0x800F5440;
                        if (((u32) (var_s0->unk3 & 0xE) >> 1) == 1) {
                            arg0->unk70 = -1;
                            arg0->unk61 = (u8) (arg0->unk61 & 0xFD);
                        }
                    } else {
                        var_s0 = NULL;
                    }
                    if ((game_rand16() & 0x3FF) < 0x64) {
                        temp_v1_6 = game_rand16() & 0xFFF;
                        var_v0_4 = 5;
                        if (temp_v1_6 >= 0xA) {
                            if (temp_v1_6 < 0x320) {
                                arg0->unk61 = 0U;
                            } else {
                                var_v0_4 = 2;
                                if (temp_v1_6 >= 0x640) {
                                    var_v0_4 = 1;
                                    if (temp_v1_6 >= 0xC1C) {
                                        var_v0_4 = 3;
                                    }
                                }
                                goto block_165;
                            }
                        } else {
block_165:
                            arg0->unk61 = var_v0_4;
                        }
                        if (var_s0 != NULL) {
                            temp_v1_7 = arg0->unk61 & 3;
                            switch (temp_v1_7) {    /* switch 4; irregular */
                            case 0:                 /* switch 4 */
                                var_v0_5 = (var_s0->unk3 & 0xF1) | 8;
block_179:
                                var_s0->unk3 = var_v0_5;
                                break;
                            case 1:                 /* switch 4 */
                                var_v0_5 = var_s0->unk3 & 0xF1;
                                goto block_179;
                            case 2:                 /* switch 4 */
                                if (arg0->unk70 >= 0) {
                                    var_v0_5 = (var_s0->unk3 & 0xF1) | 2;
                                } else {
                                case 3:             /* switch 4 */
                                    var_v0_5 = (var_s0->unk3 & 0xF1) | 4;
                                }
                                goto block_179;
                            }
                        }
                    }
                    temp_a0 = (s8) arg0->unk61;
                    if (temp_a0 == 2) {
                        temp_v0_19 = temp_a0 | 1;
                        if (arg0->unk70 < 0) {
                            arg0->unk61 = temp_v0_19;
                            if (var_s0 != NULL) {
                                temp_v1_8 = temp_v0_19 & 3;
                                switch (temp_v1_8) { /* switch 5; irregular */
                                default:            /* switch 5 */
                                    if (temp_v1_8 != temp_a0) {
                                        if (temp_v1_8 != 3) {

                                        } else {
                                            goto block_194;
                                        }
                                    } else {
                                        if (arg0->unk70 >= 0) {
                                            var_v0_6 = (var_s0->unk3 & 0xF1) | 2;
                                        } else {
block_194:
                                            var_v0_6 = (var_s0->unk3 & 0xF1) | 4;
                                        }
block_195:
                                        var_s0->unk3 = var_v0_6;
                                    }
                                    break;
                                case 0:             /* switch 5 */
                                    var_v0_6 = (var_s0->unk3 & 0xF1) | 8;
                                    goto block_195;
                                case 1:             /* switch 5 */
                                    var_v0_6 = var_s0->unk3 & 0xF1;
                                    goto block_195;
                                }
                                goto block_196;
                            }
                            goto block_197;
                        }
                    }
block_196:
                    if (var_s0 == NULL) {
block_197:
                        var_a1 = 0x1C;
                        goto block_231;
                    }
                    if (((u32) (var_s0->unk3 & 0xE) >> 1) == 5) {
                        var_a1 = -1;
                        goto block_231;
                    }
                    temp_v0_20 = arg0->unk44 - 1;
                    arg0->unk44 = temp_v0_20;
                    if ((temp_v0_20 << 0x10) <= 0) {
                        if (((u32) (var_s0->unk3 & 0xE) >> 1) == 4) {
                            var_a1 = 0x19;
                        } else {
                            var_a1 = 0x16;
                        }
                        goto block_231;
                    }
                    break;
                case 30:                            /* switch 1 */
                case 30:                            /* switch 2 */
                    if (arg0->unk5E < 0) {
                        var_a1 = -1;
                        goto block_231;
                    }
                    arg0->unk63 = 0xF8;
                    if (auto_func_8004db94(arg0) == 0) {
                        var_a1 = 0x15;
                        goto block_231;
                    }
                    break;
                case 31:                            /* switch 1 */
                case 31:                            /* switch 2 */
                    temp_v0_21 = arg0->unk44 - 1;
                    arg0->unk44 = temp_v0_21;
                    if ((temp_v0_21 << 0x10) <= 0) {
                        if ((arg0->unk5E < 0) && (temp_v0_22 = iq_alloc_slot(arg0), arg0->unk5E = temp_v0_22, (temp_v0_22 & 0x8000))) {
                            var_a1 = 0x1C;
                        } else {
                            var_a1 = -1;
                        }
                        goto block_231;
                    }
                    break;
                case 32:                            /* switch 1 */
                case 32:                            /* switch 2 */
                    if (arg1 != 0) {
                        var_a1 = 0x1E;
                        goto block_231;
                    }
                    break;
                case 33:                            /* switch 1 */
                case 33:                            /* switch 2 */
                    if (arg2 != 0) {
                        var_a1 = 0x1F;
                        goto block_231;
                    }
                    if (arg1 != 0) {
                        temp_v0_23 = arg0->unk76 - 1;
                        arg0->unk76 = temp_v0_23;
                        if ((temp_v0_23 << 0x18) == 0) {
                            var_a1 = -1;
                            goto block_231;
                        }
                        goto block_221;
                    }
                    break;
                case 34:                            /* switch 1 */
                case 34:                            /* switch 2 */
                    if (arg1 != 0) {
                        var_a1 = 0x1D;
                        goto block_231;
                    }
                    break;
                case 35:                            /* switch 1 */
                case 36:                            /* switch 1 */
                case 35:                            /* switch 2 */
                case 36:                            /* switch 2 */
                    if (arg0->unk4E < 0) {
                        temp_v0_24 = arg0->unk6A;
                        if (temp_v0_24 >= arg0->unk18) {
                            var_a1 = (s8) arg0->unk76;
                            arg0->unk18 = temp_v0_24;
                            temp_v0_25 = arg0->unk6A << 0x10;
                            arg0->unk34 = temp_v0_25;
                            arg0->unk40 = temp_v0_25;
                            goto block_231;
                        }
                        goto block_229;
                    }
                    temp_v1_9 = arg0->unk6A;
                    if (arg0->unk18 >= temp_v1_9) {
                        var_a1 = (s8) arg0->unk76;
                        arg0->unk18 = temp_v1_9;
                        temp_v0_26 = arg0->unk6A << 0x10;
                        arg0->unk34 = temp_v0_26;
                        arg0->unk40 = temp_v0_26;
                        goto block_231;
                    }
block_229:
                    temp_v0_27 = arg0->unk44 - 1;
                    arg0->unk44 = temp_v0_27;
                    if (temp_v0_27 & 0x8000) {
                        var_a1 = (s8) arg0->unk76;
                        goto block_231;
                    }
                    break;
                }
            }
        }
        break;
    }
}
