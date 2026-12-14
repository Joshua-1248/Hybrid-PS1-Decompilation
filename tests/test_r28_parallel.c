/* Compare full-resolution output against the previous serial renderer, and
 * between worker counts. Includes genuine GTE packet tags and all optional
 * perspective/subpixel/crack paths, dither, mask, blending and VRAM wrapping. */
#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static H*h;
static void w(uint32_t a,uint32_t v){writemem(h,a,v,4);assert(!h->stopped);}
static void g0(uint32_t v){w(0x1f801810,v);}
static void g1(uint32_t v){w(0x1f801814,v);}
static uint32_t xy(int x,int y){return (uint16_t)x|((uint32_t)(uint16_t)y<<16);}
static uint64_t hash(const void*p,size_t n){const unsigned char*s=p;uint64_t z=1469598103934665603ull;while(n--)z=(z^*s++)*1099511628211ull;return z;}
static void packet(int semi,int flip){
 uint32_t a=0x160020;w(a,0x09ffffff);w(a+4,(semi?0x36000000u:0x34000000u)|0x9d7040u);
 uint32_t raw[3]={xy(8,12),xy(310,25),xy(40,237)};
 for(int i=0;i<3;i++){
  uint32_t p=a+8+12*i;
  if(i)w(p-4,i==1?0x20f080:0x9070f0);
  h->gte_data[12+i]=raw[i];h->pc_sxy[i]=(PCVertex){(i==0?8:i==1?310:40)+.375,(i==0?12:i==1?25:237)+.625,i==1?.25:1,raw[i]};
  if(flip)h->pc_sxy[i].x+=.25;
  pc_store_sxy(h,p,12+i);assert((pc_vertex_read(h,p,raw[i]).invz>0)==!!(pc_options&(PC_NO_AFFINE|PC_NO_WARP|PC_GEOMETRY_CRACK_FIX)));
  w(p+4,i==1?0x010a00c8:i==2?0xc800:0);
 }
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
static void run(unsigned options){
 pc_options=PC_WINDOW_3D|options;gpu_reset(h);memset(h->vram,0,sizeof h->vram);
 for(int y=0;y<256;y++)for(int x=0;x<256;x++)h->vram[y*1024+640+x]=(x+y)%11?((x&31)|((y&31)<<5)|(((x^y)&31)<<10)|((x&8)?0x8000:0)):0;
 g0(0xe3000000);g0(0xe407ffff);g0(0xe100030a);g1(0x08000001);g1(0x03000000);g1(0x07000000|(240u<<10));
 gpu_color_prepare(h);gpu_window_prepare(h,1920,1440);
 g0(0x60010203);g0(xy(0,0));g0(xy(320,240));
 g0(0xe6000000);packet(0,0);g0(0xe6000001);packet(1,1);g0(0xe6000002);packet(0,1);
 uint32_t*out=calloc(1920u*1440u,4);assert(out);int width,height;
 assert(gpu_window_frame(h,out,&width,&height)&&width==1920&&height==1440);
 printf("options=%08x native=%016"PRIx64" frame=%016"PRIx64" ",options,hash(h->vram,sizeof h->vram),hash(out,(size_t)width*height*4));
 g1(0x05000000|900u|(400u<<10));assert(gpu_window_frame(h,out,&width,&height)&&width==1920&&height==1440);
 printf("wrapped=%016"PRIx64"\n",hash(out,(size_t)width*height*4));
 free(out);gpu_window_release(h);gpu_color_release(h);
}
int main(void){h=calloc(1,sizeof *h);assert(h);for(int i=0;i<16;i++){unsigned f=(i&1?PC_NO_AFFINE:0)|(i&2?PC_NO_WARP:0)|(i&4?PC_GEOMETRY_CRACK_FIX:0)|(i&8?PC_TRUE_COLOR:0);run(f);}free(h);return 0;}
