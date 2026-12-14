/* GTE register-access wrapper; not portable or ordinary C logic. */
void setvertex1(const unsigned *a0) {
    register const unsigned *r0 __asm__("$4") = a0;
    __asm__ volatile(".word 0xc8820000\n\t.word 0xc8830004" :: "r"(r0) : "memory");
}
