/* Full block-state comparison against original generated AOT, not just pixels. */
#define _POSIX_C_SOURCE 200809L
#include "native_geometry_blocks.h"
#include "micro_dispatch.h"
#include <time.h>
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
static uint32_t seed=0x116;static uint32_t rng(void){seed=seed*1664525u+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t x,unsigned n){writemem(h,a,x,n);assert(!h->stopped);}
static void mat(H*h){for(unsigned i=0;i<8;i++)gte_write(h,i,1,i==0||i==2||i==4?4096:i==7?700:0);gte_write(h,24,1,160u<<16);gte_write(h,25,1,120u<<16);gte_write(h,26,1,256);}
static uint64_t ns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000ull+ts.tv_nsec;}
static int compare_original(H*h,int micro){return (micro&&micro_dispatch(h))||aot_dispatch(h);}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;for(unsigned k=0;k<5;k++){uint64_t t_original=0,t_native=0;
 for(unsigned f=0;f<8;f++)for(unsigned i=0;i<256;i++){
 memset(a,0,sizeof *a);pc_options=(f&1?PC_GEOMETRY_CRACK_FIX:0)|(f&2?PC_NO_AFFINE:0)|(f&4?PC_NO_WARP:0);for(unsigned j=1;j<32;j++)a->r[j]=rng();a->limit=1000000;a->steps=123;a->r[29]=0x801ff000;a->r[28]=0x8009d054;a->r[11]=0x1f800020;mat(a);
 for(unsigned j=0;j<32;j++)w(a,0x80160000+4*j,rng(),4);
 for(unsigned j=0;j<8;j++)w(a,0x8009fc48+4*j,rng(),4);
 w(a,0x801ff010,1+i%9,4);
 if(k==0){a->pc=0x8002a46c;a->r[24]=0x80160000;a->r[3]=0x8009fc40+8*(i%5);}
 if(k==1){a->pc=0x8002a52c;a->r[3]=0x8009fc48;a->r[4]=0x1f800014+12*(i%5);}
 if(k==2){a->pc=0x800306c0;a->r[17]=i%4;a->r[5]=0x80160000+8*(i%4);a->r[8]=0x1f80008c;a->r[22]=0x1f800094;a->r[6]=0x1f800000+8*(i%4);a->r[7]=0x1f8000f4+4*(i%4);w(a,0x8009e8c4,rng(),2);w(a,0x8009e8ca,rng(),2);}
 if(k>=3){a->pc=k==3?0x80032b6c:0x80032bdc;a->r[18]=0x80160000;a->r[6]=0x80161000;a->r[7]=0x80170000;a->r[8]=0x40000;a->r[5]=a->r[29]+56;w(a,0x8009e888,0x80170000,4);w(a,0x80161000,rng(),4);w(a,0x8009e84c,rng(),4);w(a,0x8009e972,rng(),2);w(a,a->r[28]+0x191c,rng(),2);for(unsigned j=0;j<4;j++)w(a,0x80160004+8*j,100+(i%10)*100+j*3,2);}
 memcpy(b,a,sizeof *b);uint64_t start=ns();if(i&1){assert(native_geometry_block(b));t_native+=ns()-start;start=ns();assert(compare_original(a,micro));t_original+=ns()-start;}else{assert(compare_original(a,micro));t_original+=ns()-start;start=ns();assert(native_geometry_block(b));t_native+=ns()-start;}if(memcmp(a,b,sizeof *a)){fprintf(stderr,"block=%u options=%u case=%u pc %x/%x steps %"PRIu64"/%"PRIu64"\n",k,f,i,a->pc,b->pc,a->steps,b->steps);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"reg %u: %x/%x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"first byte difference %zu: %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}return 2;}
 /* Budget, pending load, and interrupt state all defer to original dispatch. */
 b->pc=k==0?0x8002a46c:k==1?0x8002a52c:k==2?0x800306c0:k==3?0x80032b6c:0x80032bdc;b->limit=b->steps+1;assert(!native_geometry_block(b));b->limit=1000000;b->ldreg=2;assert(!native_geometry_block(b));b->ldreg=0;b->irq_active=1;assert(!native_geometry_block(b));
 }
 printf("block %u: 2048 complete-state comparisons passed (%s), original_ns=%"PRIu64" native_ns=%"PRIu64"\n",k,micro?"micro/AOT":"AOT",t_original,t_native);}
 free(a);free(b);return 0;}
