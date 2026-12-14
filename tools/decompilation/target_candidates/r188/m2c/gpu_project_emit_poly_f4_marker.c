/* Unverified M2C draft; not matching C. */
void gpu_project_emit_poly_f4_marker(s16 arg0, s16 arg1, s32 *arg2) {
    s16 sp0;
    s16 sp4;
    s16 sp8;
    s16 var_v0;
    void *temp_a0;
    void *temp_v1;

    sp0 = arg0;
    sp4 = arg1;
    M2C_ERROR(/* unknown instruction: lwc2 $0, ($sp) */);
    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($sp) */);
    sp8.unk0 = M2C_ERROR(/* unknown instruction: mfc2 $t4, $9 */);
    sp8.unk2 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t5, $10 */);
    sp8.unk4 = (s16) M2C_ERROR(/* unknown instruction: mfc2 $t6, $11 */);
    var_v0 = sp8;
    if (var_v0 < 0) {
        var_v0 = 0 - var_v0;
    }
    if ((var_v0 < 0xA0) && ((u32) ((spC + 0x59) & 0xFFFF) < 0xEFU)) {
        temp_v1 = *(void **)0x8009E888;
        *(void *)0x8009E888 = (void *) (temp_v1 + 0x18);
        temp_v1->unk3 = 5;
        temp_v1->unk7 = 0x28;
        temp_v1->unk8 = (s16) ((u16) sp8 + 0xA0);
        temp_v1->unkA = (s16) (0x96 - spC);
        temp_v1->unkC = (s16) ((u16) sp8 + 0xA2);
        temp_v1->unkE = (s16) (0x96 - spC);
        temp_v1->unk10 = (s16) ((u16) sp8 + 0xA0);
        temp_v1->unk12 = (s16) (0x98 - spC);
        temp_v1->unk14 = (s16) ((u16) sp8 + 0xA2);
        temp_v1->unk16 = (s16) (0x98 - spC);
        temp_v1->unk4 = (s32) *arg2;
        temp_a0 = *(void **)0x8009E78C;
        temp_v1->unk0 = (s32) ((temp_v1->unk0 & 0xFF000000) | (temp_a0->unk74 & 0xFFFFFF));
        temp_a0->unk74 = (s32) ((temp_a0->unk74 & 0xFF000000) | ((s32) temp_v1 & 0xFFFFFF));
    }
}
