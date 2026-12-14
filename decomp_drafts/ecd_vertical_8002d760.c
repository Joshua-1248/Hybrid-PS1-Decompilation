/* JP 5.877 [8002d760,8002daf8): 920-byte ECD vertical outline.
 * Host-side semantic reconstruction. Retains retail's asymmetric depth
 * check, signed projected width calculation, four F2 packets and single
 * capacity check. Not a historical compiler match or dispatch replacement. */
#include "runtime.h"
static void outline_line(H*h,uint32_t p,uint32_t x0,uint32_t y0,uint32_t x1,uint32_t y1,uint32_t r,uint32_t g,uint32_t b,uint32_t site){
 writemem(h,0x8009e888,p+16,4);
 writemem(h,p+3,3,1);writemem(h,p+7,0x40,1);
 writemem(h,p+8,x0,2);writemem(h,p+10,y0,2);writemem(h,p+12,x1,2);writemem(h,p+14,y1,2);
 writemem(h,p+4,r,1);writemem(h,p+5,g,1);writemem(h,p+6,b,1);
 uint32_t slot=readmem(h,0x8009e78c,4)+128,old=readmem(h,slot,4);
 h->at=site;writemem(h,p,(readmem(h,p,4)&0xff000000u)|(old&0xffffffu),4);
 h->at=(site==0x8002da48?0x8002da64:site==0x8002dad4?0x8002dae8:site+0x1c);writemem(h,slot,(old&0xff000000u)|(p&0xffffffu),4);
}
uint32_t ecd_vertical_draft(H*h,uint32_t e,uint32_t r,uint32_t g,uint32_t b){
 uint32_t sp=h->r[29]-40,p=readmem(h,0x8009e888,4),ret=0;
 h->r[29]=sp;
 if(p>=readmem(h,0x8009e860,4))goto done;
 uint32_t x=readmem(h,e+0x14,2)-readmem(h,0x8009e8c4,2),y=readmem(h,e+0x18,2)-readmem(h,0x8009e8c6,2),z=readmem(h,e+0x16,2)-readmem(h,0x8009e8ca,2);
 int32_t height=(int16_t)readmem(h,e+0x56,2);
 for(unsigned i=0;i<2;i++){writemem(h,sp+8*i,x,2);writemem(h,sp+8*i+2,y-(i?height:0),2);writemem(h,sp+8*i+4,z,2);}
 gte_write(h,0,0,readmem(h,sp,4));gte_write(h,1,0,readmem(h,sp+4,4));gte_cmd(h,0x00180001);
 h->at=0x8002d808;pc_store_sxy(h,sp+16,14);uint32_t depth=gte_read(h,19,0);writemem(h,sp+32,depth,4);
 if((int32_t)depth<81){ret=sp+8;goto done;}
 gte_write(h,0,0,readmem(h,sp+8,4));gte_write(h,1,0,readmem(h,sp+12,4));gte_cmd(h,0x00180001);
 h->at=0x8002d840;pc_store_sxy(h,sp+24,14);
 uint32_t ax=readmem(h,sp+16,2),ay=readmem(h,sp+18,2),bx=readmem(h,sp+24,2),by=readmem(h,sp+26,2);
 int32_t radius=(int16_t)readmem(h,e+0x1c,2),half=1;
 if(height){int32_t product=radius*((int32_t)(int16_t)ay-(int32_t)(int16_t)by);half=product/height;h->lo=(uint32_t)half;h->hi=(uint32_t)(product%height);}
 outline_line(h,p,ax-half,ay,ax+half,ay,r,g,b,0x8002d928);
 outline_line(h,p+16,bx-half,by,bx+half,by,r,g,b,0x8002d9bc);
 outline_line(h,p+32,ax-half,ay,bx-half,by,r,g,b,0x8002da48);
 outline_line(h,p+48,ax+half,ay,bx+half,by,r,g,b,0x8002dad4);
 ret=readmem(h,readmem(h,0x8009e78c,4)+128,4);
done:h->r[29]=sp+40;return ret;
}
