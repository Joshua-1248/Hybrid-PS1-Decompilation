/* Unverified M2C draft; not matching C. */
? libapi_entercriticalsection();                    /* extern */
? libapi_exitcriticalsection();                     /* extern */
? libapi_flushcache();                              /* extern */

void remove_ChgclrPAD(void) {
    s32 *var_v1;
    s32 var_t2;

    *(s32 *)0x8009E6F4 = saved_reg_ra;
    libapi_entercriticalsection();
    var_t2 = 9;
    var_v1 = (void *(*)())0xB0()->unk16C + 0x62C;
    do {
        var_t2 -= 1;
        *var_v1 = 0;
        var_v1 += 4;
    } while (var_t2 != 0);
    libapi_flushcache();
    libapi_exitcriticalsection();
}
