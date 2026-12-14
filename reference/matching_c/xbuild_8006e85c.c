/* GTE background colour: scale components to the control-register format.
 * Clang's MIPS-I assembler lacks CTC2, so encode these hardware intrinsics. */
void xbuild_8006e85c(unsigned r,unsigned g,unsigned b){
 register unsigned red __asm__("$4")=r<<4;
 register unsigned green __asm__("$5")=g<<4;
 register unsigned blue __asm__("$6")=b<<4;
 __asm__ volatile(".word 0x48c4a800\n\t.word 0x48c5b000\n\t.word 0x48c6b800" :: "r"(red),"r"(green),"r"(blue));
}
