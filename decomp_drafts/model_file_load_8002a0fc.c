/* JP 5.877 [8002a0fc,8002a1fc): load a packed model file, publish model
 * pointers and relocate each record, update remaining bytes and cursor.
 * Original CD load and model relocation are shared calls. Staged only. */
#include "rendering_draft_shared.h"
uint32_t model_file_load_draft(H*h,uint32_t file){
 uint32_t sp=h->r[29]-56,gp=h->r[28],ra=h->r[31],ret=0;
 for(unsigned i=0;i<7;i++)w32(h,sp+24+4*i,h->r[16+i]);w32(h,sp+52,ra);h->r[29]=sp;
 h->r[4]=file;h->r[5]=rd(h,gp+0x1890);h->r[6]=rd(h,gp+0x1900);
 if(!call(h,0x8001ce9c,0x8002a12c))goto done;
 ret=h->r[2];h->r[18]=0;h->r[21]=ret;
 uint32_t start=rd(h,gp+0x1890),count=rd(h,start),sizes=start+4,ids=sizes+4*count,model=start+4+8*count;
 h->r[17]=sizes;h->r[20]=count;h->r[19]=ids;h->r[16]=model;
 if((int32_t)count>0){h->r[22]=0x801018d8;
  for(uint32_t i=0;i<count;i++){
   h->r[4]=model;uint32_t id=rd(h,ids);ids+=4;h->r[19]=ids;h->r[18]=i+1;w32(h,0x801018d8+4*id,model);
   if(!call(h,0x80029df4,0x8002a184))goto done;
   uint32_t len=rd(h,sizes);sizes+=4;h->r[17]=sizes;w16(h,gp+0x176a,u16(h,gp+0x176a)+1);model+=len;h->r[16]=model;
  }
 }
 w32(h,gp+0x1900,rd(h,gp+0x1900)-ret);w32(h,gp+0x1890,(rd(h,gp+0x1890)+ret+3)&~3u);
 done:for(unsigned i=0;i<7;i++)h->r[16+i]=rd(h,sp+24+4*i);h->r[29]=sp+56;h->r[31]=ra;h->r[2]=ret;return ret;
}
