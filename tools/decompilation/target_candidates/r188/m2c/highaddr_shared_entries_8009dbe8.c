/* Unverified M2C draft; not matching C. */
void highaddr_shared_entries_8009dbe8(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s16 temp_s4_2;
    s16 var_t4;
    s16 var_t5;
    s16 var_t6;
    s16 var_t7;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 temp_s6;
    s32 temp_s7;
    s32 temp_s7_2;
    s32 temp_t1;
    s32 temp_t1_2;
    s32 temp_t2_2;
    s32 temp_t2_3;
    s32 temp_t3_2;
    s32 temp_t4_2;
    s32 temp_t4_3;
    s32 temp_t5_2;
    s32 temp_t8;
    s32 temp_t8_2;
    s32 temp_t8_3;
    s32 temp_t8_4;
    s32 temp_t8_5;
    s32 temp_t9;
    s32 temp_t9_2;
    s32 temp_t9_3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s2;
    s32 var_s3;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_t0_3;
    s32 var_t2;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_t3_3;
    s32 var_t4_2;
    s32 var_t4_3;
    s32 var_t5_2;
    s32 var_t5_3;
    s32 var_t7_4;
    s32 var_t8;
    s32 var_t9;
    s32 var_t9_3;
    u16 temp_s2_2;
    u16 temp_t2;
    u16 temp_t3;
    u16 temp_t4;
    u16 temp_t5;
    u32 temp_t0;
    u32 temp_t5_3;
    u32 temp_t5_4;
    u32 temp_t5_5;
    u32 var_s3_2;
    u32 var_t8_2;
    u32 var_t9_2;
    void *temp_a0_2;
    void *temp_a1;
    void *temp_t6;
    void *var_t6_2;
    void *var_t6_3;
    void *var_t7_2;
    void *var_t7_3;

    M2C_ERROR(/* Read from unset register $v0 */)->unk20 = (s32) M2C_ERROR(/* Read from unset register $t4 */);
    var_t4 = M2C_ERROR(/* Read from unset register $v0 */)->unk2;
    if ((M2C_ERROR(/* Read from unset register $t0 */) >= 0x140) && (M2C_ERROR(/* Read from unset register $t1 */) >= 0x140) && (M2C_ERROR(/* Read from unset register $t2 */) >= 0x140) && (M2C_ERROR(/* Read from unset register $t3 */) >= 0x140)) {
        return;
    }
    M2C_ERROR(/* Read from unset register $v0 */)->unk24 = (s32) M2C_ERROR(/* Read from unset register $t5 */);
    var_t5 = M2C_ERROR(/* Read from unset register $v0 */)->unk6;
    M2C_ERROR(/* Read from unset register $v0 */)->unk28 = (s32) M2C_ERROR(/* Read from unset register $t6 */);
    var_t6 = M2C_ERROR(/* Read from unset register $v0 */)->unkA;
    M2C_ERROR(/* Read from unset register $v0 */)->unk2C = (s32) M2C_ERROR(/* Read from unset register $t7 */);
    var_t7 = M2C_ERROR(/* Read from unset register $v0 */)->unkE;
    if ((var_t4 < 0) && (var_t5 < 0) && (var_t6 < 0) && (var_t7 < 0)) {

    } else {
        if ((var_t4 >= 0x100) && (var_t5 >= 0x100) && (var_t6 >= 0x100) && (var_t7 >= 0x100)) {
            return;
        }
        M2C_ERROR(/* Read from unset register $v0 */)->unk30 = (s32) M2C_ERROR(/* Read from unset register $t8 */);
        M2C_ERROR(/* Read from unset register $v0 */)->unk38 = (s32) saved_reg_s0;
        M2C_ERROR(/* Read from unset register $v0 */)->unk3C = (s32) saved_reg_s1;
        temp_s1 = 0 - 0x40;
        temp_t8 = M2C_ERROR(/* Read from unset register $t3 */) - M2C_ERROR(/* Read from unset register $t0 */);
        if (temp_t8 >= temp_s1) {
            temp_t8_2 = M2C_ERROR(/* Read from unset register $t2 */) - M2C_ERROR(/* Read from unset register $t1 */);
            if ((temp_t8 <= 0x40) && (temp_t8_2 >= temp_s1)) {
                temp_t8_3 = var_t4 - var_t7;
                if ((temp_t8_2 <= 0x40) && (temp_t8_3 >= temp_s1)) {
                    temp_t8_4 = var_t5 - var_t6;
                    if ((temp_t8_3 <= 0x40) && (temp_t8_4 >= temp_s1) && (temp_t8_4 <= 0x40)) {
                        temp_s0 = *(s32 *)0x8009E888;
                        if (temp_s0 < *(s32 *)0x8009E860) {
                            *(void *)0x8009E888 = (s32) (temp_s0 + 0x28);
                            temp_s0->unk3 = 9;
                            temp_s0->unk4 = (s32) *(s32 *)0x8009E85C;
                            temp_s0->unk8 = (s16) M2C_ERROR(/* Read from unset register $t0 */);
                            temp_s0->unkA = var_t4;
                            temp_s0->unk10 = (s16) M2C_ERROR(/* Read from unset register $t1 */);
                            temp_s0->unk12 = var_t5;
                            temp_s0->unk18 = (s16) M2C_ERROR(/* Read from unset register $t2 */);
                            temp_s0->unk1A = var_t6;
                            temp_s0->unk20 = (s16) M2C_ERROR(/* Read from unset register $t3 */);
                            temp_s0->unk22 = var_t7;
                            temp_t2 = arg1->unk4;
                            temp_t3 = arg1->unk6;
                            temp_t4 = arg1->unk8;
                            temp_t5 = arg1->unkA;
                            temp_s0->unk16 = (u16) arg1->unk0;
                            temp_s0->unkE = (u16) arg1->unk2;
                            temp_s0->unkC = (s8) temp_t2;
                            temp_s0->unkD = (s8) temp_t4;
                            temp_s0->unk14 = (s8) temp_t3;
                            temp_s0->unk15 = (s8) temp_t4;
                            temp_s0->unk1C = (s8) temp_t2;
                            temp_s0->unk1D = (s8) temp_t5;
                            temp_s0->unk24 = (s8) temp_t3;
                            temp_t0 = arg0->unk0;
                            temp_s0->unk25 = (s8) temp_t5;
                            temp_s0->unk0 = temp_t0;
                            temp_s0->unk3 = 9;
                            arg0->unk0 = (u32) temp_s0;
                            arg0->unk3 = (s8) (temp_t0 >> 0x18);
                        }
                        return;
                    }
                }
            }
        }
        M2C_ERROR(/* Read from unset register $v0 */)->unk34 = (s32) M2C_ERROR(/* Read from unset register $t9 */);
        M2C_ERROR(/* Read from unset register $v0 */)->unk40 = (s32) saved_reg_s2;
        M2C_ERROR(/* Read from unset register $v0 */)->unk44 = (s32) saved_reg_s3;
        M2C_ERROR(/* Read from unset register $v0 */)->unk48 = (s32) saved_reg_s4;
        M2C_ERROR(/* Read from unset register $v0 */)->unk78 = arg2;
        temp_t9 = (s32) (M2C_ERROR(/* Read from unset register $t0 */) + M2C_ERROR(/* Read from unset register $t1 */) + M2C_ERROR(/* Read from unset register $t2 */) + M2C_ERROR(/* Read from unset register $t3 */)) >> 2;
        if (((M2C_ERROR(/* Read from unset register $t0 */) >= temp_t9) || (0 < 0)) && (M2C_ERROR(/* Read from unset register $t0 */) != temp_t9)) {

        }
        if ((M2C_ERROR(/* Read from unset register $t1 */) >= temp_t9) || (0 < 0)) {
            if (M2C_ERROR(/* Read from unset register $t1 */) != temp_t9) {
                goto block_34;
            }
            goto block_36;
        }
block_34:
        if ((M2C_ERROR(/* Read from unset register $t2 */) >= temp_t9) || (0 < 0)) {
block_36:
            if (M2C_ERROR(/* Read from unset register $t2 */) != temp_t9) {
                goto block_38;
            }
            goto block_40;
        }
block_38:
        if ((M2C_ERROR(/* Read from unset register $t3 */) >= temp_t9) || (0 < 0)) {
block_40:
            if (M2C_ERROR(/* Read from unset register $t3 */) != temp_t9) {

            }
        }
        temp_t9_2 = (s32) (var_t4 + var_t5 + var_t6 + var_t7) >> 2;
        if (((var_t4 >= temp_t9_2) || (var_t4 -= 1, (0 < 0))) && (var_t4 != temp_t9_2)) {
            var_t4 += 1;
        }
        if (((var_t5 >= temp_t9_2) || (var_t5 -= 1, (0 < 0))) && (var_t5 != temp_t9_2)) {
            var_t5 += 1;
        }
        if ((var_t6 >= temp_t9_2) || (var_t6 -= 1, (0 < 0))) {
            if (var_t6 != temp_t9_2) {
                var_t6 += 1;
                goto block_54;
            }
            goto block_56;
        }
block_54:
        if ((var_t7 >= temp_t9_2) || (var_t7 -= 1, (0 < 0))) {
block_56:
            if (var_t7 != temp_t9_2) {
                var_t7 += 1;
            }
        }
        var_s0 = M2C_ERROR(/* Read from unset register $t1 */) - M2C_ERROR(/* Read from unset register $t0 */);
        var_s1 = M2C_ERROR(/* Read from unset register $t3 */) - M2C_ERROR(/* Read from unset register $t2 */);
        if (var_s0 < 0) {
            var_s0 = 0 - var_s0;
        }
        M2C_ERROR(/* Read from unset register $v0 */)->unk34 = temp_t9_2;
        if (var_s1 < 0) {
            var_s1 = 0 - arg1;
        }
        var_t8 = var_s0;
        if (var_s0 >= var_s1) {
            var_t8 = var_s1;
        }
        var_s0_2 = var_t5 - var_t4;
        var_s1_2 = var_t7 - var_t6;
        if (var_s0_2 < 0) {
            var_s0_2 = 0 - var_s0_2;
        }
        M2C_ERROR(/* Read from unset register $v0 */)->unk40 = (s32) saved_reg_s2;
        if (var_s0_2 >= var_t8) {
            var_t8 = var_s0_2;
        }
        M2C_ERROR(/* Read from unset register $v0 */)->unk44 = (s32) saved_reg_s3;
        if (var_s1_2 < 0) {
            var_s1_2 = 0 - var_s1_2;
        }
        var_s0_3 = var_t7 - var_t5;
        if (var_s1_2 >= var_t8) {
            var_t8 = var_s1_2;
        }
        var_t8_2 = (var_t8 >> 5) + 1;
        var_s1_3 = var_t6 - var_t4;
        if (var_s0_3 < 0) {
            var_s0_3 = 0 - var_s0_3;
        }
        var_t9 = var_s0_3;
        if (var_s1_3 < 0) {
            var_s1_3 = 0 - var_s1_3;
        }
        var_s0_4 = M2C_ERROR(/* Read from unset register $t3 */) - M2C_ERROR(/* Read from unset register $t1 */);
        if (var_s1_3 >= var_t9) {
            var_t9 = var_s1_3;
        }
        var_s1_4 = M2C_ERROR(/* Read from unset register $t2 */) - M2C_ERROR(/* Read from unset register $t0 */);
        if (var_s0_4 < 0) {
            var_s0_4 = 0 - var_s0_4;
        }
        if (var_s0_4 >= var_t9) {
            var_t9 = var_s0_4;
        }
        arg9 = arg3;
        if (var_s1_4 < 0) {
            var_s1_4 = 0 - var_s1_4;
        }
        M2C_ERROR(/* Read from unset register $v0 */)->unk48 = (s32) saved_reg_s4;
        if (var_s1_4 >= var_t9) {
            var_t9 = var_s1_4;
        }
        var_t9_2 = (var_t9 >> 5) + 1;
        temp_s0_2 = M2C_ERROR(/* Read from unset register $t0 */) << 0x10;
        temp_s1_2 = var_t4 << 0x10;
        temp_s2 = M2C_ERROR(/* Read from unset register $t1 */) << 0x10;
        temp_s3 = var_t5 << 0x10;
        M2C_ERROR(/* Read from unset register $v0 */)->unk70 = arg0;
        M2C_ERROR(/* Read from unset register $v0 */)->unk74 = arg1;
        M2C_ERROR(/* Read from unset register $v0 */)->unk7C = arg3;
        M2C_ERROR(/* Read from unset register $v0 */)->unk4C = (s32) saved_reg_s5;
        M2C_ERROR(/* Read from unset register $v0 */)->unk50 = (s32) saved_reg_s6;
        M2C_ERROR(/* Read from unset register $v0 */)->unk54 = (s32) saved_reg_s7;
        var_t2 = 0;
        do {
            var_t8_2 = var_t8_2 >> 1;
            var_t2 += 1;
        } while (var_t8_2 != 0);
        temp_t8_5 = var_t2 - 1;
        temp_t2_2 = 1 << temp_t8_5;
        M2C_ERROR(/* Read from unset register $v0 */)->unk88 = (s32) (temp_t2_2 + 1);
        var_t3 = 0;
        do {
            var_t9_2 = var_t9_2 >> 1;
            var_t3 += 1;
        } while (var_t9_2 != 0);
        temp_t9_3 = var_t3 - 1;
        temp_t3_2 = 1 << temp_t9_3;
        M2C_ERROR(/* Read from unset register $v0 */)->unk8C = temp_t3_2;
        M2C_ERROR(/* Read from unset register $v0 */)->unk84 = temp_t3_2;
        temp_s4 = (s32) ((M2C_ERROR(/* Read from unset register $t2 */) << 0x10) - temp_s0_2) >> temp_t9_3;
        temp_s5 = (s32) ((var_t6 << 0x10) - temp_s1_2) >> temp_t9_3;
        temp_s6 = (s32) ((M2C_ERROR(/* Read from unset register $t3 */) << 0x10) - temp_s2) >> temp_t9_3;
        temp_s7 = (s32) ((var_t7 << 0x10) - temp_s3) >> temp_t9_3;
        var_t3_2 = *(void *)0x8009E888;
        temp_a2 = (s32) (temp_s2 - temp_s0_2) >> temp_t8_5;
        if (var_t3_2 < *(void *)0x8009E860) {
            var_s0_5 = temp_s0_2 + temp_s4;
            var_s2 = temp_s2 + temp_s6;
            temp_a3 = (s32) (temp_s3 - temp_s1_2) >> temp_t8_5;
            var_s1_5 = temp_s1_2 + temp_s5;
            var_s3 = temp_s3 + temp_s7;
            var_t0 = temp_t2_2;
            temp_t6 = M2C_ERROR(/* Read from unset register $v0 */) + 0xC8;
            var_t7_2 = temp_t6;
            M2C_ERROR(/* Read from unset register $v0 */)->unkC8 = (s16) ((s32) (temp_s0_2 + 0x7FFF) >> 0x10);
            temp_t6->unk2 = (s16) ((s32) (temp_s1_2 + 0x7FFF) >> 0x10);
            var_t6_2 = temp_t6 + 4;
            var_t4_2 = temp_s0_2 + temp_a2;
            var_t5_2 = temp_s1_2 + temp_a3;
            do {
                var_t6_2->unk0 = (s16) ((s32) (var_t4_2 + 0x7FFF) >> 0x10);
                var_t6_2->unk2 = (s16) ((s32) (var_t5_2 + 0x7FFF) >> 0x10);
                var_t4_2 += temp_a2;
                var_t5_2 += temp_a3;
                var_t0 -= 1;
                var_t6_2 += 4;
            } while (var_t0 != 0);
            do {
                temp_a2_2 = (s32) (var_s2 - var_s0_5) >> temp_t8_5;
                temp_t4_2 = var_s0_5;
                temp_t5_2 = var_s1_5;
                var_s0_5 += temp_s4;
                var_s2 += temp_s6;
                temp_a3_2 = (s32) (var_s3 - var_s1_5) >> temp_t8_5;
                var_s1_5 += temp_s5;
                var_s3 += temp_s7;
                var_t0_2 = temp_t2_2;
                var_t6_2->unk0 = (s16) ((s32) (temp_t4_2 + 0x7FFF) >> 0x10);
                var_t6_2->unk2 = (s16) ((s32) (temp_t5_2 + 0x7FFF) >> 0x10);
                var_t6_3 = var_t6_2 + 4;
                var_t7_3 = var_t7_2 + 4;
                var_t4_3 = temp_t4_2 + temp_a2_2;
                var_t5_3 = temp_t5_2 + temp_a3_2;
loop_94:
                var_t6_3->unk0 = (s16) ((s32) (var_t4_3 + 0x7FFF) >> 0x10);
                var_t6_3->unk2 = (s16) ((s32) (var_t5_3 + 0x7FFF) >> 0x10);
                temp_t1_2 = var_t3_2;
                var_t3_2 += 0x28;
                temp_t1_2->unk3 = 9;
                temp_t1_2->unk8 = (s16) var_t7_3->unk-4;
                temp_t1_2->unkA = (s16) var_t7_3->unk-2;
                temp_t1_2->unk10 = (s16) var_t7_3->unk0;
                temp_t1_2->unk12 = (s16) var_t7_3->unk2;
                temp_t1_2->unk18 = (s16) var_t6_3->unk-4;
                temp_t1_2->unk1A = (s16) var_t6_3->unk-2;
                temp_t1_2->unk20 = (s16) var_t6_3->unk0;
                temp_t1_2->unk22 = (s16) var_t6_3->unk2;
                var_t7_3 += 4;
                var_t6_3 += 4;
                var_t4_3 += temp_a2_2;
                var_t0_2 -= 1;
                var_t5_3 += temp_a3_2;
                if (var_t0_2 != 0) {
                    goto loop_94;
                }
                temp_a0 = M2C_ERROR(/* Read from unset register $v0 */)->unk88 * 4;
                if (((s32) var_t7_3 < (s32) var_t6_3) || (var_t7_2 = M2C_ERROR(/* Read from unset register $v0 */) + 0xC8, var_t6_2 = var_t7_2 + temp_a0, (0 < 0))) {
                    var_t6_2 = M2C_ERROR(/* Read from unset register $v0 */) + 0xC8;
                    var_t7_2 = var_t6_2 + temp_a0;
                }
                temp_t1 = M2C_ERROR(/* Read from unset register $v0 */)->unk84 - 1;
                M2C_ERROR(/* Read from unset register $v0 */)->unk84 = temp_t1;
            } while (temp_t1 != 0);
            temp_a1 = M2C_ERROR(/* Read from unset register $v0 */)->unk74;
            temp_s2_2 = temp_a1->unk4;
            temp_s4_2 = temp_a1->unk8;
            var_t0_3 = temp_s4_2 << 0x10;
            temp_s7_2 = (s32) ((temp_a1->unkA - temp_s4_2) << 0x10) >> temp_t9_3;
            var_t7_4 = *(void *)0x8009E888;
            M2C_ERROR(/* Read from unset register $v0 */)->unk6C = (s32) saved_reg_ra;
            *(void *)0x8009E888 = var_t3_2;
            var_t9_3 = M2C_ERROR(/* Read from unset register $v0 */)->unk8C;
            do {
                var_s3_2 = temp_s2_2 << 0x10;
                temp_s5_2 = var_t0_3 >> 0x10;
                temp_t2_3 = (s32) (var_t0_3 + temp_s7_2) >> 0x10;
                var_t3_3 = M2C_ERROR(/* Read from unset register $v0 */)->unk88 - 1;
loop_101:
                temp_t4_3 = var_t7_4;
                var_t7_4 += 0x28;
                temp_t4_3->unk4 = (s32) *(void *)0x8009E85C;
                temp_t4_3->unk16 = (s16) temp_a1->unk0;
                temp_t4_3->unkE = (s16) temp_a1->unk2;
                temp_t5_3 = var_s3_2 >> 0x10;
                temp_t4_3->unkC = (s8) temp_t5_3;
                temp_t4_3->unk1C = (s8) temp_t5_3;
                var_s3_2 += (s32) ((temp_a1->unk6 - temp_s2_2) << 0x10) >> temp_t8_5;
                temp_a0_2 = M2C_ERROR(/* Read from unset register $v0 */)->unk70;
                temp_t5_4 = var_s3_2 >> 0x10;
                temp_t4_3->unk14 = (s8) temp_t5_4;
                temp_t4_3->unk24 = (s8) temp_t5_4;
                temp_t4_3->unkD = (s8) temp_s5_2;
                temp_t4_3->unk15 = (s8) temp_s5_2;
                temp_t4_3->unk1D = (s8) temp_t2_3;
                temp_t5_5 = temp_a0_2->unk0;
                temp_t4_3->unk25 = (s8) temp_t2_3;
                temp_t4_3->unk0 = temp_t5_5;
                temp_t4_3->unk3 = 9;
                temp_a0_2->unk0 = (u32) temp_t4_3;
                temp_a0_2->unk3 = (s8) (temp_t5_5 >> 0x18);
                var_t3_3 -= 1;
                if (var_t3_3 != 0) {
                    goto loop_101;
                }
                var_t9_3 -= 1;
                var_t0_3 += temp_s7_2;
            } while (var_t9_3 != 0);
        }
    }
}
