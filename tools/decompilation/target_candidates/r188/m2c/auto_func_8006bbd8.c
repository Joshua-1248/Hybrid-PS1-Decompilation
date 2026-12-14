/* Unverified M2C draft; not matching C. */
? PadStop();                                        /* extern */
? ResetCallback();                                  /* extern */
? StopCallback();                                   /* extern */
? auto_func_8004cf20(?);                            /* extern */
? auto_func_8006cbf8(s32, s32, s32);                /* extern */
? auto_func_800741b0();                             /* extern */
? auto_func_80077bd0();                             /* extern */
? auto_leaf_80075f20();                             /* extern */
? func_80055960();                                  /* extern */
? libapi_96_init();                                 /* extern */
? libapi_96_remove();                               /* extern */
? libapi_loadexec(?, s32, ?);                       /* extern */
? libapi_printf(?, s32);                            /* extern */
s32 libapi_strncmp(u8 *, ?, ?);                     /* extern */
s32 libapi_strtoul(u8 *, ?, ?, u8 *);               /* extern */

void auto_func_8006bbd8(void) {
    u8 sp10;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 var_v0_8;
    s32 var_v1;
    s8 *temp_v0;
    u8 *var_a0;
    u8 *var_a0_2;
    u8 *var_a0_3;
    u8 *var_a0_4;
    u8 *var_a3;
    u8 *var_a3_2;
    u8 *var_a3_3;
    u8 *var_a3_4;
    u8 *var_s0;
    u8 temp_v0_10;
    u8 temp_v0_11;
    u8 temp_v0_6;
    u8 var_v0;
    u8 var_v0_2;
    u8 var_v0_3;
    u8 var_v0_4;
    u8 var_v0_5;
    u8 var_v0_6;
    u8 var_v0_7;
    u8 var_v1_2;
    u8 var_v1_3;
    u8 var_v1_4;
    u8 var_v1_5;
    u8 var_v1_6;

    var_v1 = 0;
    do {
        temp_v0 = *(u8 **)0x8008B110 + var_v1;
        var_v1 += 1;
        *temp_v0 = 0;
    } while (var_v1 < 0x800);
    auto_func_8004cf20(0x80015904);
    var_s0 = *(void *)0x8008B110;
    (void *)0x800D7B38->unk3 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
    (void *)0x800D7B38->unk7 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
    (void *)0x800D7B38->unk8 = (s8) (void *)0x80015910->unk8;
    (void *)0x800D7B38->unk9 = (s8) (void *)0x80015910->unk9;
    saved_reg_gp->unk1674 = 4;
    saved_reg_gp->unk1678 = 0x10;
    saved_reg_gp->unk167C = 0x801FFFF0;
    var_a0 = var_s0;
    if (*var_s0 != 0) {
loop_4:
        var_a0_2 = var_s0;
        if (libapi_strncmp(var_a0, 0x8009D584, 4) == 0) {
            var_v0 = *var_s0;
            if (var_v0 != 0) {
loop_6:
                if (var_v0 != 0x63) {
                    var_s0 += 1;
                    var_v0 = *var_s0;
                    if (var_v0 != 0) {
                        goto loop_6;
                    }
                }
                var_v1_2 = *var_s0;
                temp_v0_2 = var_v1_2 & 0xFF;
                if (temp_v0_2 != 0) {
                    var_a3 = (u8 *)0x800D7B38;
                    if ((temp_v0_2 != 0xD) && (temp_v0_2 != 0xA)) {
loop_12:
                        if (var_v1_2 != 0x1A) {
                            var_s0 += 1;
                            *var_a3 = var_v1_2;
                            var_v1_2 = *var_s0;
                            temp_v0_3 = var_v1_2 & 0xFF;
                            var_a3 += 1;
                            if ((temp_v0_3 != 0) && (temp_v0_3 != 0xD)) {
                                if (temp_v0_3 != 0xA) {
                                    goto loop_12;
                                }
                            }
                        }
                    }
                    *var_a3 = 0;
                } else {
                    goto block_17;
                }
            } else {
block_17:
                (void *)0x800D7B38->unk3 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                (void *)0x800D7B38->unk7 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                (void *)0x800D7B38->unk8 = (s8) (void *)0x80015910->unk8;
                (void *)0x800D7B38->unk9 = (s8) (void *)0x80015910->unk9;
            }
            libapi_printf(0x8001591C, 0x800D7B38);
            var_a0_2 = var_s0;
        }
        var_a0_3 = var_s0;
        if (libapi_strncmp(var_a0_2, 0x8009D58C, 3) == 0) {
            var_v0_2 = *var_s0;
            if (var_v0_2 != 0) {
loop_21:
                if (var_v0_2 != 0x3D) {
                    var_s0 += 1;
                    var_v0_2 = *var_s0;
                    if (var_v0_2 != 0) {
                        goto loop_21;
                    }
                }
                if (*var_s0 != 0) {
                    var_s0 += 1;
                    var_v0_3 = *var_s0;
                    if (var_v0_3 != 0) {
loop_25:
                        if (var_v0_3 == 0x20) {
                            var_s0 += 1;
                            var_v0_3 = *var_s0;
                            if (var_v0_3 != 0) {
                                goto loop_25;
                            }
                        }
                    }
                }
            }
            var_v1_3 = *var_s0;
            var_a3_2 = &sp10;
loop_29:
            var_s0 += 1;
            if ((u32) (var_v1_3 - 0x30) < 0xAU) {
                *var_a3_2 = var_v1_3;
                var_v1_3 = *var_s0;
                var_a3_2 += 1;
                goto loop_29;
            }
            var_s0 -= 1;
            *var_a3_2 = 0;
            temp_v0_4 = libapi_strtoul(&sp10, 0, 0xA, var_a3_2);
            saved_reg_gp->unk1674 = temp_v0_4;
            libapi_printf(0x8001592C, temp_v0_4);
            var_a0_3 = var_s0;
            if (saved_reg_gp->unk1674 == 0) {
                saved_reg_gp->unk1674 = 4;
            }
        }
        if (libapi_strncmp(var_a0_3, 0x8009D590, 5) == 0) {
            var_v0_4 = *var_s0;
            if (var_v0_4 != 0) {
loop_34:
                if (var_v0_4 != 0x3D) {
                    var_s0 += 1;
                    var_v0_4 = *var_s0;
                    if (var_v0_4 != 0) {
                        goto loop_34;
                    }
                }
                if (*var_s0 != 0) {
                    var_s0 += 1;
                    var_v0_5 = *var_s0;
                    if (var_v0_5 != 0) {
loop_38:
                        if (var_v0_5 == 0x20) {
                            var_s0 += 1;
                            var_v0_5 = *var_s0;
                            if (var_v0_5 != 0) {
                                goto loop_38;
                            }
                        }
                    }
                }
            }
            var_v1_4 = *var_s0;
            var_a3_3 = &sp10;
loop_42:
            var_s0 += 1;
            if ((u32) (var_v1_4 - 0x30) < 0xAU) {
                *var_a3_3 = var_v1_4;
                var_v1_4 = *var_s0;
                var_a3_3 += 1;
                goto loop_42;
            }
            var_s0 -= 1;
            *var_a3_3 = 0;
            temp_v0_5 = libapi_strtoul(&sp10, 0, 0xA, var_a3_3);
            saved_reg_gp->unk1678 = temp_v0_5;
            libapi_printf(0x80015938, temp_v0_5);
            var_a0_4 = var_s0;
            if (saved_reg_gp->unk1678 == 0) {
                saved_reg_gp->unk1678 = 4;
                goto block_45;
            }
        } else {
block_45:
            var_a0_4 = var_s0;
        }
        if (libapi_strncmp(var_a0_4, 0x8009D598, 5) == 0) {
            var_v0_6 = *var_s0;
            if (var_v0_6 != 0) {
loop_48:
                if (var_v0_6 != 0x3D) {
                    var_s0 += 1;
                    var_v0_6 = *var_s0;
                    if (var_v0_6 != 0) {
                        goto loop_48;
                    }
                }
                if (*var_s0 != 0) {
                    var_s0 += 1;
                    var_v0_7 = *var_s0;
                    if (var_v0_7 != 0) {
loop_52:
                        if (var_v0_7 == 0x20) {
                            var_s0 += 1;
                            var_v0_7 = *var_s0;
                            if (var_v0_7 != 0) {
                                goto loop_52;
                            }
                        }
                    }
                }
            }
            var_v1_5 = *var_s0;
            var_a3_4 = &sp10;
loop_56:
            if ((u32) (var_v1_5 - 0x30) < 0xAU) {
block_55:
                temp_v0_6 = *var_s0;
                var_s0 += 1;
                *var_a3_4 = temp_v0_6;
                var_v1_5 = *var_s0;
                var_a3_4 += 1;
                goto loop_56;
            }
            if ((u32) (var_v1_5 - 0x41) < 6U) {
                goto block_55;
            }
            *var_a3_4 = 0;
            temp_v0_7 = libapi_strtoul(&sp10, 0, 0x10, var_a3_4);
            saved_reg_gp->unk167C = temp_v0_7;
            libapi_printf(0x80015944, temp_v0_7);
            if (saved_reg_gp->unk167C == 0) {
                saved_reg_gp->unk167C = 0x801FFFF0;
            }
        }
        var_v1_6 = *var_s0;
        temp_v0_8 = var_v1_6 & 0xFF;
        switch (temp_v0_8) {                        /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            break;
        default:                                    /* switch 1 */
            if (var_v1_6 != 0x1A) {
                var_s0 += 1;
                var_v1_6 = *var_s0;
                temp_v0_9 = var_v1_6 & 0xFF;
                switch (temp_v0_9) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    break;
                }
            } else {
            case 13:                                /* switch 1 */
            case 10:                                /* switch 1 */
            case 13:                                /* switch 2 */
            case 10:                                /* switch 2 */
                temp_v0_10 = *var_s0;
                var_v0_8 = temp_v0_10 & 0xFF;
                if (temp_v0_10 != 0) {
loop_69:
                    if ((var_v0_8 == 0xD) || (var_v0_8 == 0xA) || (var_v0_8 == 0x1A)) {
                        var_s0 += 1;
                        temp_v0_11 = *var_s0;
                        var_v0_8 = temp_v0_11 & 0xFF;
                        if (temp_v0_11 != 0) {
                            goto loop_69;
                        }
                    }
                    var_a0 = var_s0;
                    if (*var_s0 != 0) {
                        goto loop_4;
                    }
                }
            }
            break;
        }
    }
    auto_func_80077bd0();
    auto_func_800741b0();
    auto_leaf_80075f20();
    PadStop();
    func_80055960();
    StopCallback();
    ResetCallback();
    auto_func_8006cbf8(saved_reg_gp->unk1678, saved_reg_gp->unk1674, saved_reg_gp->unk167C);
    libapi_96_remove();
    libapi_96_init();
    libapi_loadexec(0x800D7B38, saved_reg_gp->unk167C, 0);
}
