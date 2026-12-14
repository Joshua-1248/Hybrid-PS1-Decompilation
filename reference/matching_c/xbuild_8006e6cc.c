/* Load five packed matrix words into the GTE control registers. */
void xbuild_8006e6cc(const unsigned *matrix) {
 register unsigned w0 __asm__("$8")=matrix[0];
 register unsigned w1 __asm__("$9")=matrix[1];
 register unsigned w2 __asm__("$10")=matrix[2];
 register unsigned w3 __asm__("$11")=matrix[3];
 register unsigned w4 __asm__("$12")=matrix[4];
 __asm__ volatile(".word 0x48c80000\n\t.word 0x48c90800\n\t.word 0x48ca1000\n\t.word 0x48cb1800\n\t.word 0x48cc2000" :: "r"(w0),"r"(w1),"r"(w2),"r"(w3),"r"(w4));
}
