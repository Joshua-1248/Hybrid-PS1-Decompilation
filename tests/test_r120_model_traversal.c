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
static const uint32_t pcs[]={0x8002a670,0x8002a690,0x8002a71c,0x8002a72c,0x8002a744,0x8002b2e8};
static const unsigned costs[]={8,39,4,6,6,5};
static void fixture(H*a,unsigned k,unsigned f,unsigned i){
 memset(a,0,sizeof *a);pc_options=(f&1?PC_GEOMETRY_CRACK_FIX:0)|(f&2?PC_NO_AFFINE:0)|(f&4?PC_NO_WARP:0);
 for(unsigned j=1;j<32;j++)a->r[j]=rng();a->limit=1000000;a->steps=123;a->pc=pcs[k];mat(a);
 a->r[29]=(i&1)?0x1f8003d0:0x801ff000;a->r[11]=0x1f800020;a->r[30]=0x80161000;a->r[3]=i%256;a->r[19]=0x80168000;
 a->r[22]=i%32;a->r[2]=4*(i%8);a->r[10]=i%16;
 w(a,0x8009e888,i%3?0x80170000:0x80171000,4);w(a,0x8009e860,0x80171000,4);
 for(unsigned j=0;j<8;j++)w(a,0x80011ca0+4*j,0x8002a75c+4*j,4);
 uint32_t face=a->r[30]+28*a->r[3];for(unsigned j=0;j<28;j++)w(a,face+j,rng()&255,1);
 for(unsigned j=0;j<3;j++)w(a,face+j,(rng()>>16)%248,1);
 for(unsigned j=0;j<248;j++)w(a,0x1f800020+4*j,rng(),4);
 w(a,a->r[29]+16,i%3==0?0:i%3==1?1:0xffffffff,4);w(a,a->r[29]+24,i%2?7:15,4);w(a,a->r[19],i%3?i%255:255,1);
}
static void compare(H*a,H*b,unsigned k,unsigned f,unsigned i){
 normalize(a);normalize(b);if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch k=%u f=%u i=%u PC=%x/%x steps=%"PRIu64"/%"PRIu64"\n",k,f,i,a->pc,b->pc,a->steps,b->steps);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"reg %u %x/%x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"first byte offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;
 for(unsigned k=0;k<6;k++){uint64_t orig=0,nat=0;uint32_t dst[16]={0};unsigned counts[16]={0};
 for(unsigned f=0;f<8;f++)for(unsigned i=0;i<128;i++){fixture(a,k,f,i);memcpy(b,a,sizeof *b);uint64_t t=ns();assert(compare_original(a,micro));orig+=ns()-t;t=ns();assert(native_geometry_block(b));nat+=ns()-t;compare(a,b,k,f,i);unsigned j=0;while(j<16&&counts[j]&&dst[j]!=a->pc)j++;if(j<16){dst[j]=a->pc;counts[j]++;}}
 printf("traversal block %u: 1024 full-state comparisons passed (%s), original_ns=%"PRIu64" native_ns=%"PRIu64"\n",k,micro?"micro/AOT":"AOT",orig,nat);assert(counts[0]&&counts[1]);for(unsigned j=0;j<16&&counts[j];j++)printf("branch %08x=%u\n",dst[j],counts[j]);}
 for(unsigned k=0;k<6;k++)for(unsigned i=0;i<32;i++){fixture(a,k,i&7,i);a->limit=a->steps+costs[k]-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));a->limit++;memcpy(b,a,sizeof *b);assert(compare_original(a,micro));assert(native_geometry_block(b));compare(a,b,k,i&7,i);assert(a->steps==a->limit);}
 puts("192 exact-budget comparisons and 192 one-step-short guards passed");
 unsigned guards=0;for(unsigned k=0;k<6;k++)for(unsigned j=0;j<5;j++){fixture(a,k,0,0);switch(j){case 0:a->irq_active=1;break;case 1:a->ldreg=2;break;case 2:a->boot_phase=1;break;case 3:a->stopped=1;break;case 4:a->r[0]=1;break;}memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}
 for(unsigned j=0;j<9;j++){unsigned k=j<5?1:j==5?2:j==6?3:j==7?4:5;fixture(a,k,0,0);switch(j){case 0:a->r[3]=256;break;case 1:a->r[11]=0;break;case 2:a->r[29]=0;break;case 3:a->r[30]=0xffffffff;break;case 4:w(a,a->r[30]+28*a->r[3],248,1);break;case 5:a->r[29]=0;break;case 6:a->r[29]=0;break;case 7:a->r[2]=29;break;case 8:a->r[19]=0;break;}memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}
 printf("%u invalid state guards passed\n",guards);free(a);free(b);return 0;}
