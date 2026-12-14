/* JP [8002bfc0,8002c644), 1668 bytes. Semantic C draft for the
 * radial Gouraud-line + textured billboard effect. The three original
 * draw-mode packet calls and angle lookup still use translated helpers.
 * Preserve the original single capacity test and untested second RTPT
 * flag rather than silently adding new visibility/capacity policy. */
#include "runtime.h"
static uint32_t u16(H*h,uint32_t a){return readmem(h,a,2);}
static int32_t s16(H*h,uint32_t a){return (int16_t)u16(h,a);}
static int32_t mult(H*h,uint32_t a,uint32_t b){int64_t n=(int64_t)(int32_t)a*(int32_t)b;h->lo=(uint32_t)n;h->hi=(uint32_t)((uint64_t)n>>32);return (int32_t)h->lo;}
static int divide(H*h,int32_t a,int32_t b,int32_t*out,uint32_t failzero,uint32_t failoverflow){
 if(!b||(a==INT32_MIN&&b==-1)){h->lo=!b?(a<0?1:UINT32_MAX):0x80000000u;h->hi=!b?(uint32_t)a:0;stop(h,"break",!b?failzero:failoverflow);return 0;}
 *out=a/b;h->lo=(uint32_t)*out;h->hi=(uint32_t)(a%b);return 1;
}
static int call_original(H*h,uint32_t target,uint32_t resume){h->r[31]=resume;h->pc=target;for(unsigned i=0;i<4096&&h->pc!=resume&&!h->stopped;i++){if(!aot_dispatch(h)){stop(h,"radial draft library dispatch",h->pc);return 0;}}if(h->pc!=resume||h->stopped){stop(h,"radial draft library return",h->pc);return 0;}return 1;}
static void loadvec(H*h,unsigned reg,uint32_t p){gte_write(h,reg,0,readmem(h,p,4));gte_write(h,reg+1,0,readmem(h,p+4,4));}
static void link_packet(H*h,uint32_t p,uint32_t header_site,uint32_t slot_site){uint32_t ot=readmem(h,0x8009e78c,4)+128,old=readmem(h,ot,4);h->at=header_site;writemem(h,p,(readmem(h,p,4)&0xff000000u)|(old&0xffffffu),4);h->at=slot_site;writemem(h,ot,(old&0xff000000u)|(p&0xffffffu),4);}
uint32_t ecd_radial_draft(H*h,uint32_t e,uint32_t d){
 uint32_t sp=h->r[29]-120,saved[6],ret=0;
 for(unsigned i=0;i<5;i++){saved[i]=h->r[16+i];writemem(h,sp+96+4*i,saved[i],4);}saved[5]=h->r[31];writemem(h,sp+116,saved[5],4);h->r[29]=sp;h->r[17]=e;h->r[20]=d;
 if(readmem(h,0x8009e888,4)>=readmem(h,0x8009e860,4))goto done;
 h->r[4]=0;if(!call_original(h,0x8004790c,0x8002c004))goto done;
 uint32_t scale=readmem(h,e+8,4);int32_t lift=mult(h,(uint32_t)s16(h,d+8),scale)>>16;
 uint32_t x=u16(h,e+0x14)-u16(h,0x8009e8c4),z=u16(h,e+0x16)-u16(h,0x8009e8ca),y=u16(h,e+0x18)-u16(h,0x8009e8c6);
 int32_t radial=mult(h,scale,(uint32_t)s16(h,d+4))>>8;h->r[18]=(uint32_t)radial;h->r[19]=(uint32_t)lift;
 for(unsigned i=0;i<2;i++){uint32_t v=sp+16+8*i;writemem(h,v,x,2);writemem(h,v+2,y-(i?0:(uint32_t)lift),2);writemem(h,v+4,z,2);}
 loadvec(h,0,sp+16);gte_cmd(h,0x00180001);uint32_t flag=gte_read(h,31,1);writemem(h,sp+72,flag,4);ret=flag&0x40000;if(ret)goto done;
 h->at=0x8002c0c4;pc_store_sxy(h,sp+16,14);writemem(h,sp+76,gte_read(h,19,0),4);
 loadvec(h,0,sp+24);gte_cmd(h,0x00180001);h->at=0x8002c0e8;pc_store_sxy(h,sp+24,14);writemem(h,sp+16,u16(h,sp+24),2);
 uint32_t mode=u16(h,d);int32_t shade=s16(h,0x8009e748);
 if(mode&0x200)shade=(int32_t)readmem(h,0x80101005,1)+32;
 else if(mode&0x100)shade=shade<113?128:shade+16;
 else shade=shade<33?48:shade+16;
 for(unsigned i=0;i<3;i++)writemem(h,sp+32+i,(uint32_t)shade,1);
 if(!(mode&0x300)){gte_write(h,6,0,readmem(h,sp+32,4));gte_write(h,8,0,readmem(h,sp+76,4));gte_cmd(h,0x00780010);writemem(h,sp+32,gte_read(h,22,0),4);}
 uint32_t sum=0;for(unsigned i=0;i<3;i++)sum+=readmem(h,sp+32+i,1);
 int32_t radius=mult(h,sum,(uint32_t)radial)>>17;uint32_t depth=readmem(h,sp+76,4);if((int32_t)depth<=0){depth=1;writemem(h,sp+76,1,4);}
 uint32_t falloff=readmem(h,0x8009d308,4);int32_t numerator=mult(h,(uint32_t)radius,falloff);if(!divide(h,numerator,(int32_t)(depth+falloff),&radius,0x8002c204,0x8002c21c))goto done;h->r[16]=(uint32_t)radius;
 h->r[4]=0;if(!call_original(h,0x8004790c,0x8002c22c))goto done;
 h->r[4]=(uint32_t)(s16(h,e+0x14)-s16(h,0x8009e8c4));h->r[5]=(uint32_t)(s16(h,e+0x16)-s16(h,0x8009e8ca));if(!call_original(h,0x8009d5b4,0x8002c250))goto done;
 uint32_t angle=((h->r[2]-(uint32_t)s16(h,0x800ee2ee))&0xfffu)>>2;
 for(unsigned i=0;i<4;i++){
  uint32_t p=readmem(h,0x8009e888,4);writemem(h,0x8009e888,p+20,4);writemem(h,p+3,4,1);
  uint32_t sx=u16(h,sp+16),sy=u16(h,sp+18);writemem(h,p+8,sx,2);writemem(h,p+10,sy,2);
  int32_t dx=mult(h,readmem(h,0x8008f91c+angle*4,4),(uint32_t)radius)>>16;
  int32_t dy=mult(h,readmem(h,0x8008f91c+((1024-angle)&4095)*4,4),(uint32_t)radius)>>16;
  writemem(h,p+16,sx+(uint32_t)dx,2);writemem(h,p+18,sy+(uint32_t)dy,2);for(unsigned j=0;j<3;j++)writemem(h,p+12+j,0,1);writemem(h,p+4,readmem(h,sp+32,4),4);writemem(h,p+7,0x52,1);link_packet(h,p,0x8002c350,0x8002c368);angle=(angle+1024)&4095;
 }
 h->r[4]=1;if(!call_original(h,0x8004790c,0x8002c374))goto done;
 int32_t tscale=mult(h,(uint32_t)radial,(uint32_t)s16(h,d+6))>>8;h->r[18]=(uint32_t)tscale;
 uint32_t tex=0x80101d90u+20u*(uint32_t)s16(h,d+2),w=u16(h,tex+14),height=u16(h,tex+16);
 int32_t tall=mult(h,height,(uint32_t)tscale);lift-=(tall>>16);h->r[19]=(uint32_t)lift;tall>>=15;
 int32_t half=mult(h,w,(uint32_t)tscale)>>16;
 x=u16(h,e+0x14)-u16(h,0x8009e8c4);z=u16(h,e+0x16)-u16(h,0x8009e8ca);y=u16(h,e+0x18)-u16(h,0x8009e8c6)-(uint32_t)lift;
 for(unsigned i=0;i<2;i++){uint32_t v=sp+40+8*i;writemem(h,v,x,2);writemem(h,v+2,y-(i?(uint32_t)tall:0),2);writemem(h,v+4,z,2);}
 loadvec(h,0,sp+40);loadvec(h,2,sp+48);loadvec(h,4,sp+40);gte_cmd(h,0x00280030);h->at=0x8002c454;pc_store_sxy(h,sp+56,12);h->at=0x8002c45c;pc_store_sxy(h,sp+64,13);
 numerator=mult(h,(uint32_t)half,(uint32_t)(s16(h,sp+58)-s16(h,sp+66)));if(!divide(h,numerator,tall,&half,0x8002c48c,0x8002c4a4))goto done;
 uint32_t p=readmem(h,0x8009e888,4);writemem(h,0x8009e888,p+40,4);writemem(h,p+3,9,1);
 uint32_t cx=u16(h,sp+56),top=u16(h,sp+66),bottom=u16(h,sp+58),u=readmem(h,tex+10,1),v=readmem(h,tex+12,1);
 for(unsigned i=0;i<4;i++){writemem(h,p+8+8*i,(i&1)?cx+(uint32_t)half:cx-(uint32_t)half,2);writemem(h,p+10+8*i,i<2?top:bottom,2);writemem(h,p+12+8*i,u+((i&1)?w-1:0),1);writemem(h,p+13+8*i,v+((i>=2)?height-1:0),1);}
 writemem(h,p+4,readmem(h,sp+32,4),4);writemem(h,p+7,0x2e,1);writemem(h,p+22,(u16(h,tex+8)&0xff9f)|0x20,2);writemem(h,p+14,u16(h,tex+6),2);link_packet(h,p,0x8002c608,0x8002c61c);ret=readmem(h,readmem(h,0x8009e78c,4)+128,4);
done:
 for(unsigned i=0;i<5;i++)h->r[16+i]=saved[i];h->r[31]=saved[5];h->r[29]=sp+120;return ret;
}
