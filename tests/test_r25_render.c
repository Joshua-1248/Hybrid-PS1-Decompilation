#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <inttypes.h>
static H*h;
static uint32_t rng=0x98284a21;
static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng>>8;}
static void g0(uint32_t v){writemem(h,0x1f801810,v,4);assert(!h->stopped);}
static void g1(uint32_t v){writemem(h,0x1f801814,v,4);assert(!h->stopped);}
static uint32_t xy(int x,int y){return (uint16_t)x|((uint32_t)(uint16_t)y<<16);}
static uint64_t hash(const void*p,size_t n){const unsigned char*s=p;uint64_t z=1469598103934665603ull;while(n--)z=(z^*s++)*1099511628211ull;return z;}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static void frame(int flags,int loops,int mode){
 pc_options=PC_WINDOW_3D|flags;gpu_reset(h);rng=0x98284a21;for(int y=0;y<512;y++)for(int x=0;x<1024;x++)h->vram[y*1024+x]=(uint16_t)rnd();
 g0(0xe3000000);g0(0xe407ffff);g0(0xe100030a);g1(0x03000000);if(mode)g1(0x08000001);if(mode==2)g1(0x05000000|900u|(400u<<10));g1(0x07000000|(240u<<10));gpu_color_prepare(h);gpu_window_prepare(h,1920,1440);
 uint32_t*out=calloc(1920*1440,4);assert(out);int w,ht;double start=now();
 for(int f=0;f<loops;f++){
  g0(0xe6000000);g0(0x60010013);g0(0);g0(xy(256,240));
  for(int i=0;i<90;i++){
   int x=(int)(rnd()%310)-30,y=(int)(rnd()%280)-30;
   int x1=x+(int)(rnd()%100)-40,y1=y+(int)(rnd()%130)-60;
   int x2=x+(int)(rnd()%110)-40,y2=y+(int)(rnd()%130)-60;
   g0(0xe6000000|(i%4==0?2:0));
   if(i%3==0){g0(0x34000000|(rnd()&0xffffff));g0(xy(x,y));g0(0x00600000|(rnd()&0xffff));g0(rnd()&0xffffff);g0(xy(x1,y1));g0(0x010a0000|(rnd()&0xffff));g0(rnd()&0xffffff);g0(xy(x2,y2));g0(rnd()&0xffff);}
   else if(i%3==1){g0(0x30000000|(rnd()&0xffffff));g0(xy(x,y));g0(rnd()&0xffffff);g0(xy(x1,y1));g0(rnd()&0xffffff);g0(xy(x2,y2));}
   else{g0((i%2?0x64000000:0x66000000)|(rnd()&0xffffff));g0(xy(x,y));g0(0x00600000|(rnd()&0xffff));g0(xy(48,36));}
  }
  assert(gpu_window_frame(h,out,&w,&ht)&&w==1920&&ht==1440);
 }
 printf("flags=%x native=%016"PRIx64" high=%016"PRIx64" seconds=%.6f\n",flags,hash(h->vram,sizeof h->vram),hash(out,(size_t)w*ht*4),now()-start);
 free(out);gpu_window_release(h);gpu_color_release(h);
}
int main(int argc,char**argv){h=calloc(1,sizeof *h);assert(h);int loops=argc>1?atoi(argv[1]):4;int mode=argc>2?atoi(argv[2]):0;frame(0,loops,mode);frame(PC_TRUE_COLOR,loops,mode);free(h);return 0;}
