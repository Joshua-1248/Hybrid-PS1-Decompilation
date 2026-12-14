/* R129: exhaustive byte addresses/widths and arbitrary unsigned ranges
 * against the retained R128 generated code guard. */
#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include <assert.h>
#include <inttypes.h>
#include <time.h>
extern int r128_code_overlap(uint32_t,unsigned);
static uint32_t r=0x129cab01;
static uint32_t rnd(void){r^=r<<13;r^=r>>17;r^=r<<5;return r;}
static double sec(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(void){uint64_t cases=0;for(uint32_t p=0;p<RAM_SIZE;p++)for(unsigned n=1;n<=4;n*=2){assert(code_overlap(p,n)==r128_code_overlap(p,n));cases++;}
 for(unsigned i=0;i<1000000;i++){uint32_t p=i&1?rnd():rnd()%RAM_SIZE,n=i%3?rnd():rnd()%4096;assert(code_overlap(p,n)==r128_code_overlap(p,n));cases++;}
 printf("code guard cases=%"PRIu64" PASS\n",cases);
 for(unsigned run=0;run<3;run++)for(unsigned current=0;current<2;current++){uint32_t sum=0;r=0x129cab01;int(*f)(uint32_t,unsigned)=current?code_overlap:r128_code_overlap;double start=sec();for(unsigned i=0;i<3000000;i++){uint32_t p=i%5?0x100000+(rnd()&0xfffff):rnd()&0x1fffff;sum+=f(p,4);}printf("guard %s ms=%.3f matches=%u\n",current?"R129":"R128",(sec()-start)*1000,sum);}
 return 0;}
