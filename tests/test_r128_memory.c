#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_options.h"
#include "vertex_cache.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static uint32_t seed=0x1289237u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static uint64_t hash=1469598103934665603ULL;
static void add(uint32_t v){hash=(hash^v)*1099511628211ULL;}
static uint64_t now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;}
static void reset_stop(H*h){h->stopped=0;memset(h->reason,0,sizeof h->reason);}
int main(void){H*h=calloc(1,sizeof *h);assert(h);h->boot_phase=1;unsigned tests=0;
 const uint32_t aliases[]={0,0x80000000u,0xa0000000u};
 for(unsigned i=0;i<200000;i++){
  unsigned n=1u<<(rnd()%3), off=(rnd()&(RAM_SIZE-1))&~(n-1), a=off|aliases[rnd()%3], v=rnd();
  writemem(h,a,v,n);assert(!h->stopped);uint32_t expected=n==4?v:v&((1u<<(n*8))-1);
  for(unsigned j=0;j<3;j++){uint32_t got=readmem(h,off|aliases[j],n);assert(got==expected);add(got);tests++;}
  for(unsigned j=0;j<n;j++)assert(h->ram[off+j]==(uint8_t)(v>>(j*8)));
 }
 for(unsigned i=0;i<10000;i++){
  unsigned n=1u<<(rnd()%3),off=(rnd()&1023)&~(n-1),v=rnd();uint32_t a=0x1f800000u+off;
  writemem(h,a|(i&1?0x80000000u:0),v,n);assert(!h->stopped);uint32_t expected=n==4?v:v&((1u<<(n*8))-1);
  for(unsigned j=0;j<2;j++){uint32_t got=readmem(h,a|(j?0x80000000u:0),n);assert(got==expected);add(got);tests++;}
 }
 const uint32_t bad[]={0x00200000,0x80200000,0xa0200000,0xbf800000,0x1f800400,0x9f800400,0x40000000,0xc0000000,0x80000001,0x1f800001};
 for(unsigned i=0;i<sizeof bad/sizeof *bad;i++){readmem(h,bad[i],4);assert(h->stopped);add((unsigned char)h->reason[0]);reset_stop(h);writemem(h,bad[i],0x1234,4);assert(h->stopped);add((unsigned char)h->reason[0]);reset_stop(h);tests+=2;}
 for(unsigned j=0;j<3;j++){writemem(h,aliases[j]|0x1ffffc,0x89abcdef,4);assert(readmem(h,aliases[j]|0x1ffffc,4)==0x89abcdef);tests++;}
 writemem(h,0x9f8003fc,0x12345678,4);assert(readmem(h,0x1f8003fc,4)==0x12345678);tests++;
 writemem(h,0x1f801074,0x345,4);assert(readmem(h,0xbf801074,4)==0x345);tests++;
 writemem(h,0xbf801060,0x12345678,4);assert(readmem(h,0x1f801060,4)==0x12345678);tests++;
 h->boot_phase=0;assert(code_overlap(0x2a304,4));writemem(h,0x8002a304,0,4);assert(h->stopped);reset_stop(h);tests++;
 PCVertex v={0};v.x=1;v.y=2;v.invz=0.25;v.word=0x01234567;uint32_t p=0x180000;
 writemem(h,p,v.word,4);vertex_put(h,p,v);assert(vertex_get(h,p,v.word).invz==0.25);
 writemem(h,p|0xa0000000u,0x67,1);assert(vertex_get(h,p,v.word).invz==0);tests++;
 pc_options=PC_HIDE_INVINCIBLE_DAMAGE;pc_saved_cheat_mask=pc_saved_cheat_state=1;pc_no_invincible_pushback=1;
 writemem(h,0x800ed0e8,0,4);assert(readmem(h,0xa00ed0e8,4)==1);
 writemem(h,0x80156eac,42,4);assert(!readmem(h,0x80156eac,4));
 writemem(h,0x80156ee0,42,4);assert(!readmem(h,0x80156ee0,4));tests+=3;
 pc_options=0;pc_saved_cheat_mask=pc_saved_cheat_state=0;pc_no_invincible_pushback=0;h->boot_phase=1;
 for(unsigned i=0;i<RAM_SIZE;i++)add(h->ram[i]);for(unsigned i=0;i<1024;i++)add(h->scratchpad[i]);
 printf("%u memory checks PASS digest=%016"PRIx64"\n",tests,hash);
 uint32_t sum=0;uint64_t t=now();for(unsigned i=0;i<3000000;i++){uint32_t a=0x80180000u+((i&8191)*4);sum+=readmem(h,a,4);}uint64_t r=now()-t;
 t=now();for(unsigned i=0;i<1000000;i++){uint32_t a=0x80180000u+((i&8191)*4);writemem(h,a,i,4);}uint64_t w=now()-t;
 printf("benchmark read_ns=%"PRIu64" write_ns=%"PRIu64" sum=%08x\n",r,w,sum);free(h);return 0;}
