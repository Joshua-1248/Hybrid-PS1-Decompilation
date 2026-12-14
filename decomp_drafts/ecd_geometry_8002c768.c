/* Complete JP 5.877 ECD textured quad caller [8002c768,8002cd68),
 * 1536 original bytes, including the previously staged FT4 packet tail.
 * Semantic C; uses original translated Psy-Q matrix calls at their real
 * return addresses. Keep the retail signed/low-word scale arithmetic,
 * rotation order, rejection flags, and texture blend selection. */
#include "runtime.h"
void ecd_ft4_packet_tail_draft(H*,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
static int call_library(H*h,uint32_t target,uint32_t resume){
 h->r[31]=resume;h->pc=target;
 for(unsigned i=0;i<1024&&h->pc!=resume&&!h->stopped;i++){
  if(!aot_dispatch(h)){stop(h,"ECD draft library dispatch",h->pc);return 0;}
 }
 if(h->pc!=resume||h->stopped){stop(h,"ECD draft library return",h->pc);return 0;}
 return 1;
}
static void vec_load(H*h,unsigned reg,uint32_t addr){gte_write(h,reg,0,readmem(h,addr,4));gte_write(h,reg+1,0,readmem(h,addr+4,4));}
uint32_t ecd_geometry_draft(H*h,uint32_t e,uint32_t descriptor){
 uint32_t sp=h->r[29]-168,ret=0,saved[10];
 for(unsigned i=0;i<8;i++){saved[i]=h->r[16+i];writemem(h,sp+128+4*i,saved[i],4);}
 saved[8]=h->r[30];saved[9]=h->r[31];writemem(h,sp+160,saved[8],4);writemem(h,sp+164,saved[9],4);h->r[29]=sp;
 if(readmem(h,0x8009e888,4)>=readmem(h,0x8009e860,4))goto done;
 int32_t index=(int16_t)readmem(h,descriptor+2,2);uint32_t texture=0x80101d90u+20u*(uint32_t)index;
 if(!readmem(h,texture,4))goto done;
 uint32_t width=readmem(h,texture+14,2),height=readmem(h,texture+16,2),scale=readmem(h,e+8,4);
 int32_t halfx=(int32_t)(width*scale)>>16,vertical=(int32_t)(height*scale)>>15;
 uint32_t y=readmem(h,e+0x18,2)-readmem(h,0x8009e8c6,2);
 for(unsigned i=0;i<4;i++){uint32_t v=sp+0x48+8*i;writemem(h,v,(i&1)?halfx:-halfx,2);writemem(h,v+2,y-(i<2?vertical:0),2);writemem(h,v+4,0,2);}
 /* MULT leaves the last signed product in HI/LO before the matrix calls. */
 int64_t prod=(int64_t)height*(int32_t)scale;h->lo=(uint32_t)prod;h->hi=(uint32_t)((uint64_t)prod>>32);
 h->r[21]=e;h->r[30]=descriptor;h->r[19]=(uint32_t)index;h->r[22]=width;h->r[23]=height;
 if(!call_library(h,0x8006e44c,0x8002c864))goto done;
 writemem(h,sp+16,0,2);writemem(h,sp+18,readmem(h,e+0x1e,2),2);writemem(h,sp+20,0,2);
 uint32_t matrix=sp+40;h->r[16]=matrix;h->r[4]=sp+16;h->r[5]=matrix;
 if(!call_library(h,0x8006e8ac,0x8002c884))goto done;
 for(unsigned i=0;i<3;i++)writemem(h,sp+24+4*i,0,4);
 h->r[4]=matrix;h->r[5]=sp+24;if(!call_library(h,0x8006e69c,0x8002c89c))goto done;
 h->r[4]=matrix;if(!call_library(h,0x8006e6cc,0x8002c8a4))goto done;
 h->r[4]=matrix;if(!call_library(h,0x8006e72c,0x8002c8ac))goto done;
 for(unsigned i=0;i<4;i++){
  uint32_t v=sp+0x48+8*i;vec_load(h,0,v);gte_cmd(h,0x00486012);
  for(unsigned j=0;j<3;j++)writemem(h,v+2*j,gte_read(h,9+j,0),2);
 }
 h->r[20]=sp+0x48;h->r[18]=sp+0x50;h->r[16]=sp+0x58;h->r[17]=sp+0x60;
 if(!call_library(h,0x8006e4ec,0x8002c974))goto done;
 uint32_t x=readmem(h,e+0x14,2)-readmem(h,0x8009e8c4,2),z=readmem(h,e+0x16,2)-readmem(h,0x8009e8ca,2);
 for(unsigned i=0;i<4;i++){uint32_t v=sp+0x48+8*i;writemem(h,v,readmem(h,v,2)+x,2);writemem(h,v+4,readmem(h,v+4,2)+z,2);}
 for(unsigned i=0;i<3;i++)vec_load(h,2*i,sp+0x48+8*i);
 gte_cmd(h,0x00280030);uint32_t flag=gte_read(h,31,1);writemem(h,sp+0x70,flag,4);
 ret=flag&0x40000;if(ret)goto done;
 for(unsigned i=0;i<3;i++){h->at=0x8002ca3c+4*i;pc_store_sxy(h,sp+0x48+8*i,12+i);}
 writemem(h,sp+0x74,gte_read(h,19,0),4);
 vec_load(h,0,sp+0x60);gte_cmd(h,0x00180001);h->at=0x8002ca64;pc_store_sxy(h,sp+0x60,14);
 flag=gte_read(h,31,1);writemem(h,sp+0x70,flag,4);ret=flag&0x40000;if(ret)goto done;
 uint32_t p=readmem(h,0x8009e888,4);writemem(h,0x8009e888,p+40,4);writemem(h,p+3,9,1);writemem(h,p+7,0x2c,1);
 uint32_t mode=readmem(h,descriptor,2);
 if(mode&0x200){uint32_t shade=readmem(h,0x80101005,1)+32;for(unsigned i=0;i<3;i++)writemem(h,p+4+i,shade,1);}
 else if(mode&0x100){int32_t shade=(int16_t)readmem(h,0x8009e748,2);shade=shade<113?128:shade+16;for(unsigned i=0;i<3;i++)writemem(h,p+4+i,shade,1);}
 else {gte_write(h,6,0,readmem(h,0x8009e84c,4));gte_write(h,8,0,readmem(h,sp+0x74,4)*2);gte_cmd(h,0x00780010);uint32_t rgb=gte_read(h,22,0);writemem(h,sp+0x68,rgb,4);writemem(h,p+4,rgb,4);}
 uint32_t tp=readmem(h,texture+8,2),blend=mode&0x1800;
 writemem(h,p+7,blend?0x2e:0x2c,1);
 if(blend){tp&=0xff9f;if(blend==0x800)tp|=0x20;else if(blend==0x1000)tp|=0x40;}
 h->r[7]=p;ecd_ft4_packet_tail_draft(h,p,sp,(uint32_t)index,width,height,tp);
 ret=readmem(h,readmem(h,0x8009e78c,4)+128,4);
done:
 for(unsigned i=0;i<8;i++) { h->r[16+i]=saved[i]; }
 h->r[30]=saved[8];
 h->r[31]=saved[9];
 h->r[29]=sp+168;
 return ret;
}
