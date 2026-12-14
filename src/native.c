/* R362 C source bridge: fixed-width guest addresses, host-native C functions. */
#include "runtime.h"
#include "native_geometry_blocks.c"
#include "hybrid_types.h"
#include "xbuild_8004446c.c"
#include "xbuild_80044560.c"
#include "gettpage.c"
#include "getclut.c"
#include "auto_leaf_80027db4.c"
#include "auto_static_8001bdfc.c"
#include "crossbuild_static_80049158.c"
#include "auto_leaf_8006c8b8.c"
/* Adapted from reference/xbuild_8006a038.c: unsigned shifts have defined C semantics. */
static uint32_t crc16(uint32_t crc,uint32_t byte){uint32_t data=byte<<8;for(int i=0;i<8;i++){crc=((data^crc)&0x8000)?(crc<<1)^0x1021:crc<<1;data<<=1;}return crc&0xffff;}
/* Adapted from reference/game_rand16.c: original globals remain in shared guest RAM. */
static uint32_t rand16(H*h){int32_t a=(int32_t)readmem(h,0x8009d5a8,4),b=(int32_t)readmem(h,0x8009d5ac,4);a=(a*219)%32749;b=(b*160)%32143;writemem(h,0x8009d5a8,(uint32_t)a,4);writemem(h,0x8009d5ac,(uint32_t)b,4);int32_t r=a-b;if(r<1)r+=32748;return (uint32_t)(int32_t)(int16_t)r;}
/* Adapted from reference/CdPosToInt.c: original field loads are bytes, not host pointers. */
static int bcd(uint8_t b){return (b>>4)*10+(b&15);}
static uint32_t cd_pos(H*h,uint32_t p){uint8_t*q=ram_ptr(h,p,3);if(!q)return 0;return (uint32_t)(((bcd(q[0])*60+bcd(q[1]))*75+bcd(q[2]))-150);}
/* Native stream readers retain guest 32-bit cursor fields instead of host pointers. */
static uint32_t stream_read(H*h,uint32_t cursor,unsigned n,int sign){uint32_t p=readmem(h,cursor,4);writemem(h,cursor,p+1,4);uint32_t v=readmem(h,p,1);if(n==2){writemem(h,cursor,p+2,4);v|=readmem(h,p+1,1)<<8;}return sign?(n==1?(uint32_t)(int32_t)(int8_t)v:(uint32_t)(int32_t)(int16_t)v):v;}
/* Adapted from the two R362 AI facing predicates; the original angle calculation
 * remains AOT-recompiled ASM, demonstrating C -> AOT -> C interoperability. */
static uint32_t facing(H*h,uint32_t a,uint32_t b,int wide){int32_t x=(int16_t)readmem(h,a+0x14,2),dx=x-(int16_t)readmem(h,b+0x14,2),dz=(int16_t)readmem(h,a+0x16,2)-(int16_t)readmem(h,b+0x16,2);uint32_t angle=call_aot4(h,0x8009d5b4,(uint32_t)dx,(uint32_t)dz,(uint32_t)x,0);uint32_t v=(angle-(uint32_t)(int32_t)(int16_t)readmem(h,b+0x1e,2))&0xfff;return wide?(v-0x200u)>=0xc01u:v>=0x801u;}
int native_dispatch(H*h){if(((h->pc>=0x8002a304u&&h->pc<=0x8002b2fcu)||(h->pc>=0x80030224u&&h->pc<0x8003207cu)||h->pc==0x80032b6cu||h->pc==0x80032bdcu||h->pc==0x800326fcu||h->pc==0x80032860u||h->pc==0x8003291cu||h->pc==0x800329dcu||h->pc==0x800321fcu||h->pc==0x80032328u||h->pc==0x800323d4u||h->pc==0x80032484u)&&native_geometry_block(h))return 1;uint32_t v=0;int has_result=1;h->at=h->pc;
 switch(h->pc){
 case 0x8001bdfc:v=auto_static_8001bdfc((int32_t)R(4));break;
 case 0x80027db4:v=auto_leaf_80027db4((int32_t)R(4));break;
 case 0x80032dd4:v=rand16(h);break;
 case 0x80038ee4:v=facing(h,R(4),R(5),1);break;
 case 0x80038f40:v=facing(h,R(4),R(5),0);break;
 case 0x8004446c:v=func_8004446C(R(4),R(5),R(6));break;
 case 0x80044560:v=func_80044560(R(4),R(5),R(6),R(7));break;
 case 0x80049158:{uint8_t*p=ram_ptr(h,R(4),2);if(p)v=crossbuild_static_80049158(p);break;}
 case 0x8004cdd8:v=stream_read(h,R(4),1,1);break;
 case 0x8004cdf4:v=stream_read(h,R(4),1,0);break;
 case 0x8004ce10:v=stream_read(h,R(4),2,1);break;
 case 0x8004ce48:v=stream_read(h,R(4),2,0);break;
 case 0x8006f210:v=(readmem(h,R(4),4)&0xffffffu)|0x80000000u;break;
 case 0x8006f22c:v=(readmem(h,R(4),4)&0xffffffu)==0xffffffu;break;
 case 0x8006a038:v=crc16(R(4),R(5));break;
 case 0x8006c8b8:auto_leaf_8006c8b8();has_result=0;break;
 case 0x8006f11c:v=GetTPage(R(4),R(5),R(6),R(7));break;
 case 0x8006f158:v=GetClut(R(4),R(5));break;
 case 0x80082258:v=cd_pos(h,R(4));break;
 default:return 0;
 }
 if(!h->stopped){if(has_result)h->r[2]=v;h->pc=h->r[31];h->steps++;}return 1;
}
