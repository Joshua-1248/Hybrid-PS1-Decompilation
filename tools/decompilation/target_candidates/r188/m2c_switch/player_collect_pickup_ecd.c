/* Unverified M2C switch-aware draft. */
? auto_func_80068330(?, ?);                         /* extern */
? auto_func_80069e04(s16, ?, ?, s16 *);             /* extern */
? auto_leaf_80069f30(s16, ?, ?);                    /* extern */
s16 player_add_ammo(?, ?);                          /* extern */
? split_8003308c(?);                                /* extern */
? split_80034ee8(void *);                           /* extern */
s16 weapon_unlock_slot(?);                          /* extern */

s32 player_collect_pickup_ecd(void *arg0) {
    ? var_a1;
    ? var_a1_2;
    ? var_a1_3;
    ? var_a1_4;
    ? var_a1_5;
    ? var_a1_6;
    ? var_a1_7;
    ? var_a1_8;
    ? var_a1_9;
    ? var_a2;
    ? var_a2_2;
    s16 temp_v0;
    s16 temp_v0_10;
    s16 temp_v0_11;
    s16 temp_v0_12;
    s16 temp_v0_13;
    s16 temp_v0_14;
    s16 temp_v0_15;
    s16 temp_v0_16;
    s16 temp_v0_17;
    s16 temp_v0_18;
    s16 temp_v0_19;
    s16 temp_v0_20;
    s16 temp_v0_21;
    s16 temp_v0_22;
    s16 temp_v0_23;
    s16 temp_v0_24;
    s16 temp_v0_25;
    s16 temp_v0_26;
    s16 temp_v0_27;
    s16 temp_v0_28;
    s16 temp_v0_29;
    s16 temp_v0_2;
    s16 temp_v0_30;
    s16 temp_v0_4;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_8;
    s16 temp_v0_9;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_5;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s16 var_a0;
    s16 var_a0_2;
    s16 var_a0_3;
    s16 var_a0_4;
    s16 var_s0;
    s16 var_s0_10;
    s16 var_s0_11;
    s16 var_s0_12;
    s16 var_s0_13;
    s16 var_s0_14;
    s16 var_s0_15;
    s16 var_s0_16;
    s16 var_s0_2;
    s16 var_s0_3;
    s16 var_s0_4;
    s16 var_s0_5;
    s16 var_s0_6;
    s16 var_s0_7;
    s16 var_s0_8;
    s16 var_s0_9;
    s32 temp_a0;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_13;
    s32 var_v0_14;
    s32 var_v0_15;
    s32 var_v0_16;
    s32 var_v0_17;
    s32 var_v0_18;
    s32 var_v0_19;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    u16 temp_v0_3;

    temp_v0 = arg0->unk1A - 2;
    var_s2 = 1;
    switch (temp_v0) {
    case 0x0:
        *(s32 *)0x80156E50 = 0x42;
        auto_func_80069e04(*(s16 *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xE0);
        *(s16 *)0x800DBEE8 = 0;
        break;
    case 0x1:
        *(void *)0x80156E50 = 0x43;
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xE0);
        *(s16 *)0x800DBEEA = 0;
        break;
    case 0x2:
        *(void *)0x80156E50 = 0x44;
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xE0);
        *(s16 *)0x800DBEEC = 0;
        break;
    case 0x12:
        if ((player_add_ammo(1, 0xF) << 0x10) != 0) {
            *(void *)0x80156E50 = 0;
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
block_105:
            auto_func_80068330(4, 0xE0);
        } else {
block_227:
            var_s2 = 0;
        }
        break;
    case 0x13:
        if ((player_add_ammo(0, 0x14) << 0x10) != 0) {
            *(void *)0x80156E50 = 1;
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            goto block_105;
        }
        goto block_227;
    case 0x14:
        if ((player_add_ammo(2, 0xC) << 0x10) != 0) {
            *(void *)0x80156E50 = 2;
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            goto block_105;
        }
        goto block_227;
    case 0x15:
        if ((player_add_ammo(3, 0x3C) << 0x10) != 0) {
            *(void *)0x80156E50 = 3;
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            goto block_105;
        }
        goto block_227;
    case 0x16:
        auto_func_80068330(4, 0xFF);
        if (*(s16 *)0x800EE318 < (*(s32 *)0x80156DDC + 0x64)) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xD, 0);
            auto_func_80068330(4, 0xE0);
            temp_v0_2 = (u16) *(s16 *)0x800EE318 + 5;
            *(s16 *)0x800EE318 = temp_v0_2;
            temp_v1 = *(s32 *)0x80156DDC + 0x64;
            if (temp_v1 < temp_v0_2) {
                *(s16 *)0x800EE318 = temp_v1;
            }
        }
        *(s32 *)0x80156DB4 = 0;
        *(void *)0x80156E50 = 4;
        break;
    case 0x17:
        temp_v1_2 = *(s16 *)0x80089C1A;
        temp_v0_3 = *(u16 *)0x800DB646 + 1;
        *(void *)0x800DB646 = temp_v0_3;
        if (temp_v1_2 < (s16) temp_v0_3) {
            *(void *)0x800DB646 = (u16) temp_v1_2;
        }
        auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
        auto_func_80068330(4, 0xE0);
        *(void *)0x80156E50 = 5;
        break;
    case 0x18:
        *(void *)0x80156E50 = 6;
        *(s16 *)0x800DBED2 = 0;
        if (*(void *)0x8009E8CE == 1) {
            split_8003308c(0);
            var_a1 = 3;
        } else {
            var_a1 = 6;
        }
        auto_func_80069e04(*(void *)0x8009E8CE, var_a1, 0);
        auto_func_80068330(4, 0xFF);
        temp_v0_4 = *(void *)0x800EE318;
        temp_a0 = *(void *)0x80156DDC;
        temp_v0_5 = temp_v0_4 + 0x64;
        if (temp_v0_4 < temp_a0) {
            *(void *)0x800EE318 = temp_v0_5;
            if (temp_a0 < temp_v0_5) {
                *(void *)0x800EE318 = (s16) temp_a0;
            }
        }
        break;
    case 0x19:
        temp_v1_3 = *(void *)0x800EE318;
        if (temp_v1_3 < *(void *)0x80156DDC) {
            if (temp_v1_3 < 0x3C) {
                var_a1_2 = 0xD;
            } else {
                var_a1_2 = 3;
            }
            auto_func_80069e04(*(void *)0x8009E8CE, var_a1_2, 0);
            auto_func_80068330(4, 0xE0);
            temp_v1_4 = *(void *)0x80156DDC;
            temp_v0_6 = (u16) *(void *)0x800EE318 + 0xC;
            *(void *)0x800EE318 = temp_v0_6;
            if (temp_v1_4 < temp_v0_6) {
                *(void *)0x800EE318 = (s16) temp_v1_4;
            }
            *(void *)0x80156E50 = 7;
        } else {
            goto block_227;
        }
        break;
    case 0x1A:
        temp_v1_5 = *(void *)0x800EE318;
        if (temp_v1_5 < *(void *)0x80156DDC) {
            if (temp_v1_5 < 0x3C) {
                var_a1_3 = 0xD;
            } else {
                var_a1_3 = 3;
            }
            auto_func_80069e04(*(void *)0x8009E8CE, var_a1_3, 0);
            auto_func_80068330(4, 0xE0);
            temp_v1_6 = *(void *)0x80156DDC;
            temp_v0_7 = (u16) *(void *)0x800EE318 + 0x1E;
            *(void *)0x800EE318 = temp_v0_7;
            if (temp_v1_6 < temp_v0_7) {
                *(void *)0x800EE318 = (s16) temp_v1_6;
            }
            *(void *)0x80156E50 = 8;
        } else {
            goto block_227;
        }
        break;
    case 0x1B:
        if ((player_add_ammo(6, 1) << 0x10) != 0) {
            var_a0 = *(void *)0x8009E8CE;
            *(void *)0x80156E50 = 9;
            var_a1_4 = 0xC;
            if (var_a0 == 2) {
                var_a0 = 2;
                var_a1_4 = 0xE;
            }
            auto_func_80069e04(var_a0, var_a1_4, 0);
            goto block_105;
        }
        goto block_227;
    case 0x1C:
        if ((player_add_ammo(4, 0xF) << 0x10) != 0) {
            *(void *)0x80156E50 = 0xA;
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            goto block_105;
        }
        goto block_227;
    case 0x1D:
        if ((player_add_ammo(5, 1) << 0x10) != 0) {
            *(void *)0x80156E50 = 0xB;
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            goto block_105;
        }
        goto block_227;
    case 0x1E:
        auto_func_80069e04(*(void *)0x8009E8CE, 3, 0);
        auto_func_80068330(4, 0xFF);
        *(void *)0x80156E50 = 0xC;
        *(s32 *)0x8009E82C = 1;
        break;
    case 0x1F:
        var_a0_2 = *(void *)0x8009E8CE;
        *(s32 *)0x80156DA0 = 1;
        *(void *)0x80156E50 = 0xD;
        *(s32 *)0x80156DA8 = (s32) ((*(s16 *)0x8009E764 * 2) + 0x80090000)->unk-63BC;
        var_a1_5 = 0xC;
        if (var_a0_2 == 2) {
            var_a0_2 = 2;
            var_a1_5 = 0xE;
        }
        auto_func_80069e04(var_a0_2, var_a1_5, 0);
        goto block_105;
    case 0x20:
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xFF);
        *(s32 *)0x8009E864 = 2;
        *(s16 *)0x800DBED4 = 0;
        *(void *)0x80156E50 = 0xE;
        break;
    case 0x21:
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xFF);
        *(void *)0x80156E50 = 0xF;
        *(void *)0x80156E40 = (s32) (*(s32 *)0x80156E40 | 1);
        break;
    case 0x22:
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xFF);
        *(void *)0x80156E50 = 0x10;
        *(void *)0x80156E40 = (s32) (*(void *)0x80156E40 | 4);
        break;
    case 0x23:
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xFF);
        *(void *)0x80156E50 = 0x11;
        *(void *)0x80156E40 = (s32) (*(void *)0x80156E40 | 2);
        break;
    case 0x24:
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xFF);
        *(void *)0x80156E50 = 0x12;
        *(void *)0x80156E40 = (s32) (*(void *)0x80156E40 | 8);
        break;
    case 0x25:
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        auto_func_80068330(4, 0xFF);
        *(s16 *)0x800DBED6 = 0;
        *(void *)0x80156E50 = 0x13;
        break;
    case 0x26:
        temp_v0_8 = *(s16 *)0x800EE31A;
        temp_v0_9 = temp_v0_8 + 0x32;
        if (temp_v0_8 < 0xC8) {
            *(s16 *)0x800EE31A = temp_v0_9;
            if (temp_v0_9 >= 0xC9) {
                *(s16 *)0x800EE31A = 0xC8;
            }
            var_a0_3 = *(void *)0x8009E8CE;
            *(void *)0x80156E50 = 0x14;
            var_a1_6 = 0xC;
            if (var_a0_3 == 2) {
                var_a0_3 = 2;
                var_a1_6 = 0xE;
            }
            auto_func_80069e04(var_a0_3, var_a1_6, 0);
            goto block_105;
        }
        goto block_227;
    case 0x27:
        var_a1_7 = 0xD;
        if (*(void *)0x800EE318 < 0x28) {
            var_a0_4 = *(void *)0x8009E8CE;
        } else {
            var_a0_4 = *(void *)0x8009E8CE;
            var_a1_7 = 0xC;
            if (var_a0_4 == 2) {
                var_a0_4 = 2;
                var_a1_7 = 0xE;
            }
        }
        auto_func_80069e04(var_a0_4, var_a1_7, 0);
        auto_func_80068330(4, 0xE0);
        *(void *)0x800EE2D4 = (s32) (*(s32 *)0x800EE2D4 | 0x20000000);
        *(void *)0x80156E50 = 0x15;
        *(s32 *)0x80156DC0 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63C4;
        break;
    case 0x28:
        if (*(void *)0x800EE318 >= 0x10) {
            auto_func_80069e04(*(void *)0x8009E8CE, 2, 0);
        }
        auto_func_80068330(4, 0xE0);
        *(void *)0x80156E50 = 0x16;
        *(void *)0x800EE318 = (s16) ((u16) *(void *)0x800EE318 - 0xF);
        break;
    case 0x29:
        if (*(void *)0x800EE318 < (*(void *)0x80156DDC + 0x64)) {
            auto_func_80069e04(*(void *)0x8009E8CE, 2, 0);
            auto_func_80068330(4, 0xE0);
            temp_v0_10 = (u16) *(void *)0x800EE318 + 5;
            *(void *)0x800EE318 = temp_v0_10;
            temp_v1_7 = *(void *)0x80156DDC + 0x64;
            if (temp_v1_7 < temp_v0_10) {
                *(void *)0x800EE318 = temp_v1_7;
            }
            *(void *)0x80156DB4 = 1;
            *(void *)0x80156E50 = 0x17;
            *(s32 *)0x80156DB8 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63D4;
        } else {
            goto block_227;
        }
        break;
    case 0x2A:
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        *(s16 *)0x800DBED8 = 0;
        var_v0 = 0x18;
