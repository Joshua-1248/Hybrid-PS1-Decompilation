/* Verify the runtime md helper against independent widened reference math,
 * including original load delay and instruction retirement. */
#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include <assert.h>
#include <stdlib.h>
#include <inttypes.h>
#include <time.h>
#include <limits.h>
static uint32_t seed=0x130fed42u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static double sec(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static void one(H*h,uint32_t a,uint32_t b,int sign,int div){uint32_t hi,lo;
 if(div){if(!b){hi=a;lo=sign&&(int32_t)a<0?1:UINT32_MAX;}else if(sign){int64_t x=(int32_t)a,y=(int32_t)b;hi=(uint32_t)(x%y);lo=(uint32_t)(x/y);}else{hi=a%b;lo=a/b;}}
 else{uint64_t z=sign?(uint64_t)((int64_t)(int32_t)a*(int64_t)(int32_t)b):(uint64_t)a*b;hi=(uint32_t)(z>>32);lo=(uint32_t)z;}
 uint64_t steps=h->steps;unsigned reg=1+rnd()%31;uint32_t val=rnd();h->ldreg=reg;h->ldval=val;md(h,a,b,sign,div);
 assert(h->hi==hi&&h->lo==lo&&h->steps==steps+1&&h->r[reg]==val&&!h->ldreg&&!h->ldval&&!h->stopped);}
int main(void){H*h=calloc(1,sizeof*h);assert(h);h->limit=UINT64_MAX;static const uint32_t edge[]={0,1,2,0x7fffffff,0x80000000,0x80000001,0xfffffffe,0xffffffff,0x10000};unsigned n=0;
 for(unsigned i=0;i<sizeof edge/sizeof *edge;i++)for(unsigned j=0;j<sizeof edge/sizeof *edge;j++)for(int s=0;s<2;s++)for(int d=0;d<2;d++){one(h,edge[i],edge[j],s,d);n++;}
 for(unsigned i=0;i<1000000;i++){uint32_t a=rnd(),b=rnd();if(i%7==0)b=0;if(i%11==0)b=UINT32_MAX;if(i%13==0)a=0x80000000u;one(h,a,b,i&1,(i>>1)&1);n++;}
 printf("multiply/divide state comparisons=%u\n",n);
 for(unsigned trial=0;trial<3;trial++){seed=0x789abcd1u;uint64_t sum=0;double t=sec();for(unsigned i=0;i<3000000;i++){uint32_t a=rnd(),b=rnd();if(i%13==0)b=1+i%1024;md(h,a,b,1,1);sum+=h->lo;sum+=h->hi;}printf("signed div ms=%.3f digest=%016"PRIx64"\n",(sec()-t)*1000,sum);}
 free(h);return 0;}
