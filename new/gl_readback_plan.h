#ifndef HYBRID_GL_READBACK_PLAN_H
#define HYBRID_GL_READBACK_PLAN_H
#include "gl_primitives.h"
#include <stddef.h>
/* Each rect describes a final readback region, in packed uint words.
 * All source destination bands are synchronized over their full width.
 * Merge only continuous Y ranges, so any added X pixels are already valid.
 * No new VRAM bands may be introduced. */
typedef struct { int32_t x,y,w,h,offset; } GLPReadRect;
static size_t glp_rect_words(GLPReadRect r){return (size_t)((r.w+1)/2)*r.h;}
static GLPReadRect glp_rect_union(GLPReadRect a,GLPReadRect b){
 int x=a.x<b.x?a.x:b.x,y=a.y<b.y?a.y:b.y;
 int ex=a.x+a.w>b.x+b.w?a.x+a.w:b.x+b.w,ey=a.y+a.h>b.y+b.h?a.y+a.h:b.y+b.h;
 return (GLPReadRect){x,y,ex-x,ey-y,0};
}
static unsigned glp_readback_plan(const GLPrimitive *jobs,unsigned count,GLPReadRect plan[GLP_BATCH_MAX],size_t *words){
 for(unsigned i=0;i<count;i++){const int32_t*p=jobs[i].p;plan[i]=(GLPReadRect){p[0],p[1],p[2],p[3],0};}
 for(;;){
  size_t best=0;unsigned ai=0,bi=0;GLPReadRect merged={0};
  for(unsigned a=0;a<count;a++)for(unsigned b=a+1;b<count;b++){
   GLPReadRect x=plan[a],y=plan[b];
   if(x.y+x.h<y.y||y.y+y.h<x.y)continue;
   GLPReadRect r=glp_rect_union(x,y);size_t sum=glp_rect_words(x)+glp_rect_words(y),cost=glp_rect_words(r);
   if(sum>cost&&sum-cost>best){best=sum-cost;ai=a;bi=b;merged=r;}
  }
  if(!best)break;
  plan[ai]=merged;plan[bi]=plan[--count];
 }
 *words=0;for(unsigned i=0;i<count;i++){plan[i].offset=(int32_t)*words;*words+=glp_rect_words(plan[i]);}
 return count;
}
#endif
