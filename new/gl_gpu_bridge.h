#ifndef HYBRID_GL_GPU_BRIDGE_H
#define HYBRID_GL_GPU_BRIDGE_H
#include "gl_primitives.h"
/* Native triangle clipping and gradients are already complete. Enhanced
 * subpixel/perspective, true-color and scaled surfaces stay CPU. */
static int gl_dma_replay;
/* Only a probe of the native mirror after enhanced rendering may bypass
 * the high-surface exclusion. Actual native draws retain their old policy. */
static int gl_mirror_probe;
static int native_gl_prepare(H*h,const Mode*m,Vtx a,Vtx b,Vtx c,
 int minx,int miny,int maxx,int maxy,const int64_t dx[5],const int64_t dy[5],GLPrimitive*j){
 if(gl_dma_replay||!glp_available()||(high_active(h)&&!gl_mirror_probe)||full_active(h))return 0;
 *j=(GLPrimitive){{minx,miny,maxx-minx+1,maxy-miny+1,a.x,a.y,b.x,b.y,c.x,c.y,
  (m->textured?GLP_TEXTURED:0)|(m->raw?GLP_RAW:0)|(m->semi?GLP_SEMI:0)|(m->gouraud?GLP_GOURAUD:0)|(m->dither?GLP_DITHER:0),
  (int)m->tpx,(int)m->tpy,(int)m->tmode,(int)m->smode,(int)m->clutx,(int)m->cluty,(int)h->gpu_env[1],(int)(h->gpu_env[5]&3),a.r,a.g,a.b,a.u,a.v}};
 for(int i=0;i<5;i++){if(dx[i]<INT32_MIN||dx[i]>INT32_MAX||dy[i]<INT32_MIN||dy[i]>INT32_MAX)return 0;j->p[24+i]=(int32_t)dx[i];j->p[29+i]=(int32_t)dy[i];}
 return glp_eligible(j);
}
#endif
