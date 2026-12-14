/* JP 5.877 [8003213c,80032610): recursive flat room geometry.
 * Staged semantic C; original retail packet path, no timing claim. */
#include "room_subdivision_shared.h"
uint32_t room_flat_subdivision_draft(H*h,uint32_t v,int32_t depth){
 uint32_t sp=h->r[29]-64,ra=h->r[31];
 for(unsigned i=0;i<3;i++)w32(h,sp+48+4*i,h->r[16+i]);w32(h,sp+60,ra);
 h->r[29]=sp;h->r[17]=v;h->r[18]=depth;
 uint32_t ret;
 if(depth>=2||!near_vertex(h,v))ret=emit_black_room_quad(h,v,0x800325dc,0x800325f0);
 else if(all_behind(h,v))ret=s16(h,v+28);
 else{
  static const uint32_t resumes[]={0x80032328,0x800323d4,0x80032484,0x80032530};
  uint32_t q=sp+16;h->r[16]=q;h->r[18]=depth+1;
  for(unsigned i=0;i<4;i++){make_child(h,q,v,i);h->r[31]=resumes[i];ret=room_flat_subdivision_draft(h,q,depth+1);}
 }
 for(unsigned i=0;i<3;i++)h->r[16+i]=rd(h,sp+48+4*i);h->r[29]=sp+64;h->r[31]=ra;h->r[2]=ret;return ret;
}
