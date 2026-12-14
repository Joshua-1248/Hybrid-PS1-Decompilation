/* JP 5.877 ecd_render_geometry_8002d454 [0x8002d454,0x8002d760).
 * Behavioral C reconstruction, not historical compiler matching. Renders
 * four closed vertical line loops around an ECD record. Keep repeated
 * edges, one initial buffer check and early depth rejection as in retail. */
#include "runtime.h"
uint32_t ecd_wireframe_draft(H*h,uint32_t ecd,uint32_t red,uint32_t green,uint32_t blue){
 const uint32_t sp=h->r[29]-96,pointer=0x8009e888,limit=0x8009e860,ot=0x8009e78c;
 h->r[29]=sp;for(unsigned i=0;i<6;i++)writemem(h,sp+72+4*i,h->r[16+i],4);
 uint32_t result=0;
 if(readmem(h,pointer,4)>=readmem(h,limit,4))goto done;
 int32_t x=(int16_t)readmem(h,ecd+0x14,2),z=(int16_t)readmem(h,ecd+0x16,2),y=(int16_t)readmem(h,ecd+0x18,2),r=(int16_t)readmem(h,ecd+0x1c,2),height=(int16_t)readmem(h,ecd+0x56,2);
 if(r<0)r=2;if(height<0)height=-height;
 for(unsigned i=0;i<4;i++)writemem(h,sp+i*8+2,i<2?y-height:y,2);
 for(unsigned side=0;side<4;side++){
  for(unsigned i=0;i<4;i++){
   int right=i==1||i==2;
   int32_t xx=(side&1)?x+(side==3?r:-r):x+(right?r:-r);
   int32_t zz=(side&1)?z+(right?r:-r):z+(side==2?r:-r);
   writemem(h,sp+i*8,xx,2);writemem(h,sp+i*8+4,zz,2);
  }
  for(unsigned i=0;i<4;i++){
   uint32_t v=sp+32+i*8;
   const uint32_t origin[]={0x8009e8c4,0x8009e8c6,0x8009e8ca};
   for(unsigned j=0;j<3;j++)writemem(h,v+2*j,readmem(h,sp+i*8+2*j,2)-readmem(h,origin[j],2),2);
   gte_write(h,0,0,readmem(h,v,4));gte_write(h,1,0,readmem(h,v+4,4));gte_cmd(h,0x00180001u);
   h->at=0x8002d640;pc_store_sxy(h,v,14);writemem(h,sp+64,gte_read(h,31,1),4);
   if(readmem(h,sp+64,4)&0x40000){result=0x40000;goto done;}
  }
  for(unsigned i=0;i<4;i++){
   uint32_t p=readmem(h,pointer,4),v=sp+32+i*8,n=sp+32+((i+1)&3)*8;
   writemem(h,pointer,p+16,4);writemem(h,p+3,3,1);writemem(h,p+7,0x40,1);
   writemem(h,p+8,readmem(h,v,2),2);writemem(h,p+10,readmem(h,v+2,2),2);writemem(h,p+12,readmem(h,n,2),2);
   writemem(h,p+4,red,1);writemem(h,p+5,green,1);writemem(h,p+6,blue,1);writemem(h,p+14,readmem(h,n+2,2),2);
   uint32_t slot=readmem(h,ot,4)+128,old=readmem(h,slot,4);
   h->at=0x8002d708;writemem(h,p,(readmem(h,p,4)&0xff000000u)|(old&0xffffffu),4);h->at=0x8002d71c;writemem(h,slot,(old&0xff000000u)|(p&0xffffffu),4);
  }
 }
 result=1;
done:
 h->r[29]=sp+96;return result;
}
