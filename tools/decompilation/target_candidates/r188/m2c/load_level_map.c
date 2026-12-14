/* Unverified M2C draft; not matching C. */
s32 auto_func_8004cf20();                           /* extern */
? auto_large_800285b4(?, s16);                      /* extern */
? libapi_printf(?, s16, s16);                       /* extern */
s32 stream_read_le32_1(s32 *);                      /* extern */
s16 stream_read_s16le(s32 *);                       /* extern */
s8 stream_read_s8(s32 *);                           /* extern */
s32 stream_read_u16le(s32 *);                       /* extern */
s8 stream_read_u8(s32 *);                           /* extern */

s32 load_level_map(s16 arg0) {
    s32 sp10;
    s16 *var_s0_2;
    s16 *var_s1_4;
    s16 *var_s1_6;
    s16 *var_s2_2;
    s16 *var_s3_2;
    s16 *var_s6;
    s16 temp_v0_2;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v0_8;
    s16 var_s4_2;
    s16 var_s4_3;
    s16 var_s5_2;
    s16 var_s5_3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s0_4;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_5;
    s32 var_s5;
    s32 var_s5_4;
    s32 var_v0;
    s8 temp_v0_4;
    void *temp_s0;
    void *var_s0;
    void *var_s0_3;
    void *var_s2;
    void *var_s2_3;
    void *var_s3;
    void *var_s4;

    temp_v0 = auto_func_8004cf20();
    sp10 = temp_v0;
    if (temp_v0 == 0) {
        libapi_printf(0x80015408, arg0);
        return -1;
    }
    var_v0 = -2;
    if ((stream_read_u16le(&sp10) & 0xFFFF) == 0x7001) {
        temp_v0_2 = stream_read_s16le(&sp10);
        saved_reg_gp->unk1924 = (s32) temp_v0_2;
        if (temp_v0_2 >= 0x401) {
            auto_large_800285b4(0x80015428, temp_v0_2);
        }
        temp_v0_3 = saved_reg_gp->unk1924;
        if (temp_v0_3 <= 0) {
            return -3;
        }
        var_s5 = 0;
        if (temp_v0_3 > 0) {
            var_s2 = (void *)0x801575A0;
            var_s4 = NULL;
            do {
                var_s2->unk2F = 0;
                var_s1 = 0;
                var_s3 = var_s4;
loop_10:
                temp_s0 = var_s3 + 0x801575A0;
                *(0x801575A0 + (s32) var_s3) = stream_read_s16le(&sp10);
                temp_s0->unk2 = stream_read_s16le(&sp10);
                temp_s0->unk4 = stream_read_s16le(&sp10);
                var_s1 += 1;
                temp_s0->unk6 = stream_read_s16le(&sp10);
                var_s3 += 8;
                if (var_s1 < 4) {
                    goto loop_10;
                }
                var_s2->unk20 = stream_read_s16le(&sp10);
                var_s2->unk22 = stream_read_s16le(&sp10);
                var_s2->unk39 = stream_read_u8(&sp10);
                var_s2->unk3B = stream_read_u8(&sp10);
                var_s2->unk3A = stream_read_u8(&sp10);
                temp_v0_4 = stream_read_u8(&sp10);
                var_s2->unk38 = temp_v0_4;
                var_s2->unk2E = temp_v0_4;
                var_s2->unk3C = stream_read_u8(&sp10);
                var_s2->unk3D = stream_read_u8(&sp10);
                var_s1_2 = 0;
                var_s2->unk3E = stream_read_u8(&sp10);
                var_s2->unk2F = 0;
loop_12:
                (var_s2 + var_s1_2)->unk24 = stream_read_s8(&sp10);
                var_s1_2 += 1;
                if (var_s1_2 < 0xA) {
                    goto loop_12;
                }
                var_s1_3 = 0;
                var_s0 = var_s2;
loop_14:
                var_s0->unk30 = stream_read_s16le(&sp10);
                var_s1_3 += 1;
                var_s0 += 2;
                if (var_s1_3 < 4) {
                    goto loop_14;
                }
                var_s2->unk40 = stream_read_le32_1(&sp10);
                var_s2 += 0x68;
                var_s5 += 1;
                var_s4 += 0x68;
            } while (var_s5 < saved_reg_gp->unk1924);
        }
        var_s5_2 = 0;
        var_s4_2 = 0;
        if (saved_reg_gp->unk1924 > 0) {
            var_s2_2 = (s16 *)0x800A6088;
            var_s1_4 = (s16 *)0x800A6888;
            do {
                *var_s2_2 = var_s4_2;
                *var_s1_4 = var_s5_2;
                var_s1_4 += 2;
                var_s4_2 += 1;
                var_s0_2 = (var_s4_2 * 2) + 0x800A6888;
loop_19:
                temp_v0_5 = stream_read_s16le(&sp10);
                *var_s0_2 = temp_v0_5;
                var_s0_2 += 2;
                var_s1_4 += 2;
                var_s4_2 += 1;
                if (temp_v0_5 >= 0) {
                    goto loop_19;
                }
                var_s5_2 += 1;
                var_s2_2 += 2;
            } while (var_s5_2 < saved_reg_gp->unk1924);
        }
        if (var_s4_2 > 0xDBFF) {
            auto_large_800285b4(0x80015440, var_s4_2);
        }
        if (stream_read_s16le(&sp10) != -2) {
            auto_large_800285b4(0x80015458, 0);
        }
        saved_reg_gp->unk1794 = 0;
        saved_reg_gp->unk16FC = 0;
        temp_v0_6 = stream_read_s16le(&sp10);
        saved_reg_gp->unk1664 = (s32) temp_v0_6;
        if (temp_v0_6 >= 0x11) {
            auto_large_800285b4(0x80015474, temp_v0_6);
        }
        var_s5_3 = 0;
        if (saved_reg_gp->unk1664 > 0) {
            var_s2_3 = (void *)0x800C2088;
            do {
                var_s2_3->unk0 = 0;
                temp_v0_7 = stream_read_s16le(&sp10);
                var_s2_3->unk2 = temp_v0_7;
                if (temp_v0_7 >= 0x11) {
                    *(s32 *)0x800F7D80 = (s32) temp_v0_7;
                    libapi_printf(0x80015488, var_s5_3, var_s2_3->unk2);
                    auto_large_800285b4(0x80015498, var_s5_3);
                }
                var_s1_5 = 0;
                if (var_s2_3->unk2 > 0) {
                    var_s0_3 = var_s2_3;
                    do {
                        var_s0_3->unk4 = stream_read_s16le(&sp10);
                        var_s1_5 += 1;
                        var_s0_3 += 2;
                    } while (var_s1_5 < var_s2_3->unk2);
                }
                temp_v1 = var_s5_3 * 2;
                var_s5_3 += 1;
                (temp_v1 + 0x80100000)->unk103A = (u16) var_s2_3->unk4;
                var_s2_3 += 0x24;
            } while (var_s5_3 < saved_reg_gp->unk1664);
        }
        var_s1_6 = (s16 *)0x800DBF8A;
        var_s4_3 = 0;
        var_s5_4 = 0;
        var_s6 = (s16 *)0x800F8FF8;
        do {
            var_s3_2 = var_s6;
loop_37:
            temp_v0_8 = stream_read_s16le(&sp10);
            if (temp_v0_8 != 0) {
                *var_s3_2 = (s16) ((s32) (var_s1_6 - 0x800DBF88) >> 1);
                var_s0_4 = 0;
                if (temp_v0_8 > 0) {
                    do {
                        *var_s1_6 = stream_read_s16le(&sp10);
                        var_s1_6 += 2;
                        var_s0_4 += 1;
                        var_s4_3 += 1;
                    } while (var_s0_4 < temp_v0_8);
                }
                *var_s1_6 = -1;
                var_s1_6 += 2;
            } else {
                *var_s3_2 = 0;
            }
            var_s3_2 += 2;
            if ((s32) var_s3_2 < (s32) (var_s6 + 0x100)) {
                goto loop_37;
            }
            var_s5_4 += 1;
            var_s6 += 0x100;
        } while (var_s5_4 < 0x80);
        var_v0 = 0;
        if (var_s4_3 >= 0x7800) {
            auto_large_800285b4(0x800154A8, var_s4_3);
            var_v0 = 0;
        }
        /* Duplicate return node #46. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
