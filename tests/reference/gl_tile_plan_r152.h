#ifndef HYBRID_GL_TILE_PLAN_H
#define HYBRID_GL_TILE_PLAN_H
#include <stdint.h>
/* Conservative 8x8 tile-row coverage; actual pixel edge tests are unchanged. */
#define GL_TILE_ROWS 256
#define GL_TILE_WORDS (GL_TILE_ROWS*3)
static inline int64_t gl_tile_floor(int64_t a,int64_t b){int64_t q=a/b;return q-(a%b<0);}
static inline int gl_tile_plan(const int32_t*p,const int64_t repair[3],int seam,int native,int32_t*out,int cap,unsigned*groups){
 int w=p[2],h=p[3],grid=p[49],scale=grid?grid:2,vs=grid?1:2,half=native?0:scale/2;
 *groups=0;
 if(w<=0||w>8192||h<=0||h>4096||p[0]<0||p[0]>8192||p[1]<0||p[1]>4096||scale<2||scale>256)return -1;
 if((h+7)/8>cap)return -1;
 int64_t x[3],y[3],dx[3],dy[3],bias[3];
 for(int i=0;i<3;i++){if(p[4+2*i]<-2097152||p[4+2*i]>2097152||p[5+2*i]<-2097152||p[5+2*i]>2097152)return -1;x[i]=(int64_t)vs*p[4+2*i];y[i]=(int64_t)vs*p[5+2*i];}
 for(int i=0;i<3;i++){int j=(i+1)%3;dx[i]=x[j]-x[i];dy[i]=y[j]-y[i];bias[i]=(dy[i]<0||(dy[i]==0&&dx[i]>0))?0:-1;
  /* repair is in opposite-vertex order: edge (1,2), (2,0), (0,1). */
  if(seam){bias[i]=repair[(i+2)%3];if(bias[i]<-(INT64_C(1)<<45)||bias[i]>(INT64_C(1)<<45))return -1;}}
 int n=0;unsigned total=0;int64_t qx=(int64_t)scale*p[0]+half;
 for(int ty=0;ty<(h+7)/8;ty++){
  int first=ty*8,last=first+7;if(last>=h)last=h-1;
  int64_t lo=0,hi=w-1;
  for(int i=0;i<3&&lo<=hi;i++){
   int64_t qy=(int64_t)scale*(p[1]+(dx[i]>=0?last:first))+half;
   int64_t e=dx[i]*(qy-y[i])-dy[i]*(qx-x[i])+bias[i],step=-dy[i]*scale;
   if(step>0){int64_t l=-gl_tile_floor(e,step);if(l>lo)lo=l;}
   else if(step<0){int64_t r=gl_tile_floor(e,-step);if(r<hi)hi=r;}
   else if(e<0)hi=-1;
  }
  if(lo>hi)continue;
  unsigned begin=(unsigned)lo/8,end=(unsigned)hi/8;total+=end-begin+1;
  out[n*3]=(int32_t)total;out[n*3+1]=(int32_t)begin;out[n*3+2]=ty;n++;
 }
 *groups=total;return n;
}
static inline unsigned gl_tile_rect_groups(const int32_t*p){return (unsigned)((p[2]+7)/8)*(unsigned)((p[3]+7)/8);}
#endif
