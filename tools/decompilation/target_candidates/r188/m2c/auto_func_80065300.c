/* Unverified M2C draft; not matching C. */
? gpu_project_emit_line_f2(s16, s16, s16, void *, s32); /* extern */
? gpu_project_emit_poly_f4_marker(s16, s16, ?);     /* extern */
? xbuild_80047fc8(?, ?, ?);                         /* extern */

void auto_func_80065300(s16 arg0, s16 arg1, s16 arg2) {
    void *sp48;
    s32 sp50;
    ? var_a2;
    ? var_a2_2;
    s16 temp_a0;
    s16 temp_a1;
    s32 temp_v1;
    s32 var_fp;
    s32 var_fp_2;
    s32 var_fp_3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    u8 var_s1;
    void *var_a3;
    void *var_a3_2;
    void *var_a3_3;
    void *var_s0;
    void *var_s0_2;
    void *var_s5;
    void *var_s7;
    void *var_s7_2;

    M2C_ERROR(/* unknown instruction: ctc2 $t4, $0 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $1 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $2 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $3 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $4 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $5 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $6 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $7 */);
    temp_v1 = *(s32 *)0x80156D90;
    var_s4 = 1;
    if (temp_v1 < 0x1E1) {
        var_s4 = 0;
        if (temp_v1 > 0) {
            var_s4 = *(s32 *)0x8009E980 & 0x10;
        }
    }
    if (*(s32 *)0x800ED114 & 0x20) {
        var_a2 = 0x8009D30C;
    } else {
        var_a2 = 0x8009D310;
    }
    xbuild_80047fc8(0xA0, 0x96, var_a2);
    saved_reg_gp->unk1708 = 0;
    if (*(s32 *)0x800ED0E0 != 0) {
        var_s7 = (void *)0x801575A0;
        var_fp = 0;
        if (saved_reg_gp->unk1924 > 0) {
loop_8:
            if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
                var_s0 = var_s7->unk60;
                if (var_s0 != NULL) {
                    do {
                        var_a2_2 = 0x8009D314;
                        if ((u32) (var_s0->unk1A - 0x5C) < 0xCU) {
                            var_a2_2 = 0x8009D318;
                        }
                        gpu_project_emit_poly_f4_marker((s16) ((s32) (var_s0->unk14 - arg0) >> arg2), (s16) ((s32) (var_s0->unk16 - arg1) >> arg2), var_a2_2);
                        var_s0 = var_s0->unk20;
                    } while (var_s0 != NULL);
                }
                var_fp += 1;
                var_s7 += 0x68;
                if (var_fp < saved_reg_gp->unk1924) {
                    goto loop_8;
                }
            }
        }
    }
    if (var_s4 != 0) {
        var_s7_2 = (void *)0x801575A0;
        var_fp_2 = 0;
        if (saved_reg_gp->unk1924 > 0) {
            do {
                var_s0_2 = var_s7_2->unk60;
                if (var_s0_2 != NULL) {
loop_17:
                    if (var_s0_2->unk4 & 0x40000) {
                        temp_a0 = var_s0_2->unk14;
                        var_v0 = temp_a0 - *(s16 *)0x8009E8C4;
                        if (var_v0 < 0) {
                            var_v0 = 0 - var_v0;
                        }
                        if (var_v0 < 0x1000) {
                            temp_a1 = var_s0_2->unk16;
                            var_v0_2 = temp_a1 - *(s16 *)0x8009E8CA;
                            if (var_v0_2 < 0) {
                                var_v0_2 = 0 - var_v0_2;
                            }
                            if (var_v0_2 < 0x1000) {
                                if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
                                    gpu_project_emit_poly_f4_marker((s16) ((s32) (temp_a0 - arg0) >> arg2), (s16) ((s32) (temp_a1 - arg1) >> arg2), 0x8009D314);
                                    goto block_26;
                                }
                            } else {
                                goto block_26;
                            }
                        } else {
                            goto block_26;
                        }
                    } else {
block_26:
                        var_s0_2 = var_s0_2->unk20;
                        if (var_s0_2 != NULL) {
                            goto loop_17;
                        }
                    }
                }
                var_fp_2 += 1;
                var_s7_2 += 0x68;
            } while (var_fp_2 < saved_reg_gp->unk1924);
            goto block_28;
        }
    } else {
block_28:
        var_s7_2 = (void *)0x801575A0;
    }
    var_fp_3 = 0;
    if (saved_reg_gp->unk1924 > 0) {
        var_s5 = (void *)0x801575A0 + 0x36;
        sp48 = (void *)0x801575A0 + 8;
        sp50 = 0;
loop_31:
        if ((u32) *(void *)0x8009E888 < (u32) *(void *)0x8009E860) {
            if (var_s5->unkA & 0x200000) {
                var_s1 = (sp50 + 0x80150000)->unk75E6;
                if (((s32) var_s1 >= 0x54) || ((u32) (var_s1 - 7) < 0x3EU)) {
                    var_s1 = 0;
                }
                if (var_s5->unkA & 0x800000) {
                    if ((var_s5->unk-6 != -1) && (var_s1 != 0)) {

                    }
                    gpu_project_emit_line_f2(arg0, arg1, arg2, var_s7_2);
                }
                if (var_s5->unkA & 0x01000000) {
                    if ((var_s5->unk-4 != -1) && (var_s1 != 0)) {
                        var_a3 = var_s7_2 + 8;
                    } else {
                        var_a3 = var_s7_2 + 8;
                    }
                    gpu_project_emit_line_f2(arg0, arg1, arg2, var_a3, 0x40);
                }
                if (var_s5->unkA & 0x02000000) {
                    if ((var_s5->unk-2 != -1) && (var_s1 != 0)) {
                        var_a3_2 = var_s7_2 + 0x18;
                    } else {
                        var_a3_2 = var_s7_2 + 0x18;
                    }
                    gpu_project_emit_line_f2(arg0, arg1, arg2, var_a3_2, 0x40);
                }
                if (var_s5->unkA & 0x04000000) {
                    if ((var_s5->unk0 != -1) && (var_s1 != 0)) {
                        var_a3_3 = var_s7_2 + 0x10;
                    } else {
                        var_a3_3 = var_s7_2 + 0x10;
                    }
                    gpu_project_emit_line_f2(arg0, arg1, arg2, var_a3_3, 0x40);
                }
            }
            var_fp_3 += 1;
            var_s5 += 0x68;
            var_s7_2 += 0x68;
            sp50 += 0x68;
            sp48 += 0x68;
            if (var_fp_3 < saved_reg_gp->unk1924) {
                goto loop_31;
            }
        }
    }
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $0 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $1 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $2 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $3 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $4 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t4, $5 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t5, $6 */);
    M2C_ERROR(/* unknown instruction: ctc2 $t6, $7 */);
}
