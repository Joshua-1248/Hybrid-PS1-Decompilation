/* Unverified M2C draft; not matching C. */
? libapi_entercriticalsection();                    /* extern */
? libapi_flushcache();                              /* extern */

void patch_pad(void) {
    s32 var_t1;
    void *var_v0;

    *(s32 *)0x8009E6D4 = saved_reg_ra;
    libapi_entercriticalsection();
    var_v0 = (void *(*)())0xB0()->unk16C;
    *(s32 *)0x8009E6DC = var_v0 + 0x884;
    var_t1 = 0xB;
    *(s32 *)0x8009E6E0 = var_v0 + 0x894;
    do {
        var_t1 -= 1;
        var_v0->unk594 = 0;
        var_v0 += 4;
    } while (var_t1 != 0);
    libapi_flushcache();
}
