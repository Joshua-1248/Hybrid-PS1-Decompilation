/* R48 independent scalar oracles for staged rows and packed mask lanes. */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "visual_rows.h"
#include "gl_high_mask_pack.h"
static uint32_t seed=0x48001111u;
static uint32_t rnd(void){seed=seed*1664525u+1013904223u;return seed;}
int main(void){
 uint16_t p[8192],q[8192],tmp[8192],ref[8192];uint32_t c[8192],d[8192],rgb[8192],refc[8192],a[260],b[260];
 for(unsigned k=0;k<20000;k++){
  unsigned width=1024*(1+rnd()%8),start=rnd()%width,to=rnd()%width,n=rnd()%(width+1),mask=k%4;int full=(k/4)%2;
  for(unsigned i=0;i<width;i++){p[i]=q[i]=(uint16_t)(rnd()>>16);c[i]=d[i]=rnd()&0xffffffu;}
  for(unsigned i=0;i<n;i++){ref[i]=q[(start+i)%width];refc[i]=d[(start+i)%width];}
  visual_read_row(p,full?c:NULL,start,n,width,tmp,rgb);assert(!memcmp(ref,tmp,n*2));if(full)assert(!memcmp(refc,rgb,n*4));
  for(unsigned i=0;i<n;i++){unsigned x=(to+i)%width;if(!(mask&2)||!(q[x]&0x8000)){q[x]=ref[i]|((mask&1)?0x8000:0);if(full)d[x]=refc[i];}}
  visual_write_row(p,full?c:NULL,to,n,width,tmp,rgb,mask);assert(!memcmp(p,q,width*2)&&!memcmp(c,d,width*4));
  size_t bit=rnd()%96,count=rnd()%(width+1);for(unsigned i=0;i<260;i++)a[i]=b[i]=rnd()&0x11111111u;
  for(size_t i=0;i<count;i++)if(p[i]&0x8000)b[(bit+i)>>5]|=UINT32_C(1)<<((bit+i)&31);
  glh_pack_mask(a,bit,p,count);assert(!memcmp(a,b,sizeof a));
 }
 puts("20000 staged row operations and 20000 packed mask layouts PASS");return 0;
}
