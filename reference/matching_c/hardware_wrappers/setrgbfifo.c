/* GTE register-access wrapper; not portable or ordinary C logic. */
void setrgbfifo(const unsigned *a0, const unsigned *a1, const unsigned *a2) {
    register const unsigned *r0 __asm__("$4") = a0;
    register const unsigned *r1 __asm__("$5") = a1;
    register const unsigned *r2 __asm__("$6") = a2;
    __asm__ volatile(".word 0xc8940000\n\t.word 0xc8b50000\n\t.word 0xc8d60000" :: "r"(r0),"r"(r1),"r"(r2) : "memory");
}
