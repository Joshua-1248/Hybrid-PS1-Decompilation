#ifndef HYBRID_GEOMETRY_CLIP_PLANES_H
#define HYBRID_GEOMETRY_CLIP_PLANES_H
#include <string.h>
typedef struct {double x,y,z,r,g,b,u,v;} NearVertex;
typedef struct {double z,left,right,top,bottom;int legacy;} NearClip;
/* Optional counters for the isolated differential test; production passes NULL. */
typedef struct {unsigned eval,passes,copies;} NearClipStats;
static inline double near_distance(const NearClip*p,NearVertex a,int plane){
 switch(plane){case 0:return a.z-p->z;
 case 1:return p->legacy?a.x+4096*a.z:a.x-p->left*a.z;
 case 2:return p->right*a.z-a.x;
 case 3:return p->legacy?a.y+4096*a.z:a.y-p->top*a.z;
 default:return p->bottom*a.z-a.y;}
}
static inline NearVertex near_mix(NearVertex a,NearVertex b,double t){
 #define MIX(f) a.f+(b.f-a.f)*t
 return (NearVertex){MIX(x),MIX(y),MIX(z),MIX(r),MIX(g),MIX(b),MIX(u),MIX(v)};
 #undef MIX
}
static inline unsigned near_outcode(const NearClip*p,NearVertex v){
 unsigned mask=0;for(int k=0;k<5;k++)if(near_distance(p,v,k)<0)mask|=1u<<k;return mask;
}
/* Keep the R150 directed intersection formula and order. A wholly inside
 * plane cannot change the polygon, so do not copy it. Evaluate each vertex
 * once per plane rather than twice per edge. */
static inline int near_clip_triangle(const NearClip*p,const NearVertex v[3],NearVertex result[10],NearClipStats*stats){
 NearVertex buf[2][10];const NearVertex*in=v;int next=0,n=3;
 for(int k=0;k<5;k++){
  double d[10];unsigned outside=0;
  for(int i=0;i<n;i++){d[i]=near_distance(p,in[i],k);outside+=(d[i]<0);}
  if(stats)stats->eval+=n;
  if(!outside)continue;
  if(outside==(unsigned)n)return 0;
  NearVertex*out=buf[next];int count=0;
  if(stats)stats->passes++;
  for(int i=0;i<n;i++){
   int j=i+1==n?0:i+1;NearVertex s=in[i],t=in[j];double ds=d[i],dt=d[j];
   if(ds>=0){if(count>=10)return 0;out[count++]=s;}
   if((ds<0&&dt>0)||(ds>0&&dt<0)){if(count>=10)return 0;out[count++]=ds<0?near_mix(s,t,ds/(ds-dt)):near_mix(t,s,dt/(dt-ds));}
  }
  if(stats)stats->copies+=count;
  if(count<3)return 0;
  n=count;in=out;next^=1;
 }
 memcpy(result,in,(size_t)n*sizeof *in);if(stats)stats->copies+=n;return n;
}
#endif
