#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <inttypes.h>
#include <time.h>
#ifndef R48_GPU_SOURCE
#define R48_GPU_SOURCE "../src/gpu.c"
#endif
#include R48_GPU_SOURCE
#include "gl_high_mask_pack.h"
static uint32_t rng=480177;
static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static uint64_t hash48(const void*buf,size_t n){const unsigned char*p=buf;uint64_t h=1469598103934665603ull;for(size_t i=0;i<n;i++)h=(h^p[i])*1099511628211ull;return h;}
static double now48(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec*1e-9;}
static void cmd(H*h,uint32_t c){gp0(h,c,(PCVertex){0});assert(!h->stopped);}
static uint32_t xy48(unsigned x,unsigned y){return x|(y<<16);}
static void fill48(H*h,unsigned x,unsigned y,unsigned w,unsigned ht,uint32_t rgb){cmd(h,0x02000000|rgb);cmd(h,xy48(x,y));cmd(h,xy48(w,ht));}
static void copy48(H*h,unsigned x,unsigned y,unsigned dx,unsigned dy,unsigned w,unsigned ht,unsigned m){cmd(h,0xe6000000|m);cmd(h,0x80000000);cmd(h,xy48(x,y));cmd(h,xy48(dx,dy));cmd(h,xy48(w,ht));}
static void setup48(H*h,int scale,int color){gpu_window_release(h);gpu_color_release(h);pc_options=0;gpu_reset(h);for(unsigned i=0;i<1024u*512u;i++)h->vram[i]=(uint16_t)(rnd()>>16);h->gpu_status=(h->gpu_status&~(3u<<17))|(1u<<17);h->gpu_display[2]=240u<<10;pc_options=(scale?PC_WINDOW_3D:0)|(color?PC_TRUE_COLOR:0);gpu_color_prepare(h);if(scale)gpu_window_prepare(h,320*scale,240*scale);}
static void snapshot48(H*h,int scale,int color,int seq){size_t n=(size_t)high.w*high.ht;printf("case %d %d %d native=%016"PRIx64" color=%016"PRIx64" high=%016"PRIx64" rgb=%016"PRIx64"\n",scale,color,seq,hash48(h->vram,sizeof h->vram),color_px?hash48(color_px,1024u*512u*4):0,high.px?hash48(high.px,n*2):0,high.rgb?hash48(high.rgb,n*4):0);}
static void mask_test(void){uint16_t src[8192];uint32_t a[260],b[260];for(unsigned i=0;i<8192;i++)src[i]=(uint16_t)(rnd()>>16);for(int t=0;t<20000;t++){size_t start=rnd()%96,n=rnd()%8193;for(int k=0;k<260;k++)a[k]=b[k]=rnd()&0x11111111;for(size_t i=0;i<n;i++)if(src[i]&0x8000)b[(start+i)>>5]|=UINT32_C(1)<<((start+i)&31);glh_pack_mask(a,start,src,n);assert(!memcmp(a,b,sizeof a));}puts("20000 packed mask comparisons PASS");}
int main(void){H*h=calloc(1,sizeof *h);assert(h);mask_test();for(int scale=0;scale<=6;scale+=2)for(int color=0;color<2;color++){setup48(h,scale,color);for(int m=0;m<4;m++){cmd(h,0xe6000000|m);fill48(h,1008,503,37,23,0x26a785);fill48(h,15,3,1023,13,0xd91f3a);fill48(h,15,3,0,12,0xffeedd);copy48(h,1003,505,1015,510,73,21,m);copy48(h,1015,510,1003,505,73,21,m);copy48(h,19,20,29,21,303,43,m);copy48(h,1021,508,3,1,0,9,m);snapshot48(h,scale,color,m);} }
 for(int color=0;color<2;color++){setup48(h,6,color);double times[3];for(int rep=0;rep<3;rep++){double t=now48();for(int i=0;i<30;i++){fill48(h,0,0,320,240,(unsigned)i*0x12345);copy48(h,0,0,320,240,320,240,0);}times[rep]=now48()-t;}for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(times[i]>times[j]){double t=times[i];times[i]=times[j];times[j]=t;}printf("fill-copy color=%d pairs_per_sec=%.3f ms=%.3f\n",color,30/times[1],1000*times[1]/30);snapshot48(h,6,color,9);}
 gpu_window_release(h);gpu_color_release(h);free(h);return 0;}
