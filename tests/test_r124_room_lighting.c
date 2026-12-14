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
static const uint32_t pcs[]={0x80030224,0x8003026c,0x80030284,0x8003029c,0x800302a0,0x800302c8,0x800302d0,0x800302f0,0x80030360,0x80030368,0x80030370,0x80030374,0x8003038c,0x800303ac,0x800303c0,0x800303cc,0x800303d8,0x80030450,0x80030458,0x80030478,0x80030490,0x800304a0,0x800304bc,0x800304fc,0x8003050c,0x80030510,0x80030518,0x80030520,0x80030528,0x8003052c,0x8003055c,0x80030594,0x800305a4,0x800305b0,0x800305c4,0x800307a0,0x80030884,0x80030894,0x800308a4,0x800308b4,0x800308cc,0x800308dc,0x800308f0,0x80030924,0x80030988,0x80030a94,0x80030a10,0x80030bb0,0x80030b70,0x8003093c,0x800309a0,0x80030a2c,0x80030aac,0x80031f84,0x80031fb0,0x80031ff0,0x80032018};
static const unsigned ns[]={18,6,6,1,10,2,8,28,2,2,1,6,8,5,3,3,30,2,8,6,4,7,16,4,1,2,2,2,1,12,14,4,3,5,24,32,4,4,4,6,4,5,13,6,6,6,7,2,16,23,28,26,49,11,16,10,25};
static uint32_t rng=0x122;static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static void w(H*h,uint32_t p,uint32_t v,unsigned n){writemem(h,p,v,n);assert(!h->stopped);}
static uint64_t clockns(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000ull+ts.tv_nsec;}
static void fixture(H*h,unsigned k,unsigned i){
 memset(h,0,sizeof *h);h->limit=1000000;h->steps=123;h->pc=pcs[k];pc_options=(i&1?PC_GEOMETRY_CRACK_FIX:0)|(i&2?PC_NO_AFFINE:0)|(i&4?PC_NO_WARP:0);
 for(unsigned j=1;j<32;j++)h->r[j]=rnd();for(unsigned j=0;j<0x150;j+=4)w(h,0x1f800000+j,rnd(),4);
 uint32_t sp=(i&8)?0x1f800300:0x801ff000,gp=0x80160000,m=0x80161000,e=0x80162000,base=0x800a05c0;
 h->r[28]=gp;h->r[29]=sp;h->r[18]=m;h->r[3]=e;h->r[4]=m+60;h->r[5]=i;h->r[7]=base;h->r[8]=i%4;h->r[9]=i%4+1;h->r[10]=i&16?127:i%5;h->r[11]=base+8;h->r[6]=0;h->r[17]=i%5-1;h->r[22]=0x1f800094;h->r[16]=0x1f8000d4;h->r[19]=m;h->r[30]=0x8008a3f4;
 for(unsigned j=0;j<96;j+=4)w(h,sp+j,rnd(),4);w(h,sp+80,0x801010c8,4);w(h,sp+88,0x80151348,4);
 w(h,0x80156d9c,i&16?1:0,4);w(h,0x80156da4,i&32?480:481,4);w(h,0x8009e980,i&64?16:0,4);w(h,0x801010c8,i&32?65535:2,2);
 w(h,0x8009e860,i&16?0x80170000:0x8016ffff,4);w(h,0x8009e888,0x8016ffff,4);w(h,0x80151348,i&32?0xff:0,1);
 for(unsigned j=0;j<5;j++)w(h,0x801014c8+j*4,rnd(),4);w(h,0x801575a0+208+70,i&32?0x1000:0,2);
 for(unsigned j=0;j<104;j+=4)w(h,m+j,rnd(),4);w(h,m+47,i&16?0:255,1);w(h,m+100,i&16?0:e,4);w(h,e,i&32?0:e+32,4);w(h,e+20,rnd(),2);w(h,e+22,rnd(),2);
 w(h,gp+0x16f4,rnd(),2);w(h,gp+0x1550,i&16?0xffffffff:1,4);w(h,gp+0x1554,i&32?0xffffffff:1,4);w(h,0x8009e824,i%4,2);w(h,0x8009e8c4,rnd(),2);w(h,0x8009e8ca,rnd(),2);w(h,0x8009e8c6,rnd(),2);w(h,0x8009e7b8,rnd(),4);
 for(unsigned j=0;j<10;j++){w(h,base+j*8,e+j*32,4);w(h,base+j*8+4,rnd(),4);}
 if(k==7)h->r[4]=2;
 if((k==11||k==22)&&(i&1)){h->ldreg=k==11?2:6;h->ldval=rnd();}
 if(k==14||k==22||k==23)h->r[3]=e;
 if(k==22){h->r[4]=base;h->r[8]=128;}
 if(k==30){h->r[7]=base;h->r[6]=0;}
 if(k==35)h->r[17]=4;
 if(k==49){h->r[18]=0x80164000;h->r[17]=0x80164004;h->r[21]=0x1f8000f4;h->r[23]=sp+64;w(h,0x80164000,i%4,4);w(h,0x80164004,(i+1)%4,4);}
 if(k>=50&&k<=52){h->r[18]=0x80164000;h->r[17]=0x80164004;h->r[20]=0x1f8000b4;w(h,0x80164000,i%4,4);w(h,0x80164004,(i+1)%4,4);}
 if(k==54){h->r[16]=0x80165000;w(h,0x8009e78c,0x80166000,4);w(h,0x80165000,rnd(),4);w(h,0x80166080,rnd(),4);}
 if(k==56){h->r[29]=sp=(i&8)?0x1f800280:0x801ff000;for(unsigned j=128;j<168;j+=4)w(h,sp+j,rnd(),4);}
 if(k==48){h->r[17]=h->r[30]+(i%5)*4;h->r[18]=0x8008a3f0;}
}
/* Ignore only PCVertex ABI tail padding, not named fields. */
static void clear_vertex_padding(PCVertex*v){size_t off=offsetof(PCVertex,word)+sizeof v->word;memset((unsigned char*)v+off,0,sizeof *v-off);}
static void normalize(H*h){for(unsigned i=0;i<3;i++)clear_vertex_padding(&h->pc_sxy[i]);for(unsigned i=0;i<PC_VERTEX_TAGS;i++)clear_vertex_padding(&h->pc_vertex_tags[i].v);}
static void cmp(H*a,H*b,unsigned k,unsigned i){normalize(a);normalize(b);if(memcmp(a,b,sizeof *a)){fprintf(stderr,"mismatch %08x i=%u pc=%08x/%08x steps=%"PRIu64"/%"PRIu64" at=%08x/%08x\n",pcs[k],i,a->pc,b->pc,a->steps,b->steps,a->at,b->at);for(unsigned j=0;j<32;j++)if(a->r[j]!=b->r[j])fprintf(stderr,"r%u %08x/%08x\n",j,a->r[j],b->r[j]);for(size_t j=0;j<sizeof *a;j++)if(((unsigned char*)a)[j]!=((unsigned char*)b)[j]){fprintf(stderr,"offset %zx %02x/%02x\n",j,((unsigned char*)a)[j],((unsigned char*)b)[j]);break;}abort();}}
int main(void){H*a=calloc(1,sizeof *a),*b=malloc(sizeof *b);assert(a&&b);int micro=getenv("HYBRID_R116_COMPARE_MICRO")!=NULL;unsigned total=0,guards=0;
 for(unsigned k=0;k<sizeof pcs/sizeof *pcs;k++){uint64_t ot=0,nt=0;for(unsigned i=0;i<128;i++){fixture(a,k,i);a->limit=a->steps+ns[k];memcpy(b,a,sizeof *b);uint64_t t=clockns();assert((micro&&micro_dispatch(a))||aot_dispatch(a));ot+=clockns()-t;t=clockns();if(!native_geometry_block(b)){fprintf(stderr,"native rejected %08x i=%u\n",pcs[k],i);abort();}nt+=clockns()-t;cmp(a,b,k,i);assert(a->steps==a->limit);total++;}
 printf("%08x: 128 exact-budget full-state comparisons PASS original_ns=%"PRIu64" native_ns=%"PRIu64"\n",pcs[k],ot,nt);fflush(stdout);
 for(unsigned i=0;i<8;i++){fixture(a,k,i);a->limit=a->steps+ns[k]-1;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b));assert(!memcmp(a,b,sizeof *a));guards++;}}
 /* Rejected pointers and wrong delayed-load registers must be nonmutating. */
 static const unsigned bad[]={0,3,4,7,10,11,12,13,14,15,16,19,20,22,23,29,30,34,35,36,38,39,46,49,50,51,52,53,54,55,56};
 for(unsigned j=0;j<sizeof bad/sizeof *bad;j++){unsigned k=bad[j];fixture(a,k,1);switch(k){case 0:case 3:case 4:case 7:case 19:case 34:case 35:case 53:case 55:case 56:a->r[29]=0;break;case 10:case 12:case 15:case 20:case 39:a->r[18]=0;break;case 11:case 13:case 16:case 36:case 38:a->r[28]=0;break;case 14:case 22:case 23:a->r[3]=0;break;case 29:a->r[6]=0x40000000;break;case 30:a->r[7]=0;break;case 46:a->r[19]=0;break;case 49:a->r[23]=0;break;case 50:case 51:case 52:a->r[16]=0;break;case 54:a->r[16]=0;break;}memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 for(unsigned k=0;k<57;k++){fixture(a,k,0);a->ldreg=9;a->ldval=0x1234;memcpy(b,a,sizeof *b);assert(!native_geometry_block(b)&&!memcmp(a,b,sizeof *a));guards++;}
 printf("%u comparisons, %u rejected-state checks PASS (%s)\n",total,guards,micro?"micro/AOT":"AOT");free(a);free(b);return 0;}
