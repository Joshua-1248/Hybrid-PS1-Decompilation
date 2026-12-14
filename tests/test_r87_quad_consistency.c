/* Exercise actual GP0 FT4/GT4 DMA submission with missing GTE tags.
 * Partial metadata must never change only one triangle's texture or position. */
#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static H*h; static uint32_t*frame,*baseline;static uint16_t*vr;
static void w(uint32_t a,uint32_t v){writemem(h,a,v,4);assert(!h->stopped);}
static void g0(uint32_t v){w(0x1f801810,v);}static void g1(uint32_t v){w(0x1f801814,v);}
static uint32_t xy(int x,int y){return (uint16_t)x|((uint32_t)(uint16_t)y<<16);}
static void setup(unsigned opt){gpu_reset(h);memset(h->vram,0,sizeof h->vram);memset(h->pc_vertex_tags,0,sizeof h->pc_vertex_tags);h->at=0;h->vblanks=10;pc_options=opt;
 for(int y=0;y<128;y++)for(int x=0;x<128;x++)h->vram[y*1024+640+x]=(uint16_t)(1+(x%30)+((y%31)<<5)+(((x^y)%31)<<10));
 g0(0xe3000000);g0(0xe407ffff);g1(0x08000001);g1(0x03000000);g1(0x07000000|(240u<<10));gpu_color_prepare(h);gpu_window_prepare(h,640,480);}
static void quad(int mask,int depth,int shaded,int semi){const uint32_t a=0x160020;int x[]={110,166,114,163},y[]={70,75,134,126};unsigned op=(shaded?0x3c:0x2c)|(semi?2:0);uint32_t p=a+4;unsigned count=shaded?12:9;
 for(int i=0;i<4;i++){
 if(!i||shaded){w(p,(i?0:op<<24)|0x808080);p+=4;}
 uint32_t raw=xy(x[i],y[i]);if(mask&(1<<i)){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){x[i]+.8,y[i]-.7,1.0/(depth+i*depth/3.0),raw};pc_store_sxy(h,p,12);}else w(p,raw);p+=4;
 w(p,(i==1?0x10au<<16:0)|(i&1?80:0)|(i&2?80<<8:0));p+=4;}
 assert(p==a+4+4*count);h->at=0x80032d9c;w(a,(count<<24)|0xffffff);h->at=0;w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);}
int main(void){h=calloc(1,sizeof *h);frame=malloc(640*480*4);baseline=malloc(640*480*4);vr=malloc(sizeof h->vram);assert(h&&frame&&baseline&&vr);unsigned n=0,changes=0;
 for(int fix=0;fix<2;fix++)for(int hi=0;hi<2;hi++)for(int effect=1;effect<4;effect++)for(int type=0;type<4;type++)for(int depth=1024;depth<=8192;depth*=2){unsigned opt=(fix?PC_GEOMETRY_CRACK_FIX:0)|(hi?PC_WINDOW_3D:0)|(effect&1?PC_NO_WARP:0)|(effect&2?PC_NO_AFFINE:0);int width,height;
 setup(opt);quad(0,depth,type&1,type&2);memcpy(vr,h->vram,sizeof h->vram);if(hi)assert(gpu_window_frame(h,baseline,&width,&height));assert(h->vram[100*1024+130]);
 for(int mask=1;mask<15;mask++){setup(opt);quad(mask,depth,type&1,type&2);int diff=memcmp(vr,h->vram,sizeof h->vram)!=0;if(hi){assert(gpu_window_frame(h,frame,&width,&height));diff|=memcmp(frame,baseline,640*480*4)!=0;}changes+=diff;n++;
#ifndef BASELINE
 assert(!diff);
#endif
 }
 }
 printf("%u partial-tag quad cases, %u inconsistent renders\n",n,changes);
#ifdef BASELINE
 assert(changes);
#endif
 gpu_window_release(h);gpu_color_release(h);free(h);free(vr);free(frame);free(baseline);return 0;}
