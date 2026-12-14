#ifndef HYBRID_GL_TILE_PLAN_H
#define HYBRID_GL_TILE_PLAN_H
#include <stdint.h>
/* Conservative 8x8 tile-row coverage; actual pixel edge tests are unchanged. */
#define GL_TILE_ROWS 384
#define GL_TILE_WORDS (GL_TILE_ROWS*3)
#define GL_TILE_PACK_WORDS (GL_TILE_ROWS*2)
/* Each row packs its x tile and y tile into one word. Bounds above allow
 * at most 1024 columns and 512 rows, so the fields never overlap. */
static inline void gl_tile_pack(const int32_t *rows,int n,int32_t *out){
 for(int i=0;i<n;i++){out[i*2]=rows[i*3];out[i*2+1]=rows[i*3+1]|(rows[i*3+2]<<10);}
}
/* R154: one word per actual tile row. The low 20 bits store the
 * exclusive group endpoint (at most 1024*512); bits 20..29 store X.
 * Empty rows repeat the previous endpoint, so upper-bound lookup skips
 * them automatically. The shader obtains Y from the row index. Separate
 * native/enhanced tables each start at cumulative group zero. */
#define GL_TILE_DENSE_ROWS 768
#define GL_TILE_SURFACE_ROWS 512
#define GL_TILE_ENDPOINT_MASK UINT32_C(0xfffff)
static inline int gl_tile_dense_pack(const int32_t *rows,int n,int32_t *out){
 unsigned end=0;int y=0;
 for(int i=0;i<n;i++){
  while(y<rows[3*i+2])out[y++]=(int32_t)end;
  end=(unsigned)rows[3*i];out[y++]=(int32_t)(end|((unsigned)rows[3*i+1]<<20));
 }
 return y;
}
static inline int64_t gl_tile_floor(int64_t a,int64_t b){int64_t q=a/b;return q-(a%b<0);}
static inline int gl_tile_plan_impl(const int32_t*p,const int64_t repair[3],int seam,int native,int32_t*out,int cap,unsigned*groups,int dense){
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
 /* R156: row-max edge values are affine in tile Y. Precompute the
  * X/Y increments and base values once per triangle. The final partial
  * row still uses its actual last sample rather than padding to 8. */
 int64_t row_base[3],row_delta[3],xstep[3],ystep[3];
 for(int i=0;i<3;i++){
  int64_t qy=(int64_t)scale*(p[1]+(dx[i]>=0?7:0))+half;
  row_base[i]=dx[i]*(qy-y[i])-dy[i]*(qx-x[i])+bias[i];
  ystep[i]=dx[i]*scale;row_delta[i]=ystep[i]*8;xstep[i]=-dy[i]*scale;
 }
 for(int ty=0;ty<(h+7)/8;ty++){
  int first=ty*8,last=first+7;if(last>=h)last=h-1;
  int64_t lo=0,hi=w-1;
  for(int i=0;i<3&&lo<=hi;i++){
   int64_t e=row_base[i]+row_delta[i]*ty,step=xstep[i];
   if(dx[i]>=0&&last<first+7)e-=ystep[i]*(first+7-last);
   if(step>0){if(e+step*hi<0){hi=-1;break;}if(e+step*lo<0)lo=-gl_tile_floor(e,step);}
   else if(step<0){if(e+step*lo<0){hi=-1;break;}if(e+step*hi<0)hi=gl_tile_floor(e,-step);}
   else if(e<0)hi=-1;
  }
  if(lo>hi)continue;
  unsigned begin=(unsigned)lo/8,end=(unsigned)hi/8;
  if(dense){while(n<ty)out[n++]=(int32_t)total;total+=end-begin+1;out[n++]=(int32_t)(total|(begin<<20));}
  else{total+=end-begin+1;out[n*3]=(int32_t)total;out[n*3+1]=(int32_t)begin;out[n*3+2]=ty;n++;}
 }
 *groups=total;return n;
}
/* R157: emit the final uniform representation without a sparse scratch
 * table or an additional conversion pass. Trailing empty rows are omitted. */
static inline int gl_tile_plan(const int32_t*p,const int64_t repair[3],int seam,int native,int32_t*out,int cap,unsigned*groups){return gl_tile_plan_impl(p,repair,seam,native,out,cap,groups,0);}
static inline int gl_tile_plan_dense(const int32_t*p,const int64_t repair[3],int seam,int native,int32_t*out,int cap,unsigned*groups){return gl_tile_plan_impl(p,repair,seam,native,out,cap,groups,1);}
static inline unsigned gl_tile_rect_groups(const int32_t*p){return (unsigned)((p[2]+7)/8)*(unsigned)((p[3]+7)/8);}
#endif
