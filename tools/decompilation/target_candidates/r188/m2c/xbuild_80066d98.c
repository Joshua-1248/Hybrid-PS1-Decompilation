/* Unverified M2C draft; not matching C. */
void xbuild_80066d98(s32 arg0, s16 arg1) {
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a0_4;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a0_7;
    s16 temp_a3;
    s16 temp_a3_2;
    s16 temp_a3_3;
    s16 temp_a3_4;
    s16 temp_t1;
    s16 temp_t1_2;
    s16 temp_t1_3;
    s16 temp_t1_4;
    s16 temp_t2;
    s16 temp_v1;
    s16 var_a1;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a3_3;
    s32 var_a3_4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_t0;

    var_a1 = arg1;
    temp_t0 = (arg0 * 0x68) + 0x801575A0;
    temp_t2 = temp_t0->unk20;
    temp_t0->unk22 = var_a1;
    temp_t0->unk40 = (s32) (temp_t0->unk40 & ~3);
    if (var_a1 >= temp_t2) {
        var_a1 = temp_t2 - 1;
    }
    temp_v1 = temp_t0->unk30;
    if (temp_v1 != -1) {
        temp_a2 = (temp_v1 * 0x68) + 0x801575A0;
        temp_a3 = temp_a2->unk20;
        temp_t1 = temp_a2->unk22;
        temp_a2->unk40 = (s32) (temp_a2->unk40 & ~4);
        if (var_a1 < temp_a3) {
            if (temp_a3 < temp_t2) {
                temp_t0->unk2 = temp_a3;
                temp_t0->unk40 = (s32) (temp_t0->unk40 | 0x1100);
                var_v0 = temp_a2->unk40 & ~0x4000;
            } else if (temp_t2 == temp_a3) {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & ~0x1000);
                var_v0 = temp_a2->unk40 & ~0x4000;
            } else {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & ~0x1000);
                temp_a2->unk2 = temp_t2;
                var_v0 = temp_a2->unk40 | 0x4400;
            }
            temp_a2->unk40 = var_v0;
            if (var_a1 < temp_t1) {
                temp_t0->unk6 = temp_t1;
                var_v0_2 = temp_t0->unk40 | 0x10100;
                goto block_13;
            }
            if (var_a1 == temp_t1) {
                var_v0_2 = temp_t0->unk40 & 0xFFFEFFFF;
block_13:
                temp_t0->unk40 = var_v0_2;
                temp_a2->unk40 = (s32) (temp_a2->unk40 & 0xFFFBFFFF);
            } else {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & 0xFFFEFFFF);
                temp_a2->unk16 = var_a1;
                temp_a2->unk40 = (s32) (temp_a2->unk40 | 0x40400);
            }
        } else {
            var_a3 = var_a1 - temp_a3;
            temp_t0->unk6 = temp_t2;
            temp_t0->unk40 = (s32) ((temp_t0->unk40 & ~0x1000) | 0x10100);
            if (var_a3 < 0) {
                var_a3 += 0xFF;
            }
            temp_a0 = var_a1 - (((var_a3 >> 8) + 1) << 8);
            temp_a2->unk12 = temp_a0;
            temp_a2->unk16 = temp_a0;
            temp_a2->unk40 = (s32) (temp_a2->unk40 | 0x44400);
        }
    } else {
        if (temp_t0->unk2 < var_a1) {
            temp_t0->unk2 = var_a1;
        }
        if (var_a1 >= temp_t0->unk6) {
            temp_t0->unk6 = temp_t2;
        }
    }
    temp_a0_2 = temp_t0->unk32;
    if (temp_a0_2 != -1) {
        temp_a2_2 = (temp_a0_2 * 0x68) + 0x801575A0;
        temp_a3_2 = temp_a2_2->unk20;
        temp_t1_2 = temp_a2_2->unk22;
        temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 & ~8);
        if (var_a1 < temp_a3_2) {
            if (temp_a3_2 < temp_t2) {
                temp_t0->unkA = temp_a3_2;
                temp_t0->unk40 = (s32) (temp_t0->unk40 | 0x2200);
                var_v0_3 = temp_a2_2->unk40 & 0xFFFF7FFF;
            } else if (temp_t2 == temp_a3_2) {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & ~0x2000);
                var_v0_3 = temp_a2_2->unk40 & 0xFFFF7FFF;
            } else {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & ~0x2000);
                temp_a2_2->unk2 = temp_t2;
                var_v0_3 = temp_a2_2->unk40 | 0x8800;
            }
            temp_a2_2->unk40 = var_v0_3;
            if (var_a1 < temp_t1_2) {
                temp_t0->unkE = temp_t1_2;
                var_v0_4 = temp_t0->unk40 | 0x20200;
                goto block_33;
            }
            if (var_a1 == temp_t1_2) {
                var_v0_4 = temp_t0->unk40 & 0xFFFDFFFF;
block_33:
                temp_t0->unk40 = var_v0_4;
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 & 0xFFF7FFFF);
            } else {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & 0xFFFDFFFF);
                temp_a2_2->unk1E = var_a1;
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 | 0x80800);
            }
        } else {
            var_a3_2 = var_a1 - temp_a3_2;
            temp_t0->unkE = temp_t2;
            temp_t0->unk40 = (s32) ((temp_t0->unk40 & ~0x2000) | 0x20200);
            if (var_a3_2 < 0) {
                var_a3_2 += 0xFF;
            }
            temp_a0_3 = var_a1 - (((var_a3_2 >> 8) + 1) << 8);
            temp_a2_2->unk1A = temp_a0_3;
            temp_a2_2->unk1E = temp_a0_3;
            temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 | 0x88800);
        }
    } else {
        if (temp_t0->unkA < var_a1) {
            temp_t0->unkA = var_a1;
        }
        if (var_a1 >= temp_t0->unkE) {
            temp_t0->unkE = temp_t2;
        }
    }
    temp_a0_4 = temp_t0->unk34;
    if (temp_a0_4 != -1) {
        temp_a2_3 = (temp_a0_4 * 0x68) + 0x801575A0;
        temp_a3_3 = temp_a2_3->unk20;
        temp_t1_3 = temp_a2_3->unk22;
        temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 & ~1);
        if (var_a1 < temp_a3_3) {
            if (temp_a3_3 < temp_t2) {
                temp_t0->unk12 = temp_a3_3;
                temp_t0->unk40 = (s32) (temp_t0->unk40 | 0x4400);
                var_v0_5 = temp_a2_3->unk40 & ~0x1000;
            } else if (temp_t2 == temp_a3_3) {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & ~0x4000);
                var_v0_5 = temp_a2_3->unk40 & ~0x1000;
            } else {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & ~0x4000);
                temp_a2_3->unk2 = temp_t2;
                var_v0_5 = temp_a2_3->unk40 | 0x1100;
            }
            temp_a2_3->unk40 = var_v0_5;
            if (var_a1 < temp_t1_3) {
                temp_t0->unk16 = temp_a3_3;
                var_v0_6 = temp_t0->unk40 | 0x40400;
                goto block_53;
            }
            if (var_a1 == temp_t1_3) {
                var_v0_6 = temp_t0->unk40 & 0xFFFBFFFF;
block_53:
                temp_t0->unk40 = var_v0_6;
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 & 0xFFFEFFFF);
            } else {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & 0xFFFBFFFF);
                temp_a2_3->unk6 = var_a1;
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 | 0x10100);
            }
        } else {
            var_a3_3 = var_a1 - temp_a3_3;
            temp_t0->unk16 = temp_t2;
            temp_t0->unk40 = (s32) ((temp_t0->unk40 & ~0x4000) | 0x40400);
            if (var_a3_3 < 0) {
                var_a3_3 += 0xFF;
            }
            temp_a0_5 = var_a1 - (((var_a3_3 >> 8) + 1) << 8);
            temp_a2_3->unk2 = temp_a0_5;
            temp_a2_3->unk6 = temp_a0_5;
            temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 | 0x11100);
        }
    } else {
        if (temp_t0->unk12 < var_a1) {
            temp_t0->unk12 = var_a1;
        }
        if (var_a1 >= temp_t0->unk16) {
            temp_t0->unk16 = temp_t2;
        }
    }
    temp_a0_6 = temp_t0->unk36;
    if (temp_a0_6 != -1) {
        temp_a2_4 = (temp_a0_6 * 0x68) + 0x801575A0;
        temp_a3_4 = temp_a2_4->unk20;
        temp_t1_4 = temp_a2_4->unk22;
        temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 & ~2);
        if (var_a1 < temp_a3_4) {
            if (temp_a3_4 < temp_t2) {
                temp_t0->unk1A = temp_a3_4;
                temp_t0->unk40 = (s32) (temp_t0->unk40 | 0x8800);
                var_v0_7 = temp_a2_4->unk40 & ~0x2000;
            } else if (temp_t2 == temp_a3_4) {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & 0xFFFF7FFF);
                var_v0_7 = temp_a2_4->unk40 & ~0x2000;
            } else {
                temp_t0->unk40 = (s32) (temp_t0->unk40 & 0xFFFF7FFF);
                temp_a2_4->unk2 = temp_t2;
                var_v0_7 = temp_a2_4->unk40 | 0x2200;
            }
            temp_a2_4->unk40 = var_v0_7;
            if (var_a1 < temp_t1_4) {
                temp_t0->unk1E = temp_t1_4;
                var_v0_8 = temp_t0->unk40 | 0x80800;
                goto block_73;
            }
            if (var_a1 == temp_t1_4) {
                var_v0_8 = temp_t0->unk40 & 0xFFF7FFFF;
block_73:
                temp_t0->unk40 = var_v0_8;
                temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 & 0xFFFDFFFF);
                return;
            }
            temp_t0->unk40 = (s32) (temp_t0->unk40 & 0xFFF7FFFF);
            temp_a2_4->unkE = var_a1;
            temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 | 0x20200);
            return;
        }
        var_a3_4 = var_a1 - temp_a3_4;
        temp_t0->unk1E = temp_t2;
        temp_t0->unk40 = (s32) ((temp_t0->unk40 & 0xFFFF7FFF) | 0x80800);
        if (var_a3_4 < 0) {
            var_a3_4 += 0xFF;
        }
        temp_a0_7 = var_a1 - (((var_a3_4 >> 8) + 1) << 8);
        temp_a2_4->unkA = temp_a0_7;
        temp_a2_4->unkE = temp_a0_7;
        temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 | 0x22200);
        return;
    }
    if (temp_t0->unk1A < var_a1) {
        temp_t0->unk1A = var_a1;
    }
    if (var_a1 >= temp_t0->unk1E) {
        temp_t0->unk1E = temp_t2;
    }
}
