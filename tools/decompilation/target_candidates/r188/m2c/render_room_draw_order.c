/* Unverified M2C draft; not matching C. */
? room_render_gte_setup();                          /* extern */
? split_8003372c(?);                                /* extern */
? split_80034fa0(s32);                              /* extern */
? split_800350a8(void *, ?, s32);                   /* extern */
? split_800353f4(void *, ?);                        /* extern */

void render_room_draw_order(s32 arg0) {
    s32 sp20;
    s16 *var_s3;
    s16 *var_s3_2;
    s16 temp_fp;
    s16 temp_t2;
    s16 temp_t3;
    s32 *var_s1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_a2;
    s32 var_s0;
    s32 var_s2;
    s32 var_t0;
    s32 var_v1;
    s8 *temp_v1_6;
    s8 *var_s7;
    u16 *var_s6;
    u16 var_t3;
    void *temp_s0;
    void *temp_s0_2;

    if ((*(s32 *)0x8009E774 != 0) && !(*(s32 *)0x8009E8DC & 0xF)) {
        var_s2 = saved_reg_gp->unk1924;
        var_s0 = 0x801575A0;
        if (var_s2 != 0) {
            var_s1 = (s32 *)0x801575E0;
            do {
                if (*var_s1 & 0x400000) {
                    split_80034fa0(var_s0);
                    *var_s1 &= 0xFFBFFFFF;
                }
                var_s2 -= 1;
                var_s1 += 0x68;
                var_s0 += 0x68;
            } while (var_s2 != 0);
        }
    }
    room_render_gte_setup();
    var_s6 = (u16 *)0x801010C8;
    var_s7 = (s8 *)0x80151348;
    temp_fp = *(s16 *)0x800EE2E2;
    var_a2 = ((0x400 - ((*(s16 *)0x8009E826 - 0x40A) & 0xFFF)) & 0xFFF) * 4;
    temp_v0 = ((arg0 * 2) + 0x800A0000)->unk6088 * 2;
    var_s3 = temp_v0 + 0x800A6888;
    var_t3 = (u16) *(0x800A6888 + temp_v0);
    if (*(0x800A6888 + temp_v0) >= 0) {
        do {
            temp_s0 = ((s16) var_t3 * 0x68) + 0x801575A0;
            if ((*(void *)0x8009E774 != 0) && !(temp_s0->unk40 & 0x400000)) {
                split_800350a8(temp_s0, 0, var_a2);
            }
            var_a2 = (s32) temp_s0;
            if ((*var_s3 == temp_fp) || (((M2C_ERROR(/* unknown instruction: mtc2 $s4, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s2, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0)) || (M2C_ERROR(/* unknown instruction: mtc2 $s4, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s2, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0)) || (M2C_ERROR(/* unknown instruction: mtc2 $s4, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s2, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0)) || (M2C_ERROR(/* unknown instruction: mtc2 $s4, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s2, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0))) && ((M2C_ERROR(/* unknown instruction: mtc2 $s2, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s5, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0)) || (M2C_ERROR(/* unknown instruction: mtc2 $s2, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s5, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0)) || (M2C_ERROR(/* unknown instruction: mtc2 $s2, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s5, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0)) || (M2C_ERROR(/* unknown instruction: mtc2 $s2, $12 */), M2C_ERROR(/* unknown instruction: mtc2 $v1, $14 */), M2C_ERROR(/* unknown instruction: mtc2 $s5, $13 */), M2C_ERROR(/* unknown instruction: swc2 $24, ($s1) */), (sp20 < 0))))) {
                temp_t3 = *(void *)0x8009E8C4;
                temp_v0_2 = (s16) var_a2->unk0 - temp_t3;
                temp_t2 = *(void *)0x8009E8CA;
                temp_a1 = var_a2->unk4 - temp_t2;
                temp_v0_3 = (s16) var_a2->unk8 - temp_t3;
                temp_a1_2 = var_a2->unkC - temp_t2;
                var_t0 = (temp_v0_2 * temp_v0_2) + (temp_a1 * temp_a1);
                temp_v1 = (temp_v0_3 * temp_v0_3) + (temp_a1_2 * temp_a1_2);
                if (temp_v1 < var_t0) {
                    var_t0 = temp_v1;
                }
                temp_v0_4 = (s16) var_a2->unk10 - temp_t3;
                temp_a1_3 = var_a2->unk14 - temp_t2;
                temp_v1_2 = (temp_v0_4 * temp_v0_4) + (temp_a1_3 * temp_a1_3);
                if (temp_v1_2 < var_t0) {
                    var_t0 = temp_v1_2;
                }
                temp_a0 = var_a2->unk4 + var_a2->unkC + var_a2->unk14 + var_a2->unk1C;
                temp_v0_5 = (s16) var_a2->unk18 - temp_t3;
                temp_a1_4 = var_a2->unk1C - temp_t2;
                temp_v1_3 = (temp_v0_5 * temp_v0_5) + (temp_a1_4 * temp_a1_4);
                if (temp_v1_3 < var_t0) {
                    var_t0 = temp_v1_3;
                }
                temp_v1_4 = (s32) ((s16) var_a2->unk0 + (s16) var_a2->unk8 + (s16) var_a2->unk10 + (s16) var_a2->unk18) >> 2;
                temp_v0_6 = temp_v1_4 - temp_t3;
                var_a2 = temp_v0_6 * temp_v0_6;
                temp_a1_5 = (temp_a0 >> 2) - temp_t2;
                temp_v1_5 = var_a2 + (temp_a1_5 * temp_a1_5);
                if (temp_v1_5 < var_t0) {
                    var_t0 = temp_v1_5;
                }
                temp_v1_6 = var_s7;
                var_s7 += 1;
                *var_s6 = (u16) *var_s3;
                var_s6 += 2;
                *temp_v1_6 = var_t0 > 0x400000;
            }
            var_s3 += 2;
            var_t3 = (u16) *var_s3;
        } while (*var_s3 >= 0);
    }
    *var_s6 = -1U;
    if ((*(void *)0x8009E774 != 0) && ((u8) *(void *)0x8009E8DC == 0)) {
        var_s3_2 = (s16 *)0x801010C8;
        var_v1 = (u16) *(s16 *)0x801010C8 << 0x10;
        if (*(s16 *)0x801010C8 >= 0) {
            do {
                temp_s0_2 = ((var_v1 >> 0x10) * 0x68) + 0x801575A0;
                if ((temp_s0_2->unk40 & 0x400000) && ((temp_s0_2->unk20 - temp_s0_2->unk22) >= 0x21)) {
                    split_800353f4(temp_s0_2, 0);
                }
                var_s3_2 += 2;
                var_v1 = (u16) *var_s3_2 << 0x10;
            } while (*var_s3_2 >= 0);
        }
    }
    split_8003372c(0x801010C8);
}
