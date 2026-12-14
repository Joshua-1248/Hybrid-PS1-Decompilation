/* Unverified M2C draft; not matching C. */
s32 xbuild_80044560(?, s32, s16, s16);              /* extern */

void auto_trap_80021fdc(void *arg0, void *arg1, s32 arg2, ? arg3, s32 arg4, s32 *arg5, s32 *arg6) {
    s16 temp_a1;
    s16 temp_v0_2;
    s16 temp_v1;
    s16 var_s1;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_lo;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a3;
    s32 var_v0;
    s32 var_v1;
    u16 temp_t0;
    u16 temp_t1;
    u16 temp_t3;
    u16 temp_t4;
    void *temp_s1;
    void *temp_s2;

    temp_v1 = arg2 + 1;
    var_s1 = temp_v1;
    temp_a2 = arg2 * 4;
    temp_t0 = arg0->unk0;
    temp_t1 = arg0->unk4;
    temp_t3 = *(0x8009FA98 + temp_a2);
    temp_t4 = (temp_a2 + 0x8009FA98)->unk2;
    if (temp_v1 == saved_reg_gp->unk14DC) {
        var_s1 = 0;
    }
    temp_a3 = (s16) arg1->unk0 - (s16) temp_t0;
    temp_a0 = (s16) arg1->unk4 - (s16) temp_t1;
    temp_v0 = (s32) (var_s1 << 0x10) >> 0xE;
    temp_a1 = *(0x8009FA98 + temp_v0);
    temp_v0_2 = (temp_v0 + 0x8009FA98)->unk2;
    var_a0 = (temp_a3 * ((s16) temp_t4 - (s16) temp_t1)) - (temp_a0 * ((s16) temp_t3 - (s16) temp_t0));
    var_a3 = (temp_a0 * (temp_a1 - (s16) temp_t3)) - (temp_a3 * (temp_v0_2 - (s16) temp_t4));
    var_v1 = var_a0;
    if (var_a0 < 0) {
        var_v1 = 0 - var_v1;
    }
    if (var_v1 > 0x20000) {
        do {
            var_a0 = var_a0 >> 1;
            var_v0 = var_a0;
            if (var_a0 < 0) {
                var_v0 = 0 - var_v0;
            }
            var_a3 = var_a3 >> 1;
        } while (var_v0 > 0x20000);
    }
    if (var_a3 == 0) {
        temp_v0_3 = arg2 * 4;
        temp_s2 = temp_v0_3 + 0x8009FA98;
        temp_v1_2 = (s32) (var_s1 << 0x10) >> 0xE;
        temp_s1 = temp_v1_2 + 0x8009FA98;
        temp_s0 = xbuild_80044560(arg3, arg4, *(0x8009FA98 + temp_v0_3), temp_s2->unk2);
        if (temp_s0 < xbuild_80044560(arg3, arg4, *(0x8009FA98 + temp_v1_2), temp_s1->unk2)) {
            *arg5 = (s32) *(0x8009FA98 + temp_v0_3);
            *arg6 = (s32) temp_s2->unk2;
            return;
        }
        *arg5 = (s32) *(0x8009FA98 + temp_v1_2);
        *arg6 = (s32) temp_s1->unk2;
        return;
    }
    temp_lo = (s32) (var_a0 << 0xA) / var_a3;
    *arg5 = (s16) temp_t3 + ((s32) ((temp_a1 - (s16) temp_t3) * temp_lo) >> 0xA);
    *arg6 = (s16) temp_t4 + ((s32) ((temp_v0_2 - (s16) temp_t4) * temp_lo) >> 0xA);
}
