#ifndef HYBRID_GL_HIGH_BRIDGE_H
#define HYBRID_GL_HIGH_BRIDGE_H
#include "gl_primitives.h"
static int high_gl_prepare_mode(const HighJob*j,int warp,GLHighPrimitive*g,int resident){
 const Mode*m=&j->mode;
 if((j->seam&&!resident)||!glp_available())return 0;
 *g=(GLHighPrimitive){{j->px0,j->y0,j->count,j->y1-j->y0,
 (int)(j->x[0]/256),(int)(j->y[0]/256),(int)(j->x[1]/256),(int)(j->y[1]/256),(int)(j->x[2]/256),(int)(j->y[2]/256),
 (m->textured?GLP_TEXTURED:0)|(m->raw?GLP_RAW:0)|(m->semi?GLP_SEMI:0)|(m->gouraud?GLP_GOURAUD:0)|(m->dither?GLP_DITHER:0)|(high.rgb?GLH_COLOR:0)|(m->room3d&&m->textured?GLH_FRACTIONAL_UV:0),
 (int)m->tpx,(int)m->tpy,(int)m->tmode,(int)m->smode,(int)m->clutx,(int)m->cluty,(int)j->h->gpu_env[1],(int)(j->h->gpu_env[5]&3)}};
 for(int i=0;i<3;i++){const Vtx*v=&j->v[i];int k=19+5*i;g->p[k]=v->r;g->p[k+1]=v->g;g->p[k+2]=v->b;g->p[k+3]=m->room3d?v->fu:v->u;g->p[k+4]=m->room3d?v->fv:v->v;}
 g->p[34]=high.sx;g->p[35]=high.sy;
 /* CPU reciprocal, power-of-two scaled to the shader's doubled grid.
  * Avoid a driver-dependent FP64 reciprocal and preserve CPU rounding. */
 /* Preserve the original 1/256-pixel vertices exactly. Reduce by the
  * largest common power of two that also represents pixel centers.
  * The shader-side eligibility check rejects unsafe 32-bit edge ranges. */
 int divisor=128;
 if(warp||(resident&&(j->seam||j->rejected_semi))){
  if(warp&&!(glh_policy_active()&GLH_POLICY_WARP))return 0;
  if(resident&&(j->seam||j->rejected_semi))divisor=1;
  for(int i=0;i<3;i++)while(j->x[i]%divisor||j->y[i]%divisor)divisor/=2;
  for(int i=0;i<3;i++){int64_t x=j->x[i]/divisor,y=j->y[i]/divisor;
   if(x<INT32_MIN||x>INT32_MAX||y<INT32_MIN||y>INT32_MAX)return 0;
   g->p[4+2*i]=(int32_t)x;g->p[5+2*i]=(int32_t)y;}
  g->p[49]=256/divisor;
 }
 double inv=j->inv_area*(double)(divisor*divisor);uint64_t bits;memcpy(&bits,&inv,sizeof bits);
 uint32_t lo=(uint32_t)bits,hi=(uint32_t)(bits>>32);memcpy(g->p+36,&lo,4);memcpy(g->p+37,&hi,4);
 float inv32=(float)inv;memcpy(g->p+38,&inv32,4);
 g->p[39]=j->persp;
 if(j->persp||j->depth_test)for(int i=0;i<3;i++){
  double z=j->v[i].projected.invz;
  /* Original GTE projection has a positive finite reciprocal depth.
   * Decline synthetic/out-of-range tags rather than infer a depth. */
  if(!(z>=1.0/65536.0&&z<=4096.0))return 0;
  memcpy(&bits,&z,8);lo=(uint32_t)bits;hi=(uint32_t)(bits>>32);
  memcpy(g->p+40+2*i,&lo,4);memcpy(g->p+41+2*i,&hi,4);float z32=(float)z;memcpy(g->p+46+i,&z32,4);
 }
 return 1;
}
static int high_gl_prepare(const HighJob*j,int warp,GLHighPrimitive*g){return high_gl_prepare_mode(j,warp,g,0);}
#endif
