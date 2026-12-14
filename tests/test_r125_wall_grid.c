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
static const uint32_t pcs[]={0x80031560,0x80031568,0x80031580,0x800315c0,0x800315d8,0x800315fc,0x80031608,0x80031614,0x80031658,0x80031664,0x80031680,0x8003168c,0x80031698,0x800316dc,0x800316ec,0x800317f4,0x80031804,0x800319d4,0x80031c20,0x80031e18};
static const unsigned ns[]={2,4,16,6,8,3,2,17,3,6,3,2,17,4,7,4,14,14,14,14};
static uint32_t rng=0x122;static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static void w(H*h,uint32_t p,uint32_t v,unsigned n){writemem(h,p,v,n);assert(!h->stopped);}
static uint64_t clockns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000ull+ts.tv_nsec;}
static void fixture(H*h,unsigned k,unsigned i){
 memset(h,0,sizeof *h);h->limit=1000000;h->steps=123;h->pc=pcs[k];pc_options=(i&1?PC_GEOMETRY_CRACK_FIX:0)|(i&2?PC_NO_AFFINE:0)|(i&4?PC_NO_WARP:0);
 for(unsigned j=1;j<32;j++)h->r[j]=rnd();for(unsigned j=0;j<0x150;j+=4)w(h,0x1f800000+j,rnd(),4);
 h->r[28]=0x80160000;h->r[17]=i%4;h->r[18]=0x80161000;h->r[19]=0x80164000;h->r[20]=0x80164004;h->r[21]=0x1f800000;h->r[16]=0x1f8000d4;
 w(h,0x80164000,i%4,4);w(h,0x80164004,(i+1)%4,4);w(h,0x1f800108,i%8==0?0:i%8==1?UINT32_MAX:4,4);w(h,0x1f80012c,i&1,4);
 if(k==5||k==10)h->r[4]=i&1?UINT32_MAX:4;
 if(k==6||k==11){h->r[1]=0x80000000;h->r[2]=i&1?0x80000000:4;}
 if(k==9)h->r[4]=i%8==0?0:i%8==1?UINT32_MAX:4;
 if(k==13){h->r[2]=0x80161000;w(h,0x80161000+38,i&1?255:1,1);}
 if(k==14){h->r[3]=0-(i%8);w(h,0x80101038+2*(i%8),rnd(),2);}
 if(k==15)h->r[6]=i&1;

}
static void cmp(H*a,H*b,unsigned k,unsigned i){if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch %08x i=%u pc=%08x/%08x steps=%"PRIu64"/%"PRIu64" at=%08x/%08x\n",pcs[k],i,a->pc,b->pc,a->steps,b->steps,a->at,b->at);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"r%u %08x/%08x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;unsigned total=0,guards=0;
 for(unsigned k=0;k<sizeof pcs/sizeof *pcs;k++){uint64_t ot=0,nt=0;for(unsigned i=0;i<128;i++){fixture(a,k,i);a->limit=a->steps+ns[k];memcpy(b,a,sizeof *b);uint64_t t=clockns();assert((micro&&micro_dispatch(a))||aot_dispatch(a));ot+=clockns()-t;t=clockns();if(!native_geometry_block(b)){fprintf(stderr,"native rejected %08x i=%u\n",pcs[k],i);abort();}nt+=clockns()-t;cmp(a,b,k,i);assert(a->steps==a->limit);total++;}
 printf("%08x: 128 exact-budget full-state comparisons PASS original_ns=%"PRIu64" native_ns=%"PRIu64"\n",pcs[k],ot,nt);fflush(stdout);
 for(unsigned i=0;i<8;i++){fixture(a,k,i);a->limit=a->steps+ns[k]-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}}
 for(unsigned k=0;k<20;k++){fixture(a,k,0);a->ldreg=9;a->ldval=0x1234;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 for(unsigned k=0;k<20;k++){if(k!=2&&k!=7&&k!=12&&k!=13&&k!=14)continue;fixture(a,k,1);if(k==13)a->r[2]=0;else if(k==14)a->r[3]=0x20000000;else a->r[19]=0;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 printf("%u comparisons, %u rejected-state checks PASS (%s)\n",total,guards,micro?"micro/AOT":"AOT");free(a);free(b);return 0;}
