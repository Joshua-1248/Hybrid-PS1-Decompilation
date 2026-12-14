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
#include <stddef.h>
/* PCVertex has ABI tail padding; compare all named state, not indeterminate padding. */
static void clear_vertex_padding(PCVertex*v){size_t off=offsetof(PCVertex,word)+sizeof v->word;memset((unsigned char*)v+off,0,sizeof *v-off);}
static void normalize(H*h){for(unsigned i=0;i<3;i++)clear_vertex_padding(&h->pc_sxy[i]);for(unsigned i=0;i<PC_VERTEX_TAGS;i++)clear_vertex_padding(&h->pc_vertex_tags[i].v);}
static uint32_t seed=0x116;static uint32_t rng(void){seed=seed*1664525u+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t x,unsigned n){writemem(h,a,x,n);assert(!h->stopped);}
static void mat(H*h){for(unsigned i=0;i<8;i++)gte_write(h,i,1,i==0||i==2||i==4?4096:i==7?700:0);gte_write(h,24,1,160u<<16);gte_write(h,25,1,120u<<16);gte_write(h,26,1,256);}
static uint64_t ns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000ull+ts.tv_nsec;}
static int compare_original(H*h,int micro){return (micro&&micro_dispatch(h))||aot_dispatch(h);}
static const uint32_t pcs[]={0x8002a910,0x8002aab4,0x8002aed4,0x8002b0a8};
static void fixture(H*a,unsigned k,unsigned f){
 memset(a,0,sizeof *a);pc_options=(f&1?PC_GEOMETRY_CRACK_FIX:0)|(f&2?PC_NO_AFFINE:0)|(f&4?PC_NO_WARP:0);
 for(unsigned j=1;j<32;j++)a->r[j]=rng();a->limit=1000000;a->steps=123;a->pc=pcs[k];mat(a);
 a->r[29]=0x1f800380;a->r[24]=0x80160000;a->r[18]=0x80160000;a->r[9]=0x80161000;a->r[11]=0x1f800020;
 a->r[7]=rng()%200;a->r[6]=rng()%200;a->r[25]=rng()%200;a->r[17]=rng()%200;
 a->r[15]=0xffffff;a->r[16]=0xff000000;
 w(a,0x8009e888,0x80170000,4);w(a,0x8009e78c,0x80172000,4);w(a,0x80172080,rng(),4);
 for(unsigned j=0;j<8;j++){w(a,0x80160000+4*j,rng(),4);w(a,0x80161000+4*j,rng(),4);}
 for(unsigned j=0;j<248*3;j++)w(a,0x80160000+4*j,rng(),4);
 for(unsigned j=0;j<16;j++)w(a,0x80170000+4*j,rng(),4);
 for(unsigned j=0;j<248;j++)w(a,0x1f800020+4*j,rng(),4);
}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;
 for(unsigned k=0;k<4;k++){uint64_t orig=0,nat=0;
 for(unsigned f=0;f<8;f++)for(unsigned i=0;i<256;i++){fixture(a,k,f);memcpy(b,a,sizeof *b);uint64_t t=ns();if(i&1){assert(native_geometry_block(b));nat+=ns()-t;t=ns();assert(compare_original(a,micro));orig+=ns()-t;}else{assert(compare_original(a,micro));orig+=ns()-t;t=ns();assert(native_geometry_block(b));nat+=ns()-t;}normalize(a);normalize(b);if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch k=%u f=%u i=%u PC=%x/%x steps=%"PRIu64"/%"PRIu64"\n",k,f,i,a->pc,b->pc,a->steps,b->steps);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"reg %u %x/%x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"first byte offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}return 2;}}
 printf("model block %u: 2048 full-state comparisons passed (%s), original_ns=%"PRIu64" native_ns=%"PRIu64"\n",k,micro?"micro/AOT":"AOT",orig,nat);}
 unsigned rejected=0;for(unsigned k=0;k<4;k++)for(unsigned j=0;j<18;j++){fixture(a,k,7);switch(j){case 0:a->r[24]++;break;case 1:a->r[9]=0x80170000;break;case 2:a->r[7]=248;break;case 3:a->r[11]=0;break;case 4:w(a,0x8009e888,0x8002a75c,4);break;case 5:w(a,0x8009e78c,0x8016ff80,4);break;case 6:a->limit=a->steps+1;break;case 7:a->ldreg=2;break;case 8:a->irq_active=1;break;case 9:a->boot_phase=1;break;case 10:w(a,0x8009e888,0x8009e888,4);break;case 11:a->r[9]=0x1f8003fc;break;case 12:a->r[24]=0x80170000-6-12*(a->r[7]&255);break;case 13:a->r[29]=0x1f800020+4*a->r[7];break;case 14:a->r[29]=0x8009e888;break;case 15:a->r[24]=0xffffffff;break;case 16:a->r[29]=0x8002a910;break;case 17:a->limit=a->steps+100;break;}memcpy(b,a,sizeof *b);assert(!native_geometry_block(a));assert(!memcmp(a,b,sizeof *a));rejected++;}
 printf("%u rejected model states left unchanged\n",rejected);
 static const unsigned counts[]={105,132,117,144};
 for(unsigned k=0;k<4;k++)for(unsigned i=0;i<64;i++){
  fixture(a,k,i&7);unsigned cost=counts[k]+9*(3+(k&1));
  /* The original masks all four indices to eight bits before using them. */
  static const unsigned regs[]={7,6,25,17};for(unsigned j=0;j<4;j++)a->r[regs[j]]|=rng()&0xffffff00u;
  if(i&1)a->r[6]=a->r[7]; /* Repeated normal/vertex index. */
  a->limit=a->steps+cost-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));
  a->limit++;memcpy(b,a,sizeof *b);assert(compare_original(a,micro));assert(native_geometry_block(b));normalize(a);normalize(b);assert(!memcmp(a,b,sizeof *a));assert(a->steps==a->limit);
 }
 puts("256 exact-budget and masked/repeated index comparisons passed; 256 one-step-short guards passed");free(a);free(b);return 0;}
