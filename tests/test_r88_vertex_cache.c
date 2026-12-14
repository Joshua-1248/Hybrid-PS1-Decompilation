/* Reproduce the direct-mapped cache collision that can switch a static
 * textured wall from perspective to affine between frames. The GPU packet
 * words and coordinates are held fixed. No unrelated geometry is drawn. */
#define main old_quad_main
#include "test_r87_quad_consistency.c"
#undef main
#include "vertex_cache.h"
static uint32_t collide(uint32_t a){for(uint32_t b=0x150000;b<0x180000;b+=4)if(b!=a&&vertex_hash(a)==vertex_hash(b))return b;abort();}
static void collision_tag(uint32_t a){uint32_t raw=xy(10,10);h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){10.1,10.2,1.0/512,raw};pc_store_sxy(h,a,12);}
static void emit(int mask,int noise,int badraw){const uint32_t a=0x160020;uint32_t p=a+4;int x[]={110,166,114,163},y[]={70,75,134,126};uint32_t tagaddrs[4];for(int i=0;i<4;i++){
 if(!i){w(p,0x2c808080);p+=4;}uint32_t raw=xy(x[i],y[i]);if(badraw&&i==3)raw|=0x0800u;tagaddrs[i]=p;
 if(mask&(1<<i)){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){x[i]+.8,y[i]-.7,1.0/(1024+i*1024/3.0),raw};pc_store_sxy(h,p,12);}else w(p,raw);p+=4;w(p,(i==1?0x10au<<16:0)|(i&1?80:0)|(i&2?80<<8:0));p+=4;}
 if(noise)collision_tag(collide(tagaddrs[0]));
 h->at=0x80032d9c;w(a,(9<<24)|0xffffff);h->at=0;w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
int main(void){h=calloc(1,sizeof *h);frame=malloc(640*480*4);baseline=malloc(640*480*4);vr=malloc(sizeof h->vram);assert(h&&frame&&baseline&&vr);unsigned stable=0,bad=0,collision_diff=0,raw_diff=0;
 for(int fix=0;fix<2;fix++)for(int hi=0;hi<2;hi++)for(int effect=1;effect<4;effect++){
  unsigned opt=(fix?PC_GEOMETRY_CRACK_FIX:0)|(hi?PC_WINDOW_3D:0)|(effect&1?PC_NO_WARP:0)|(effect&2?PC_NO_AFFINE:0);int width,height;
  setup(opt);emit(15,0,0);memcpy(vr,h->vram,sizeof h->vram);if(hi)assert(gpu_window_frame(h,baseline,&width,&height));
  for(int j=0;j<4;j++){setup(opt);emit(15,1,0);int d=memcmp(vr,h->vram,sizeof h->vram)!=0;if(hi){assert(gpu_window_frame(h,frame,&width,&height));d|=memcmp(frame,baseline,640*480*4)!=0;}collision_diff+=d;stable++;}
  setup(opt);emit(0,0,1);memcpy(vr,h->vram,sizeof h->vram);if(hi)assert(gpu_window_frame(h,baseline,&width,&height));
  for(int mask=1;mask<=15;mask++){setup(opt);emit(mask,0,1);int d=memcmp(vr,h->vram,sizeof h->vram)!=0;if(hi){assert(gpu_window_frame(h,frame,&width,&height));d|=memcmp(frame,baseline,640*480*4)!=0;}raw_diff+=d;bad++;}
 }
 printf("%u repeated-frame collision cases, %u inconsistent images; %u noncanonical SXY quad cases, %u inconsistent images\n",stable,collision_diff,bad,raw_diff);
#ifndef BASELINE
 assert(!collision_diff&&!raw_diff);
 /* Force four distinct physical words to share a primary hash. Every
  * exact byte overwrite, expiry and raw mismatch must fail closed. */
 setup(PC_NO_WARP);uint32_t a[4],n=0;for(uint32_t b=0;b<RAM_SIZE;b+=4)if(vertex_hash(b)==vertex_hash(0x160000)&&b>=0x100000&&n<4)a[n++]=b;assert(n==4);
 for(unsigned i=0;i<n;i++)collision_tag(a[i]);for(unsigned i=0;i<n;i++)assert(pc_vertex_read(h,a[i],xy(10,10)).invz>0);
 for(unsigned i=0;i<n;i++){assert(!pc_vertex_read(h,a[i],xy(11,10)).invz);writemem(h,0x80000000u+a[i]+1,0,1);assert(!pc_vertex_read(h,a[i],xy(10,10)).invz);for(unsigned j=i+1;j<n;j++)assert(pc_vertex_read(h,a[j],xy(10,10)).invz>0);}
 for(unsigned i=0;i<n;i++)collision_tag(a[i]);h->vblanks+=4;for(unsigned i=0;i<n;i++)assert(!pc_vertex_read(h,a[i],xy(10,10)).invz);puts("Four-way exact-address collision, partial overwrite, wrong word and expiry checks PASS");
#else
 assert(collision_diff&&raw_diff);
#endif
 gpu_window_release(h);gpu_color_release(h);free(h);free(vr);free(frame);free(baseline);return 0;}
