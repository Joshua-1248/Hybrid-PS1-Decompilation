/* JP 5.877 world_debug_label_render [8002e584,8002e664), 224 bytes.
 * The original calls sprintf("%ld", value) and the six-pixel text drawer.
 * Reconstruct caller in C, with exact original guest call/return addresses
 * because the delegated translated callees spill them to guest stack RAM.
 * This staged draft is not installed in native dispatch. */
#include "runtime.h"
static void label_call(H*h,uint32_t addr,uint32_t ret,uint32_t a,uint32_t b,uint32_t c){
 h->r[4]=a;h->r[5]=b;h->r[6]=c;h->r[31]=ret;h->pc=addr;
 while(!h->stopped&&h->pc!=ret){
  if(h->steps>=h->limit){stop(h,"draft call budget",h->pc);break;}
  if(platform_dispatch(h))continue;
  if(!aot_dispatch(h)){stop(h,"draft callee block missing",h->pc);break;}
  h->aot_blocks++;
 }
}
uint32_t world_debug_label_draft(H*h,uint32_t point,uint32_t value){
 uint32_t sp=h->r[29]-64,ra=h->r[31],s16=h->r[16];h->r[29]=sp;
 writemem(h,sp+60,ra,4);writemem(h,sp+56,s16,4);
 uint32_t result=0;
 if(readmem(h,0x8009e888,4)<readmem(h,0x8009e860,4)){
  static const uint32_t camera[3]={0x8009e8c4,0x8009e8c6,0x8009e8ca};
  for(unsigned i=0;i<3;i++)writemem(h,sp+16+2*i,readmem(h,point+2*i,2)-readmem(h,camera[i],2),2);
  gte_write(h,0,0,readmem(h,sp+16,4));gte_write(h,1,0,readmem(h,sp+20,4));gte_cmd(h,0x00180001u);
  h->at=0x8002e610;pc_store_sxy(h,sp+24,14);
  uint32_t depth=gte_read(h,19,0);writemem(h,sp+48,depth,4);
  result=(int32_t)depth<81;
  if(!result){
   h->r[16]=sp+32;h->r[2]=result;h->r[3]=readmem(h,camera[1],2);
   label_call(h,0x80084d88,0x8002e640,sp+32,0x8009d0d8,value);
   label_call(h,0x80027c28,0x8002e650,sp+32,(uint32_t)(int32_t)(int16_t)readmem(h,sp+24,2),(uint32_t)(int32_t)(int16_t)readmem(h,sp+26,2));
   result=h->r[2];
  }
 }
 h->r[16]=s16;h->r[29]=sp+64;h->r[31]=ra;return result;
}
