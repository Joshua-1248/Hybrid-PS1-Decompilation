#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include "geometry_provenance.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static H*h;static uint32_t *out;static int width,height;static unsigned tpage=0x10a,clut,variation;
static void w(uint32_t a,uint32_t v){writemem(h,a,v,4);assert(!h->stopped);}
static void g0(uint32_t v){w(0x1f801810,v);}static void g1(uint32_t v){w(0x1f801814,v);}
static uint32_t xy(int x,int y){return (uint16_t)x|((uint32_t)(uint16_t)y<<16);}
static void setup(unsigned opts,uint16_t tex){gpu_reset(h);memset(h->vram,0,sizeof h->vram);memset(h->pc_vertex_tags,0,sizeof h->pc_vertex_tags);h->at=0;h->vblanks=10;pc_options=opts;for(int y=0;y<128;y++)for(int x=0;x<128;x++)h->vram[y*1024+640+x]=tex;g0(0xe3000000);g0(0xe407ffff);g1(0x08000001);g1(0x03000000);g1(0x07000000|(240u<<10));gpu_color_prepare(h);gpu_window_prepare(h,640,480);}
static void quad(int left,int right,int slant,int source,int tagged,int stale){uint32_t a=0x160020;h->at=0;int x[]={left,right,left+slant,right+slant},y[]={20,20,100,100};for(int i=0;i<4;i++){uint32_t p=a+4+12*i;w(p,(i?0:0x3e000000)|(variation?(unsigned[]){0x808080,0xc07090,0x304060,0xa0f020}[i]:0x808080));uint32_t raw=xy(x[i],y[i]);if(tagged){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){x[i]+.125,y[i]+.125,1,raw};pc_store_sxy(h,p+4,12);}else w(p+4,raw);w(p+8,(i==1?tpage<<16:i==0?clut<<16:0)|(variation?(unsigned[]){0,0x40,0x4000,0x4040}[i]:0));}h->at=source==1?0x80032d9c:source==2?0x8002a7c4:0x8002e584;w(a,0x0cffffff);h->at=0;if(stale==1)w(a,0x0cffffff);else if(stale==2)h->vblanks+=4;w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);}
static unsigned native_gap(int slant){int holes=0;for(int y=25;y<95;y++){int x=60+(y-20)*slant/80;for(int dx=0;dx<2;dx++)holes+=h->vram[y*1024+x+dx]==0;}return holes;}
static unsigned high_gap(int slant){assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);unsigned holes=0;for(int y=50;y<190;y++){int x=120+(y-40)*slant/80;for(int dx=0;dx<4;dx++)holes+=(out[y*640+x+dx]&0xffffff)==0;}return holes;}
static void pair(int gap,int slant,int source,int tagged,int stale){quad(20,60,slant,source,tagged,stale);quad(60+gap,100,slant,source,tagged,stale);}
/* Execute actual retail room emission, including GTE and original link
 * stores, with a controlled pair of camera-space ceiling/wall quads. */
