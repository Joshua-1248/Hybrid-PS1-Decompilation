/* Unverified M2C draft; not matching C. */
void auto_leaf_80024f94(s32 arg0) {
    s16 temp_v0;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_19;
    s32 temp_v1_20;
    s32 temp_v1_21;
    s32 temp_v1_22;
    s32 temp_v1_23;
    s32 temp_v1_24;
    s32 temp_v1_25;
    s32 temp_v1_26;
    s32 temp_v1_27;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_v0;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    temp_v0 = *(s16 *)0x8009E8F0;
    if (temp_v0 != 0) {
        if (arg0 & temp_v0) {
            if (arg0 & 0x1000) {
                temp_v1 = (void *)0x80156E44->unk0;
                if (temp_v1 < 0) {
                    temp_v0_2 = temp_v1 + 0x30;
                    (void *)0x80156E44->unk0 = temp_v0_2;
                    if (temp_v0_2 > 0) {
                        (void *)0x80156E44->unk0 = 0;
                    }
                    goto block_24;
                }
                if (temp_v1 < 0x10) {
                    (void *)0x80156E44->unk0 = 0x10;
                    goto block_24;
                }
                var_v0 = arg0 & 0xA000;
                if (temp_v1 < *(s32 *)0x80156E04) {
                    (void *)0x80156E44->unk0 = (s32) (temp_v1 + *(s32 *)0x80156E08);
                    goto block_24;
                }
            } else if (arg0 & 0x4000) {
                temp_v1_2 = (void *)0x80156E44->unk0;
                temp_v0_3 = temp_v1_2 - 0x30;
                if (temp_v1_2 > 0) {
                    (void *)0x80156E44->unk0 = temp_v0_3;
                    if (temp_v0_3 < 0) {
                        (void *)0x80156E44->unk0 = 0;
                    }
                    goto block_24;
                }
                if (temp_v1_2 >= 9) {
                    (void *)0x80156E44->unk0 = 8;
                    goto block_24;
                }
                var_v0 = arg0 & 0xA000;
                if (*(s32 *)0x80156E0C < temp_v1_2) {
                    (void *)0x80156E44->unk0 = (s32) (temp_v1_2 - *(void *)0x80156E08);
                    goto block_24;
                }
            } else {
                temp_v0_4 = (void *)0x80156E44->unk0;
                if (temp_v0_4 > 0) {
                    temp_v0_5 = temp_v0_4 - 0x10;
                    (void *)0x80156E44->unk0 = temp_v0_5;
                    if (temp_v0_5 < 0) {
                        (void *)0x80156E44->unk0 = 0;
                    }
                } else {
                    temp_v0_6 = temp_v0_4 + 0x10;
                    if (temp_v0_4 < 0) {
                        (void *)0x80156E44->unk0 = temp_v0_6;
                        if (temp_v0_6 > 0) {
                            (void *)0x80156E44->unk0 = 0;
                        }
                    }
                }
block_24:
                var_v0 = arg0 & 0xA000;
            }
            if (var_v0 != 0) {
                if (arg0 & 0x8000) {
                    temp_v1_3 = *(s32 *)0x80156E60;
                    if ((0 - *(s32 *)0x80156E10) < temp_v1_3) {
                        *(s32 *)0x80156E60 = temp_v1_3 - *(s32 *)0x80156E14;
                    }
                    goto block_33;
                }
                var_v1 = arg0 & 0xC;
                if (arg0 & 0x2000) {
                    temp_v1_4 = *(void *)0x80156E60;
                    if (temp_v1_4 < *(void *)0x80156E10) {
                        *(void *)0x80156E60 = (s32) (temp_v1_4 + *(void *)0x80156E14);
                    }
                    goto block_33;
                }
            } else {
                *(void *)0x80156E60 = 0;
block_33:
                var_v1 = arg0 & 0xC;
            }
            if (var_v1 == 0xC) {
                if (*(s32 *)0x80156E58 != 0) {
                    if (*(s32 *)0x80156E5C < 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_5 = *(void *)0x80156E5C;
                    if (temp_v1_5 < *(s32 *)0x80156E18) {
                        var_v0_2 = temp_v1_5 + *(s32 *)0x80156E1C;
                        goto block_155;
                    }
                } else {
                    if (*(void *)0x80156E5C > 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_6 = *(void *)0x80156E5C;
                    if ((0 - *(void *)0x80156E18) < temp_v1_6) {
                        var_v0_3 = temp_v1_6 - *(void *)0x80156E1C;
                        goto block_160;
                    }
                }
            } else {
                if (arg0 & 4) {
                    if (*(void *)0x80156E5C > 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_7 = *(void *)0x80156E5C;
                    if ((0 - *(void *)0x80156E18) < temp_v1_7) {
                        var_v0_4 = temp_v1_7 - *(void *)0x80156E1C;
                        goto block_166;
                    }
                    goto block_167;
                }
                if (arg0 & 8) {
                    if (*(void *)0x80156E5C < 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_8 = *(void *)0x80156E5C;
                    if (temp_v1_8 < *(void *)0x80156E18) {
                        var_v0_5 = temp_v1_8 + *(void *)0x80156E1C;
                        goto block_173;
                    }
                    goto block_174;
                }
                goto block_175;
            }
        } else {
            temp_v1_9 = (void *)0x80156E44->unk0;
            temp_t0 = *(s32 *)0x80156E20;
            if (temp_t0 < temp_v1_9) {
                (void *)0x80156E44->unk0 = (s32) (temp_v1_9 - 0x30);
            }
            temp_a3 = *(s32 *)0x80156E28;
            if ((void *)0x80156E44->unk0 < temp_a3) {
                (void *)0x80156E44->unk0 = (s32) ((void *)0x80156E44->unk0 + 0x30);
            }
            temp_v1_10 = *(void *)0x80156E60;
            temp_a2 = *(s32 *)0x80156E2C;
            var_v0_6 = 0 - temp_a2;
            if (temp_a2 < temp_v1_10) {
                *(void *)0x80156E60 = (s32) (temp_v1_10 - *(s32 *)0x80156E30);
                var_v0_6 = 0 - temp_a2;
            }
            if (*(void *)0x80156E60 < var_v0_6) {
                *(void *)0x80156E60 = (s32) (*(void *)0x80156E60 + *(void *)0x80156E30);
            }
            temp_v1_11 = *(void *)0x80156E5C;
            temp_a2_2 = *(s32 *)0x80156E34;
            var_v0_7 = 0 - temp_a2_2;
            if (temp_a2_2 < temp_v1_11) {
                *(void *)0x80156E5C = (s32) (temp_v1_11 - *(s32 *)0x80156E38);
                var_v0_7 = 0 - temp_a2_2;
            }
            var_v0_8 = arg0 & 0x1000;
            if (*(void *)0x80156E5C < var_v0_7) {
                *(void *)0x80156E5C = (s32) (*(void *)0x80156E5C + *(void *)0x80156E38);
                var_v0_8 = arg0 & 0x1000;
            }
            if (var_v0_8 != 0) {
                temp_v1_12 = (void *)0x80156E44->unk0;
                if (temp_v1_12 < 0) {
                    var_v0_9 = temp_v1_12 + 0x30;
                    goto block_85;
                }
                if (temp_v1_12 < 0x10) {
                    (void *)0x80156E44->unk0 = 0x10;
                    goto block_87;
                }
                var_v0_10 = arg0 & 0xA000;
                if (temp_v1_12 < temp_t0) {
                    (void *)0x80156E44->unk0 = (s32) (temp_v1_12 + *(s32 *)0x80156E24);
                    goto block_87;
                }
            } else if (arg0 & 0x4000) {
                temp_v1_13 = (void *)0x80156E44->unk0;
                temp_v0_7 = temp_v1_13 - 0x30;
                if (temp_v1_13 > 0) {
                    (void *)0x80156E44->unk0 = temp_v0_7;
                    if (temp_v0_7 < 0) {
                        (void *)0x80156E44->unk0 = 0;
                    }
                    goto block_87;
                }
                if (temp_v1_13 >= 9) {
                    (void *)0x80156E44->unk0 = 8;
                    goto block_87;
                }
                var_v0_10 = arg0 & 0xA000;
                if (temp_a3 < temp_v1_13) {
                    (void *)0x80156E44->unk0 = (s32) (temp_v1_13 - (void *)0x80156E44->unk-20);
                    goto block_87;
                }
            } else {
                temp_v0_8 = (void *)0x80156E44->unk0;
                if (temp_v0_8 > 0) {
                    temp_v0_9 = temp_v0_8 - 0x10;
                    (void *)0x80156E44->unk0 = temp_v0_9;
                    if (temp_v0_9 < 0) {
                        (void *)0x80156E44->unk0 = 0;
                    }
                } else {
                    var_v0_9 = temp_v0_8 + 0x10;
                    if (temp_v0_8 < 0) {
block_85:
                        (void *)0x80156E44->unk0 = var_v0_9;
                        if (var_v0_9 > 0) {
                            (void *)0x80156E44->unk0 = 0;
                        }
                    }
                }
block_87:
                var_v0_10 = arg0 & 0xA000;
            }
            if (var_v0_10 != 0) {
                if (arg0 & 0x8000) {
                    temp_v1_14 = *(void *)0x80156E60;
                    if ((0 - *(void *)0x80156E2C) < temp_v1_14) {
                        *(void *)0x80156E60 = (s32) (temp_v1_14 - *(void *)0x80156E30);
                    }
                    goto block_96;
                }
                var_v1_2 = arg0 & 0xC;
                if (arg0 & 0x2000) {
                    temp_v1_15 = *(void *)0x80156E60;
                    if (temp_v1_15 < *(void *)0x80156E2C) {
                        *(void *)0x80156E60 = (s32) (temp_v1_15 + *(void *)0x80156E30);
                    }
                    goto block_96;
                }
            } else {
                *(void *)0x80156E60 = 0;
block_96:
                var_v1_2 = arg0 & 0xC;
            }
            if (var_v1_2 == 0xC) {
                if (*(void *)0x80156E58 != 0) {
                    if (*(void *)0x80156E5C < 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_16 = *(void *)0x80156E5C;
                    if (temp_v1_16 < *(void *)0x80156E34) {
                        var_v0_2 = temp_v1_16 + *(void *)0x80156E38;
                        goto block_155;
                    }
                } else {
                    if (*(void *)0x80156E5C > 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_17 = *(void *)0x80156E5C;
                    if ((0 - *(void *)0x80156E34) < temp_v1_17) {
                        var_v0_3 = temp_v1_17 - *(void *)0x80156E38;
                        goto block_160;
                    }
                }
            } else {
                if (arg0 & 4) {
                    if (*(void *)0x80156E5C > 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_18 = *(void *)0x80156E5C;
                    if ((0 - *(void *)0x80156E34) < temp_v1_18) {
                        var_v0_4 = temp_v1_18 - *(void *)0x80156E38;
                        goto block_166;
                    }
                    goto block_167;
                }
                if (arg0 & 8) {
                    if (*(void *)0x80156E5C < 0) {
                        *(void *)0x80156E5C = 0;
                    }
                    temp_v1_19 = *(void *)0x80156E5C;
                    if (temp_v1_19 < *(void *)0x80156E34) {
                        var_v0_5 = temp_v1_19 + *(void *)0x80156E38;
                        goto block_173;
                    }
                    goto block_174;
                }
                goto block_175;
            }
        }
    } else {
        if (arg0 & 0x1000) {
            temp_v1_20 = (void *)0x80156E44->unk0;
            if (temp_v1_20 < 0) {
                temp_v0_10 = temp_v1_20 + 0x30;
                (void *)0x80156E44->unk0 = temp_v0_10;
                if (temp_v0_10 > 0) {
                    (void *)0x80156E44->unk0 = 0;
                }
                goto block_139;
            }
            if (temp_v1_20 < 0x10) {
                (void *)0x80156E44->unk0 = 0x10;
                goto block_139;
            }
            var_v0_11 = arg0 & 0xA000;
            if (temp_v1_20 < *(s32 *)0x80156DE8) {
                (void *)0x80156E44->unk0 = (s32) (temp_v1_20 + *(s32 *)0x80156DEC);
                goto block_139;
            }
        } else if (arg0 & 0x4000) {
            temp_v1_21 = (void *)0x80156E44->unk0;
            temp_v0_11 = temp_v1_21 - 0x30;
            if (temp_v1_21 > 0) {
                (void *)0x80156E44->unk0 = temp_v0_11;
                if (temp_v0_11 < 0) {
                    (void *)0x80156E44->unk0 = 0;
                }
                goto block_139;
            }
            if (temp_v1_21 >= 9) {
                (void *)0x80156E44->unk0 = 8;
                goto block_139;
            }
            var_v0_11 = arg0 & 0xA000;
            if (*(s32 *)0x80156DF0 < temp_v1_21) {
                (void *)0x80156E44->unk0 = (s32) (temp_v1_21 - *(void *)0x80156DEC);
                goto block_139;
            }
        } else {
            temp_v0_12 = (void *)0x80156E44->unk0;
            if (temp_v0_12 > 0) {
                temp_v0_13 = temp_v0_12 - 0x10;
                (void *)0x80156E44->unk0 = temp_v0_13;
                if (temp_v0_13 < 0) {
                    (void *)0x80156E44->unk0 = 0;
                }
            } else {
                temp_v0_14 = temp_v0_12 + 0x10;
                if (temp_v0_12 < 0) {
                    (void *)0x80156E44->unk0 = temp_v0_14;
                    if (temp_v0_14 > 0) {
                        (void *)0x80156E44->unk0 = 0;
                    }
                }
            }
block_139:
            var_v0_11 = arg0 & 0xA000;
        }
        if (var_v0_11 != 0) {
            if (arg0 & 0x8000) {
                temp_v1_22 = *(void *)0x80156E60;
                if ((0 - *(s32 *)0x80156DF4) < temp_v1_22) {
                    *(void *)0x80156E60 = (s32) (temp_v1_22 - *(s32 *)0x80156DF8);
                }
                goto block_148;
            }
            var_v1_3 = arg0 & 0xC;
            if (arg0 & 0x2000) {
                temp_v1_23 = *(void *)0x80156E60;
                if (temp_v1_23 < *(void *)0x80156DF4) {
                    *(void *)0x80156E60 = (s32) (temp_v1_23 + *(void *)0x80156DF8);
                }
                goto block_148;
            }
        } else {
            *(void *)0x80156E60 = 0;
block_148:
            var_v1_3 = arg0 & 0xC;
        }
        if (var_v1_3 == 0xC) {
            if (*(void *)0x80156E58 != 0) {
                if (*(void *)0x80156E5C < 0) {
                    *(void *)0x80156E5C = 0;
                }
                temp_v1_24 = *(void *)0x80156E5C;
                if (temp_v1_24 < *(s32 *)0x80156DFC) {
                    var_v0_2 = temp_v1_24 + *(s32 *)0x80156E00;
block_155:
                    *(void *)0x80156E5C = var_v0_2;
                }
            } else {
                if (*(void *)0x80156E5C > 0) {
                    *(void *)0x80156E5C = 0;
                }
                temp_v1_25 = *(void *)0x80156E5C;
                if ((0 - *(void *)0x80156DFC) < temp_v1_25) {
                    var_v0_3 = temp_v1_25 - *(void *)0x80156E00;
block_160:
                    *(void *)0x80156E5C = var_v0_3;
                }
            }
        } else {
            if (arg0 & 4) {
                if (*(void *)0x80156E5C > 0) {
                    *(void *)0x80156E5C = 0;
                }
                temp_v1_26 = *(void *)0x80156E5C;
                if ((0 - *(void *)0x80156DFC) < temp_v1_26) {
                    var_v0_4 = temp_v1_26 - *(void *)0x80156E00;
block_166:
                    *(void *)0x80156E5C = var_v0_4;
                }
block_167:
                *(void *)0x80156E58 = 1;
                return;
            }
            if (arg0 & 8) {
                if (*(void *)0x80156E5C < 0) {
                    *(void *)0x80156E5C = 0;
                }
                temp_v1_27 = *(void *)0x80156E5C;
                if (temp_v1_27 < *(void *)0x80156DFC) {
                    var_v0_5 = temp_v1_27 + *(void *)0x80156E00;
block_173:
                    *(void *)0x80156E5C = var_v0_5;
                }
block_174:
                *(void *)0x80156E58 = 0;
                return;
            }
block_175:
            *(void *)0x80156E5C = 0;
        }
    }
}
