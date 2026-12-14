/* Unverified M2C switch-aware draft. */
? auto_func_80061d4c(void *, s32);                  /* extern */
s32 auto_func_8009d734(void *, s32);                /* extern */
s32 auto_func_8009d7f4(void *, s32 *);              /* extern */
s32 auto_func_8009d874(void *);                     /* extern */
s32 auto_leaf_8006a008();                           /* extern */
void *ecd_alloc(?, s16, s16, s16, s32, s32, s32, s32); /* extern */
? ecd_relink_room(void *, s16);                     /* extern */
void *entity_fx_runtime_pre_deactivate(?, s16, s16, s16, s32, s32, s32); /* extern */
s32 game_rand16();                                  /* extern */
s32 split_800376d0(void *, ?, ?, s16);              /* extern */
? split_80037c18(?, ?);                             /* extern */
s32 split_80039a28(void *, ?);                      /* extern */
s32 split_80039c28(void *, ?);                      /* extern */
s32 split_80039f08(void *);                         /* extern */
? split_80039f70(void *);                           /* extern */
s32 split_8003a03c(?, s32);                         /* extern */
s32 split_8003a088(void *, ?);                      /* extern */
? split_8003a148(void *, ?, s32);                   /* extern */
? split_8003a620(void *);                           /* extern */
? split_8003dbb8(s16);                              /* extern */
? split_8003dd68(s16, s32, ?);                      /* extern */
? split_80050eec(void *, s16, s16);                 /* extern */
? split_8005117c(void *, s16, s16);                 /* extern */
? split_8005140c(void *, s16, s16);                 /* extern */
? xbuild_8002104c(void *);                          /* extern */
? xbuild_800697e4(?, void *);                       /* extern */

