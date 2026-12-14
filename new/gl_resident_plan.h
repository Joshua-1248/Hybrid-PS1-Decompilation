#ifndef HYBRID_GL_RESIDENT_PLAN_H
#define HYBRID_GL_RESIDENT_PLAN_H
#include "gl_readback_plan.h"
/* R105 original host code. Pack final destination regions into at most
 * sixteen disjoint 32-row strips, independent of the number of draws.
 * Pixels in the enclosing rectangle must be synchronized before dispatch.
 * No intermediate per-triangle results are needed by a synchronous DMA run. */
static unsigned glp_resident_plan(const GLPrimitive *jobs,unsigned count,
                                  GLPReadRect plan[GLP_BATCH_MAX],size_t *words){
 GLPReadRect strip[GLP_BATCH_MAX]={{0}};
 for(unsigned j=0;j<count;j++){
  const int32_t*p=jobs[j].p;int end=p[1]+p[3];
  for(int s=p[1]/32;s<=(end-1)/32;s++){
   int lo=p[1]>32*s?p[1]:32*s,hi=end<32*(s+1)?end:32*(s+1);
   GLPReadRect r={p[0],lo,p[2],hi-lo,0};
   strip[s]=strip[s].w?glp_rect_union(strip[s],r):r;
  }
 }
 unsigned n=0;*words=0;
 for(unsigned s=0;s<GLP_BATCH_MAX;s++)if(strip[s].w){
  strip[s].offset=(int32_t)*words;*words+=glp_rect_words(strip[s]);plan[n++]=strip[s];
 }
 return n;
}
#endif
