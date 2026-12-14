/* GTE register-access wrapper; not portable or ordinary C logic. */
void set_geom_screen(unsigned a0) {
    register unsigned r0 __asm__("$4") = a0;
    __asm__ volatile(".word 0x48c4d000" :: "r"(r0));
}