void ecd_update_by_type(void *arg0, s16 arg1, s16 arg2) {
    s32 sp20;
    ? var_a1;
    s16 temp_a0_2;
    s16 temp_a0_6;
    s16 temp_a1_3;
    s16 temp_a1_4;
    s16 temp_a3;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 temp_s0_3;
    s16 temp_s0_4;
    s16 temp_s0_5;
    s16 temp_s1;
    s16 temp_s1_2;
    s16 temp_s2;
    s16 temp_v0;
    s16 temp_v0_10;
    s16 temp_v0_11;
    s16 temp_v0_13;
    s16 temp_v0_14;
    s16 temp_v0_9;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 var_v0_3;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_a0_10;
    s32 temp_a1;
    s32 temp_lo;
    s32 temp_v0_12;
    s32 temp_v0_15;
    s32 temp_v0_17;
    s32 temp_v0_20;
    s32 temp_v0_4;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s8 *temp_a0;
    s8 *temp_a0_3;
    s8 *temp_a0_4;
    s8 *temp_a0_5;
    u16 temp_a1_2;
    u16 temp_v0_2;
    u32 temp_v0_6;
    void *temp_a0_7;
    void *temp_a0_8;
    void *temp_a0_9;
    void *temp_v0_16;
    void *temp_v0_18;
    void *temp_v0_19;
    void *temp_v0_3;
    void *temp_v0_5;
    void *var_s0;

    temp_v0 = arg0->unk1A - 6;
    switch (temp_v0) {                              /* switch 1 */
    case 0x56:                                      /* switch 1 */
    case 0x57:                                      /* switch 1 */
    case 0x56:                                      /* switch 2 */
    case 0x57:                                      /* switch 2 */
        split_8005117c(arg0, arg1, arg2);
        return;
    case 0x58:                                      /* switch 1 */
    case 0x59:                                      /* switch 1 */
    case 0x5A:                                      /* switch 1 */
    case 0x5B:                                      /* switch 1 */
    case 0x5C:                                      /* switch 1 */
    case 0x5D:                                      /* switch 1 */
    case 0x5E:                                      /* switch 1 */
    case 0x5F:                                      /* switch 1 */
    case 0x58:                                      /* switch 2 */
    case 0x59:                                      /* switch 2 */
    case 0x5A:                                      /* switch 2 */
    case 0x5B:                                      /* switch 2 */
    case 0x5C:                                      /* switch 2 */
    case 0x5D:                                      /* switch 2 */
    case 0x5E:                                      /* switch 2 */
    case 0x5F:                                      /* switch 2 */
        split_8003a620(arg0);
        split_80050eec(arg0, arg1, arg2);
        return;
    case 0x60:                                      /* switch 1 */
    case 0x60:                                      /* switch 2 */
        split_8005140c(arg0, arg1, arg2);
        return;
    case 0x61:                                      /* switch 1 */
    case 0x61:                                      /* switch 2 */
        arg0->unk64 = (s32) (arg0->unk64 - 1);
        temp_v0_2 = arg0->unk44 - 1;
        arg0->unk44 = temp_v0_2;
        if (arg0->unk48 <= 0) {
            temp_v0_3 = ecd_alloc(0xC8, arg0->unk14, arg0->unk16, arg0->unk18, (s32) arg0->unk12, 0, 0, -2);
            if (temp_v0_3 != NULL) {
                temp_v0_3->unk76 = (u8) (((s16) arg0->unk1A * 0x24) + 0x80080000)->unk7913;
                temp_v0_4 = ((u32) (auto_leaf_8006a008() & 0xFF) >> 4) + 8;
                temp_v0_3->unk64 = 0x32C8;
                temp_v0_3->unk44 = (s16) (((s32) (temp_v0_3->unk76 << 0x18) >> 0x17) + temp_v0_4);
            }
            arg0->unk4 = (s32) (arg0->unk4 & ~8 & ~0x40 & 0xFFFBFFFF & ~0x200);
            split_8003a148(arg0, 0x800873CC, 0xFFFBFFFF);
            xbuild_800697e4(2, arg0);
        } else if (((temp_v0_2 << 0x10) <= 0) && ((split_80039c28(arg0, 0x800EE2D0) << 0x10) != 0)) {
            if ((split_8003a03c(0x66) < ((*(s16 *)0x8009E764 * 4) + 0x1C)) && (split_80039f08(arg0) != 0) && (split_8003a088(arg0, 0x66) < ((*(void *)0x8009E764 * 2) + 6))) {
                split_80039f70(arg0);
                arg0->unk4 = (s32) (arg0->unk4 & ~0x800);
                arg0->unk44 = (u16) (0x258 - (*(void *)0x8009E764 * 0x78));
            } else {
                arg0->unk44 = 0U;
            }
        }
        temp_v1 = arg0->unk4;
        if ((temp_v1 & 0x800) && (arg0->unk64 <= 0)) {
            arg0->unk4 = (s32) (temp_v1 & ~0x800);
            temp_a1 = *(void *)0x8009E764 * 2;
            arg0->unk64 = (s32) ((6 - temp_a1) * 0x3C);
            if ((split_8003a03c(0x66, temp_a1) < 0x1C) && (split_80039f08(arg0) != 0)) {
                split_80039f70(arg0);
                return;
            }
        }
    default:                                        /* switch 1 */
        return;
    case 0x1:                                       /* switch 1 */
    case 0x1:                                       /* switch 2 */
        if (*(s16 *)0x800DBEE6 == 0) {
            var_v0 = arg0->unk1E + 8;
block_67:
            arg0->unk1E = (u16) (var_v0 & 0xFFF);
            return;
        }
        break;
    case 0x2:                                       /* switch 1 */
    case 0x2:                                       /* switch 2 */
        if (arg0->unk48 <= 0) {
            arg0->unk4 = 0x80000001;
            arg0->unk4C = 0x26;
            return;
        }
        break;
    case 0xD:                                       /* switch 1 */
    case 0x4B:                                      /* switch 1 */
    case 0x7A:                                      /* switch 1 */
    case 0xD:                                       /* switch 2 */
    case 0x4B:                                      /* switch 2 */
    case 0x7A:                                      /* switch 2 */
        if ((arg0->unk48 <= 0) && (arg0->unk60 != 0)) {
            if ((s16) arg0->unk1A == 0x13) {
                var_a1 = 0x80085A4C;
            } else {
                var_a1 = 0x80085AC0;
            }
            split_8003a148(arg0, var_a1);
            arg0->unk60 = 0;
            arg0->unk4 = (s32) ((arg0->unk4 | 4) & ~8);
            temp_v0_5 = ecd_alloc(0xC8, arg0->unk14, arg0->unk16, arg0->unk18, (s32) arg0->unk12, 0, 0, -2);
            if (temp_v0_5 != NULL) {
                temp_v0_5->unk76 = (u8) (((s16) arg0->unk1A * 0x24) + 0x80080000)->unk7913;
                temp_v0_6 = (u32) (auto_leaf_8006a008() & 0xFF) >> 4;
                temp_v0_5->unk64 = 0x2328;
                temp_v0_5->unk44 = (s16) (temp_v0_6 + ((s32) (temp_v0_5->unk76 << 0x18) >> 0x17));
                return;
            }
        } else if (arg0->unk18 < arg0->unk58) {
            temp_v0_7 = arg0->unk34 + 0xC0000;
            arg0->unk34 = temp_v0_7;
            arg0->unk40 = temp_v0_7;
            arg0->unk18 = (s16) arg0->unk36;
            return;
        }
        break;
    case 0x2C:                                      /* switch 1 */
    case 0x2C:                                      /* switch 2 */
        if (!(arg0->unk4 & 0x40000)) {
            var_v0_2 = arg1 << 0x10;
            if (arg0->unk48 < *(s16 *)0x800886CE) {
                split_8003a148(arg0, 0x800872F0);
                arg0->unk4 = (s32) (arg0->unk4 | 0x40000);
                var_v0_2 = arg1 << 0x10;
            }
            if ((var_v0_2 != 0) && (auto_func_8009d734(arg0, arg0->unk64) != 0)) {
                split_8003a148(arg0, 0x800872F0);
                arg0->unk4 = (s32) (arg0->unk4 | 0x40000);
            }
        }
        if (arg0->unk18 < arg0->unk58) {
            temp_v0_8 = arg0->unk34 + 0xC0000;
            arg0->unk34 = temp_v0_8;
            arg0->unk40 = temp_v0_8;
            arg0->unk18 = (s16) arg0->unk36;
        }
        if (arg0->unk48 < 0) {
            split_8003a148(arg0, 0x80087288);
            arg0->unk4 = (s32) (arg0->unk4 & ~8);
            return;
        }
        break;
    case 0x0:                                       /* switch 1 */
    case 0x0:                                       /* switch 2 */
        if (arg0->unk48 <= 0) {
            temp_a0 = arg0->unk78;
            arg0->unk4 = (s32) (arg0->unk4 & ~8);
            if (temp_a0 != NULL) {
                *temp_a0 = 0xCD;
            }
            arg0->unk1A = 0xCDU;
            var_v0_3 = 0xD4;
block_60:
            arg0->unk4C = var_v0_3;
            split_8003dbb8(arg0->unk12);
            xbuild_800697e4(0xC, arg0);
            if (arg0->unk61 & 1) {
                temp_a0_2 = arg0->unk12;
                temp_a1_2 = ((temp_a0_2 * 0x68) + 0x80150000)->unk75E6;
                if (!(temp_a1_2 & 0x1000)) {
                    split_8003dd68(temp_a0_2, temp_a1_2 & 0xFF, 0);
                    return;
                }
            }
        }
        break;
    case 0x4E:                                      /* switch 1 */
    case 0x4E:                                      /* switch 2 */
        if (arg0->unk48 <= 0) {
            temp_a0_3 = arg0->unk78;
            arg0->unk4 = (s32) (arg0->unk4 & ~8);
            if (temp_a0_3 != NULL) {
                *temp_a0_3 = 0xCE;
            }
            arg0->unk1A = 0xCEU;
            var_v0_3 = 0xBF;
            goto block_60;
        }
        break;
    case 0x4F:                                      /* switch 1 */
    case 0x4F:                                      /* switch 2 */
        if (arg0->unk48 <= 0) {
            temp_a0_4 = arg0->unk78;
            arg0->unk4 = (s32) (arg0->unk4 & ~8);
            if (temp_a0_4 != NULL) {
                *temp_a0_4 = 0xCF;
            }
            arg0->unk1A = 0xCFU;
            var_v0_3 = 0xC1;
            goto block_60;
        }
        break;
    case 0x50:                                      /* switch 1 */
    case 0x50:                                      /* switch 2 */
        if (arg0->unk48 <= 0) {
            temp_a0_5 = arg0->unk78;
            arg0->unk4 = (s32) (arg0->unk4 & ~8);
            if (temp_a0_5 != NULL) {
                *temp_a0_5 = 0xD0;
            }
            arg0->unk1A = 0xD0U;
            var_v0_3 = 0xC3;
            goto block_60;
        }
        break;
    case 0x55:                                      /* switch 1 */
    case 0x55:                                      /* switch 2 */
        if (!(*(s32 *)0x8009E980 & 0xF) && ((split_800376d0(arg0, 0x800EE2D0, 0x40) << 0x10) != 0)) {
            xbuild_800697e4(0x17, arg0);
            split_80037c18(0x800EE2D0, 0x10);
            return;
        }
        break;
    case 0x77:                                      /* switch 1 */
    case 0x77:                                      /* switch 2 */
        var_v0 = arg0->unk1E + 3;
        goto block_67;
    case 0xBE:                                      /* switch 1 */
    case 0xBE:                                      /* switch 2 */
        temp_v0_9 = (s16) arg0->unk44;
        if (temp_v0_9 > 0) {
            arg0->unk44 = (u16) (temp_v0_9 - 1);
        }
        if ((arg0->unk48 <= 0) || (((s16) arg0->unk44 <= 0) && ((split_80039a28(arg0, 0x12C) << 0x10) != 0))) {
            arg0->unk4 = (s32) (arg0->unk4 & ~8);
            split_8003a148(arg0, 0x80086258);
        }
        xbuild_8002104c(arg0);
        temp_v0_10 = arg0->unk18;
        if (temp_v0_10 < arg0->unk58) {
            arg0->unk18 = (s16) (temp_v0_10 + 8);
        }
        temp_a3 = arg0->unk1C;
        var_s0 = ((arg0->unk12 * 0x68) + 0x80150000)->unk7600;
        if (var_s0 != NULL) {
            do {
                if ((var_s0->unk4 & 0x10) && (var_s0 != arg0->unk24)) {
                    temp_v1_2 = temp_a3 + var_s0->unk1C;
                    var_v0_4 = arg0->unk14 - var_s0->unk14;
                    if (var_v0_4 < 0) {
                        var_v0_4 = 0 - var_v0_4;
                    }
                    if (temp_v1_2 >= var_v0_4) {
                        var_v0_5 = arg0->unk16 - var_s0->unk16;
                        if (var_v0_5 < 0) {
                            var_v0_5 = 0 - var_v0_5;
                        }
                        if ((temp_v1_2 >= var_v0_5) && (arg0 != var_s0) && (var_s0->unk1A != 0xC4) && (((temp_v1_3 = var_s0->unk18, temp_a0_6 = arg0->unk18, var_v0_6 = temp_v1_3 < temp_a0_6, ((temp_a0_6 < temp_v1_3) == 0)) && (var_v0_6 = temp_v1_3 < temp_a0_6, ((temp_v1_3 < (temp_a0_6 - arg0->unk56)) == 0))) || ((var_v0_6 == 0) && (temp_a0_6 >= (temp_v1_3 - var_s0->unk56))))) {
                            arg0->unk18 = (s16) ((u16) var_s0->unk18 - (u16) var_s0->unk56);
                        }
                    }
                }
                var_s0 = var_s0->unk20;
            } while (var_s0 != NULL);
        }
        temp_v0_11 = arg0->unk58;
        if (temp_v0_11 < arg0->unk18) {
            arg0->unk18 = temp_v0_11;
        }
        temp_v0_12 = arg0->unk18 << 0x10;
        arg0->unk34 = temp_v0_12;
        arg0->unk40 = temp_v0_12;
        if ((split_800376d0(arg0, 0x800EE2D0, 0x20, temp_a3) << 0x10) == 0) {
            arg0->unk4 = (s32) (arg0->unk4 | 0x10);
            return;
        }
        break;
    case 0xAD:                                      /* switch 1 */
    case 0xAE:                                      /* switch 1 */
    case 0xAD:                                      /* switch 2 */
    case 0xAE:                                      /* switch 2 */
        if ((s16) arg0->unk44 == 0) {
            arg0->unk4 = (s32) (arg0->unk4 | 0x80);
        }
        temp_a0_7 = (arg0->unk12 * 0x68) + 0x801575A0;
        temp_v1_4 = arg0->unk18;
        if ((temp_a0_7->unk20 < temp_v1_4) || (temp_v1_4 < temp_a0_7->unk22)) {
            arg0->unk4 = (s32) (arg0->unk4 | 0x80);
        }
block_141:
        arg0->unk44 = (u16) (arg0->unk44 - 1);
        return;
    case 0xAC:                                      /* switch 1 */
    case 0xB1:                                      /* switch 1 */
    case 0xB2:                                      /* switch 1 */
    case 0xB3:                                      /* switch 1 */
    case 0xB4:                                      /* switch 1 */
    case 0xB5:                                      /* switch 1 */
    case 0xB6:                                      /* switch 1 */
    case 0xB7:                                      /* switch 1 */
    case 0xBC:                                      /* switch 1 */
    case 0xBD:                                      /* switch 1 */
    case 0xCB:                                      /* switch 1 */
    case 0xAC:                                      /* switch 2 */
    case 0xB1:                                      /* switch 2 */
    case 0xB2:                                      /* switch 2 */
    case 0xB3:                                      /* switch 2 */
    case 0xB4:                                      /* switch 2 */
    case 0xB5:                                      /* switch 2 */
    case 0xB6:                                      /* switch 2 */
    case 0xB7:                                      /* switch 2 */
    case 0xBC:                                      /* switch 2 */
    case 0xBD:                                      /* switch 2 */
    case 0xCB:                                      /* switch 2 */
        temp_v0_13 = arg0->unk1A - 0xB2;
        if ((u32) temp_v0_13 < 0x20U) {
            switch (((temp_v0_13 * 4) + 0x80010000)->unk330) { /* switch 2; unable to parse jump table */
            case 0xC0:                              /* switch 1 */
            case 0xC0:                              /* switch 2 */
                arg0->unk4E = (s16) ((u16) arg0->unk4E + 0x4B);
                if ((s16) arg0->unk44 == 0) {
                    arg0->unk4 = (s32) (arg0->unk4 | 0x80);
                }
                temp_a0_8 = (arg0->unk12 * 0x68) + 0x801575A0;
                temp_a1_3 = temp_a0_8->unk20;
                temp_v1_5 = arg0->unk18;
                if (temp_a1_3 < temp_v1_5) {
                    if ((temp_v1_5 - temp_a1_3) >= 0x21) {
                        arg0->unk4 = (s32) (arg0->unk4 | 0x80);
                    }
                    var_v1 = arg0->unk4E;
                    if (var_v1 < 0) {
                        var_v1 = 0 - var_v1;
                    }
                    arg0->unk18 = (s16) (u16) temp_a0_8->unk20;
                    temp_v0_14 = 0 - ((s32) (var_v1 * 0xD0) >> 8);
                    arg0->unk4E = temp_v0_14;
                    if (temp_v0_14 >= -0x1C7) {
                        arg0->unk4E = 0;
                        arg0->unk4 = (s32) (arg0->unk4 | 0x80);
                    }
                }
                temp_v1_6 = temp_a0_8->unk22;
                if (arg0->unk18 < temp_v1_6) {
                    var_v1_2 = arg0->unk4E;
                    arg0->unk18 = temp_v1_6;
                    if (var_v1_2 < 0) {
                        var_v1_2 = 0 - var_v1_2;
                    }
                    temp_v0_15 = (s32) (var_v1_2 * 0xD0) >> 8;
                    arg0->unk4E = (s16) temp_v0_15;
                    if (temp_v0_15 & 0x8000) {
                        arg0->unk4E = 0;
                    }
                }
                goto block_141;
            case 0xC1:                              /* switch 1 */
            case 0xC1:                              /* switch 2 */
                arg0->unk4E = (s16) ((u16) arg0->unk4E + 0x4B);
                if ((s16) arg0->unk44 == 0) {
                    arg0->unk4 = (s32) (arg0->unk4 | 0x80);
                }
                temp_a0_9 = (arg0->unk12 * 0x68) + 0x801575A0;
                if (temp_a0_9->unk20 < arg0->unk18) {
                    arg0->unk4 = (s32) (arg0->unk4 | 0x80);
                }
                temp_v1_7 = temp_a0_9->unk22;
                if (arg0->unk18 < temp_v1_7) {
                    arg0->unk18 = temp_v1_7;
                    arg0->unk4E = 0x4B;
                }
                goto block_141;
            case 0xC2:                              /* switch 1 */
            case 0xC2:                              /* switch 2 */
                if ((s16) arg0->unk44 == 0) {
                    arg0->unk4 = (s32) (arg0->unk4 | 0x80);
                }
                if ((game_rand16() & 0x3FFF) < arg0->unk64) {
                    temp_s0 = (u16) arg0->unk18 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 2);
                    temp_v0_16 = ecd_alloc(0xC7, arg0->unk14, arg0->unk16, temp_s0, (s32) arg0->unk12, game_rand16() & 0xFFF, 0, -2);
                    if (temp_v0_16 != NULL) {
                        temp_v0_16->unk4E = (s16) ((s32) (((game_rand16() & 0x3FF) - 0xAFF) * arg0->unk76) >> 4);
                        temp_lo = ((game_rand16() & 0xF) << 7) * arg0->unk76;
                        temp_v0_16->unk44 = 0x4B0;
                        temp_v0_16->unk50 = (s16) ((temp_lo >> 4) + (arg0->unk6A + 1));
                    }
                }
                goto block_141;
            case 0xB9:                              /* switch 1 */
            case 0xB9:                              /* switch 2 */
                temp_v1_8 = (u16) arg0->unk18 - (game_rand16() & 3);
                arg0->unk18 = temp_v1_8;
                arg0->unk34 = (s32) (temp_v1_8 << 0x10);
                return;
            case 0xBA:                              /* switch 1 */
            case 0xBB:                              /* switch 1 */
            case 0xBA:                              /* switch 2 */
            case 0xBB:                              /* switch 2 */
                temp_v0_17 = arg0->unk34 + (arg0->unk4E << 9);
                arg0->unk34 = temp_v0_17;
                arg0->unk18 = (s16) (temp_v0_17 >> 0x10);
                return;
            case 0xC5:                              /* switch 1 */
            case 0xC5:                              /* switch 2 */
                temp_s0_2 = arg0->unk1C;
                if (temp_s0_2 != 0x1D2) {
                    arg0->unk1C = 0x1D2;
                    if ((auto_func_8009d874(arg0) << 0x10) != 0) {
                        arg0->unk1C = temp_s0_2;
                        return;
                    }
                }
                break;
            case 0xAB:                              /* switch 1 */
            case 0xAB:                              /* switch 2 */
                if (!(game_rand16() & 0x7F)) {
                    temp_s1 = (arg0->unk14 + (game_rand16() & 0x1FF)) - 0x100;
                    temp_s0_3 = (arg0->unk16 + (game_rand16() & 0x1FF)) - 0x100;
                    temp_v0_18 = entity_fx_runtime_pre_deactivate(0x39, temp_s1, temp_s0_3, arg0->unk18, -1, (s32) arg0->unk12, game_rand16() & 0x7FF);
                    if (temp_v0_18 != NULL) {
                        temp_v0_18->unk1C = (s16) ((auto_leaf_8006a008() & 0xF) + 7);
                    }
                }
                if (!(game_rand16() & 0x1F)) {
                    temp_s2 = (arg0->unk14 + (game_rand16() & 0x1FF)) - 0x100;
                    temp_s1_2 = (arg0->unk16 + (game_rand16() & 0x1FF)) - 0x100;
                    temp_s0_4 = (u16) arg0->unk18 + ((auto_leaf_8006a008() & 0xFF) - 0x400);
                    temp_v0_19 = entity_fx_runtime_pre_deactivate(0x3A, temp_s2, temp_s1_2, temp_s0_4, -1, (s32) arg0->unk12, game_rand16() & 0x7FF);
                    if (temp_v0_19 != NULL) {
                        temp_v0_19->unk1C = (s16) ((auto_leaf_8006a008() & 0xF) + 3);
                    }
                }
                break;
            }
        } else {
            arg0->unk38 = (s32) arg0->unk2C;
            arg0->unk40 = (s32) arg0->unk34;
            arg0->unk3C = (s32) arg0->unk30;
            arg0->unk2C = (s32) (arg0->unk2C + ((s32) (((arg0->unk52 * 4) + 0x80090000)->unk-6E4 * arg0->unk50) >> 7));
            temp_a1_4 = (s16) arg0->unk44;
            temp_a0_10 = arg0->unk34 + (arg0->unk4E << 9);
            arg0->unk34 = temp_a0_10;
            arg0->unk30 = (s32) (arg0->unk30 + ((s32) (((((0x400 - arg0->unk52) & 0xFFF) * 4) + 0x80090000)->unk-6E4 * arg0->unk50) >> 7));
            arg0->unk18 = (s16) (temp_a0_10 >> 0x10);
            arg0->unk14 = (s16) arg0->unk2E;
            arg0->unk16 = (s16) arg0->unk32;
            if (temp_a1_4 <= 0) {
                auto_func_80061d4c(arg0, 0);
                return;
            }
            temp_s0_5 = arg0->unk12;
            arg0->unk44 = (u16) (temp_a1_4 - 1);
            temp_v0_20 = auto_func_8009d7f4(arg0, &sp20);
            arg0->unk6A = (u16) (arg0->unk6A + 1);
            switch (temp_v0_20) {                   /* switch 3; irregular */
            case -1:                                /* switch 3 */
                ecd_relink_room(arg0, temp_s0_5);
                return;
            case 1:                                 /* switch 3 */
                auto_func_80061d4c(arg0, sp20);
                return;
            }
        }
        break;
    }
}
