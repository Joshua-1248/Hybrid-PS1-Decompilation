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
static const uint32_t pcs[]={0x8003125c,0x8003183c,0x80031a0c,0x80031c58,0x80031e50,0x80031458,0x80031480,0x8003190c,0x80031adc,0x80031d28,0x80031f20,0x80031f48,0x800314a8,0x800314bc,0x800314f0,0x80031244,0x80030820,0x80030838,0x8003083c,0x8003084c,0x8003086c};
static const unsigned ns[]={76,41,41,41,41,10,10,10,10,10,10,15,5,13,6,6,6,1,4,8,6};
static uint32_t rng=0x122;static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static void w(H*h,uint32_t p,uint32_t v,unsigned n){writemem(h,p,v,n);assert(!h->stopped);}
static uint64_t clockns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000ull+ts.tv_nsec;}
static void fixture(H*h,unsigned k,unsigned i){
 memset(h,0,sizeof *h);h->limit=1000000;h->steps=123;h->pc=pcs[k];pc_options=(i&1?PC_GEOMETRY_CRACK_FIX:0)|(i&2?PC_NO_AFFINE:0)|(i&4?PC_NO_WARP:0);
 for(unsigned j=1;j<32;j++)h->r[j]=rnd();for(unsigned j=0;j<0x150;j+=4)w(h,0x1f800000+j,rnd(),4);
 h->r[28]=0x80160000;h->r[29]=(i&8)?0x1f800300:0x801ff000;h->r[16]=0x1f8000d4;h->r[22]=0x1f800094;h->r[5]=0x1f80009c;h->r[17]=i%6;
 w(h,h->r[28]+0x154c,rnd(),4);w(h,h->r[28]+0x1550,i&16?0xffffffff:0,4);w(h,h->r[29]+88,0x80161000,4);w(h,0x80161000,i&32?0xff:0,1);
 w(h,0x8009e860,i&16?0x80170000:0x8016ffff,4);w(h,0x8009e888,0x8016ffff,4);
 for(unsigned j=0;j<3;j++)w(h,0x1f800120+4*j,i&32?1:0xffffffff,4);
 w(h,0x1f800108,2,4);w(h,0x1f800134,i&16?0:2,4);w(h,0x1f800138,2,4);w(h,0x1f80012c,i&16?0:0x11,4);
 if(!k)h->r[16]=0x1f8000b4;
}
static void cmp(H*a,H*b,unsigned k,unsigned i){if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch %08x i=%u pc=%08x/%08x steps=%"PRIu64"/%"PRIu64" at=%08x/%08x\n",pcs[k],i,a->pc,b->pc,a->steps,b->steps,a->at,b->at);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"r%u %08x/%08x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;unsigned total=0,guards=0;
 for(unsigned k=0;k<sizeof pcs/sizeof *pcs;k++){uint64_t ot=0,nt=0;for(unsigned i=0;i<256;i++){fixture(a,k,i);a->limit=a->steps+ns[k];memcpy(b,a,sizeof *b);uint64_t t=clockns();assert((micro&&micro_dispatch(a))||aot_dispatch(a));ot+=clockns()-t;t=clockns();assert(native_geometry_block(b));nt+=clockns()-t;cmp(a,b,k,i);assert(a->steps==a->limit);total++;}
 printf("%08x: 256 exact-budget full-state comparisons PASS original_ns=%"PRIu64" native_ns=%"PRIu64"\n",pcs[k],ot,nt);
 for(unsigned i=0;i<8;i++){fixture(a,k,i);a->limit=a->steps+ns[k]-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}}
 for(unsigned k=0;k<5;k++){fixture(a,k,0);a->r[16]=0x1f800050;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 printf("%u comparisons, %u rejected-state checks PASS (%s)\n",total,guards,micro?"micro/AOT":"AOT");free(a);free(b);return 0;}
