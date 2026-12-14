/* Unverified M2C draft; not matching C. */
? auto_trap_800617f4();                             /* extern */

void auto_func_8009d7f4(void) {
    *(void **)0x8009D5A0 = sp;
    auto_trap_800617f4();
    *(void *)0x8009D5A0 = NULL;
}
