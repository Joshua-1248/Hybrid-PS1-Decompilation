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
static const uint32_t pcs[]={0x80030bb8,0x80030bcc,0x80030bf8,0x80030c10,0x80030c74,0x80030ca0,0x80030cb8,0x80030d4c,0x80030d64,0x80030d88,0x80030d94,0x80030da0,0x80030dd4,0x80030de0,0x80030dfc,0x80030e08,0x80030e14,0x80030e68,0x80030e80,0x80030ea4,0x80030eb0,0x80030ebc,0x80030ef0,0x80030efc,0x80030f18,0x80030f24,0x80030f30,0x80030624,0x80030654,0x80030670};
static const unsigned ns[]={5,11,6,25,11,6,37,6,8,3,2,13,3,6,3,2,21,6,8,3,2,13,3,6,3,2,7,12,7,20};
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
 h->r[18]=0x80161000;h->r[5]=0x8009e5b8;h->r[3]=i%256*2;h->r[4]=i;h->r[6]=0x1f8000b4;
 if(k==28)h->r[5]=0x1f800094;
 if((k==3||k==6)&&(i&1)){h->r[28]=0x8009d054;h->r[2]=0x80162000;}
 w(h,h->r[28]+0x1564,((k==3||k==6)&&(i&1))?0x80162100:0x80162000,4);w(h,0x80161000+36,i,1);w(h,0x80161000+37,255-i,1);
 for(unsigned j=0;j<14;j+=2)w(h,0x80162000+j,rnd(),2);
 for(unsigned j=0;j<5;j++)w(h,0x801014c8+j*4,rnd(),4);
 if(k==9||k==14||k==19||k==24)h->r[5]=i&1?UINT32_MAX:1;
 if(k==10||k==15||k==20||k==25)h->r[k==25?2:3]=i&1?h->r[1]:~h->r[1];
 if(k==13||k==23||k==26)h->r[5]=i%4?rnd():0;
 if(k==8||k==18){if(i%8==0){w(h,0x1f800138,0,4);}else if(i%8==1){w(h,0x1f800138,UINT32_MAX,4);w(h,0x1f800000+(k==8?0x40:0x48),0x80000000u,4);}}
 if((k==13||k==23)&&i%8==1){h->r[5]=UINT32_MAX;w(h,0x1f800000+(k==13?0x44:0x4c),0x80000000u,4);}

}
static void cmp(H*a,H*b,unsigned k,unsigned i){if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch %08x i=%u pc=%08x/%08x steps=%"PRIu64"/%"PRIu64" at=%08x/%08x\n",pcs[k],i,a->pc,b->pc,a->steps,b->steps,a->at,b->at);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"r%u %08x/%08x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;unsigned total=0,guards=0;
 for(unsigned k=0;k<sizeof pcs/sizeof *pcs;k++){uint64_t ot=0,nt=0;for(unsigned i=0;i<256;i++){fixture(a,k,i);a->limit=a->steps+ns[k];memcpy(b,a,sizeof *b);uint64_t t=clockns();assert((micro&&micro_dispatch(a))||aot_dispatch(a));ot+=clockns()-t;t=clockns();assert(native_geometry_block(b));nt+=clockns()-t;cmp(a,b,k,i);assert(a->steps==a->limit);total++;}
 printf("%08x: 256 exact-budget full-state comparisons PASS original_ns=%"PRIu64" native_ns=%"PRIu64"\n",pcs[k],ot,nt);
 for(unsigned i=0;i<8;i++){fixture(a,k,i);a->limit=a->steps+ns[k]-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}}

 for(unsigned k=0;k<30;k++){if(k!=0&&k!=1&&k!=3&&k!=4&&k!=6&&k!=27&&k!=28)continue;fixture(a,k,0);if(k==0)a->r[18]=0;else if(k==1||k==4)a->r[3]=0x70000000;else if(k==3||k==6)w(a,a->r[28]+0x1564,0x1f801000,4);else if(k==27)a->r[18]=0;else a->r[5]=0;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 printf("%u comparisons, %u rejected-state checks PASS (%s)\n",total,guards,micro?"micro/AOT":"AOT");free(a);free(b);return 0;}
