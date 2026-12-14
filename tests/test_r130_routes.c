/* Original dispatcher compared against generated R130 routing with stub groups.
 * The stubs identify the selected group without executing guest instructions. */
#define _POSIX_C_SOURCE 200809L
#include "runtime_hook_route.h"
#include "micro_dispatch.h"
#include <assert.h>
#include <stdlib.h>
#include <time.h>
#include <inttypes.h>
int r129_micro_dispatch(H*);
int micro_group_0(H*h){(void)h;return 11;}
int micro_group_1(H*h){(void)h;return 12;}
int micro_group_2(H*h){(void)h;return 13;}
int micro_group_3(H*h){(void)h;return 14;}
static const uint32_t hook_sites[]={
 0x8001dd84,0x8002104c,0x8002225c,0x80024990,0x80024f94,0x80025a58,
 0x80026760,0x80026778,0x80026884,0x80026aec,0x80026f08,0x80027444,
 0x800274b8,0x800274e8,0x80027574,0x800298cc,0x80029b64,0x80032d58,
 0x8004be04,0x800556cc,0x8005a27c,0x8005a5e8,0x8005e444,0x8005fd10,
 0x8006039c,0x8006052c,0x800606e8,0x800606f8,0x800607a4,0x80061090,
 0x80061580,0x80061660,0x800617f4,0x800633d8,0x800692e4,0x80069e04,
 0x8006c800,0x8007bdf8,0x8007c058,0x80083ab0,0x80083d58};
static unsigned hook_ref(uint32_t pc){for(unsigned i=0;i<sizeof hook_sites/sizeof *hook_sites;i++)if(hook_sites[i]==pc)return 1;return 0;}
static uint32_t seed=0x130ac435u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static double sec(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(void){H*h=calloc(1,sizeof*h);assert(h);unsigned matches=0,hooks=0;uint64_t cases=0;
 for(uint32_t i=0;i<RAM_SIZE;i++){h->pc=0x80000000u+i;int a=r129_micro_dispatch(h),b=micro_dispatch(h);assert(a==b);assert(runtime_hook_entry(h->pc)==hook_ref(h->pc));matches+=a!=0;hooks+=hook_ref(h->pc);cases++;}
 for(unsigned i=0;i<200000;i++){h->pc=rnd();assert(r129_micro_dispatch(h)==micro_dispatch(h));assert(runtime_hook_entry(h->pc)==hook_ref(h->pc));cases++;}
 assert(matches==1041&&hooks==41);
 printf("route comparisons=%"PRIu64" recognized micro=%u hooks=%u\n",cases,matches,hooks);
 /* Same mixed workload for both dispatch functions. No guest work in either.
  * Group hits alternate with ordinary aligned and unaligned misses. */
 uint32_t*pc=malloc(1000000*sizeof*pc);assert(pc);unsigned n=0;for(uint32_t i=0;i<RAM_SIZE;i+=4){h->pc=0x80000000u+i;if(r129_micro_dispatch(h))pc[n++]=h->pc;}assert(n==1041);
 for(unsigned i=n;i<1000000;i++)pc[i]=(i%3==0)?pc[rnd()%n]:0x80000000u+(rnd()%RAM_SIZE);
 for(unsigned r=0;r<3;r++)for(unsigned mode=0;mode<2;mode++){int(*dispatch)(H*)=mode?micro_dispatch:r129_micro_dispatch;unsigned digest=0;double t=sec();for(unsigned i=0;i<1000000;i++){h->pc=pc[i];digest+=(unsigned)dispatch(h);}printf("route mode=%u ms=%.3f digest=%u\n",mode,(sec()-t)*1000,digest);}
 free(pc);free(h);return 0;}
