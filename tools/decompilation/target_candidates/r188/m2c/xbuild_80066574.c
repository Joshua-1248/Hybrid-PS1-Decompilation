/* Unverified M2C draft; not matching C. */
void xbuild_80066574(s32 arg0, s16 arg1) {
    s16 temp_a0_2;
    s16 temp_a0_4;
    s16 temp_a0_6;
    s16 temp_t0;
    s16 temp_t0_2;
    s16 temp_t0_3;
    s16 temp_t0_4;
    s16 temp_t2;
    s16 temp_t2_2;
    s16 temp_t2_3;
    s16 temp_t2_4;
    s16 temp_t3;
    s16 temp_v1;
    s16 temp_v1_3;
    s16 temp_v1_5;
    s16 temp_v1_7;
    s16 temp_v1_9;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a3_2;
    s32 temp_t1;
    s32 temp_t1_2;
    s32 temp_t1_3;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_8;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a3;

    temp_a3 = (arg0 * 0x68) + 0x801575A0;
    temp_t3 = temp_a3->unk22;
    temp_v1 = temp_a3->unk30;
    temp_a3->unk20 = arg1;
    temp_a3->unk40 = (s32) (temp_a3->unk40 & ~3);
    if (temp_v1 != -1) {
        temp_a2 = (temp_v1 * 0x68) + 0x801575A0;
        temp_t0 = temp_a2->unk22;
        temp_t2 = temp_a2->unk20;
        temp_a2->unk40 = (s32) (temp_a2->unk40 & ~4);
        if (temp_t0 < arg1) {
            if (temp_a3->unk22 < temp_t0) {
                temp_a3->unk6 = temp_t0;
                temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x10100);
                temp_a2->unk40 = (s32) (temp_a2->unk40 & 0xFFFBFFFF);
            }
            if (arg1 < temp_t2) {
                temp_v1_2 = temp_a3->unk40 & ~0x1000;
                temp_a3->unk40 = temp_v1_2;
                if (!(temp_v1_2 & 0x10000)) {
                    temp_a3->unk40 = (s32) (temp_v1_2 & ~0x100);
                }
                temp_a2->unk12 = arg1;
                temp_a2->unk40 = (s32) (temp_a2->unk40 | 0x4400);
            } else if (arg1 == temp_t2) {
                temp_a2->unk40 = (s32) (temp_a2->unk40 & ~0x4000);
                temp_a3->unk40 = (s32) (temp_a3->unk40 & ~0x1000);
            } else {
                temp_a2->unk40 = (s32) (temp_a2->unk40 & ~0x4000);
                temp_a3->unk2 = temp_t2;
                temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x1100);
            }
        } else {
            var_a0 = arg1 - temp_t0;
            temp_a3->unk40 = (s32) ((temp_a3->unk40 & 0xFFFEFFFF) | 0x1100);
            temp_a3->unk2 = (s16) (u16) temp_a3->unk22;
            if (var_a0 < 0) {
                var_a0 += 0xFF;
            }
            temp_v1_3 = arg1 - (((var_a0 >> 8) - 1) << 8);
            temp_t1 = temp_a2->unk40;
            temp_a0 = temp_t1 | 0x400;
            temp_a2->unk40 = temp_a0;
            if (temp_v1_3 < temp_t2) {
                temp_a2->unk40 = (s32) (temp_t1 | 0x4400);
                temp_a2->unk12 = temp_v1_3;
            } else {
                temp_a2->unk40 = (s32) (temp_a0 & ~0x4000);
            }
            if (temp_t0 < temp_v1_3) {
                temp_a2->unk16 = temp_v1_3;
                temp_a2->unk40 = (s32) (temp_a2->unk40 | 0x40000);
            } else {
                temp_a2->unk40 = (s32) (temp_a2->unk40 & 0xFFFBFFFF);
            }
        }
    } else {
        if (temp_a3->unk2 >= arg1) {
            temp_a3->unk2 = temp_t3;
        }
        if (arg1 < temp_a3->unk6) {
            temp_a3->unk6 = arg1;
        }
    }
    temp_a0_2 = temp_a3->unk32;
    if (temp_a0_2 != -1) {
        temp_a2_2 = (temp_a0_2 * 0x68) + 0x801575A0;
        temp_t0_2 = temp_a2_2->unk22;
        temp_t2_2 = temp_a2_2->unk20;
        temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 & ~8);
        if (temp_t0_2 < arg1) {
            if (temp_a3->unk22 < temp_t0_2) {
                temp_a3->unkE = temp_t0_2;
                temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x20200);
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 & 0xFFF7FFFF);
            }
            if (arg1 < temp_t2_2) {
                temp_v1_4 = temp_a3->unk40 & ~0x2000;
                temp_a3->unk40 = temp_v1_4;
                if (!(temp_v1_4 & 0x20000)) {
                    temp_a3->unk40 = (s32) (temp_v1_4 & ~0x200);
                }
                temp_a2_2->unk1A = arg1;
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 | 0x8800);
            } else if (arg1 == temp_t2_2) {
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 & 0xFFFF7FFF);
                temp_a3->unk40 = (s32) (temp_a3->unk40 & ~0x2000);
            } else {
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 & 0xFFFF7FFF);
                temp_a3->unkA = temp_t2_2;
                temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x2200);
            }
        } else {
            var_a0_2 = arg1 - temp_t0_2;
            temp_a3->unk40 = (s32) ((temp_a3->unk40 & 0xFFFDFFFF) | 0x2200);
            temp_a3->unkA = (s16) (u16) temp_a3->unk22;
            if (var_a0_2 < 0) {
                var_a0_2 += 0xFF;
            }
            temp_v1_5 = arg1 - (((var_a0_2 >> 8) - 1) << 8);
            temp_a0_3 = temp_a2_2->unk40;
            temp_t1_2 = temp_a0_3 | 0x800;
            temp_a2_2->unk40 = temp_t1_2;
            if (temp_v1_5 < temp_t2_2) {
                temp_a2_2->unk40 = (s32) (temp_a0_3 | 0x8800);
                temp_a2_2->unk1A = temp_v1_5;
            } else {
                temp_a2_2->unk40 = (s32) (temp_t1_2 & 0xFFFF7FFF);
            }
            if (temp_t0_2 < temp_v1_5) {
                temp_a2_2->unk1E = temp_v1_5;
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 | 0x80000);
            } else {
                temp_a2_2->unk40 = (s32) (temp_a2_2->unk40 & 0xFFF7FFFF);
            }
        }
    } else {
        if (temp_a3->unkA >= arg1) {
            temp_a3->unkA = temp_t3;
        }
        if (arg1 < temp_a3->unkE) {
            temp_a3->unkE = arg1;
        }
    }
    temp_a0_4 = temp_a3->unk34;
    if (temp_a0_4 != -1) {
        temp_a2_3 = (temp_a0_4 * 0x68) + 0x801575A0;
        temp_t0_3 = temp_a2_3->unk22;
        temp_t2_3 = temp_a2_3->unk20;
        temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 & ~1);
        if (temp_t0_3 < arg1) {
            if (temp_a3->unk22 < temp_t0_3) {
                temp_a3->unk16 = temp_t0_3;
                temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x40400);
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 & 0xFFFEFFFF);
            }
            if (arg1 < temp_t2_3) {
                temp_v1_6 = temp_a3->unk40 & ~0x4000;
                temp_a3->unk40 = temp_v1_6;
                if (!(temp_v1_6 & 0x40000)) {
                    temp_a3->unk40 = (s32) (temp_v1_6 & ~0x400);
                }
                temp_a2_3->unk2 = arg1;
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 | 0x1100);
            } else if (arg1 == temp_t2_3) {
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 & ~0x1000);
                temp_a3->unk40 = (s32) (temp_a3->unk40 & ~0x4000);
            } else {
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 & ~0x1000);
                temp_a3->unk12 = temp_t2_3;
                temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x4400);
            }
        } else {
            var_a0_3 = arg1 - temp_t0_3;
            temp_a3->unk40 = (s32) ((temp_a3->unk40 & 0xFFFBFFFF) | 0x4400);
            temp_a3->unk12 = (s16) (u16) temp_a3->unk22;
            if (var_a0_3 < 0) {
                var_a0_3 += 0xFF;
            }
            temp_v1_7 = arg1 - (((var_a0_3 >> 8) - 1) << 8);
            temp_t1_3 = temp_a2_3->unk40;
            temp_a0_5 = temp_t1_3 | 0x100;
            temp_a2_3->unk40 = temp_a0_5;
            if (temp_v1_7 < temp_t2_3) {
                temp_a2_3->unk40 = (s32) (temp_t1_3 | 0x1100);
                temp_a2_3->unk2 = temp_v1_7;
            } else {
                temp_a2_3->unk40 = (s32) (temp_a0_5 & ~0x1000);
            }
            if (temp_t0_3 < temp_v1_7) {
                temp_a2_3->unk6 = temp_v1_7;
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 | 0x10000);
            } else {
                temp_a2_3->unk40 = (s32) (temp_a2_3->unk40 & 0xFFFEFFFF);
            }
        }
    } else {
        if (temp_a3->unk12 >= arg1) {
            temp_a3->unk12 = temp_t3;
        }
        if (arg1 < temp_a3->unk16) {
            temp_a3->unk16 = arg1;
        }
    }
    temp_a0_6 = temp_a3->unk36;
    if (temp_a0_6 != -1) {
        temp_a2_4 = (temp_a0_6 * 0x68) + 0x801575A0;
        temp_t0_4 = temp_a2_4->unk22;
        temp_t2_4 = temp_a2_4->unk20;
        temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 & ~2);
        if (temp_t0_4 < arg1) {
            if (temp_a3->unk22 < temp_t0_4) {
                temp_a3->unk1E = temp_t0_4;
                temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x80800);
                temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 & 0xFFFDFFFF);
            }
            if (arg1 < temp_t2_4) {
                temp_v1_8 = temp_a3->unk40 & 0xFFFF7FFF;
                temp_a3->unk40 = temp_v1_8;
                if (!(temp_v1_8 & 0x80000)) {
                    temp_a3->unk40 = (s32) (temp_v1_8 & ~0x800);
                }
                temp_a2_4->unkA = arg1;
                temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 | 0x2200);
                return;
            }
            if (arg1 == temp_t2_4) {
                temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 & ~0x2000);
                temp_a3->unk40 = (s32) (temp_a3->unk40 & 0xFFFF7FFF);
                return;
            }
            temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 & ~0x2000);
            temp_a3->unk1A = temp_t2_4;
            temp_a3->unk40 = (s32) (temp_a3->unk40 | 0x8800);
            return;
        }
        var_a0_4 = arg1 - temp_t0_4;
        temp_a3->unk40 = (s32) ((temp_a3->unk40 & 0xFFF7FFFF) | 0x8800);
        temp_a3->unk1A = (s16) (u16) temp_a3->unk22;
        if (var_a0_4 < 0) {
            var_a0_4 += 0xFF;
        }
        temp_v1_9 = arg1 - (((var_a0_4 >> 8) - 1) << 8);
        temp_a3_2 = temp_a2_4->unk40;
        temp_a0_7 = temp_a3_2 | 0x200;
        temp_a2_4->unk40 = temp_a0_7;
        if (temp_v1_9 < temp_t2_4) {
            temp_a2_4->unk40 = (s32) (temp_a3_2 | 0x2200);
            temp_a2_4->unkA = temp_v1_9;
        } else {
            temp_a2_4->unk40 = (s32) (temp_a0_7 & ~0x2000);
        }
        if (temp_t0_4 < temp_v1_9) {
            temp_a2_4->unkE = temp_v1_9;
            temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 | 0x20000);
            return;
        }
        temp_a2_4->unk40 = (s32) (temp_a2_4->unk40 & 0xFFFDFFFF);
        return;
    }
    if (temp_a3->unk1A >= arg1) {
        temp_a3->unk1A = temp_t3;
    }
    if (arg1 < temp_a3->unk1E) {
        temp_a3->unk1E = arg1;
    }
}