static void retail_quad(int left,int right,int drop_depth){
 const uint32_t a=0x80160020,ot=0x80161000,verts=0x80162000,uv=0x80162100;
 h->at=0;w(0x8009e888,a);w(0x8009e78c,ot);w(ot+0x80,0x00ffffff);w(0x8009e84c,0x3e808080);w(uv,0);
 h->r[28]=0x80100000;writemem(h,h->r[28]+0x191c,0x010a,2);writemem(h,0x8009e972,0,2);
 int x[]={left,right,left,right},y[]={20,20,100,100};
 for(int i=0;i<4;i++){w(verts+8*i,xy(x[i]*2,y[i]*2));w(verts+8*i+4,512);}
 memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->pc_sxy,0,sizeof h->pc_sxy);
 gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,26,1,256);
 h->pc=0x80032610;h->r[4]=verts;h->r[5]=2;h->r[6]=uv;h->r[29]=0x801ff000;h->r[31]=RETURN_PC;h->limit=h->steps+100000;h->ldreg=0;execute(h,0);
 if(h->stopped)fprintf(stderr,"retail emit: %s\n",h->reason);assert(!h->stopped&&h->pc==RETURN_PC);
 h->at=0;assert(readmem(h,a,4)==0x0cffffff);assert(readmem(h,a+4,4)>>24==0x3e);assert(readmem(h,ot+0x80,4)==(a&0xffffff));
 if(pc_options&PC_GEOMETRY_CRACK_FIX)assert(pc_vertex_read(h,a,0x0cffffff).invz<0);
 if(drop_depth)for(int i=0;i<4;i++){uint32_t p=a+8+12*i;w(p,readmem(h,p,4));assert(!pc_vertex_read(h,p,readmem(h,p,4)).invz);}
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
int main(void){h=calloc(1,sizeof *h);out=malloc(640*480*4);assert(h&&out);
 for(int color=0;color<2;color++)for(int high=0;high<2;high++)for(int src=1;src<=2;src++)for(int slope=-1;slope<=1;slope++){unsigned opts=(color?PC_TRUE_COLOR:0)|(high?PC_WINDOW_3D:0);int slant=slope*40;setup(opts,0x03e0);pair(2,slant,src,0,0);assert(native_gap(slant)>0);if(high)assert(high_gap(slant)>0);setup(opts|PC_GEOMETRY_CRACK_FIX,0x03e0);pair(2,slant,src,0,0);assert(!native_gap(slant));if(high)assert(!high_gap(slant));}
 puts("24 original-shaped 3E room/model cases: two-pixel cracks closed in native, window-resolution and true color");
 for(int high=0;high<2;high++)for(int color=0;color<2;color++)for(int tex=0;tex<2;tex++){unsigned opts=(color?PC_TRUE_COLOR:0)|(high?PC_WINDOW_3D:0);uint16_t t=tex?0x83e0:0;setup(opts,t);pair(2,0,1,0,0);uint16_t*base=malloc(sizeof h->vram);assert(base);memcpy(base,h->vram,sizeof h->vram);uint32_t*frame=malloc(640*480*4);assert(frame);if(high)assert(gpu_window_frame(h,frame,&width,&height));setup(opts|PC_GEOMETRY_CRACK_FIX,t);pair(2,0,1,0,0);assert(!memcmp(base,h->vram,sizeof h->vram));if(high){assert(gpu_window_frame(h,out,&width,&height));assert(!memcmp(out,frame,640*480*4));}free(frame);free(base);}
 puts("STP blended and transparent textures retain byte-identical coverage, including true color and enhanced resolution");
 for(int stale=0;stale<3;stale++){setup(PC_GEOMETRY_CRACK_FIX|PC_WINDOW_3D,0x03e0);pair(2,0,stale?1:0,0,stale);assert(native_gap(0)>0&&high_gap(0)>0);}
 puts("Unrelated writers, rewritten and expired DMA headers do not qualify");
 /* Palette transparency is determined by the resolved CLUT color, not
  * the texture index. Exercise 4-bit and 8-bit paths. */
 for(int depth=0;depth<2;depth++)for(int color=0;color<3;color++){
  setup(PC_GEOMETRY_CRACK_FIX|PC_WINDOW_3D|PC_TRUE_COLOR,0);tpage=depth?0x8a:0xa;clut=480<<6;
  h->vram[640]=depth?0x0101:0x1111;h->vram[480*1024+1]=(uint16_t[]){0x03e0,0x83e0,0}[color];pair(2,0,1,0,0);
  assert((native_gap(0)==0)==(color==0));assert((high_gap(0)==0)==(color==0));
 }
 tpage=0x10a;clut=0;puts("4-bit and 8-bit CLUT resolved opaque/STP/zero texels PASS");
 /* Preserve genuine translucent Gouraud interpolation, even with
  * independent texture and geometry precision options enabled. */
 variation=1;for(int flags=0;flags<2;flags++){
  unsigned opts=PC_WINDOW_3D|PC_TRUE_COLOR|(flags?(PC_NO_WARP|PC_NO_AFFINE):0);
  setup(opts,0x83e0);pair(2,0,1,1,0);uint16_t*base=malloc(sizeof h->vram);uint32_t*frame=malloc(640*480*4);assert(base&&frame);memcpy(base,h->vram,sizeof h->vram);assert(gpu_window_frame(h,frame,&width,&height));
  setup(opts|PC_GEOMETRY_CRACK_FIX,0x83e0);pair(2,0,1,1,0);assert(!memcmp(base,h->vram,sizeof h->vram));assert(gpu_window_frame(h,out,&width,&height));assert(!memcmp(out,frame,640*480*4));free(base);free(frame);
 }
 variation=0;puts("Gouraud STP interpolation and coverage unchanged with/without perspective and precision options");
 setup(PC_GEOMETRY_CRACK_FIX|PC_WINDOW_3D|PC_TRUE_COLOR,0x03e0);g0(0xe6000001);g0(0x600000ff);g0(xy(60,50));g0(xy(2,1));g0(0xe6000002);pair(2,0,1,0,0);assert(h->vram[50*1024+60]==0x801f&&h->vram[50*1024+61]==0x801f);assert(gpu_window_frame(h,out,&width,&height));for(int i=0;i<4;i++)assert(out[100*640+120+i]==0xff0000);puts("GPU mask-protected seam pixels retained in both surfaces");

 setup(PC_GEOMETRY_CRACK_FIX|PC_WINDOW_3D,0x03e0);pair(1,0,0,1,0);assert(gpu_window_frame(h,out,&width,&height));assert(out[100*640+120]&&out[100*640+121]);puts("Tagged semi-enabled polygons also close one-pixel opaque seams");
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++){setup(PC_WINDOW_3D|(micro?PC_MICRO_OPT:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),0x03e0);retail_quad(20,60,1);retail_quad(62,100,1);unsigned nh=native_gap(0),hh=high_gap(0);printf("Native room emitter micro=%d fix=%d native holes=%u enhanced holes=%u\n",micro,fix,nh,hh);assert(fix?(!nh&&!hh):(nh&&hh));}
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}
