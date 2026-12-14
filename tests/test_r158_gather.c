#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include "gl_native_gather.h"
static uint32_t rng=0xaad8dede;
static unsigned rnd(unsigned n){rng=rng*1664525u+1013904223u;return (rng>>8)%n;}
int main(void){GLNativeBounds bounds[32]={0};uint64_t old_total=0,new_total=0;
 for(unsigned k=0;k<100000;k++){
  GLNativeGatherRect plan[32];uint32_t dirty=0;int x0=1024,y0=512,x1=0,y1=0;int minx[32],maxx[32]={0},miny[32],maxy[32]={0};
  for(unsigned b=0;b<32;b++){minx[b]=1024;miny[b]=512;}
  unsigned count=1+rnd(32);
  for(unsigned j=0;j<count;j++){
   int x=rnd(1024),y=rnd(512),w=1+rnd(1024-x),h=1+rnd(512-y);if(k&1){w=1+rnd(w<64?w:64);h=1+rnd(h<16?h:16);}
   int p[]={x,y,w,h};uint32_t bits=0;for(int yy=y;yy<y+h;yy++){unsigned b=yy/16;bits|=UINT32_C(1)<<b;if(x<minx[b])minx[b]=x;if(x+w>maxx[b])maxx[b]=x+w;if(yy<miny[b])miny[b]=yy;if(yy+1>maxy[b])maxy[b]=yy+1;}
   gl_native_mark(bounds,dirty,bits,p);dirty|=bits;if(x<x0)x0=x;if(y<y0)y0=y;if(x+w>x1)x1=x+w;if(y+h>y1)y1=y+h;
  }
  unsigned n,gx,gy,pixels; n=gl_native_gather_plan(bounds,dirty,plan,&pixels,&gx,&gy);unsigned i=0,off=0,old=0;
  for(unsigned b=0;b<32;b++)if(dirty&(UINT32_C(1)<<b)){
   GLNativeGatherRect r=plan[i++];assert(r.x==minx[b]&&r.y==miny[b]&&r.w==maxx[b]-minx[b]&&r.h==maxy[b]-miny[b]&&r.offset==(int)off);assert((unsigned)(r.w+7)/8<=gx&&(unsigned)(r.h+7)/8<=gy);off+=r.w*r.h;
   int lo=y0>(int)b*16?y0:(int)b*16,hi=y1<(int)(b+1)*16?y1:(int)(b+1)*16;old+=(hi-lo)*(x1-x0);
  }
  assert(i==n&&off==pixels&&pixels<=old&&pixels<=1024*512&&gx<=128&&gy<=2);old_total+=old;new_total+=pixels;
 }
 printf("PASS 100000 independent per-band plans; old pixels=%"PRIu64" new pixels=%"PRIu64"\n",old_total,new_total);return 0;
}
