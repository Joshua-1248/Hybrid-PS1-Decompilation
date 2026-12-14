/* Unverified M2C draft; not matching C. */
s32 auto_func_800445e8(s32, s32, s32, s32);         /* extern */
s32 auto_trap_800211cc(void *, s32);                /* extern */

s32 auto_func_80023818(void *arg0, s32 arg1) {
    s16 temp_a0;
    s16 temp_a1_2;
    s16 temp_s4;
    s16 temp_s5;
    s16 var_s2;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_t0;
    s32 var_a1;
    s32 var_s7;
    s32 var_v0;
    s32 var_v1;
    u16 temp_s6;
    void *temp_s0;

    var_s2 = saved_reg_s2;
    var_s7 = saved_reg_s7;
    temp_a0 = arg0->unk52;
    var_a1 = (s32) (arg0->unk50 * arg0->unk44) >> 2;
    temp_lo = arg0->unk4E * arg0->unk44;
    arg0->unk2C = (s32) (arg0->unk38 + ((s32) (((s32) ((temp_a0 * 4) + 0x80090000)->unk-6E4 >> 4) * var_a1) >> 1));
    temp_lo_2 = ((s32) ((((0x400 - temp_a0) & 0xFFF) * 4) + 0x80090000)->unk-6E4 >> 4) * var_a1;
    temp_s6 = arg0->unk12;
    temp_s4 = arg0->unk58;
    temp_s5 = arg0->unk5A;
    arg0->unk34 = (s32) (arg0->unk40 + (temp_lo << 9));
    arg0->unk30 = (s32) (arg0->unk3C + (temp_lo_2 >> 1));
    arg0->unk18 = (s16) arg0->unk36;
    arg0->unk14 = (s16) arg0->unk2E;
    arg0->unk16 = (s16) arg0->unk32;
    if (arg1 == 1) {
        temp_s0 = arg0->unk64;
        var_s7 = arg0->unk40;
        var_s2 = arg0->unk56 + 1;
        var_v1 = temp_s0->unk34 - ((*(s32 *)0x8008FC3C * auto_func_800445e8(arg0->unk14 - temp_s0->unk14, arg0->unk16 - temp_s0->unk16, temp_lo, temp_lo_2)) + 0xFFD80000);
        temp_a0_2 = var_v1 >> 0x10;
        temp_a1 = arg0->unk5A + var_s2;
        if (temp_a0_2 < temp_a1) {
            var_v1 = temp_a1 << 0x10;
        }
        temp_a1_2 = arg0->unk58;
        if (temp_a1_2 < temp_a0_2) {
            var_v1 = temp_a1_2 << 0x10;
        }
        var_a1 = arg0->unk40;
        temp_a0_3 = var_v1 >> 0x10;
        arg0->unk6A = (s16) temp_a0_3;
        if (var_v1 < var_a1) {
            var_v0 = (s32) (var_a1 - var_v1) >> 0x10;
        } else {
            arg0->unk34 = var_v1;
            arg0->unk40 = var_v1;
            var_v0 = (s32) (var_v1 - var_a1) >> 0x10;
            arg0->unk18 = (s16) temp_a0_3;
        }
        arg0->unk56 = (s16) ((u16) arg0->unk56 + var_v0);
    }
    temp_t0 = auto_trap_800211cc(arg0, var_a1);
    if (arg1 == 1) {
        arg0->unk56 = var_s2;
        arg0->unk40 = var_s7;
    }
    arg0->unk58 = temp_s4;
    arg0->unk5A = temp_s5;
    arg0->unk12 = temp_s6;
    arg0->unk2C = (s32) arg0->unk38;
    arg0->unk30 = (s32) arg0->unk3C;
    arg0->unk34 = (s32) arg0->unk40;
    arg0->unk14 = (s16) arg0->unk3A;
    arg0->unk16 = (s16) arg0->unk3E;
    arg0->unk18 = (s16) arg0->unk42;
    if ((temp_t0 << 0x10) != 0) {
        return 1;
    }
    arg0->unk4 = (s32) (arg0->unk4 | 0x20000);
    return 0;
}
