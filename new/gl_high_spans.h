#ifndef HYBRID_GL_HIGH_SPANS_H
#define HYBRID_GL_HIGH_SPANS_H
/* Original host-only scanline layout for the doubled integer sample grid.
 * The caller has already checked dimensions, winding and arithmetic bounds.
 * Each row stores local first pixel, number of covered pixels and word offset.
 * A top-left biased edge inequality is affine in x, so its intersection
 * with the clipped rectangle is exactly one inclusive integer interval. */
static size_t glh_plan_spans_grid(const int32_t *p,int group,int words,int32_t *rows,int *maxgroups,int grid){
 int scale=grid?grid:2,vertex_scale=grid?1:2;
 size_t total=0;*maxgroups=0;
 int64_t edge[3],xstep[3],ystep[3];
 int64_t qx=scale*(int64_t)p[0]+scale/2,qy=scale*(int64_t)p[1]+scale/2;
 /* Advance exact biased edge values once per row, rather than reconstruct
  * the three edge equations repeatedly. No change to integer coverage. */
 for(int k=0;k<3;k++){
  int j=(k+1)%3;
  int64_t ax=vertex_scale*(int64_t)p[4+2*k],ay=vertex_scale*(int64_t)p[5+2*k];
  int64_t dx=vertex_scale*(int64_t)p[4+2*j]-ax,dy=vertex_scale*(int64_t)p[5+2*j]-ay;
  edge[k]=dx*(qy-ay)-dy*(qx-ax)+(dy<0||(dy==0&&dx>0)?0:-1);xstep[k]=-scale*dy;ystep[k]=scale*dx;
 }
 for(int y=0;y<p[3];y++){
  int64_t lo=0,hi=p[2]-1;
  for(int k=0;k<3;k++){
   int64_t e=edge[k],step=xstep[k];
   if(step>0&&e<0){int64_t bound=(-e+step-1)/step;if(bound>lo)lo=bound;}
   else if(step<0){if(e<0){hi=-1;break;}int64_t bound=e/(-step);if(bound<hi)hi=bound;}
   else if(!step&&e<0){hi=-1;break;}
   if(lo>hi)break;
  }
  for(int k=0;k<3;k++)edge[k]+=ystep[k];
  int count=lo<=hi?(int)(hi-lo+1):0;
  int groups=(count+group-1)/group;
  rows[3*y]=count?(int32_t)lo:0;rows[3*y+1]=count;rows[3*y+2]=(int32_t)total;
  total+=(size_t)groups*words;if(groups>*maxgroups)*maxgroups=groups;
 }
 return total;
}
static inline size_t glh_plan_spans(const int32_t*p,int group,int words,int32_t*rows,int*maxgroups){return glh_plan_spans_grid(p,group,words,rows,maxgroups,0);}
#endif
