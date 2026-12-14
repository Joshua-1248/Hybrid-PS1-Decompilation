/* ECD screen-space textured centre and radial Gouraud line/triangle fan.
 * JP [8002b32c,8002ba28), 1788 bytes. Reconstructed from retained AOT
 * instruction sites; not a historical compiler match or dispatch replacement. */
#include "runtime.h"
static uint32_t rd(H*h,uint32_t a){return readmem(h,a,4);}
static uint32_t u16(H*h,uint32_t a){return readmem(h,a,2);}
static int32_t s16(H*h,uint32_t a){return (int16_t)u16(h,a);}
static uint32_t u8(H*h,uint32_t a){return readmem(h,a,1);}
static void w32(H*h,uint32_t a,uint32_t v){writemem(h,a,v,4);}
static void w16(H*h,uint32_t a,uint32_t v){writemem(h,a,v,2);}
static void w8(H*h,uint32_t a,uint32_t v){writemem(h,a,v,1);}
static int32_t mul(H*h,int32_t a,int32_t b){int64_t v=(int64_t)a*b;h->lo=(uint32_t)v;h->hi=(uint32_t)((uint64_t)v>>32);return (int32_t)h->lo;}
static int32_t quotient(H*h,int32_t a,int32_t b){h->lo=(uint32_t)(a/b);h->hi=(uint32_t)(a%b);return (int32_t)h->lo;}
static uint32_t allocate(H*h,unsigned size){uint32_t p=rd(h,0x8009e888);w32(h,0x8009e888,p+size);return p;}
static uint32_t link(H*h,uint32_t p,uint32_t header_site,uint32_t slot_site){uint32_t ot=rd(h,0x8009e78c)+0x7c;h->at=header_site;w32(h,p,(rd(h,p)&0xff000000u)|(rd(h,ot)&0xffffffu));uint32_t v=(rd(h,ot)&0xff000000u)|(p&0xffffffu);h->at=slot_site;w32(h,ot,v);return v;}
static uint32_t draw_mode(H*h,uint32_t sp,uint32_t mode,uint32_t resume,uint32_t header_site,uint32_t slot_site){uint32_t p=allocate(h,12);w32(h,sp+16,0);h->r[16]=p;h->r[4]=p;h->r[5]=1;h->r[6]=1;h->r[7]=mode;h->r[31]=resume;h->pc=0x80070bdc;for(unsigned i=0;i<4096&&h->pc!=resume&&!h->stopped;i++){if(!aot_dispatch(h)){stop(h,"ECD draw mode dispatch",h->pc);break;}}if(h->pc!=resume&&!h->stopped)stop(h,"ECD draw mode return",h->pc);return link(h,p,header_site,slot_site);}
static int32_t trig(H*h,uint32_t angle){return (int32_t)rd(h,0x8008f91c+4*(angle&4095));}
static void xy(H*h,uint32_t p,uint32_t x,uint32_t y){w16(h,p,x);w16(h,p+2,y);}
uint32_t ecd_primitive_draft(H*h,uint32_t e,uint32_t d){
 uint32_t sp=h->r[29]-112,saved[10],ret=0;
 for(unsigned i=0;i<8;i++){saved[i]=h->r[16+i];w32(h,sp+72+4*i,saved[i]);}saved[8]=h->r[30];saved[9]=h->r[31];w32(h,sp+104,saved[8]);w32(h,sp+108,saved[9]);h->r[29]=sp;
 if(rd(h,0x8009e888)>=rd(h,0x8009e860))goto done;
 int32_t extent=s16(h,d+6),segments=s16(h,d+2),palette=s16(h,d+4),spread=s16(h,d+10);uint32_t radial_scale=(uint32_t)s16(h,d+8)<<8;
 w32(h,sp+48,radial_scale);w32(h,sp+40,(uint32_t)segments);w32(h,sp+56,(uint32_t)spread);
 uint32_t angle=(u16(h,d)&0x2000)?((uint32_t)s16(h,e+0x44)*61)&4095:(uint32_t)s16(h,d+12);
 w16(h,sp+24,u16(h,e+0x14)-u16(h,0x8009e8c4));w16(h,sp+28,u16(h,e+0x16)-u16(h,0x8009e8ca));w16(h,sp+26,u16(h,e+0x18)-u16(h,0x8009e8c6));
 gte_write(h,0,0,rd(h,sp+24));gte_write(h,1,0,rd(h,sp+28));gte_cmd(h,0x00180001);uint32_t flag=gte_read(h,31,1);w32(h,sp+32,flag);ret=flag&0x40000;if(ret)goto done;
 h->at=0x8002b448;pc_store_sxy(h,sp+24,14);uint32_t depth=gte_read(h,19,0);w32(h,sp+36,depth);ret=(uint32_t)extent<<2;if((int32_t)depth<=0)goto done;
 int32_t size=quotient(h,(int32_t)((uint32_t)extent*160u),(int32_t)depth);int32_t x=s16(h,sp+24),y=s16(h,sp+26);ret=0;if(size>=161)goto done;
 h->r[17]=(uint32_t)y;draw_mode(h,sp,0,0x8002b4d4,0x8002b528,0x8002b548);if(h->stopped)goto done;
 uint32_t color0=rd(h,0x80096c3c+(uint32_t)palette*4),color1=rd(h,0x80096c50+(uint32_t)palette*4),color2=rd(h,0x80096c64+(uint32_t)palette*4);
 uint32_t p=allocate(h,40);w8(h,p+3,9);int32_t half=size>>1;int32_t half_y=(int32_t)((uint32_t)size<<8)>>9;
 xy(h,p+8,x-half,y-half_y);xy(h,p+16,x+half,y-half_y);xy(h,p+24,x-half,y+half_y);xy(h,p+32,x+half,y+half_y);w32(h,p+4,color0);w16(h,sp+64,y);
 uint32_t u=u8(h,0x801031ae),v=u8(h,0x801031b0),w=u8(h,0x801031b2),height=u8(h,0x801031b4);
 for(unsigned i=0;i<4;i++){w8(h,p+12+8*i,u+((i&1)?w-1:0));w8(h,p+13+8*i,v+((i&2)?height-1:0));}
 w8(h,p+7,0x2e);int32_t radius=mul(h,(int32_t)radial_scale,size)>>16;w16(h,p+22,(u16(h,0x801031ac)&0xff9f)|0x20);
 if(!segments){h->lo=UINT32_MAX;h->hi=4096;stop(h,"unsupported trap",0x0007000d);goto done;}
 int32_t step=quotient(h,4096,segments);w16(h,p+14,u16(h,0x801031aa));link(h,p,0x8002b6e4,0x8002b6f8);
 /* Negative/zero steps do not terminate in the original; avoid hanging the host draft. */
 if(step<=0){stop(h,"nonterminating ECD fan segment count",0x8002b980);goto done;}
 for(int32_t progress=0;progress<4096;progress+=step,angle+=step){
  angle&=4095;uint32_t plus=(angle+(uint32_t)spread)&4095,minus=(angle-(uint32_t)spread)&4095;
  int32_t px=x+(mul(h,radius,trig(h,plus))>>16),py=y+(mul(h,radius,trig(h,1024-plus))>>16);
  p=allocate(h,20);w8(h,p+3,4);w32(h,p+4,color0);w8(h,p+7,0x52);xy(h,p+8,x,y);w32(h,p+12,color2);xy(h,p+16,px,py);link(h,p,0x8002b7e8,0x8002b7fc);
  int32_t mx=x+(mul(h,size,trig(h,angle))>>16),my=y+(mul(h,size,trig(h,1024-angle))>>16);
  p=allocate(h,28);w8(h,p+3,6);w32(h,p+4,color0);w32(h,p+12,color1);w32(h,p+20,color2);w8(h,p+7,0x32);xy(h,p+8,x,y);xy(h,p+16,mx,my);xy(h,p+24,px,py);link(h,p,0x8002b894,0x8002b8b0);
  int32_t nx=x+(mul(h,radius,trig(h,minus))>>16),ny=y+(mul(h,radius,trig(h,1024-minus))>>16);
  p=allocate(h,28);w8(h,p+3,6);w32(h,p+4,color0);w32(h,p+12,color1);w32(h,p+20,color2);w8(h,p+7,0x32);xy(h,p+8,x,y);xy(h,p+16,mx,my);xy(h,p+24,nx,ny);link(h,p,0x8002b968,0x8002b984);
 }
 ret=draw_mode(h,sp,32,0x8002b9b4,0x8002b9dc,0x8002b9f0);
 done:for(unsigned i=0;i<8;i++)h->r[16+i]=saved[i];h->r[30]=saved[8];h->r[31]=saved[9];h->r[29]=sp+112;return ret;
}