block_90:
        *(void *)0x80156E50 = var_v0;
        auto_func_80068330(4, 0xFF);
        break;
    case 0x2C:
        var_v0_2 = 0x1A;
block_104:
        *(void *)0x80156E50 = var_v0_2;
        goto block_105;
    case 0x2D:
        *(s32 *)0x80156D8C = 1;
        *(void *)0x80156E50 = 0x1B;
        *(s32 *)0x80156D90 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63CC;
        auto_func_80068330(4, 0xE0);
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        break;
    case 0x2E:
        *(s32 *)0x80156DAC = 1;
        *(void *)0x80156E50 = 0x1C;
        *(s32 *)0x80156DB0 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63DC;
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        goto block_105;
    case 0x2F:
        *(s32 *)0x80156D9C = 1;
        *(void *)0x80156E50 = 0x1D;
        *(s32 *)0x80156DA4 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63E4;
        auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
        goto block_105;
    case 0x30:
        var_v0_2 = 0x1E;
        goto block_104;
    case 0x31:
        *(s16 *)0x800DBEDA = 0;
        *(void *)0x80156E50 = 0x1F;
        auto_func_80069e04(*(void *)0x8009E8CE, 6, 0);
        goto block_105;
    case 0x32:
        *(s16 *)0x800DBEDC = 0;
        *(void *)0x80156E50 = 0x20;
        auto_func_80069e04(*(void *)0x8009E8CE, 6, 0);
        goto block_105;
    case 0x33:
        *(s16 *)0x800DBEDE = 0;
        *(void *)0x80156E50 = 0x21;
        auto_func_80069e04(*(void *)0x8009E8CE, 6, 0);
        goto block_105;
    case 0x34:
        *(s16 *)0x800DBEE0 = 0;
        *(void *)0x80156E50 = 0x22;
        auto_func_80069e04(*(void *)0x8009E8CE, 6, 0);
        goto block_105;
    case 0x35:
        *(s16 *)0x800DBEE2 = 0;
        *(void *)0x80156E50 = 0x23;
        auto_func_80069e04(*(void *)0x8009E8CE, 6, 0);
        goto block_105;
    case 0x36:
        *(s16 *)0x800DBEE4 = 0;
        *(void *)0x80156E50 = 0x24;
        auto_func_80069e04(*(void *)0x8009E8CE, 6, 0);
        goto block_105;
    case 0x37:
        var_v0 = 0x25;
        *(s16 *)0x800DBEE6 = 0;
        goto block_90;
    case 0x38:
        *(void *)0x80156E50 = 0x26;
        var_v0_3 = *(s32 *)0x80156DC4 | 1;
