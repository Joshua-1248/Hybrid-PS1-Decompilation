#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static H*h;
static void w(uint32_t a,uint32_t v){writemem(h,a,v,4);assert(!h->stopped);}
static void g0(uint32_t v){w(0x1f801810,v);}
static void g1(uint32_t v){w(0x1f801814,v);}
static uint32_t xy(int x,int y){return (uint16_t)x|((uint32_t)(uint16_t)y<<16);}
static void packet(int quad,int semi,int tags,const int x[],const int y[],double delta){
 uint32_t a=0x160020;int n=quad?4:3;w(a,((unsigned)(n+1)<<24)|0xffffff);w(a+4,(quad?0x280000ffu:0x200000ffu)|(semi?0x02000000:0));
 for(int i=0;i<n;i++){uint32_t p=a+8+4*i,raw=xy(x[i],y[i]);if(tags&(1<<i)){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){x[i]+delta,y[i]+delta,1,raw};pc_store_sxy(h,p,12);}else w(p,raw);}
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
static void setup(unsigned opts){gpu_reset(h);memset(h->vram,0,sizeof h->vram);memset(h->pc_vertex_tags,0,sizeof h->pc_vertex_tags);pc_options=opts;g0(0xe3000000);g0(0xe407ffff);g1(0x08000001);g1(0x03000000);g1(0x07000000|(240u<<10));gpu_color_prepare(h);gpu_window_prepare(h,640,480);}
int main(void){h=calloc(1,sizeof *h);assert(h);uint32_t*out=malloc(640*480*4);assert(out);int width,height;
 /* An oversized triangle covering the viewport. Test the default cull,
  * fully tagged repair and untagged/semitransparent exclusions. */
 int x[]={-600,600,0},y[]={-100,-100,600};
 for(int i=0;i<4;i++){setup(PC_WINDOW_3D|PC_NO_WARP|(i?PC_GEOMETRY_CRACK_FIX:0));packet(0,i==3,i==2?0:7,x,y,.25);assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);int native=h->vram[100*1024+100]!=0,enhanced=(out[200*640+200]&0xffffff)!=0;assert(native==(i==1)&&enhanced==(i==1));}
 puts("Oversized projected opaque triangle recovered; retail, untagged and semi-transparent culls retained PASS");
 /* A partially tagged quad. Both triangles must use shared projected
  * edge coordinates; both triangles now fall back together if any tag is missing. */
 int qx[]={20,120,20,120},qy[]={20,20,120,120};
 for(int i=0;i<2;i++){setup(PC_WINDOW_3D|PC_NO_WARP|(i?PC_GEOMETRY_CRACK_FIX:0));packet(1,0,7,qx,qy,-0.75);assert(gpu_window_frame(h,out,&width,&height));int holes=0;for(int py=50;py<220;py++)for(int px=50;px<220;px++)if(!(out[py*640+px]&0xffffff))holes++;printf("Partial quad fix=%d interior holes=%d\n",i,holes);assert(holes==0);}
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);puts("Mixed metadata quad seam PASS");return 0;}
