/* Unverified M2C draft; not matching C. */
? libapi_entercriticalsection();                    /* extern */
? libapi_exitcriticalsection();                     /* extern */
? libapi_flushcache();                              /* extern */

void patch_gte(void) {
    s32 *var_t2;
    s32 temp_v1;
    void *var_v0;

    *(s32 *)0x8009E704 = saved_reg_ra;
    libapi_entercriticalsection();
    var_v0 = (void *(*)())0xB0()->unk18;
    var_t2 = (s32 *)0x8006EE34;
    do {
        temp_v1 = *var_t2;
        var_t2 += 4;
        var_v0 += 4;
        var_v0->unk-4 = temp_v1;
    } while (var_t2 != (s32 *)0x8006EE6C);
    libapi_flushcache();
    libapi_exitcriticalsection();
}
