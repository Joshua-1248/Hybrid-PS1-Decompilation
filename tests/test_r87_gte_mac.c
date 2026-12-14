/* Reference: IR saturation reads the signed 32-bit MAC, not the 44-bit accumulator. */
#include "runtime.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
int main(void){H*h=calloc(1,sizeof *h);assert(h);unsigned n=0,bad=0;for(int shift=0;shift<2;shift++)for(int lm=0;lm<2;lm++)for(int sign=-1;sign<=1;sign+=2)for(int i=0;i<64;i++){
 int32_t tr=sign*(524288+i*16384);gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,5,1,tr);gte_write(h,6,1,tr);gte_write(h,7,1,tr);gte_write(h,0,0,0);gte_write(h,1,0,0);gte_write(h,26,1,256);gte_cmd(h,1|(shift<<19)|(lm<<10));int32_t mac=(int32_t)((int64_t)tr*(shift?1:4096));int32_t ir=mac<(lm?0:-32768)?(lm?0:-32768):mac>32767?32767:mac;for(int j=1;j<=3;j++){bad+=((int32_t)gte_read(h,24+j,0)!=mac);bad+=((int32_t)gte_read(h,8+j,0)!=ir);n++;}}
 printf("%u signed MAC/IR boundary cases, %u mismatches\n",n,bad);
#ifndef BASELINE
 assert(!bad);
#else
 assert(bad);
#endif
 free(h);return 0;}
