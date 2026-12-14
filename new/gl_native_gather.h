#ifndef HYBRID_GL_NATIVE_GATHER_H
#define HYBRID_GL_NATIVE_GATHER_H
#include <stdint.h>
/* Conservative destination bounds independently tracked per 16-row band.
 * Clearing the dirty mask also invalidates bounds. */
typedef struct {int x0,y0,x1,y1;} GLNativeBounds;
typedef struct {int x,y,w,h,offset;} GLNativeGatherRect;
static inline void gl_native_mark(GLNativeBounds bounds[32],uint32_t old,uint32_t bits,const int p[4]){
 for(unsigned b=0;b<32;b++)if(bits&(UINT32_C(1)<<b)){
  int y0=p[1]>(int)b*16?p[1]:(int)b*16;
  int y1=p[1]+p[3]<(int)(b+1)*16?p[1]+p[3]:(int)(b+1)*16;
  GLNativeBounds *r=&bounds[b];
  if(!(old&(UINT32_C(1)<<b)))*r=(GLNativeBounds){p[0],y0,p[0]+p[2],y1};
  else{if(p[0]<r->x0)r->x0=p[0];if(y0<r->y0)r->y0=y0;if(p[0]+p[2]>r->x1)r->x1=p[0]+p[2];if(y1>r->y1)r->y1=y1;}
 }
}
static inline unsigned gl_native_gather_plan(const GLNativeBounds bounds[32],uint32_t bits,GLNativeGatherRect out[32],unsigned *pixels,unsigned *gx,unsigned *gy){
 unsigned n=0,total=0,mx=0,my=0;
 for(unsigned b=0;b<32;b++)if(bits&(UINT32_C(1)<<b)){
  const GLNativeBounds *r=&bounds[b];int w=r->x1-r->x0,h=r->y1-r->y0;
  out[n++]=(GLNativeGatherRect){r->x0,r->y0,w,h,(int)total};total+=(unsigned)w*h;
  unsigned x=(w+7)/8,y=(h+7)/8;if(x>mx)mx=x;if(y>my)my=y;
 }
 *pixels=total;*gx=mx;*gy=my;return n;
}
#endif
