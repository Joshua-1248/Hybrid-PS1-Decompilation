/* JP 5.877 [80032610,80032dd4): recursive textured room geometry.
 * Preserves original UV half-size truncation, black far fallback, and
 * tentative GT4 allocation/rollback on GTE flag 0x40000. Staged only. */
#include "room_subdivision_shared.h"
static uint32_t textured_leaf(H*h,uint32_t v,uint32_t uv,uint32_t sp){
 if(s16(h,v+4)>=2001)return emit_black_room_quad(h,v,0x80032b58,0x80032db0);
 project_three(h,v);uint32_t p=rd(h,0x8009e888);w32(h,0x8009e888,p+52);w8(h,p+3,12);
 uint32_t flag=gte_read(h,31,1);w32(h,sp+56,flag);
 for(unsigned i=0;i<3;i++)pc_store_sxy(h,p+8+12*i,12+i);
 if(flag&0x40000){w32(h,0x8009e888,p);return p;}
 gte_write(h,6,0,rd(h,0x8009e84c));
 uint32_t u=u8(h,uv),t=u8(h,uv+1),du=u8(h,uv+2),dt=u8(h,uv+3);
 for(unsigned i=0;i<4;i++){
  gte_write(h,8,0,(uint32_t)s16(h,v+4+8*i)*2u);gte_cmd(h,0x00780010);
  if(!i){w16(h,p+14,u16(h,0x8009e972));w16(h,p+26,u16(h,h->r[28]+0x191c));}
  else{unsigned j=i-1;w8(h,p+12*i,u+(j&1?du:0));w8(h,p+12*i+1,t+(j&2?dt:0));}
  w32(h,p+4+12*i,gte_read(h,22,0));
 }
 w8(h,p+7,0x3e);project_fourth(h,v);w8(h,p+48,u+du);w8(h,p+49,t+dt);flag=gte_read(h,31,1);w32(h,sp+56,flag);pc_store_sxy(h,p+44,14);
 if(flag&0x40000){w32(h,0x8009e888,p);return p;}
 return link_room_packet(h,p,0x80032d9c,0x80032db0);
}
uint32_t room_textured_subdivision_draft(H*h,uint32_t v,int32_t depth,uint32_t uv){
 uint32_t sp=h->r[29]-88,ra=h->r[31];
 for(unsigned i=0;i<4;i++)w32(h,sp+64+4*i,h->r[16+i]);w32(h,sp+80,ra);h->r[29]=sp;h->r[18]=v;h->r[19]=depth;
 uint32_t ret;
 int split=depth<2&&(near_vertex(h,v)||(!depth&&s16(h,v+4)<768));
 if(!split)ret=textured_leaf(h,v,uv,sp);
 else if(all_behind(h,v))ret=s16(h,v+28);
 else{
  static const uint32_t resumes[]={0x80032860,0x8003291c,0x800329dc,0x80032a98};
  uint32_t q=sp+16,t=sp+48;h->r[16]=q;h->r[17]=t;h->r[19]=depth+1;
  for(unsigned i=0;i<4;i++){
   make_child(h,q,v,i);
   if(i==0){w8(h,t,u8(h,uv));w8(h,t+1,u8(h,uv+1));w8(h,t+2,u8(h,uv+2)>>1);w8(h,t+3,u8(h,uv+3)>>1);}
   else if(i==1)w8(h,t,u8(h,t)+u8(h,t+2));
   else if(i==2)w8(h,t+1,u8(h,t+1)+u8(h,t+3));
   else w8(h,t,u8(h,t)-u8(h,t+2));
   h->r[31]=resumes[i];ret=room_textured_subdivision_draft(h,q,depth+1,t);
  }
 }
 for(unsigned i=0;i<4;i++)h->r[16+i]=rd(h,sp+64+4*i);h->r[29]=sp+88;h->r[31]=ra;h->r[2]=ret;return ret;
}
