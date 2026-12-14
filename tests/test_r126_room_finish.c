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
static const uint32_t pcs[]={0x80031508,0x80031578,0x80031708,0x80031778,0x80031794,0x8003179c,0x80031934,0x8003197c,0x8003199c,0x800319ac,0x800319c8,0x80031b04,0x80031b1c,0x80031b2c,0x80031b48,0x80031c10,0x80031d50,0x80031d98,0x80031db8,0x80031dc8,0x80031e04};
static const unsigned ns[]={22,2,28,7,2,22,18,8,4,7,3,6,4,7,50,4,18,8,4,15,5};
static uint32_t rng=0x122;static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static void w(H*h,uint32_t p,uint32_t v,unsigned n){writemem(h,p,v,n);assert(!h->stopped);}
static uint64_t clockns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000ull+ts.tv_nsec;}
static void fixture(H*h,unsigned k,unsigned i){
 memset(h,0,sizeof *h);h->limit=1000000;h->steps=123;h->pc=pcs[k];pc_options=(i&1?PC_GEOMETRY_CRACK_FIX:0)|(i&2?PC_NO_AFFINE:0)|(i&4?PC_NO_WARP:0);
 for(unsigned j=1;j<32;j++)h->r[j]=rnd();for(unsigned j=0;j<0x150;j+=4)w(h,0x1f800000+j,rnd(),4);
 h->r[28]=0x80160000;h->r[17]=i%4;h->r[18]=0x80161000;h->r[19]=0x80164000;h->r[20]=0x80164004;h->r[21]=0x1f800000;h->r[16]=0x1f8000d4;h->r[29]=0x80165000;h->r[30]=i&1?0x80161564:0x80164008;
 w(h,0x80164000,i%4,4);w(h,0x80164004,(i+1)%4,4);w(h,0x80161564,0x80162000,4);
 for(unsigned j=0;j<16;j+=2)w(h,0x80162000+j,rnd(),2);
 w(h,0x80161550,rnd(),4);w(h,0x80161554,rnd(),4);w(h,0x80161560,i&1?rnd():0,4);
 w(h,0x8009e860,0x80170000,4);w(h,0x8009e888,i&2?0x8016ffff:0x80170001,4);
 if(k==2||k==14){h->r[23]=0x80162000;h->r[2]=h->r[3]=0;}
 if(k==3)h->r[2]=8*(i%4);
 if(k==5&&i&1){h->ldreg=3;h->ldval=rnd();}
 if(k==12){h->r[2]=0x80161000;w(h,0x8016102a,i&1?255:1,1);}
 if(k==13){h->r[3]=0-(i%8);w(h,0x80101038+2*(i%8),rnd(),2);}

}
static unsigned cost(unsigned k){return ns[k]+(k==0?4:0);}
static void cmp(H*a,H*b,unsigned k,unsigned i){if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch %08x i=%u pc=%08x/%08x steps=%"PRIu64"/%"PRIu64" at=%08x/%08x\n",pcs[k],i,a->pc,b->pc,a->steps,b->steps,a->at,b->at);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"r%u %08x/%08x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;unsigned total=0,guards=0;
 for(unsigned k=0;k<sizeof pcs/sizeof *pcs;k++){uint64_t ot=0,nt=0;for(unsigned i=0;i<128;i++){fixture(a,k,i);a->limit=a->steps+cost(k);memcpy(b,a,sizeof *b);uint64_t t=clockns();assert((micro&&micro_dispatch(a))||aot_dispatch(a));ot+=clockns()-t;t=clockns();if(!native_geometry_block(b)){fprintf(stderr,"native rejected %08x i=%u\n",pcs[k],i);abort();}nt+=clockns()-t;cmp(a,b,k,i);assert(a->steps==a->limit);total++;}
 printf("%08x: 128 exact-budget full-state comparisons PASS original_ns=%"PRIu64" native_ns=%"PRIu64"\n",pcs[k],ot,nt);fflush(stdout);
 for(unsigned i=0;i<8;i++){fixture(a,k,i);a->limit=a->steps+cost(k)-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}}
 for(unsigned k=0;k<21;k++){fixture(a,k,0);a->ldreg=9;a->ldval=0x1234;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 for(unsigned k=0;k<21;k++){if(k!=0&&k!=2&&k!=3&&k!=4&&k!=5&&k!=6&&k!=8&&k!=9&&k!=12&&k!=13&&k!=14&&k!=16&&k!=18&&k!=19)continue;fixture(a,k,1);if(k==0)a->r[19]=0;else if(k==2||k==14)a->r[30]=0;else if(k==3)a->r[18]=0;else if(k==12)a->r[2]=0;else if(k==13)a->r[3]=0x20000000;else if(k==4||k==8||k==18)a->r[28]=0;else a->r[16]=0;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 /* R125's first wall-grid block consumes the pending r2 load from 31578.
  * Check the boundary both with and without its optimization. */
 for(unsigned i=0;i<128;i++){
  fixture(a,1,i);a->limit=a->steps+18;memcpy(b,a,sizeof *b);
  assert((micro&&micro_dispatch(a))||aot_dispatch(a));assert(native_geometry_block(b));cmp(a,b,1,i);
  assert(a->pc==0x80031580&&a->ldreg==2);
  assert((micro&&micro_dispatch(a))||aot_dispatch(a));assert(native_geometry_block(b));cmp(a,b,1,i);total+=2;
 }
 /* Explicit trap entries must not be consumed by the native adapter. */
 static const uint32_t traps[]={0x80030d84,0x80030d9c,0x80030df8,0x80030e10,0x80030ea0,0x80030eb8,0x80030f14,0x80030f2c,0x8003105c,0x80031074,0x800310c8,0x800310e0,0x8003116c,0x80031184,0x800311e0,0x800311f8,0x800315f8,0x80031610,0x8003167c,0x80031694};
 for(unsigned i=0;i<sizeof traps/sizeof *traps;i++){fixture(a,0,i);a->pc=traps[i];memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));assert((micro&&micro_dispatch(b))||aot_dispatch(b));assert(b->stopped&&b->at==traps[i]);guards++;}
 printf("%u comparisons, %u rejected-state checks PASS (%s)\n",total,guards,micro?"micro/AOT":"AOT");free(a);free(b);return 0;}
