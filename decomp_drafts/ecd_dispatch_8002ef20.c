/* JP [8002ef20,8002f748), 2088 bytes. ECD render dispatch, with original
 * descriptor lookup, guest jump table, stack switch, and shared renderers.
 * Case addresses are observed in retained instruction listings; table contents
 * are intentionally read from guest data, not guessed from case order. */
#include "rendering_draft_shared.h"
#define STACK_TOKEN 0x8009d5a0u
static int dispatch_call(H*h,uint32_t target,uint32_t resume,unsigned n,uint32_t a,uint32_t b,uint32_t c,uint32_t d){uint32_t arg[]={a,b,c,d};for(unsigned i=0;i<n;i++)h->r[4+i]=arg[i];return call(h,target,resume);}
#define CALL(t,r,n,a,b,c,d) do{if(!dispatch_call(h,t,r,n,a,b,c,d))return;}while(0)
#define DESC rd(h,gp+0x1534)
#define SCALE rd(h,e+8)
#define SUB(r,d,s) CALL(0x8002cd68,r,3,e,d,s,0)
#define VERTICAL(r) CALL(0x8002d760,r,4,e,64,255,0)
#define BILL(r,i,o,f) CALL(0x8002bae4,r,4,i,o,e,f)
#define MODEL(r,d,s) CALL(0x8002e0ac,r,3,e,d,s,0)
static uint32_t angle_sector(H*h,uint32_t e,uint32_t resume){uint32_t x=(uint32_t)(s16(h,e+0x14)-s16(h,0x8009e8c4)),z=(uint32_t)(s16(h,e+0x16)-s16(h,0x8009e8ca));dispatch_call(h,0x8009d5b4,resume,2,x,z,0,0);return ((u16(h,e+0x1e)-h->r[2]+64)&4095)>>9;}
static int32_t product_low(H*h,uint32_t a,int32_t b){int64_t v=(int64_t)(int32_t)a*b;h->lo=(uint32_t)v;h->hi=(uint32_t)((uint64_t)v>>32);return (int32_t)h->lo;}
static int restore_stack(H*h,uint32_t resume){uint32_t token=rd(h,STACK_TOKEN);return !token||dispatch_call(h,0x8006c9b0,resume,1,token,0,0,0);}
void ecd_dispatch_draft(H*h,uint32_t e){
 uint32_t sp=h->r[29]-48,gp=h->r[28],s0=h->r[16],s1=h->r[17],ra=h->r[31];w32(h,sp+32,s0);w32(h,sp+36,s1);w32(h,sp+40,ra);h->r[29]=sp;h->r[16]=e;
 CALL(0x8006c9b0,0x8002ef40,1,0x1f800400,0,0,0);w32(h,STACK_TOKEN,h->r[2]);
 if((int32_t)rd(h,e+4)>=0){
  w32(h,gp+0x153c,e);uint32_t src=rd(h,gp+0x153c);e=0x800a0540;
  w16(h,e+0x14,u16(h,src+0x14));w16(h,e+0x16,u16(h,src+0x16));w16(h,e+0x18,u16(h,src+0x18));w32(h,e+8,rd(h,src+8));w16(h,e+0x12,u16(h,src+0x12));w16(h,e+0x1c,u16(h,src+6));uint32_t kind=u16(h,rd(h,src+0xc));h->r[16]=e;w32(h,gp+0x153c,0);w16(h,e+0x4c,kind);uint32_t dir=u16(h,src+0x1c);w16(h,e+0x56,64);w16(h,e+0x1a,0);w32(h,e+4,1);w16(h,e+0x1e,dir);
 }
 uint32_t d=rd(h,0x8008e55c+4u*(uint32_t)s16(h,e+0x4c));w32(h,gp+0x1534,d);uint32_t type=u16(h,d)&15;
 uint32_t target=type<14?rd(h,0x80011d20+4*type):0x8002f6d0;
 uint32_t sector,flags,scale;
 switch(target){
 case 0x8002f044:
  if(!s16(h,DESC+2))break;
  if(!restore_stack(h,0x8002f078))return;
  w32(h,STACK_TOKEN,0);CALL(0x800285b4,0x8002f70c,2,0x80011d00,s16(h,e+0x1a),0,0);break;
 case 0x8002f094: d=DESC;BILL(0x8002f39c,s16(h,d+2),0,s16(h,d));break;
 case 0x8002f0ac: d=DESC;BILL(0x8002f39c,s16(h,d+4),s16(h,d+2),s16(h,d));break;
 case 0x8002f0c8:
  if(rd(h,0x80156da0)&&(rd(h,e+4)&64))VERTICAL(0x8002f100);
  d=DESC;h->r[17]=d;sector=angle_sector(h,e,0x8002f128);if(h->stopped)return;
  BILL(0x8002f198,s16(h,d+0x14+2*sector),0,(int16_t)(u16(h,d+0x12)^(sector>=5?0x2000:0)));
  /* fall through to second directional billboard */
 case 0x8002f198:
  d=DESC;h->r[17]=d;sector=angle_sector(h,e,0x8002f1c0);if(h->stopped)return;
  BILL(0x8002f22c,s16(h,d+2+2*sector),0,(int16_t)(u16(h,d)^(sector>=5?0x2000:0)));
  d=DESC;if(u16(h,d)&0x4000)SUB(0x8002f540,d+0x26,(uint32_t)s16(h,d+0x24)<<8);break;
 case 0x8002f254:
  CALL(0x8002bfc0,0x8002f260,2,e,DESC,0,0);d=DESC;BILL(0x8002f278,s16(h,d+0xc),0,s16(h,d+0xa));d=DESC;{
  uint32_t saved_scale=SCALE;
  w32(h,e+8,(uint32_t)(product_low(h,saved_scale,s16(h,d+0xe))>>8));scale=(uint32_t)(product_low(h,SCALE,s16(h,d+0xe))>>8);
  w32(h,gp+0x1538,saved_scale);SUB(0x8002f2c0,d+0x10,scale);w32(h,e+8,rd(h,gp+0x1538));break;
  }
 case 0x8002f2cc:
  if(rd(h,0x80156da0)&&(rd(h,e+4)&64))VERTICAL(0x8002f304);
  d=DESC;h->r[17]=d;sector=angle_sector(h,e,0x8002f32c);if(h->stopped)return;
  BILL(sector>=5?0x8002f380:0x8002f39c,s16(h,d+2+2*sector),0,(int16_t)(u16(h,d)^(sector>=5?0x2000:0)));break;
 case 0x8002f3a4:
  d=DESC;flags=u16(h,d);if(flags&0x8000){int32_t id=s16(h,e+0x6a);uint32_t player=rd(h,0x8009e97c);int same=!id||(uint32_t)id==player||(id==5&&(player&1));w16(h,d,same?flags|0x400:flags&0xfbff);}
  if(rd(h,0x80156da0)&&(u16(h,DESC)&0x80)&&(rd(h,e+4)&64))VERTICAL(0x8002f474);
  MODEL(0x8002f484,DESC,0);d=DESC;if(u16(h,d)&0x4000)SUB(0x8002f540,d+8,(uint32_t)s16(h,d+6)<<8);break;
 case 0x8002f4ac:
  if(rd(h,0x80156da0)&&(u16(h,DESC)&0x80)&&(rd(h,e+4)&64))VERTICAL(0x8002f500);
  d=DESC;MODEL(0x8002f514,d,s16(h,d+6));d=DESC;if(u16(h,d)&0x4000)SUB(0x8002f540,d+0xa,(uint32_t)s16(h,d+8)<<8);break;
 case 0x8002f548:
  if(rd(h,0x80156da0)&&(rd(h,e+4)&64))VERTICAL(0x8002f580);
  if(!restore_stack(h,0x8002f59c))return;w32(h,STACK_TOKEN,0);MODEL(0x8002f5b4,DESC,0);d=DESC;if(u16(h,d)&0x4000)SUB(0x8002f5e0,d+8,(uint32_t)s16(h,d+6)<<8);goto done;
 case 0x8002f5e8: CALL(0x8002c768,0x8002f5f4,2,e,DESC,0,0);break;
 case 0x8002f5fc: SUB(0x8002f60c,DESC,SCALE);break;
 case 0x8002f614:
  w16(h,e+0x18,u16(h,e+0x18)-12-u16(h,0x8009e7f4));SUB(0x8002f63c,DESC,SCALE);
  w16(h,e+0x18,u16(h,e+0x18)+12);SUB(0x8002f658,DESC,SCALE);
  w16(h,e+0x18,u16(h,e+0x18)+2*u16(h,0x8009e7f4)-256);SUB(0x8002f684,DESC,SCALE);
  w16(h,e+0x18,u16(h,e+0x18)+12);SUB(0x8002f6a0,DESC,SCALE);
  w16(h,e+0x18,u16(h,e+0x18)+244-u16(h,0x8009e7f4));break;
 case 0x8002f6bc: CALL(0x8002b32c,0x8002f6c8,2,e,DESC,0,0);break;
 case 0x8002f6d0:
  if(!restore_stack(h,0x8002f6ec))return;w32(h,STACK_TOKEN,0);CALL(0x800285b4,0x8002f70c,2,0x80011d0c,s16(h,DESC),0,0);break;
 default:stop(h,"unrecognized retained ECD dispatch case",target);return;
 }
 if(!restore_stack(h,0x8002f728))return;w32(h,STACK_TOKEN,0);
 done:h->r[16]=s0;h->r[17]=s1;h->r[31]=ra;h->r[29]=sp+48;
}
