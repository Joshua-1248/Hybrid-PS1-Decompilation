#ifndef HYBRID_GEOMETRY_MODEL_CULL_H
#define HYBRID_GEOMETRY_MODEL_CULL_H
#include "model_geometry_policy.h"
/* R87: after the original NCLIP rejection branch, permit only genuinely
 * front-facing near-plane crossings. The sign of det([X,Y,Z]) is the
 * sign of the perspective-projected area after clipping to positive Z.
 * Never change the original GTE result, face flags or packet allocation. */
static void pc_model_recover_culled(H*h){
 int full=pc_full_model_clip();
 if((!full&&(!pc_legacy_model_hole_repair()||!(pc_options&PC_GEOMETRY_CRACK_FIX)))||h->at!=0x8002a728u||
    h->pc!=0x8002b2e8u||h->stopped||h->irq_active||h->boot_phase||h->ldreg||
    h->r[11]!=0x1f800020u||h->r[4]!=0||(int32_t)h->r[2]>0||
    h->r[2]!=h->gte_data[24])return;
 uint32_t sp=h->r[29],face=h->r[9];
 if(!near_guest_range(sp,28)||!near_guest_range(face,28)||
    (sp&3u)||readmem(h,sp+16,4)!=h->r[2])return;
 unsigned type=h->r[10]&readmem(h,sp+24,4);if(type>=8)return;
 unsigned indices[]={h->r[7],h->r[6],h->r[25],h->r[17]};
 /* Format bit 0 is quad. Validate all four vertices before changing the
  * branch, because the rasterizer requires all four depths. */
 double x[4],y[4],z[4];unsigned focal=0;int special=0,front=0;
 for(unsigned i=0;i<3+(type&1);i++){
  if(indices[i]>=248||indices[i]!=readmem(h,face+i,1))return;
  uint32_t a=0x1f800020u+indices[i]*4,raw=readmem(h,a,4);
  if(i<3&&raw!=h->gte_data[12+i])return;
  PCVertex p=pc_vertex_read(h,a,raw);unsigned f;
  if(pc_model_near_decode(p.invz,&z[i],&f)){
   if(focal&&f!=focal)return;
   focal=f;if(i<3)special++;x[i]=p.x;y[i]=p.y;
  }else if(p.invz>0){z[i]=1/p.invz;x[i]=p.x*z[i];y[i]=p.y*z[i];}
  else return;
  if(!(z[i]>=-65535&&z[i]<=65535&&x[i]>=-1e11&&x[i]<=1e11&&y[i]>=-1e11&&y[i]<=1e11))return;
 }
 if(!special)return;
 for(int i=0;i<3;i++)front+=z[i]>=(full?1.0:focal/2+1.0);
 if(!front)return;
 double positive=x[0]*y[1]*z[2]+x[1]*y[2]*z[0]+x[2]*y[0]*z[1];
 double negative=x[0]*y[2]*z[1]+x[1]*y[0]*z[2]+x[2]*y[1]*z[0];
 /* Conservative relative margin against cancellation on degenerate faces. */
 double scale=1;for(int i=0;i<3;i++)for(int j=0;j<3;j++)for(int k=0;k<3;k++){
  double term=x[i]*y[j]*z[k];scale+=term<0?-term:term;
 }
 if(positive-negative>scale*1e-12)h->pc=0x8002a72cu;
}
#endif
