#include "gl_vram_upload.h"
#include <assert.h>
#include <stdio.h>
static uint16_t a[16384],b[16384];
static uint32_t seed=4232;
static uint32_t rng(void){seed=seed*1664525u+1013904223u;return seed;}
int main(void){
 for(size_t i=0;i<16384;i++)a[i]=(uint16_t)rng();
 for(int t=0;t<20000;t++){
  size_t n=1+rng()%16384;memcpy(b,a,n*2);
  for(unsigned i=0;i<(unsigned)t%17;i++){size_t k=rng()%n;b[k]^=(uint16_t)(1+rng()%65535);}
  size_t first=0,last=n;while(first<n&&a[first]==b[first])first++;
  while(last&&a[last-1]==b[last-1])last--;
  assert(glp_equal_prefix(a,b,n)==first);assert(glp_equal_suffix(a,b,n)==n-last);
  if(first<n){assert(first<last);memcpy(b+first,a+first,(last-first)*2);assert(!memcmp(a,b,n*2));}
 }
 puts("20000 randomized exact prefix/suffix and changed-range repairs PASS");return 0;
}