block_94:
        *(void *)0x80156DC4 = var_v0_3;
        auto_func_80069e04(*(void *)0x8009E8CE, 6, 0);
        auto_func_80068330(4, 0xFF);
        break;
    case 0x39:
        *(void *)0x80156E50 = 0x27;
        var_v0_3 = *(void *)0x80156DC4 | 2;
        goto block_94;
    case 0x3A:
        *(void *)0x80156E50 = 0x28;
        var_v0_3 = *(void *)0x80156DC4 | 4;
        goto block_94;
    case 0x3B:
        if (*(void *)0x80156D8C != 0) {
            *(void *)0x80156E50 = 0x29;
            *(void *)0x80156D90 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63CC;
            auto_func_80069e04(*(void *)0x8009E8CE, 0xE, 0);
            goto block_105;
        }
        goto block_227;
    case 0x3C:
        var_a1_8 = 0xD;
        if (*(void *)0x800EE318 < 0x3C) {
            var_a2 = 0;
        } else {
            var_a1_8 = 3;
            var_a2 = 1;
        }
        auto_func_80069e04(*(void *)0x8009E8CE, var_a1_8, var_a2);
        temp_v0_11 = (u16) *(void *)0x800EE318 + 0x64;
        *(void *)0x800EE318 = temp_v0_11;
        temp_v1_8 = *(void *)0x80156DDC + 0x64;
        if (temp_v1_8 < temp_v0_11) {
            *(void *)0x800EE318 = temp_v1_8;
        }
        temp_v0_12 = ((u16) *(void *)0x800EE31A + 0x96) - (*(void *)0x8009E764 * 0x32);
        *(void *)0x800EE31A = temp_v0_12;
        var_v0_2 = 0x2A;
        if (temp_v0_12 >= 0xC9) {
            *(void *)0x800EE31A = 0xC8;
            var_v0_2 = 0x2A;
        }
        goto block_104;
    case 0x3D:
        if (*(void *)0x8009E764 < 2) {
            temp_v0_13 = *(void *)0x800EE318;
            var_a1_9 = 0xD;
            if (temp_v0_13 < 0x32) {
                var_a2_2 = 0;
                *(void *)0x800EE318 = (s16) (temp_v0_13 + 0x32);
            } else {
                goto block_111;
            }
        } else {
            temp_v0_14 = *(void *)0x800EE318;
            var_a1_9 = 0xD;
            if (temp_v0_14 < 0x19) {
                var_a2_2 = 0;
                *(void *)0x800EE318 = (s16) (temp_v0_14 + 0x19);
            } else {
block_111:
                *(void *)0x800EE318 = (s16) (*(void *)0x800EE318 * 2);
                temp_v1_9 = *(void *)0x80156DDC + 0x64;
                if (temp_v1_9 < (s16) (*(void *)0x800EE318 * 2)) {
                    *(void *)0x800EE318 = temp_v1_9;
                }
                var_a1_9 = 3;
                var_a2_2 = 1;
            }
        }
        auto_func_80069e04(*(void *)0x8009E8CE, var_a1_9, var_a2_2, (s16 *)0x800EE318);
        auto_func_80068330(4, 0xE0);
        *(void *)0x80156E50 = 0x2B;
        break;
    case 0x3E:
        temp_v0_15 = weapon_unlock_slot(8);
        if (temp_v0_15 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0 = player_add_ammo(1, 0xF);
            goto block_119;
        }
        var_s0 = player_add_ammo(1, 0xF);
        var_v0_4 = temp_v0_15 | var_s0;
        if (var_s0 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_119:
            var_v0_4 = temp_v0_15 | var_s0;
        }
        if (var_v0_4 != 0) {
            *(void *)0x80156E50 = 0x2C;
        } else {
            goto block_227;
        }
        break;
    case 0x3F:
        temp_v0_16 = weapon_unlock_slot(9);
        if (temp_v0_16 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_2 = player_add_ammo(0, 0x14);
            goto block_126;
        }
        var_s0_2 = player_add_ammo(0, 0x14);
        var_v0_5 = temp_v0_16 | var_s0_2;
        if (var_s0_2 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_126:
            var_v0_5 = temp_v0_16 | var_s0_2;
        }
        if (var_v0_5 != 0) {
            *(void *)0x80156E50 = 0x2D;
        } else {
            goto block_227;
        }
        break;
    case 0x40:
        temp_v0_17 = weapon_unlock_slot(0xA);
        if (temp_v0_17 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_3 = player_add_ammo(0, 0x14);
            goto block_133;
        }
        var_s0_3 = player_add_ammo(0, 0x14);
        var_v0_6 = temp_v0_17 | var_s0_3;
        if (var_s0_3 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_133:
            var_v0_6 = temp_v0_17 | var_s0_3;
        }
        if (var_v0_6 != 0) {
            *(void *)0x80156E50 = 0x2E;
        } else {
            goto block_227;
        }
        break;
    case 0x41:
        temp_v0_18 = weapon_unlock_slot(0xB);
        if (temp_v0_18 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_4 = player_add_ammo(1, 0xF);
            goto block_140;
        }
        var_s0_4 = player_add_ammo(1, 0xF);
        var_v0_7 = temp_v0_18 | var_s0_4;
        if (var_s0_4 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_140:
            var_v0_7 = temp_v0_18 | var_s0_4;
        }
        if (var_v0_7 != 0) {
            *(void *)0x80156E50 = 0x2F;
        } else {
            goto block_227;
        }
        break;
    case 0x42:
        temp_v0_19 = weapon_unlock_slot(0x11);
        if (temp_v0_19 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_5 = player_add_ammo(3, 0x3C);
            goto block_147;
        }
        var_s0_5 = player_add_ammo(3, 0x3C);
        var_v0_8 = temp_v0_19 | var_s0_5;
        if (var_s0_5 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_147:
            var_v0_8 = temp_v0_19 | var_s0_5;
        }
        if (var_v0_8 != 0) {
            *(void *)0x80156E50 = 0x30;
        } else {
            goto block_227;
        }
        break;
    case 0x43:
        temp_v0_20 = weapon_unlock_slot(0x12);
        if (temp_v0_20 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_6 = player_add_ammo(3, 0x3C);
            goto block_154;
        }
        var_s0_6 = player_add_ammo(3, 0x3C);
        var_v0_9 = temp_v0_20 | var_s0_6;
        if (var_s0_6 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_154:
            var_v0_9 = temp_v0_20 | var_s0_6;
        }
        if (var_v0_9 != 0) {
            *(void *)0x80156E50 = 0x31;
        } else {
            goto block_227;
        }
        break;
    case 0x44:
        temp_v0_21 = weapon_unlock_slot(0x10);
        if (temp_v0_21 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_7 = player_add_ammo(3, 0x3C);
            goto block_161;
        }
        var_s0_7 = player_add_ammo(3, 0x3C);
        var_v0_10 = temp_v0_21 | var_s0_7;
        if (var_s0_7 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_161:
            var_v0_10 = temp_v0_21 | var_s0_7;
        }
        if (var_v0_10 != 0) {
            *(void *)0x80156E50 = 0x32;
        } else {
            goto block_227;
        }
        break;
    case 0x45:
        temp_v0_22 = weapon_unlock_slot(0x13);
        if (temp_v0_22 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_8 = player_add_ammo(3, 0x3C);
            goto block_168;
        }
        var_s0_8 = player_add_ammo(3, 0x3C);
        var_v0_11 = temp_v0_22 | var_s0_8;
        if (var_s0_8 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_168:
            var_v0_11 = temp_v0_22 | var_s0_8;
        }
        if (var_v0_11 != 0) {
            *(void *)0x80156E50 = 0x33;
        } else {
            goto block_227;
        }
        break;
    case 0x46:
        temp_v0_23 = weapon_unlock_slot(0x14);
        if (temp_v0_23 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_9 = player_add_ammo(3, 0x78);
            goto block_175;
        }
        var_s0_9 = player_add_ammo(3, 0x78);
        var_v0_12 = temp_v0_23 | var_s0_9;
        if (var_s0_9 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_175:
            var_v0_12 = temp_v0_23 | var_s0_9;
        }
        if (var_v0_12 != 0) {
            *(void *)0x80156E50 = 0x34;
        } else {
            goto block_227;
        }
        break;
    case 0x47:
        temp_v0_24 = weapon_unlock_slot(0xC);
        if (temp_v0_24 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_10 = player_add_ammo(2, 0xC);
            goto block_182;
        }
        var_s0_10 = player_add_ammo(2, 0xC);
        var_v0_13 = temp_v0_24 | var_s0_10;
        if (var_s0_10 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_182:
            var_v0_13 = temp_v0_24 | var_s0_10;
        }
        if (var_v0_13 != 0) {
            *(void *)0x80156E50 = 0x35;
        } else {
            goto block_227;
        }
        break;
    case 0x48:
        temp_v0_25 = weapon_unlock_slot(0xD);
        if (temp_v0_25 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_11 = player_add_ammo(2, 0xC);
            goto block_189;
        }
        var_s0_11 = player_add_ammo(2, 0xC);
        var_v0_14 = temp_v0_25 | var_s0_11;
        if (var_s0_11 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_189:
            var_v0_14 = temp_v0_25 | var_s0_11;
        }
        if (var_v0_14 != 0) {
            *(void *)0x80156E50 = 0x36;
        } else {
            goto block_227;
        }
        break;
    case 0x49:
        temp_v0_26 = weapon_unlock_slot(0xE);
        if (temp_v0_26 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_12 = player_add_ammo(2, 0xC);
            goto block_196;
        }
        var_s0_12 = player_add_ammo(2, 0xC);
        var_v0_15 = temp_v0_26 | var_s0_12;
        if (var_s0_12 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_196:
            var_v0_15 = temp_v0_26 | var_s0_12;
        }
        if (var_v0_15 != 0) {
            *(void *)0x80156E50 = 0x37;
        } else {
            goto block_227;
        }
        break;
    case 0x4A:
        temp_v0_27 = weapon_unlock_slot(0xF);
        if (temp_v0_27 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_13 = player_add_ammo(2, 0xC);
            goto block_203;
        }
        var_s0_13 = player_add_ammo(2, 0xC);
        var_v0_16 = temp_v0_27 | var_s0_13;
        if (var_s0_13 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_203:
            var_v0_16 = temp_v0_27 | var_s0_13;
        }
        if (var_v0_16 != 0) {
            *(void *)0x80156E50 = 0x38;
        } else {
            goto block_227;
        }
        break;
    case 0x4B:
        temp_v0_28 = weapon_unlock_slot(0x15);
        if (temp_v0_28 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_14 = player_add_ammo(4, 0xF);
            goto block_210;
        }
        var_s0_14 = player_add_ammo(4, 0xF);
        var_v0_17 = temp_v0_28 | var_s0_14;
        if (var_s0_14 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_210:
            var_v0_17 = temp_v0_28 | var_s0_14;
        }
        if (var_v0_17 != 0) {
            *(void *)0x80156E50 = 0x39;
        } else {
            goto block_227;
        }
        break;
    case 0x4C:
        temp_v0_29 = weapon_unlock_slot(0x16);
        if (temp_v0_29 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_15 = player_add_ammo(4, 0xF);
            goto block_217;
        }
        var_s0_15 = player_add_ammo(4, 0xF);
        var_v0_18 = temp_v0_29 | var_s0_15;
        if (var_s0_15 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_217:
            var_v0_18 = temp_v0_29 | var_s0_15;
        }
        if (var_v0_18 != 0) {
            *(void *)0x80156E50 = 0x3A;
        } else {
            goto block_227;
        }
        break;
    case 0x4D:
        temp_v0_30 = weapon_unlock_slot(0x17);
        if (temp_v0_30 != 0) {
            auto_func_80068330(4, 0xE0);
            auto_leaf_80069f30(*(void *)0x8009E8CE, 0xC, 0);
            var_s0_16 = player_add_ammo(5, 1);
            goto block_224;
        }
        var_s0_16 = player_add_ammo(5, 1);
        var_v0_19 = temp_v0_30 | var_s0_16;
        if (var_s0_16 != 0) {
            auto_func_80069e04(*(void *)0x8009E8CE, 0xB, 0);
            auto_func_80068330(4, 0xE0);
block_224:
            var_v0_19 = temp_v0_30 | var_s0_16;
        }
        if (var_v0_19 != 0) {
            *(void *)0x80156E50 = 0x3B;
        } else {
            goto block_227;
        }
        break;
    }
    if (var_s2 != 0) {
        *(void *)0x8009E8E8 = (s32) (*(s32 *)0x8009E8E8 + 1);
        split_80034ee8(arg0);
    }
    return var_s2;
}
