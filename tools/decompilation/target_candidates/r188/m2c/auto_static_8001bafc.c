/* Unverified M2C draft; not matching C. */
s32 CdComstr(s32);                                  /* extern */
s32 auto_func_8001c3f0();                           /* extern */
s32 auto_func_8001c5d8();                           /* extern */
s32 auto_leaf_80081b6c(s32);                        /* extern */
? auto_leaf_80081cf0(?);                            /* extern */
? libapi_printf(?, s32);                            /* extern */

void auto_static_8001bafc(s32 arg0, u8 *arg1) {
    ? (*temp_a1)(s32, ?);
    ? (*temp_v1)(s32, ?);
    ? (*temp_v1_2)(s32, ?);
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;

    if (*(s32 *)0x800874DC == 0) {
        *(s32 *)0x800874DC = 1;
        temp_s0 = *(s32 *)0x800ED270;
        if (temp_s0 == 2) {
            temp_a0 = arg0 & 0xFF;
            switch (temp_a0) {                      /* irregular */
            case 1:
                temp_v0 = auto_leaf_80081b6c(temp_a0);
                if (temp_v0 != temp_s0) {
                    if (temp_v0 == 6) {
                        if ((*arg1 & 0x15) || (auto_func_8001c3f0() != 0)) {
                            temp_v0_2 = auto_func_8001c5d8();
                            if (temp_v0_2 != 0) {
                                auto_leaf_80081cf0(0);
                                *(s32 *)0x800ED270 = 0;
                                temp_v1 = *(void *)0x800EE28C;
                                *(void *)0x80156F10 = temp_v0_2;
                                if (temp_v1 != NULL) {
                                    temp_v1(temp_v0_2);
                                }
                                *(void *)0x800EE28C = NULL;
                                goto block_22;
                            }
                        }
                    } else {
block_19:
                        libapi_printf(0x80010D98, CdComstr(auto_leaf_80081b6c() & 0xFF));
                        auto_leaf_80081cf0(0);
                        *(s32 *)0x800ED270 = 0;
                        temp_a1 = *(void *)0x800EE28C;
                        *(void *)0x80156F10 = -6;
                        if (temp_a1 != NULL) {
                            temp_a1(-6, temp_a1);
                        }
                        *(void *)0x800EE28C = NULL;
block_22:
                        *(s32 *)0x800F7DB0 = 1;
                    }
                }
                break;
            case 5:
                temp_v0_3 = auto_leaf_80081b6c(temp_a0);
                if ((temp_v0_3 == temp_s0) || (temp_v0_3 == 6)) {
                    temp_v0_4 = auto_func_8001c5d8();
                    if (temp_v0_4 != 0) {
                        auto_leaf_80081cf0(0);
                        *(s32 *)0x800ED270 = 0;
                        temp_v1_2 = *(? (**)(s32, ?))0x800EE28C;
                        *(s32 *)0x80156F10 = temp_v0_4;
                        if (temp_v1_2 != NULL) {
                            temp_v1_2(temp_v0_4);
                        }
                        *(? (**)(s32, ?))0x800EE28C = NULL;
                        goto block_22;
                    }
                } else {
                    goto block_19;
                }
                break;
            }
        }
        *(void *)0x800874DC = 0;
    }
}
