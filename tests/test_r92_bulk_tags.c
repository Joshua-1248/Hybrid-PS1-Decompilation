#define main old_quad_main
#include "test_r87_quad_consistency.c"
#undef main
#include "vertex_cache.h"
extern int bios_libc(H*,uint32_t);
/* Actual BIOS memory calls between emission and DMA submission. Keep the
 * packet and the referenced texture unchanged; unrelated bulk memory
 * operations must not flip perspective/affine mode. */
static void bulk(unsigned fn,uint32_t a,uint32_t b,unsigned n){h->r[4]=a;h->r[5]=b;h->r[6]=n;assert(bios_libc(h,fn));assert(!h->stopped&&h->r[2]==a);}
static void tagged(uint32_t p,uint32_t raw,double x,double y,double inv){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){x,y,inv,raw};pc_store_sxy(h,p,12);assert(pc_vertex_read(h,p,raw).invz==inv);}
static void draw(unsigned fn,int nearbuf){const uint32_t a=0x160020;uint32_t p=a+4;int x[]={110,166,114,163},y[]={70,75,134,126};
 for(int i=0;i<4;i++){if(!i){w(p,0x2c808080);p+=4;}tagged(p,xy(x[i],y[i]),x[i]+.8,y[i]-.7,1.0/(1024+i*1024/3.0));p+=4;w(p,(i==1?0x10au<<16:0)|(i&1?80:0)|(i&2?80<<8:0));p+=4;}
 h->at=0x80032d9c;w(a,(9<<24)|0xffffff);h->at=0;
 if(fn){uint32_t dest=nearbuf?0xa0140000u:0x80100000u;bulk(fn,dest,fn==0x2b?0:0x80120000u,PC_VERTEX_TAGS*4u);}
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
int main(void){h=calloc(1,sizeof*h);frame=malloc(640*480*4);baseline=malloc(640*480*4);vr=malloc(sizeof h->vram);assert(h&&frame&&baseline&&vr);unsigned cases=0,bad=0;int width,height;
 for(int fix=0;fix<2;fix++)for(int hi=0;hi<2;hi++)for(int effect=1;effect<4;effect++)for(int n=0;n<2;n++){
  unsigned opt=(fix?PC_GEOMETRY_CRACK_FIX:0)|(hi?PC_WINDOW_3D:0)|(effect&1?PC_NO_WARP:0)|(effect&2?PC_NO_AFFINE:0);
  setup(opt);draw(0,n);memcpy(vr,h->vram,sizeof h->vram);if(hi)assert(gpu_window_frame(h,baseline,&width,&height));
  for(unsigned fn=0x2a;fn<=0x2c;fn++){setup(opt);draw(fn,n);int d=memcmp(vr,h->vram,sizeof h->vram)!=0;if(hi){assert(gpu_window_frame(h,frame,&width,&height));d|=memcmp(frame,baseline,640*480*4)!=0;}bad+=d;cases++;}
 }
 printf("%u stationary-wall BIOS bulk-write cases, %u changed renders\n",cases,bad);
#ifdef BASELINE
 assert(bad);
#else
 assert(!bad);
 /* Each overwritten byte interval must invalidate overlapping words,
  * even with unchanged bytes and aliases. Adjacent words and source
  * tags survive. Test both the small-word and bulk table-scan paths. */
 unsigned safety=0;
 for(unsigned fn=0x2a;fn<=0x2c;fn++)for(unsigned k=0;k<2;k++)for(unsigned alias=0;alias<3;alias++)for(unsigned offset=0;offset<4;offset++){
  setup(PC_NO_WARP);uint32_t a=0x100000,raw=xy(0,0),n=k?PC_VERTEX_TAGS*4u:32;
  uint32_t start=a+offset,end=start+n,first=start&~3u,last=(end-1)&~3u;
  uint32_t positions[]={first-4,first,last,last+4,0x180000};
  for(unsigned i=0;i<5;i++)tagged(positions[i],raw,0,0,1.0/512);
  bulk(fn,start+(uint32_t[]){0,0x80000000u,0xa0000000u}[alias],fn==0x2b?0:0x80180000u,n);
  for(unsigned i=0;i<5;i++)assert((pc_vertex_read(h,positions[i],raw).invz>0)==(i!=1&&i!=2));safety++;
 }
 printf("%u exact-overlap BIOS memcpy/memset/memmove safety cases PASS\n",safety);
#endif
 gpu_window_release(h);gpu_color_release(h);free(h);free(vr);free(frame);free(baseline);return 0;}
