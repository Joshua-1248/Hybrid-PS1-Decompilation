/* Semantic C draft of the 308-byte packet-writing tail of
 * ecd_render_geometry_8002c768 [8002cc00,8002cd34). This is NOT a whole
 * function or a matching-C promotion. The guest caller supplies the
 * projected stack vertices, texture index and dimensions. The adapter
 * preserves authenticated PC-port metadata hooks at original SH/SW sites. */
#include "runtime.h"
void ecd_ft4_packet_tail_draft(H*h,uint32_t packet,uint32_t sp,uint32_t index,uint32_t width,uint32_t height,uint32_t tpage){
    h->at=0x8002cc04;writemem(h,packet+22,tpage,2);
    for(unsigned i=0;i<4;i++){
        uint32_t x=readmem(h,sp+0x48+8*i,2),y=readmem(h,sp+0x4a+8*i,2);
        h->at=0x8002cc10+0x18*i;writemem(h,packet+8+8*i,x,2);
        h->r[2]=y;h->at=0x8002cc1c+0x18*i;writemem(h,packet+10+8*i,y,2);
    }
    uint32_t texture=0x80101d90u+20*index;
    uint32_t u=readmem(h,texture+10,1),v=readmem(h,texture+12,1);
    uint32_t right=u+width-1,bottom=v+height-1;
    h->at=0x8002cc7c;writemem(h,packet+14,readmem(h,texture+6,2),2);
    h->at=0x8002cc88;writemem(h,packet+12,u,1);
    h->at=0x8002cc94;writemem(h,packet+13,v,1);
    h->at=0x8002cca8;writemem(h,packet+20,right,1);
    h->at=0x8002ccb4;writemem(h,packet+21,v,1);
    h->at=0x8002ccc0;writemem(h,packet+28,u,1);
    h->at=0x8002ccd4;writemem(h,packet+29,bottom,1);
    h->at=0x8002cce8;writemem(h,packet+36,right,1);
    h->at=0x8002ccfc;writemem(h,packet+37,bottom,1);
    uint32_t ot=readmem(h,0x8009e78cu,4)+128;
    uint32_t old=readmem(h,ot,4),header=readmem(h,packet,4);
    h->at=0x8002cd1c;writemem(h,packet,(header&0xff000000u)|(old&0x00ffffffu),4);
    h->at=0x8002cd30;writemem(h,ot,(old&0xff000000u)|(packet&0x00ffffffu),4);
}
