/* GTE translation vector in the final three words of a PS1 MATRIX. */
typedef struct { short m[3][3]; short pad; int t[3]; } Matrix;
void xbuild_8006e72c(const Matrix *matrix){
 register int x __asm__("$8")=matrix->t[0];
 register int y __asm__("$9")=matrix->t[1];
 register int z __asm__("$10")=matrix->t[2];
 __asm__ volatile(".word 0x48c82800\n\t.word 0x48c93000\n\t.word 0x48ca3800" :: "r"(x),"r"(y),"r"(z));
}
