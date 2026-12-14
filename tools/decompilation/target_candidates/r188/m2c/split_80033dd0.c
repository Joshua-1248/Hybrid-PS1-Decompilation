/* Unverified M2C draft; not matching C. */
? xbuild_8002104c(s32);                             /* extern */
s16 xbuild_80064090(s16, s16);                      /* extern */

void split_80033dd0(void) {
    s16 temp_v0;
    s16 var_a1;
    s32 temp_v1;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    void *temp_v0_2;
    void *var_a0;
    void *var_a0_2;
    void *var_s0;
    void *var_v1;

    var_s1 = 0;
    var_s0 = (void *)0x800EE2D0;
    do {
        if (var_s0->unk4 != 0) {
            temp_v0 = xbuild_80064090(var_s0->unk14, var_s0->unk16);
            if (temp_v0 < 0) {
                if (var_s1 != 0) {
                    var_s0->unk4 = 0;
                    var_s0->unk1A = 0xFF;
                } else {
                    var_s0->unk12 = 0;
                    goto block_6;
                }
            } else {
block_6:
                var_s0->unk12 = temp_v0;
                var_s0->unk20 = 0;
                var_s0->unk0 = 0;
            }
        }
        var_s1 += 1;
        var_s0 += 0x7C;
    } while (var_s1 < 0xEA);
    saved_reg_gp->unk1574 = 0;
    var_a1 = 1;
    var_a0 = (void *)0x800EE34C;
    do {
        if ((var_a0->unk4 == 0) || (var_a0->unk1A == 0xFF)) {
            temp_v1 = saved_reg_gp->unk1574;
            *(0x800A09C0 + (temp_v1 * 2)) = var_a1;
            saved_reg_gp->unk1574 = (s32) (temp_v1 + 1);
        }
        var_a1 += 1;
        var_a0 += 0x7C;
    } while (var_a1 < 0xEA);
    var_s1_2 = 0;
    var_v1 = (void *)0x801575A0;
    do {
        var_v1->unk60 = 0;
        var_v1->unk64 = 0;
        var_s1_2 += 1;
        var_v1 += 0x68;
    } while (var_s1_2 < 0x400);
    var_s1_3 = 0;
    var_a0_2 = (void *)0x800EE2D0;
    do {
        if (var_a0_2->unk4 != 0) {
            temp_v0_2 = (var_a0_2->unk12 * 0x68) + 0x801575A0;
            var_a0_2->unk20 = (void *) temp_v0_2->unk60;
            temp_v0_2->unk60 = var_a0_2;
        }
        var_s1_3 += 1;
        var_a0_2 += 0x7C;
    } while (var_s1_3 < 0xEA);
    var_s1_4 = 0;
    var_s0_2 = 0x800EE2D0;
    do {
        xbuild_8002104c(var_s0_2);
        xbuild_8002104c(var_s0_2 + 0x7C);
        var_s1_4 += 2;
        var_s0_2 += 0xF8;
    } while (var_s1_4 < 0xEA);
}
