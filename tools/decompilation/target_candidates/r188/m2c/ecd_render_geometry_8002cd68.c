/* Unverified M2C draft; not matching C. */
? auto_unusual_8006e44c(s16, s16, ?, u32);          /* extern */
? auto_unusual_8006e4ec();                          /* extern */
? func_8006E8AC(s16 *, ? *);                        /* extern */
? gpu_emit_clipped_poly_ft4(u16 *, ?, ?, ?, s32);   /* extern */
? xbuild_8006e69c(? *, s32 *);                      /* extern */
? xbuild_8006e6cc(? *);                             /* extern */
? xbuild_8006e72c(? *);                             /* extern */

s32 *ecd_render_geometry_8002cd68(void *arg0, void *arg1, s32 arg2) {
    ? sp1B;
    s16 sp20;
    u16 sp22;
    s16 sp24;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    ? sp38;
    u16 sp58;
    u16 sp5A;
    u16 sp5C;
    u16 sp5E;
    u16 sp60;
    u16 sp62;
    ? sp68;
    s32 sp70;
    s32 sp74;
    s16 temp_a0_2;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_s5;
    s16 temp_v0;
    s16 temp_v0_3;
    s16 temp_v1_3;
    s16 var_v0;
    s32 temp_a0;
    s32 temp_s2;
    s32 temp_v0_4;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_s1;
    s32 var_v1;
    s8 var_v0_3;
    u16 temp_v1;
    u16 var_v0_2;
    u16 var_v0_4;
    u32 var_a3;
    u32 var_a3_2;
    u32 var_a3_3;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v0_5;
    void *temp_v1_2;
    void *var_a2;
    void *var_t0;
    void *var_v1_2;

    var_v0 = (u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860;
    if (var_v0 != 0) {
        var_v0 = arg1->unk2;
        temp_s5 = var_v0;
        if (((var_v0 * 0x14) + 0x80100000)->unk1D90 != 0) {
            temp_a2 = arg1->unk0;
            if ((arg0->unk1A != 0x5B) && (temp_a2 & 0x40)) {
                var_v0_2 = ((arg0->unk12 * 0x68) + 0x80150000)->unk75C0;
            } else {
                var_v0_2 = arg0->unk18;
            }
            *(u16 *)0x800A046A = var_v0_2 - *(u16 *)0x8009E8C6;
            *(s16 *)0x800A0468 = arg0->unk14 - *(u16 *)0x8009E8C4;
            *(s16 *)0x800A046C = arg0->unk16 - *(u16 *)0x8009E8CA;
            M2C_ERROR(/* unknown instruction: lwc2 $0, ($t3) */);
            M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($t3) */);
            sp70 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
            var_v0 = (s16) &sp74;
            if (!(sp70 & 0x40000)) {
                M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
                sp1B = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                if (temp_a2 & 0x200) {
                    var_v0_3 = *(u8 *)0x80101005 + 0x20;
                    goto block_12;
                }
                if (temp_a2 & 0x100) {
                    temp_v0 = *(s16 *)0x8009E748;
                    var_v0_3 = 0x80;
                    if (temp_v0 >= 0x71) {
                        var_v0_3 = temp_v0 + 0x10;
                    }
block_12:
                    *(s8 *)0x8009E84E = var_v0_3;
                    *(s8 *)0x8009E84D = var_v0_3;
                    (void *)0x8009E84C->unk0 = var_v0_3;
                    var_v1 = temp_s5 << 0x10;
                } else {
                    M2C_ERROR(/* unknown instruction: lwc2 $6, ($t3) */);
                    M2C_ERROR(/* unknown instruction: mtc2 $v0, $8 */);
                    M2C_ERROR(/* unknown instruction: swc2 $22, ($v0) */);
                    (void *)0x8009E84C->unk3 = (unaligned s32) M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                    var_v1 = temp_s5 << 0x10;
                }
                temp_v0_2 = ((var_v1 >> 0x10) * 0x14) + 0x80101D90;
                sp5A = temp_v0_2->unk6;
                temp_v1 = temp_v0_2->unk8;
                temp_a0 = temp_a2 & 0x1800;
                sp58 = temp_v1;
                if (temp_a0 != 0) {
                    if (temp_a0 == 0x800) {
                        var_v0_4 = (temp_v1 & 0xFF9F) | 0x20;
                    } else if (!(temp_a2 & 0x800)) {
                        var_v0_4 = (temp_v1 & 0xFF9F) | 0x40;
                    } else {
                        goto block_19;
                    }
                } else {
block_19:
                    var_v0_4 = temp_v1 & 0xFF9F;
                }
                sp58 = var_v0_4;
                temp_v1_2 = (temp_s5 * 0x14) + 0x80101D90;
                temp_v0_3 = temp_v1_2->unk10;
                var_t0 = (void *)0x800A0450;
                temp_v1_3 = temp_v1_2->unkE;
                var_a3 = 1;
                *(s16 *)0x800A0474 = 0;
                *(void *)0x800A046C = 0;
                *(s16 *)0x800A0464 = 0;
                *(s16 *)0x800A0480 = 0;
                *(void *)0x800A0468 = 0;
                *(s16 *)0x800A0450 = 0;
                *(u16 *)0x800A044A = *(void *)0x800A046A;
                temp_v0_4 = (s32) (temp_v0_3 * arg2) >> 0x10;
                temp_a0_2 = 0 - temp_v0_4;
                *(s16 *)0x800A045C = (s16) temp_v0_4;
                *(s16 *)0x800A0454 = (s16) temp_v0_4;
                *(s16 *)0x800A044C = (s16) temp_v0_4;
                *(s16 *)0x800A048C = temp_a0_2;
                *(s16 *)0x800A0484 = temp_a0_2;
                *(s16 *)0x800A047C = temp_a0_2;
                temp_v1_4 = (s32) (temp_v1_3 * arg2) >> 0x10;
                temp_a1 = 0 - temp_v1_4;
                *(s16 *)0x800A0478 = temp_a1;
                *(s16 *)0x800A0460 = temp_a1;
                (void *)0x800A0448->unk0 = temp_a1;
                *(s16 *)0x800A0488 = (s16) temp_v1_4;
                *(s16 *)0x800A0470 = (s16) temp_v1_4;
                *(s16 *)0x800A0458 = (s16) temp_v1_4;
                do {
                    var_t0->unk2 = (u16) (void *)0x800A0448->unk22;
                    var_a3 += 2;
                    var_t0->unkA = (u16) (void *)0x800A0448->unk22;
                    var_t0 += 0x10;
                } while (var_a3 < 9U);
                auto_unusual_8006e44c(temp_a0_2, temp_a1, 0x800A0448, var_a3);
                sp20 = 0;
                sp24 = 0;
                sp22 = arg0->unk1E;
                func_8006E8AC(&sp20, &sp38);
                sp28 = 0;
                sp2C = 0;
                sp30 = 0;
                xbuild_8006e69c(&sp38, &sp28);
                xbuild_8006e6cc(&sp38);
                xbuild_8006e72c(&sp38);
                M2C_ERROR(/* unknown instruction: lwc2 $0, ($v1) */);
                M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v1) */);
                (void *)0x800A0448->unk0 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
                (void *)0x800A0448->unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
                (void *)0x800A0448->unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
                var_v1_2 = (void *)0x800A0448 + 8;
                var_a3_2 = 1;
                do {
                    M2C_ERROR(/* unknown instruction: lwc2 $0, ($v1) */);
                    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v1) */);
                    var_v1_2->unk0 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
                    var_v1_2->unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
                    var_v1_2->unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
                    temp_v0_5 = var_v1_2 + 8;
                    M2C_ERROR(/* unknown instruction: lwc2 $0, ($v0) */);
                    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v0) */);
                    var_v1_2->unk8 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
                    temp_v0_5->unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
                    temp_v0_5->unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
                    var_a3_2 += 2;
                    var_v1_2 += 0x10;
                } while (var_a3_2 < 9U);
                var_s1 = 0;
                auto_unusual_8006e4ec();
                var_a3_3 = 0;
                var_a2 = (void *)0x800A0448;
                do {
                    var_a2->unk0 = (u16) (var_a2->unk0 + (arg0->unk14 - *(void *)0x8009E8C4));
                    var_a2->unk4 = (u16) (var_a2->unk4 + (arg0->unk16 - *(void *)0x8009E8CA));
                    M2C_ERROR(/* unknown instruction: lwc2 $0, ($a2) */);
                    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($a2) */);
                    M2C_ERROR(/* unknown instruction: swc2 $14, ($a2) */);
                    sp70 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
                    temp_v1_5 = 0x11 - var_a3_3;
                    var_a3_3 += 1;
                    var_s1 |= (s32) (sp70 & 0x40000) >> temp_v1_5;
                    var_a2 += 8;
                } while (var_a3_3 < 9U);
                temp_s0 = (temp_s5 * 0x14) + 0x80101D90;
                sp5C = temp_s0->unkA;
                temp_s2 = (s32) (temp_v1_3 << 0x10) >> 0x11;
                sp5E = (temp_s0->unkA + temp_s2) - 1;
                sp60 = temp_s0->unkC;
                sp62 = (temp_s0->unkC + ((s32) (temp_v0_3 << 0x10) >> 0x11)) - 1;
                if (!(var_s1 & 0xB)) {
                    gpu_emit_clipped_poly_ft4(&sp58, 0x800A0448, 0x800A0450, 0x800A0460, 0x800A0468);
                }
                sp5C = sp5E;
                sp5E = (temp_s0->unkA + temp_v1_3) - 1;
                if (!(var_s1 & 0x26)) {
                    gpu_emit_clipped_poly_ft4(&sp58, 0x800A0450, 0x800A0458, 0x800A0468, 0x800A0470);
                }
                sp60 = sp62;
                sp62 = (temp_s0->unkC + temp_v0_3) - 1;
                if (!(var_s1 & 0x1A0)) {
                    gpu_emit_clipped_poly_ft4(&sp58, 0x800A0468, 0x800A0470, 0x800A0480, 0x800A0488);
                }
                sp5C = temp_s0->unkA;
                sp5E = (temp_s0->unkA + temp_s2) - 1;
                if (!(var_s1 & 0xC8)) {
                    gpu_emit_clipped_poly_ft4(&sp58, 0x800A0460, 0x800A0468, 0x800A0478, 0x800A0480);
                }
                var_v0 = M2C_ERROR(/* Unable to handle lwr; missing a corresponding lwl */);
                (void *)0x8009E84C->unk3 = (unaligned s32) var_v0;
            }
        }
    }
    return (s32 *) var_v0;
}
