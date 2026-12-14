#ifndef HYBRID_GL_VRAM_UPLOAD_H
#define HYBRID_GL_VRAM_UPLOAD_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>
/* R46: exact dirty-run endpoint trimming. Inspect initialized shadows only. */
static inline size_t glp_equal_prefix(const uint16_t *a,const uint16_t *b,size_t n){
 size_t i=0;while(n-i>=256&&!memcmp(a+i,b+i,256*sizeof *a))i+=256;
 while(i<n&&a[i]==b[i])i++;
 return i;
}
static inline size_t glp_equal_suffix(const uint16_t *a,const uint16_t *b,size_t n){
 size_t i=n;while(i>=256&&!memcmp(a+i-256,b+i-256,256*sizeof *a))i-=256;
 while(i&&a[i-1]==b[i-1])i--;
 return n-i;
}
#endif
