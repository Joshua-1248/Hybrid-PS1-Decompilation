/* Unverified M2C draft; not matching C. */
s16 auto_func_8009d834(s32, s32);                   /* extern */
s16 auto_func_8009d874(s32, s32);                   /* extern */
? ecd_free(s32);                                    /* extern */
? ecd_pool_maintenance(void *, s16, s32, ?);        /* extern */
? ecd_relink_room(s32, s16);                        /* extern */
? ecd_update_by_type(s32, ?, s16, ?);               /* extern */
? entity_script_interpreter(s32);                   /* extern */
? libapi_printf(?);                                 /* extern */
? split_8003352c();                                 /* extern */
? split_80033dd0();                                 /* extern */
? xbuild_8002065c(s32, s32);                        /* extern */
s16 xbuild_80064090(s16, s16);                      /* extern */
? xbuild_8006990c();                                /* extern */

void ecd_update_all(void *arg0, s16 arg1, s32 arg2, ? arg3) {
    ? var_a3;
    ? var_s5;
    ? var_s6;
    s16 temp_a0;
    s16 temp_a1;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_v0_5;
    s16 temp_v1_5;
    s16 var_a1;
    s16 var_s1;
    s16 var_s4;
    s32 temp_a1_2;
    s32 temp_v0;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1_2;
    u16 *temp_v0_4;
    u32 temp_v0_2;
    u32 temp_v0_3;
    u32 temp_v1_2;
    u8 *temp_v1;
    void *var_a0;
    void *var_s0;
    void *var_s3_2;
    void *var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    temp_v1 = saved_reg_gp->unk98;
    *temp_v1 = *temp_v1;
    temp_v1_2 = saved_reg_gp->unk1568 + 1;
    saved_reg_gp->unk1568 = temp_v1_2;
    saved_reg_gp->unk1768 = (u16) ((saved_reg_gp->unk1768 + 0x10) & 0x3FF);
    if (temp_v1_2 >= 0x3DU) {
        saved_reg_gp->unk1568 = 0U;
        var_v1 = (void *)0x800EE2D0;
        var_a1 = 0;
        var_a2 = 0xEA;
        var_a0 = (void *)0x80000;
        do {
            temp_v0 = var_a2 - 1;
            if (var_v1->unk4 & 0x80000) {
                var_a1 += 1;
            }
            var_a2 = temp_v0;
            var_v1 += 0x7C;
        } while ((temp_v0 << 0x10) != 0);
        if (var_a1 < 5) {
            var_a2 = 0xEA;
            var_a3 = 0x180008;
            var_a0 = (void *)0x800EE2D4;
loop_7:
            if (var_a1 < 7) {
                temp_v1_3 = var_a0->unk0;
                var_v0 = var_a2 - 1;
                if ((temp_v1_3 & 0x180008) == 8) {
                    if (var_a0->unk16 != 0x66) {
                        var_a0->unk0 = (s32) (temp_v1_3 | 0x80000);
                        var_a1 += 1;
                    }
                    var_v0 = var_a2 - 1;
                }
                var_a2 = var_v0;
                var_a0 += 0x7C;
                if ((var_v0 << 0x10) != 0) {
                    goto loop_7;
                }
            }
        }
    }
    temp_v0_2 = saved_reg_gp->unk156C + 1;
    saved_reg_gp->unk156C = temp_v0_2;
    if (temp_v0_2 >= 0x189DU) {
        var_a1 = 1;
        var_a3 = 0xFF;
        var_a2 = 0x800A09C0;
        var_a0 = (void *)0x800EE34C;
        saved_reg_gp->unk156C = 0U;
        saved_reg_gp->unk1574 = 0;
        do {
            if ((var_a0->unk4 == 0) || (var_a0->unk1A == 0xFF)) {
                temp_v1_4 = saved_reg_gp->unk1574;
                *(0x800A09C0 + (temp_v1_4 * 2)) = var_a1;
                saved_reg_gp->unk1574 = (s32) (temp_v1_4 + 1);
            }
            var_a1 += 1;
            var_a0 += 0x7C;
        } while (var_a1 < 0xEA);
    }
    temp_v0_3 = saved_reg_gp->unk1570 + 1;
    saved_reg_gp->unk1570 = temp_v0_3;
    if (temp_v0_3 >= 0x20D1U) {
        saved_reg_gp->unk1570 = 0U;
        ecd_pool_maintenance(var_a0, var_a1, var_a2, var_a3);
    }
    saved_reg_gp->unk1580 = (s32) *(s32 *)0x800ED114;
    var_a1_2 = 0;
    if (*(s32 *)0x8009D068 >= 5) {
        var_a1_2 = *(s32 *)0x8009E980 & 1;
    }
    var_s4 = 0xE9;
    var_s3 = 0x800EE34C;
    var_s0 = (u16 *)0x800EE2E4 + 0xA8;
    saved_reg_gp->unk157C = var_a1_2;
    saved_reg_gp->unk1584 = 0;
    saved_reg_gp->unk1588 = (u16) *(u16 *)0x800EE2E4;
    saved_reg_gp->unk158C = (u16) *(u16 *)0x800EE2E6;
    do {
        if ((var_s0->unk-3C != 0) && (temp_v1_5 = var_s0->unk-26, (temp_v1_5 != 0))) {
            if (temp_v1_5 == 0xFF) {
                libapi_printf(0x80011E38);
                var_s0->unk-3C = 0;
                split_80033dd0();
            }
            temp_v1_6 = var_s0->unk-3C;
            if (temp_v1_6 & 0x80) {
                ecd_free((s32) ((0 - ((var_s3 - 0x800EE2D0) * 0x42108421)) << 0xE) >> 0x10);
                var_s4 -= 1;
            } else {
                if (temp_v1_6 & 0xE) {
                    if (*(s32 *)0x8009E774 != 0) {
                        var_v0_2 = 1;
                        if (!(temp_v1_6 & 0x180000)) {
                            var_v0_2 = 0;
                            if (saved_reg_gp->unk157C == 0) {
                                var_v0_2 = 1;
                                if (!(temp_v1_6 & 0x1000)) {
                                    var_v1_2 = var_s0->unk-2C - (s16) saved_reg_gp->unk1588;
                                    if (var_v1_2 < 0) {
                                        var_v1_2 = 0 - var_v1_2;
                                    }
                                    var_v0_3 = var_s0->unk-2A - (s16) saved_reg_gp->unk158C;
                                    if (var_v0_3 < 0) {
                                        var_v0_3 = 0 - var_v0_3;
                                    }
                                    if ((var_v1_2 >= 0x300) || (var_v0_2 = 1, ((var_v0_3 < 0x300) == 0))) {
                                        var_v0_2 = 0;
                                        if (saved_reg_gp->unk1584 == 0) {
                                            if ((u32) (*(void *)0x800ED114 - saved_reg_gp->unk1580) >= 7U) {
                                                saved_reg_gp->unk1584 = 1;
                                                var_v0_2 = 0;
                                            } else {
                                                goto block_44;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else {
block_44:
                        var_v0_2 = 1;
                    }
                    if (var_v0_2 != 0) {
                        var_s6 = 0;
                        var_s5 = 0;
                        if (temp_v1_6 & 4) {
                            if (var_s0->unk-30 == 0) {
                                var_s6 = 1;
                                var_s0->unk-34 = (u16 *) (var_s0->unk-34 + 4);
loop_49:
                                temp_s1 = var_s0->unk-34->unk0;
                                switch (temp_s1) {  /* switch 1; irregular */
                                case -1:            /* switch 1 */
                                    var_s5 = 1;
                                    var_s0->unk-34 = (u16 *) var_s0->unk-18;
                                    switch (temp_s1) { /* switch 2; irregular */
                                    case -2:        /* switch 1 */
                                    case -2:        /* switch 2 */
                                        entity_script_interpreter(var_s3);
                                        temp_v0_4 = var_s0->unk-34;
                                        var_s0->unk-34 = (u16 *) (temp_v0_4 + 4);
                                        if (temp_v0_4->unk4 >= 0) {
                                            if (temp_s1 == -3) {
                                            case -3: /* switch 1 */
                                            case -3: /* switch 2 */
                                                var_s0->unk-3C = (s32) (temp_v1_6 | 0x80);
                                                var_s0->unk-34 = (u16 *) (var_s0->unk-34 + 4);
                                            }
                                            if (temp_s1 == -4) {
                                            case -4: /* switch 1 */
                                            case -4: /* switch 2 */
                                                var_s0->unk-34 = (u16 *) (var_s0->unk-34 - 4);
                                            }
                                        } else {
                                            goto loop_49;
                                        }
                                        break;
                                    }
                                    break;
                                }
                                var_s0->unkC = (u16) var_s0->unk-34->unk0;
                                var_s0->unk-30 = (s16) var_s0->unk-34->unk2;
                            }
                            var_s0->unk-30 = (s16) ((u16) var_s0->unk-30 - 1);
                        }
                        if (temp_v1_6 & 8) {
                            var_s1 = 0;
                            if (temp_v1_6 & 2) {
                                temp_a1 = var_s0->unk10;
                                if ((temp_a1 | var_s0->unkE) != 0) {
                                    temp_a0 = var_s0->unk12;
                                    var_s0->unk-14 = (s32) (var_s0->unk-14 + ((s32) (*(0x8008F91C + (temp_a0 * 4)) * temp_a1) >> 7));
                                    temp_s2 = var_s0->unk-2E;
                                    temp_a1_2 = var_s0->unk-3C;
                                    var_s0->unk-C = (s32) (var_s0->unk-C + (var_s0->unkE << 9));
                                    var_s0->unk-10 = (s32) (var_s0->unk-10 + ((s32) (*(0x8008F91C + (((0x400 - temp_a0) & 0xFFF) * 4)) * temp_a1) >> 7));
                                    var_s0->unk-28 = (s16) var_s0->unk-A;
                                    var_s0->unk-2C = (s16) var_s0->unk-12;
                                    var_s0->unk-2A = (s16) var_s0->unk-E;
                                    if (temp_a1_2 & 0x8000) {
                                        var_s1 = auto_func_8009d834(var_s3, temp_a1_2);
                                    } else if (temp_a1_2 & 0x10000) {
                                        if (temp_a1_2 & 0x20000) {
                                            var_s1 = auto_func_8009d874(var_s3, temp_a1_2);
                                            if ((var_s1 << 0x10) != 0) {
                                                var_s0->unk10 = 0;
                                                var_s0->unk-3C = (s32) (var_s0->unk-3C & 0xFFFDFFFF);
                                            }
                                        } else {
                                            var_s0->unk10 = 0;
                                            xbuild_8002065c(var_s3, temp_a1_2);
                                        }
                                    } else {
                                        temp_v0_5 = xbuild_80064090(var_s0->unk-2C, var_s0->unk-2A);
                                        if (temp_v0_5 & 0x8000) {
                                            var_s0->unk-3C = (s32) (var_s0->unk-3C | 0x80);
                                        } else {
                                            var_s0->unk-2E = temp_v0_5;
                                        }
                                    }
                                    if (temp_s2 != var_s0->unk-2E) {
                                        ecd_relink_room(var_s3, temp_s2);
                                    }
                                }
                                var_s0->unk-8 = (s32) var_s0->unk-14;
                                var_s0->unk-4 = (s32) var_s0->unk-10;
                                var_s0->unk0 = (s32) var_s0->unk-C;
                            }
                            ecd_update_by_type(var_s3, var_s5, var_s1, var_s6);
                        }
                    }
                }
                goto block_78;
            }
        } else {
block_78:
            var_s4 -= 1;
        }
        var_s0 += 0x7C;
        var_s3 += 0x7C;
    } while (var_s4 != 0);
    xbuild_8006990c();
    var_s3_2 = (void *)0x800EE2D0;
    do {
        if (var_s3_2->unk4 & 0x80) {
            ecd_free((s32) var_s4);
        }
        var_s4 += 1;
        var_s3_2 += 0x7C;
    } while (var_s4 < 0xEA);
    split_8003352c();
}
