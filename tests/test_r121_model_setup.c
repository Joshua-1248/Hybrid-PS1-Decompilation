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
#include "render_distance.h"
static const uint32_t pcs[]={0x8002a304,0x8002a34c,0x8002a370,0x8002a3ac,0x8002a3cc,0x8002a404,0x8002a408,0x8002a4b4,0x8002a578,0x8002a5cc,0x8002a5d0,0x8002a5dc,0x8002a5e0,0x8002a61c,0x8002a62c,0x8002a640,0x8002a64c,0x8002a664,0x8002b2fc};
static const unsigned costs[]={18,9,15,8,14,1,25,30,21,1,3,1,15,4,5,3,6,3,12};
static void fixture(H*a,unsigned k,unsigned f,unsigned i){
 memset(a,0,sizeof *a);pc_options=(f&1?PC_GEOMETRY_CRACK_FIX:0)|(f&2?PC_NO_AFFINE:0)|(f&4?PC_NO_WARP:0);
 pc_draw_distance=1+i%5;pc_fog_distance=1+(i/5)%5;
 for(unsigned j=1;j<32;j++)a->r[j]=rng();a->limit=1000000;a->steps=123;a->pc=pcs[k];mat(a);
 uint32_t sp=i&1?0x1f800380:0x801ff000,m=0x80160000,vec=0x80161000,matrix=0x80162000,frames=0x80163020,lists=0x80164080,list=0x80165000,prim=0x80166000,table=0x80167000;
 a->r[29]=sp;a->r[6]=m;a->r[9]=vec;a->r[5]=matrix;a->r[19]=list;a->r[15]=i%7-3;a->r[22]=i%8;a->r[7]=(i%6==0?0x8000:i%6==1?32767:i%6==2?0xffff:i%6==3?16384:i%6==4?6400:0);a->r[4]=i%2?128:0;a->r[8]=i%3?255:256;a->r[10]=i%2?256:0;a->r[12]=i%3?255:0;a->r[2]=i%3?200u<<16:0;a->r[3]=i%2?0:255;
 for(unsigned j=0;j<32;j+=4){w(a,matrix+j,rng(),4);w(a,0x801014c8+j,rng(),4);}for(unsigned j=0;j<12;j+=4)w(a,vec+j,rng(),4);
 for(unsigned j=0;j<68;j+=4)w(a,sp+j,rng(),4);
 w(a,m+1,i%256,1);w(a,m+4,rng(),2);w(a,m+6,rng(),2);w(a,m+8,rng(),4);w(a,m+12,frames,4);w(a,m+16,table,4);w(a,m+20,lists,4);
 for(int j=-3;j<=3;j++)w(a,frames+4*j,0x80169000,4);
 for(int j=-24;j<=31;j++)w(a,lists+4*j,list,4);
 for(unsigned j=0;j<256;j++)w(a,table+4*j,prim,4);
 w(a,list,i%3?i%255:255,1);w(a,prim+23,i%2?255:0,1);
 if(k==0){w(a,sp+16,rng(),4);w(a,sp+20,vec,4);w(a,sp+24,matrix,4);}
 if(k==3){a->r[6]=i%128;w(a,0x801018d8+4*a->r[6],i%2?m:0,4);}
 if(k==4){a->r[3]=rng();w(a,matrix+24,i%2?0:0x40000000,4);}
 if(k==7)a->r[11]=0x1f800020;
 if(k==12){a->r[10]=i%2?0:256;}
 if(k==16)a->r[4]=255;
}
static void compare(H*a,H*b,unsigned k,unsigned f,unsigned i){
 normalize(a);normalize(b);if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch k=%u f=%u i=%u PC=%x/%x steps=%"PRIu64"/%"PRIu64"\n",k,f,i,a->pc,b->pc,a->steps,b->steps);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"reg %u %x/%x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"first byte offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;
 for(unsigned k=0;k<19;k++){uint64_t orig=0,nat=0;uint32_t dst[8]={0};unsigned counts[8]={0};
 for(unsigned f=0;f<8;f++)for(unsigned i=0;i<64;i++){fixture(a,k,f,i);memcpy(b,a,sizeof *b);uint64_t t=ns();assert(compare_original(a,micro));orig+=ns()-t;t=ns();assert(native_geometry_block(b));nat+=ns()-t;compare(a,b,k,f,i);unsigned j=0;while(j<8&&counts[j]&&dst[j]!=a->pc)j++;if(j<8){dst[j]=a->pc;counts[j]++;}}
 printf("model setup block %08x: 512 full-state comparisons passed (%s), original_ns=%"PRIu64" native_ns=%"PRIu64"\n",pcs[k],micro?"micro/AOT":"AOT",orig,nat);for(unsigned j=0;j<8&&counts[j];j++)printf("branch %08x=%u\n",dst[j],counts[j]);}
 for(unsigned k=0;k<19;k++)for(unsigned i=0;i<16;i++){fixture(a,k,i&7,i);a->limit=a->steps+costs[k]-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));a->limit++;memcpy(b,a,sizeof *b);assert(compare_original(a,micro));assert(native_geometry_block(b));compare(a,b,k,i&7,i);assert(a->steps==a->limit);}
 puts("304 exact-budget comparisons and 304 one-step-short guards passed");
 unsigned guards=0;for(unsigned k=0;k<19;k++)for(unsigned j=0;j<5;j++){fixture(a,k,0,0);switch(j){case 0:a->irq_active=1;break;case 1:a->ldreg=2;break;case 2:a->boot_phase=1;break;case 3:a->stopped=1;break;case 4:a->r[0]=1;break;}memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}
 static const unsigned bad[]={0,1,2,4,6,7,8,12,14,15,16,18};for(unsigned i=0;i<sizeof bad/sizeof *bad;i++){unsigned k=bad[i];fixture(a,k,0,0);switch(k){case 0:case 14:case 15:case 18:a->r[29]=0;break;case 1:case 2:a->r[9]=0;break;case 4:case 6:case 7:case 8:case 12:case 16:a->r[6]=0;break;}memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}
 printf("%u invalid state guards passed\n",guards);free(a);free(b);return 0;}
