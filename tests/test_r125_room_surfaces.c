#define _POSIX_C_SOURCE 200809L
#include "native_geometry_blocks.h"
#include "micro_dispatch.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <stddef.h>
#include <time.h>
static const uint32_t pcs[]={0x80030f4c,0x80030f58,0x80031024,0x8003103c,0x80031060,0x8003106c,0x80031078,0x800310a4,0x800310b0,0x800310cc,0x800310d8,0x800310e4,0x80031134,0x8003114c,0x80031170,0x8003117c,0x80031188,0x800311bc,0x800311c8,0x800311e4,0x800311f0,0x800311fc,0x8003138c,0x80031398,0x800313a0,0x800313a4,0x800313b0,0x800313e0,0x800313f8,0x80031408,0x80031418,0x8003141c,0x80031428,0x800318e0,0x800318e8,0x800318ec,0x800318f8,0x80031ab0,0x80031ab8,0x80031abc,0x80031ac8,0x80031cfc,0x80031d04,0x80031d08,0x80031d14,0x80031ef4,0x80031efc,0x80031f00,0x80031f0c};
static const unsigned ns[]={3,51,6,8,3,2,11,3,6,3,2,20,6,8,3,2,13,3,6,3,2,18,3,2,1,3,12,6,4,4,1,3,12,2,1,3,5,2,1,3,5,2,1,3,5,2,1,3,5};
static uint32_t rng=0x122;static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static void w(H*h,uint32_t p,uint32_t v,unsigned n){writemem(h,p,v,n);assert(!h->stopped);}
static uint64_t clockns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000ull+ts.tv_nsec;}
static void fixture(H*h,unsigned k,unsigned i){
 memset(h,0,sizeof *h);h->limit=1000000;h->steps=123;h->pc=pcs[k];pc_options=(i&1?PC_GEOMETRY_CRACK_FIX:0)|(i&2?PC_NO_AFFINE:0)|(i&4?PC_NO_WARP:0);
 for(unsigned j=1;j<32;j++)h->r[j]=rnd();for(unsigned j=0;j<0x150;j+=4)w(h,0x1f800000+j,rnd(),4);
 h->r[28]=0x80160000;h->r[17]=0x1f8000b8;h->r[18]=0x80161000;h->r[22]=0x1f800094;h->r[16]=0x1f8000d4;
 w(h,0x80161000+37,i&1?255:1,1);w(h,0x1f8000b8,i&2?0xffff:20,2);w(h,0x1f8000b4,i&4?0xfffe:23,2);
 w(h,0x1f800134,i%8==0?0:i%8==1?0xffffffff:4,4);w(h,0x8009e860,0x80170000,4);w(h,0x8009e888,i&8?0x8016ffff:0x80170001,4);
 if(k==4||k==9||k==14||k==19)h->r[k<14?4:5]=i&1?UINT32_MAX:4;
 if(k==5||k==10||k==15||k==20){h->r[1]=0x80000000;h->r[(k==5||k==15)?3:2]=i&1?0x80000000:4;}
 if(k==8||k==18)h->r[k==8?4:5]=i%8==0?0:i%8==1?UINT32_MAX:4;

}
static void cmp(H*a,H*b,unsigned k,unsigned i){if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch %08x i=%u pc=%08x/%08x steps=%"PRIu64"/%"PRIu64" at=%08x/%08x\n",pcs[k],i,a->pc,b->pc,a->steps,b->steps,a->at,b->at);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"r%u %08x/%08x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;unsigned total=0,guards=0;
 for(unsigned k=0;k<sizeof pcs/sizeof *pcs;k++){uint64_t ot=0,nt=0;for(unsigned i=0;i<128;i++){fixture(a,k,i);a->limit=a->steps+ns[k];memcpy(b,a,sizeof *b);uint64_t t=clockns();assert((micro&&micro_dispatch(a))||aot_dispatch(a));ot+=clockns()-t;t=clockns();if(!native_geometry_block(b)){fprintf(stderr,"native rejected %08x i=%u\n",pcs[k],i);abort();}nt+=clockns()-t;cmp(a,b,k,i);assert(a->steps==a->limit);total++;}
 printf("%08x: 128 exact-budget full-state comparisons PASS original_ns=%"PRIu64" native_ns=%"PRIu64"\n",pcs[k],ot,nt);fflush(stdout);
 for(unsigned i=0;i<8;i++){fixture(a,k,i);a->limit=a->steps+ns[k]-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}}
 for(unsigned k=0;k<49;k++){fixture(a,k,0);a->ldreg=9;a->ldval=0x1234;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 for(unsigned k=26;k<=32;k++){if(k==30||k==31)continue;fixture(a,k,1);if(k==26||k==32)a->r[28]=0;else if(k==27)a->r[18]=0;else a->r[17]=0;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 printf("%u comparisons, %u rejected-state checks PASS (%s)\n",total,guards,micro?"micro/AOT":"AOT");free(a);free(b);return 0;}
