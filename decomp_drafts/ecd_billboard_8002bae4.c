/* JP 5.877 [8002bae4,8002bfc0), 1244 original bytes.
 * Camera-facing FT4 from two projected vertical endpoints. Semantic C draft,
 * not a historical matching promotion. The original projects a duplicate
 * endpoint with RTPT, derives signed horizontal extent from projected height,
 * and optionally reverses winding (bit 0x2000); it does not project four
 * independent world corners. Keep that distinction for a future native port. */
#include "runtime.h"
static uint32_t load16(H *h,uint32_t p){return readmem(h,p,2);}
static void mul(H*h,uint32_t x,uint32_t y){int64_t n=(int64_t)(int32_t)x*(int32_t)y;h->lo=(uint32_t)n;h->hi=(uint32_t)((uint64_t)n>>32);}
uint32_t ecd_billboard_draft(H*h,uint32_t index,uint32_t offset,uint32_t entity,uint32_t mode){
 uint32_t sp=h->r[29]-56;h->r[29]=sp;uint32_t result=0;
 uint32_t p=readmem(h,0x8009e888,4);
 if(p>=readmem(h,0x8009e860,4))goto done;
 uint32_t tex=0x80101d90u+20u*(uint32_t)(int16_t)index;
 uint32_t w=load16(h,tex+14),height=load16(h,tex+16),scale=readmem(h,entity+8,4);
 mul(h,w,scale);int32_t half=(int32_t)h->lo>>16;
 mul(h,offset,scale);int32_t lift=(int32_t)h->lo>>16;
 mul(h,height,scale);int32_t size=(int32_t)h->lo>>15;
 uint32_t x=load16(h,entity+0x14)-load16(h,0x8009e8c4),z=load16(h,entity+0x16)-load16(h,0x8009e8ca);
 uint32_t y=load16(h,entity+0x18)-load16(h,0x8009e8c6)-(uint32_t)lift;
 writemem(h,sp,x,2);writemem(h,sp+8,x,2);writemem(h,sp+4,z,2);writemem(h,sp+12,z,2);
 writemem(h,sp+2,y,2);writemem(h,sp+10,y-(uint32_t)size-(uint32_t)lift,2);
 for(unsigned i=0;i<3;i++){uint32_t a=sp+(i==1?8:0);gte_write(h,2*i,0,readmem(h,a,4));gte_write(h,2*i+1,0,readmem(h,a+4,4));}
 gte_cmd(h,0x00280030);uint32_t flag=gte_read(h,31,1);writemem(h,sp+32,flag,4);
 /* Delay-slot ADDIU assigns v0 to the stack coordinate buffer even on rejection. */
 result=sp+16;if(flag&0x40000)goto done;
 h->at=0x8002bc10;pc_store_sxy(h,sp+16,12);h->at=0x8002bc18;pc_store_sxy(h,sp+24,13);
 writemem(h,sp+36,gte_read(h,19,0),4);
 int32_t dy=(int16_t)load16(h,sp+18)-(int16_t)load16(h,sp+26);
 mul(h,(uint32_t)half,(uint32_t)dy);int32_t product=(int32_t)h->lo;
 writemem(h,0x8009e888,p+40,4);writemem(h,p+3,9,1);
 /* Retail DIV followed by explicit BREAK on zero or signed overflow. */
 if(!size||(product==INT32_MIN&&size==-1)){h->lo=!size?(product<0?1:UINT32_MAX):0x80000000u;h->hi=!size?(uint32_t)product:0;stop(h,"break",!size?0x8002bc68:0x8002bc80);goto done;}
 int32_t extent=product/size;h->lo=(uint32_t)extent;h->hi=(uint32_t)(product%size);
 if(mode&0x200){uint32_t shade=readmem(h,0x80101005,1)+32;for(unsigned i=0;i<3;i++)writemem(h,p+4+i,shade,1);}
 else if(mode&0x100){int32_t shade=(int16_t)load16(h,0x8009e748);shade=shade<113?128:shade+16;for(unsigned i=0;i<3;i++)writemem(h,p+4+i,shade,1);}
 else {gte_write(h,6,0,readmem(h,0x8009e84c,4));gte_write(h,8,0,readmem(h,sp+36,4)*2);gte_cmd(h,0x00780010);uint32_t rgb=gte_read(h,22,0);writemem(h,sp+40,rgb,4);writemem(h,p+4,rgb,4);}
 uint32_t tp=load16(h,tex+8),blend=mode&0x1800;writemem(h,p+7,blend?0x2e:0x2c,1);
 if(blend){tp&=0xff9f;if(blend==0x800)tp|=0x20;else if(blend==0x1000)tp|=0x40;}
 writemem(h,p+22,tp,2);
 uint32_t cx=load16(h,sp+16),top=load16(h,sp+26),bottom=load16(h,sp+18);
 uint32_t left=cx-(uint32_t)extent,right=cx+(uint32_t)extent;if(mode&0x2000){uint32_t t=left;left=right;right=t;}
 for(unsigned i=0;i<4;i++){writemem(h,p+8+i*8,(i&1)?right:left,2);writemem(h,p+10+i*8,(i<2)?top:bottom,2);}
 writemem(h,p+14,load16(h,tex+6),2);
 uint32_t u=readmem(h,tex+10,1),v=readmem(h,tex+12,1);
 for(unsigned i=0;i<4;i++){writemem(h,p+12+8*i,u+((i&1)?w-1:0),1);writemem(h,p+13+8*i,v+((i>=2)?height-1:0),1);}
 uint32_t ot=readmem(h,0x8009e78c,4)+128,old=readmem(h,ot,4);
 h->at=0x8002bf9c;writemem(h,p,(readmem(h,p,4)&0xff000000u)|(old&0xffffffu),4);
 result=(old&0xff000000u)|(p&0xffffffu);h->at=0x8002bfb0;writemem(h,ot,result,4);
done:
 h->r[29]=sp+56;return result;
}
