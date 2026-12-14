#ifndef HYBRID_GEOMETRY_ECD_TAGS_H
#define HYBRID_GEOMETRY_ECD_TAGS_H
#include <math.h>
/* JP 5.877 ECD geometry 8002c768: four actual projected stack words are
 * copied into an FT4 packet using pairs of SH instructions. The second SH
 * completes the SXY word. Preserve only an exact source tag, after both
 * halves have been written; ordinary screen-space sprites are untouched. */
static inline uint32_t pc_ecd_ram_word(const H*h,uint32_t p){
 const uint8_t*b=h->ram+p;return (uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;
}
static inline void pc_ecd_note_copy(H*h,uint32_t a,uint32_t value,unsigned n){
 if(n!=2||!pc_capture_projection()||h->boot_phase||h->irq_active)return;
 unsigned i;
 switch(h->at){case 0x8002cc1cu:i=0;break;case 0x8002cc34u:i=1;break;case 0x8002cc4cu:i=2;break;case 0x8002cc64u:i=3;break;default:return;}
 uint32_t packet=h->r[7],sp=h->r[29];
 if(packet<0x80000000u||packet>0x80200000u-40||sp<0x80000000u||sp>0x80200000u-0x64||((packet|sp)&3))return;
 if(a!=packet+10+8*i||(uint16_t)value!=(uint16_t)h->r[2])return;
 if(pc_ecd_ram_word(h,0x9e888u)!=packet+40)return;
 uint32_t src=sp+0x48+8*i,dst=packet+8+8*i;
 uint32_t raw=pc_ecd_ram_word(h,src&0x1fffffffu);
 if((uint16_t)(raw>>16)!=(uint16_t)value||pc_ecd_ram_word(h,dst&0x1fffffffu)!=raw)return;
 PCVertex v=pc_vertex_read(h,src,raw);
 if(!(v.invz>0)&&(!(pc_options&PC_GEOMETRY_CRACK_FIX)||v.invz!=PC_GEOMETRY_SATURATED))return;
 vertex_put(h,dst&0x1fffffffu,v);
}
/* R146: fixed-size screen-facing ECD sprite in camera space. Project
 * with the same forward Z as the center: translating in the view plane
 * (all horizontal directions at either vertical pole) changes position,
 * not size. Keep the center depth, scratchpad support and retail packet. */
static inline int pc_billboard_quad(H*h,PCVertex q[4]){
 if(!pc_full_model_clip()||h->boot_phase||h->irq_active||h->stopped)return 0;
 /* R144: the retail ECD dispatcher swaps to 1f800400 before
  * calling this writer. Its 56-byte frame is in scratchpad, not RAM.
  * Validate the entire frame, including supported cached scratch alias. */
 uint32_t sp=h->r[29],phys=sp&0x1fffffffu;
 int main_stack=sp>=0x80010000u&&sp<=0x80200000u-56;
 int scratch_stack=phys>=0x1f800000u&&phys<=0x1f800400u-56&&
   (sp==phys||sp==(phys|0x80000000u));
 if((sp&3)||(!main_stack&&!scratch_stack))return 0;
 int w=(int)h->r[14],ht=(int)h->r[13],size=(int32_t)h->r[24]>>15;
 if(w<1||w>256||ht<1||ht>256||size<=0||size>16384)return 0;
 int x=(int16_t)readmem(h,sp,2),z=(int16_t)readmem(h,sp+4,2);
 int bottom=(int16_t)readmem(h,sp+2,2),top=(int16_t)readmem(h,sp+10,2);
 double height=bottom-top;if(height<=0||height>32767)return 0;
 double v[3]={x,(top+bottom)*.5,z},c[3];
 for(unsigned j=0;j<3;j++){c[j]=(int32_t)h->gte_ctrl[5+j];for(unsigned k=0;k<3;k++){unsigned m=j*3+k;c[j]+=(int16_t)(h->gte_ctrl[m/2]>>(16*(m&1)))*v[k]/4096.0;}}
 unsigned focal=(uint16_t)h->gte_ctrl[26];if(!focal)return 0;
 double pz=c[2];
 if(!(pz>=-65535&&pz<=65535))return 0;
 /* A center behind the near plane is clipped as a unit. A fixed camera-
  * space rectangle has constant world dimensions and is projected at Z;
  * radial range must not shrink an off-axis sprite at the same depth. */
 double hw=height*w/(2.0*ht),hh=height*.5;
 if(pz<=0)hw=hh=0;
 double ox=(int32_t)h->gte_ctrl[24]/65536.0,oy=(int32_t)h->gte_ctrl[25]/65536.0;
 for(unsigned i=0;i<4;i++){
  int right=(i&1)!=0;if(h->r[11]&0x2000)right=!right;
  double px=c[0]+(right?hw:-hw),py=c[1]+(i&2?hh:-hh);
  /* A billboard with its center behind the near plane is clipped as a
   * unit, never falls back to the retail projected endpoints. */
  if(pz>=1)q[i]=(PCVertex){px*focal/pz+ox,py*focal/pz+oy,1.0/pz,0};
  else q[i]=(PCVertex){px*focal+ox*pz,py*focal+oy*pz,PC_GEOMETRY_NEAR_Z_BASE+pz,0};
 }
 return 1;
}
static inline void pc_billboard_note_link(H*h,uint32_t a,uint32_t raw,unsigned n){
 if(n!=4||h->at!=0x8002bf9cu||a!=h->r[8]||(a&3)||a<0x80010000u||a>0x80200000u-40||raw>>24!=9)return;
 if(readmem(h,0x8009e888u,4)!=a+40)return;
 PCVertex q[4];if(!pc_billboard_quad(h,q))return;
 for(unsigned i=0;i<4;i++){uint32_t dst=a+8+8*i;q[i].word=readmem(h,dst,4);vertex_put(h,dst&0x1fffffffu,q[i]);}
 vertex_put(h,a&0x1fffffffu,(PCVertex){0,0,PC_GEOMETRY_BILLBOARD_LINK,raw});
}
static inline void pc_billboard_recover(H*h){
 if(h->at!=0x8002bc0cu||h->pc!=0x8002bfb4u||h->ldreg||!(int32_t)h->r[4])return;
 uint32_t p=readmem(h,0x8009e888u,4),end=readmem(h,0x8009e860u,4);
 if(p<0x80010000u||p>0x80200000u-40||p>end||end-p<40)return;
 PCVertex q[4];if(pc_billboard_quad(h,q))h->pc=0x8002bc10u;
}
#endif
