/* Independent scalar checks of original PS1 depth and projection operations.
 * UNR reciprocal follows the documented PSX-SPX integer sequence, using
 * the algebraically distinct signed correction formulation. */
#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
static uint32_t state=0x882612u;static uint32_t rng(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static uint32_t flag(uint32_t f){return f|((f&0x7f87e000u)?0x80000000u:0);}
static uint32_t div_ref(unsigned h,unsigned z){if(h>=2*z)return 131071;unsigned n=0;while(z<32768){z*=2;n++;}unsigned idx=((z&32767)+64)>>7;int tab=((262144/(idx+256)+1)/2)-257;if(tab<0)tab=0;int x=tab+257;int d=(128-(int)z*x)>>8;unsigned recip=(x*(131072+d)+128)>>8;uint64_t r=(((uint64_t)h<<n)*recip+32768)>>16;return r>131071?131071:(uint32_t)r;}
static uint32_t macflag(int64_t v){return v>INT32_MAX?1u<<16:v<INT32_MIN?1u<<15:0;}
static int sat(int64_t n,int lo,int hi,uint32_t*f,unsigned bit){if(n<lo){*f|=1u<<bit;return lo;}if(n>hi){*f|=1u<<bit;return hi;}return (int)n;}
static void identity(H*h){gte_write(h,0,1,4096);gte_write(h,1,1,0);gte_write(h,2,1,4096);gte_write(h,3,1,0);gte_write(h,4,1,4096);}
int main(void){H*h=calloc(1,sizeof *h);assert(h);pc_options=0;unsigned n=0,err=0;
 /* Test all 65536 unsigned SZ inputs for four focal lengths, including
  * the 0 case, divide-overflow edge and far walls; isolate quotient via DQA=1. */
 const unsigned focals[]={1,256,32768,65535};identity(h);gte_write(h,27,1,1);
 for(unsigned k=0;k<4;k++)for(unsigned z=0;z<65536;z++){
  unsigned focal=focals[k];gte_write(h,26,1,focal);gte_write(h,7,1,z);gte_write(h,0,0,0);gte_write(h,1,0,0);gte_cmd(h,0x80001);uint32_t f=0,q=div_ref(focal,z);if(z>32767)f|=1u<<22;if(focal>=2*z)f|=1u<<17;
  if(h->gte_data[19]!=z||h->gte_data[24]!=q||h->gte_ctrl[31]!=flag(f))err++;n++;
 }
 printf("%u depth/UNR projection cases, %u mismatches\n",n,err);assert(!err);
 unsigned ord=0;for(unsigned k=0;k<65536;k++){
  int64_t sum=0;for(unsigned j=16;j<20;j++)gte_write(h,j,0,rng()&65535);int16_t scale=(int16_t)rng();int quad=k&1;gte_write(h,quad?30:29,1,(uint16_t)scale);
  for(unsigned j=quad?16:17;j<20;j++)sum+=h->gte_data[j];int64_t v=sum*scale;uint32_t f=macflag(v);int otz=sat(v>>12,0,65535,&f,18);
  gte_cmd(h,quad?0x2e:0x2d);assert(h->gte_data[24]==(uint32_t)v&&h->gte_data[7]==(unsigned)otz&&h->gte_ctrl[31]==flag(f));ord++;
 }printf("%u AVSZ3/4 depth ordering cases PASS\n",ord);
 /* MVMVA cv=2 discards the first-column result but must compute IR
  * saturation flags using its low signed 32 bits. Use multiples of 2^32
  * so the discarded MAC's low word is zero, not a large saturated IR. */
 identity(h);unsigned bad=0;for(int j=-512;j<=511;j++){
  int32_t fc=j*1048576;for(int i=21;i<=23;i++)gte_write(h,i,1,(uint32_t)fc);gte_write(h,0,0,0);gte_write(h,1,0,0);gte_cmd(h,0x12|(2u<<13));if(h->gte_ctrl[31]||h->gte_data[25]||h->gte_data[26]||h->gte_data[27])bad++;
 }printf("1024 MVMVA discarded far-color MAC cases, %u mismatches\n",bad);
#ifdef BASELINE
 assert(bad);
#else
 assert(!bad);
#endif
 free(h);return 0;}
