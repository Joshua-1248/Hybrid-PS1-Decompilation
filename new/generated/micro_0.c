#include "micro_ops.h"
#include <limits.h>
#undef AT
#define AT(a) do { h->at=(a); if(h->stopped || h->steps>=h->limit) { if(!h->stopped) stop(h,"instruction budget",h->at); return 1; } } while(0)
int micro_group_0(H*h){switch(h->pc){
case 0x8001cd50u:{
AT(0x8001cd50u);W(4,R(0)+0x00000001u);
AT(0x8001cd54u);{uint32_t dest=0x80081cb8u;W(31,0x8001cd5cu);
AT(0x8001cd58u);W(5,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fac0u:{
AT(0x8001fac0u);W(29,R(29)+0xffffffd8u);
AT(0x8001fac4u);W(13,R(0)+R(0));
AT(0x8001fac8u);W(5,R(5)<<16);
AT(0x8001faccu);W(5,(int32_t)(R(5))>>13);
AT(0x8001fad0u);W(5,R(4)+R(5));
AT(0x8001fad4u);W(6,R(6)<<16);
AT(0x8001fad8u);W(6,(int32_t)(R(6))>>13);
AT(0x8001fadcu);L(7,readmem(h,(R(28)+0x000014dcu),2));
AT(0x8001fae0u);W(4,R(4)+R(6));
AT(0x8001fae4u);writemem(h,(R(29)+0x00000024u),R(17),4);T();
AT(0x8001fae8u);writemem(h,(R(29)+0x00000020u),R(16),4);T();
AT(0x8001faecu);L(15,(int16_t)readmem(h,(R(5)+0x00000000u),2));
AT(0x8001faf0u);L(12,(int16_t)readmem(h,(R(5)+0x00000004u),2));
AT(0x8001faf4u);L(14,(int16_t)readmem(h,(R(4)+0x00000000u),2));
AT(0x8001faf8u);L(11,(int16_t)readmem(h,(R(4)+0x00000004u),2));
AT(0x8001fafcu);W(3,R(15)&0x0000ffffu);
AT(0x8001fb00u);W(2,R(12)<<16);
AT(0x8001fb04u);W(25,R(3)|R(2));
AT(0x8001fb08u);W(4,R(14)&0x0000ffffu);
AT(0x8001fb0cu);W(2,R(11)<<16);
AT(0x8001fb10u);L(3,(int16_t)readmem(h,(R(28)+0x000014dcu),2));
AT(0x8001fb14u);W(0,R(0)<<0);
AT(0x8001fb18u);{uint32_t dest=((int32_t)(R(3))<=0)?0x8001fd84u:0x8001fb20u;W(0,0x8001fb20u);
AT(0x8001fb1cu);W(4,R(4)|R(2));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fb9cu:{
AT(0x8001fb9cu);{uint32_t dest=0x8001fbb0u;W(0,0x8001fba4u);
AT(0x8001fba0u);W(6,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fbb8u:{
AT(0x8001fbb8u);{uint32_t dest=0x8001fbccu;W(0,0x8001fbc0u);
AT(0x8001fbbcu);W(5,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fbd4u:{
AT(0x8001fbd4u);{uint32_t dest=(R(5)==R(0))?0x8001fbe8u:0x8001fbdcu;W(0,0x8001fbdcu);
AT(0x8001fbd8u);W(2,R(2)+R(24));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800202f8u:{
AT(0x800202f8u);W(7,R(4)+R(0));
AT(0x800202fcu);W(5,R(5)<<16);
AT(0x80020300u);W(5,(int32_t)(R(5))>>16);
AT(0x80020304u);W(2,R(0)+0x00000001u);
AT(0x80020308u);L(3,readmem(h,(R(7)+0x00000040u),4));
AT(0x8002030cu);W(2,R(2)<<(R(5)&31));
AT(0x80020310u);W(3,R(3)&R(2));
AT(0x80020314u);{uint32_t dest=(R(3)!=R(0))?0x8002034cu:0x8002031cu;W(0,0x8002031cu);
AT(0x80020318u);W(29,R(29)+0xfffffff0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002a670u:{
AT(0x8002a670u);W(2,0x800a0000u);
AT(0x8002a674u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002a678u);W(3,0x800a0000u);
AT(0x8002a67cu);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002a680u);W(0,R(0)<<0);
AT(0x8002a684u);W(2,R(2)<R(3));
AT(0x8002a688u);{uint32_t dest=(R(2)==R(0))?0x8002b2fcu:0x8002a690u;W(0,0x8002a690u);
AT(0x8002a68cu);W(3,R(5)&0x000000ffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002a744u:{
AT(0x8002a744u);W(1,0x80010000u);
AT(0x8002a748u);W(1,R(1)+R(2));
AT(0x8002a74cu);L(2,readmem(h,(R(1)+0x00001ca0u),4));
AT(0x8002a750u);W(0,R(0)<<0);
AT(0x8002a754u);{uint32_t dest=R(2);W(0,0x8002a75cu);
AT(0x8002a758u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b32cu:{
AT(0x8002b32cu);W(2,0x800a0000u);
AT(0x8002b330u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002b334u);W(3,0x800a0000u);
AT(0x8002b338u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002b33cu);W(29,R(29)+0xffffff90u);
AT(0x8002b340u);writemem(h,(R(29)+0x0000006cu),R(31),4);T();
AT(0x8002b344u);writemem(h,(R(29)+0x00000068u),R(30),4);T();
AT(0x8002b348u);writemem(h,(R(29)+0x00000064u),R(23),4);T();
AT(0x8002b34cu);writemem(h,(R(29)+0x00000060u),R(22),4);T();
AT(0x8002b350u);writemem(h,(R(29)+0x0000005cu),R(21),4);T();
AT(0x8002b354u);writemem(h,(R(29)+0x00000058u),R(20),4);T();
AT(0x8002b358u);writemem(h,(R(29)+0x00000054u),R(19),4);T();
AT(0x8002b35cu);writemem(h,(R(29)+0x00000050u),R(18),4);T();
AT(0x8002b360u);writemem(h,(R(29)+0x0000004cu),R(17),4);T();
AT(0x8002b364u);W(2,R(2)<R(3));
AT(0x8002b368u);{uint32_t dest=(R(2)==R(0))?0x8002b9f4u:0x8002b370u;W(0,0x8002b370u);
AT(0x8002b36cu);writemem(h,(R(29)+0x00000048u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b3c8u:{
AT(0x8002b3c8u);L(2,readmem(h,(R(4)+0x00000014u),2));
AT(0x8002b3ccu);W(3,0x800a0000u);
AT(0x8002b3d0u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002b3d4u);W(0,R(0)<<0);
AT(0x8002b3d8u);W(2,R(2)-R(3));
AT(0x8002b3dcu);writemem(h,(R(29)+0x00000018u),R(2),2);T();
AT(0x8002b3e0u);L(2,readmem(h,(R(4)+0x00000016u),2));
AT(0x8002b3e4u);W(3,0x800a0000u);
AT(0x8002b3e8u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002b3ecu);W(0,R(0)<<0);
AT(0x8002b3f0u);W(2,R(2)-R(3));
AT(0x8002b3f4u);writemem(h,(R(29)+0x0000001cu),R(2),2);T();
AT(0x8002b3f8u);L(2,readmem(h,(R(4)+0x00000018u),2));
AT(0x8002b3fcu);W(3,0x800a0000u);
AT(0x8002b400u);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002b404u);W(4,R(29)+0x00000018u);
AT(0x8002b408u);W(2,R(2)-R(3));
AT(0x8002b40cu);writemem(h,(R(29)+0x0000001au),R(2),2);T();
AT(0x8002b410u);gte_write(h,0,0,readmem(h,(R(4)+0x00000000u),4));T();
AT(0x8002b414u);gte_write(h,1,0,readmem(h,(R(4)+0x00000004u),4));T();
AT(0x8002b418u);W(0,R(0)<<0);
AT(0x8002b41cu);W(0,R(0)<<0);
AT(0x8002b420u);gte_cmd(h,0x00180001u);T();
AT(0x8002b424u);W(2,R(29)+0x00000020u);
AT(0x8002b428u);L(12,gte_read(h,31,1));
AT(0x8002b42cu);W(0,R(0)<<0);
AT(0x8002b430u);writemem(h,(R(2)+0x00000000u),R(12),4);T();
AT(0x8002b434u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002b438u);W(3,0x00040000u);
AT(0x8002b43cu);W(2,R(2)&R(3));
AT(0x8002b440u);{uint32_t dest=(R(2)!=R(0))?0x8002b9f4u:0x8002b448u;W(0,0x8002b448u);
AT(0x8002b444u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b47cu:{
AT(0x8002b47cu);W(1,R(0)+0xffffffffu);
AT(0x8002b480u);{uint32_t dest=(R(3)!=R(1))?0x8002b494u:0x8002b488u;W(0,0x8002b488u);
AT(0x8002b484u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b4acu:{
AT(0x8002b4acu);W(6,R(0)+0x00000001u);
AT(0x8002b4b0u);W(16,0x800a0000u);
AT(0x8002b4b4u);L(16,readmem(h,(R(16)+0xffffe888u),4));
AT(0x8002b4b8u);W(7,R(0)+R(0));
AT(0x8002b4bcu);writemem(h,(R(29)+0x00000010u),R(0),4);T();
AT(0x8002b4c0u);W(2,R(16)+0x0000000cu);
AT(0x8002b4c4u);W(1,0x800a0000u);
AT(0x8002b4c8u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002b4ccu);{uint32_t dest=0x80070bdcu;W(31,0x8002b4d4u);
AT(0x8002b4d0u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b6c0u:{
AT(0x8002b6c0u);{uint32_t dest=(R(2)!=R(1))?0x8002b6ccu:0x8002b6c8u;W(0,0x8002b6c8u);
AT(0x8002b6c4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b988u:{
AT(0x8002b988u);W(5,R(0)+0x00000001u);
AT(0x8002b98cu);W(6,R(0)+0x00000001u);
AT(0x8002b990u);W(16,0x800a0000u);
AT(0x8002b994u);L(16,readmem(h,(R(16)+0xffffe888u),4));
AT(0x8002b998u);W(7,R(0)+0x00000020u);
AT(0x8002b99cu);writemem(h,(R(29)+0x00000010u),R(0),4);T();
AT(0x8002b9a0u);W(2,R(16)+0x0000000cu);
AT(0x8002b9a4u);W(1,0x800a0000u);
AT(0x8002b9a8u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002b9acu);{uint32_t dest=0x80070bdcu;W(31,0x8002b9b4u);
AT(0x8002b9b0u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ba98u:{
AT(0x8002ba98u);W(4,R(4)+0xfffff000u);
AT(0x8002ba9cu);W(2,R(4)<<2);
h->pc=0x8002baa0u;return 1;
}
case 0x8002bad4u:{
AT(0x8002bad4u);L(31,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002bad8u);W(29,R(29)+0x00000018u);
AT(0x8002badcu);{uint32_t dest=R(31);W(0,0x8002bae4u);
AT(0x8002bae0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bc68u:{
AT(0x8002bc68u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x8002bc6cu;return 1;
}
case 0x8002bc84u:{
AT(0x8002bc84u);W(5,h->lo);
AT(0x8002bc88u);W(2,R(7)&0x00000200u);
AT(0x8002bc8cu);{uint32_t dest=(R(2)==R(0))?0x8002bca4u:0x8002bc94u;W(0,0x8002bc94u);
AT(0x8002bc90u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bcccu:{
AT(0x8002bcccu);W(2,R(3)+0x00000010u);
h->pc=0x8002bcd0u;return 1;
}
case 0x8002bd28u:{
AT(0x8002bd28u);writemem(h,(R(8)+0x00000007u),R(2),1);T();
AT(0x8002bd2cu);W(2,R(0)+0x00000800u);
AT(0x8002bd30u);{uint32_t dest=(R(3)!=R(2))?0x8002bd64u:0x8002bd38u;W(0,0x8002bd38u);
AT(0x8002bd34u);W(2,R(10)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bd98u:{
AT(0x8002bd98u);W(2,R(10)<<16);
AT(0x8002bd9cu);W(2,(int32_t)(R(2))>>16);
AT(0x8002bda0u);W(3,R(2)<<2);
AT(0x8002bda4u);W(3,R(3)+R(2));
AT(0x8002bda8u);W(3,R(3)<<2);
AT(0x8002bdacu);W(1,0x80100000u);
AT(0x8002bdb0u);W(1,R(1)+R(3));
AT(0x8002bdb4u);L(2,readmem(h,(R(1)+0x00001d98u),2));
AT(0x8002bdb8u);W(0,R(0)<<0);
AT(0x8002bdbcu);W(2,R(2)&0x0000ff9fu);
AT(0x8002bdc0u);{uint32_t dest=0x8002bdf0u;W(0,0x8002bdc8u);
AT(0x8002bdc4u);W(2,R(2)|0x00000040u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002be64u:{
AT(0x8002be64u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002be68u);W(0,R(0)<<0);
AT(0x8002be6cu);W(2,R(2)-R(5));
AT(0x8002be70u);writemem(h,(R(8)+0x00000008u),R(2),2);T();
AT(0x8002be74u);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002be78u);W(0,R(0)<<0);
AT(0x8002be7cu);writemem(h,(R(8)+0x0000000au),R(2),2);T();
AT(0x8002be80u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002be84u);W(0,R(0)<<0);
AT(0x8002be88u);W(2,R(2)+R(5));
AT(0x8002be8cu);writemem(h,(R(8)+0x00000010u),R(2),2);T();
AT(0x8002be90u);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002be94u);W(0,R(0)<<0);
AT(0x8002be98u);writemem(h,(R(8)+0x00000012u),R(2),2);T();
AT(0x8002be9cu);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002bea0u);W(0,R(0)<<0);
AT(0x8002bea4u);W(2,R(2)-R(5));
AT(0x8002bea8u);writemem(h,(R(8)+0x00000018u),R(2),2);T();
AT(0x8002beacu);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002beb0u);W(0,R(0)<<0);
AT(0x8002beb4u);writemem(h,(R(8)+0x0000001au),R(2),2);T();
AT(0x8002beb8u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002bebcu);W(0,R(0)<<0);
AT(0x8002bec0u);W(2,R(2)+R(5));
h->pc=0x8002bec4u;return 1;
}
case 0x8002bffcu:{
AT(0x8002bffcu);{uint32_t dest=0x8004790cu;W(31,0x8002c004u);
AT(0x8002c000u);W(4,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c11cu:{
AT(0x8002c11cu);W(2,R(3)&0x00000100u);
AT(0x8002c120u);{uint32_t dest=(R(2)==R(0))?0x8002c158u:0x8002c128u;W(0,0x8002c128u);
AT(0x8002c124u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c158u:{
AT(0x8002c158u);W(2,0x800a0000u);
AT(0x8002c15cu);L(2,(int16_t)readmem(h,(R(2)+0xffffe748u),2));
AT(0x8002c160u);W(0,R(0)<<0);
AT(0x8002c164u);W(3,R(2)+R(0));
AT(0x8002c168u);W(2,(int32_t)(R(2))<33);
AT(0x8002c16cu);{uint32_t dest=(R(2)!=R(0))?0x8002c178u:0x8002c174u;W(0,0x8002c174u);
AT(0x8002c170u);W(2,R(0)+0x00000030u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c1d0u:{
AT(0x8002c1d0u);W(2,R(0)+0x00000001u);
AT(0x8002c1d4u);writemem(h,(R(29)+0x0000004cu),R(2),4);T();
h->pc=0x8002c1d8u;return 1;
}
case 0x8002c214u:{
AT(0x8002c214u);{uint32_t dest=(R(5)!=R(1))?0x8002c220u:0x8002c21cu;W(0,0x8002c21cu);
AT(0x8002c218u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c250u:{
AT(0x8002c250u);W(9,R(0)+0x00000004u);
AT(0x8002c254u);W(12,R(0)+0x00000004u);
AT(0x8002c258u);W(11,0x80090000u);
AT(0x8002c25cu);W(11,R(11)+0xfffff91cu);
AT(0x8002c260u);W(8,0x00ff0000u);
AT(0x8002c264u);W(8,R(8)|0x0000ffffu);
AT(0x8002c268u);W(3,0x800f0000u);
AT(0x8002c26cu);L(3,(int16_t)readmem(h,(R(3)+0xffffe2eeu),2));
AT(0x8002c270u);W(10,0xff000000u);
AT(0x8002c274u);W(2,R(2)-R(3));
AT(0x8002c278u);W(2,R(2)&0x00000fffu);
AT(0x8002c27cu);W(7,(int32_t)(R(2))>>2);
h->pc=0x8002c280u;return 1;
}
case 0x8002c48cu:{
AT(0x8002c48cu);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x8002c490u;return 1;
}
case 0x8002c4a8u:{
AT(0x8002c4a8u);W(6,h->lo);
AT(0x8002c4acu);W(3,0x800a0000u);
AT(0x8002c4b0u);L(3,readmem(h,(R(3)+0xffffe888u),4));
AT(0x8002c4b4u);W(0,R(0)<<0);
AT(0x8002c4b8u);W(2,R(3)+0x00000028u);
AT(0x8002c4bcu);W(1,0x800a0000u);
AT(0x8002c4c0u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002c4c4u);W(2,R(0)+0x00000009u);
AT(0x8002c4c8u);writemem(h,(R(3)+0x00000003u),R(2),1);T();
AT(0x8002c4ccu);L(2,readmem(h,(R(29)+0x00000038u),2));
AT(0x8002c4d0u);W(0,R(0)<<0);
AT(0x8002c4d4u);W(2,R(2)-R(6));
AT(0x8002c4d8u);writemem(h,(R(3)+0x00000008u),R(2),2);T();
AT(0x8002c4dcu);L(2,readmem(h,(R(29)+0x00000042u),2));
AT(0x8002c4e0u);W(0,R(0)<<0);
AT(0x8002c4e4u);writemem(h,(R(3)+0x0000000au),R(2),2);T();
AT(0x8002c4e8u);L(2,readmem(h,(R(29)+0x00000038u),2));
AT(0x8002c4ecu);W(0,R(0)<<0);
AT(0x8002c4f0u);W(2,R(2)+R(6));
AT(0x8002c4f4u);writemem(h,(R(3)+0x00000010u),R(2),2);T();
AT(0x8002c4f8u);L(2,readmem(h,(R(29)+0x00000042u),2));
AT(0x8002c4fcu);W(0,R(0)<<0);
AT(0x8002c500u);writemem(h,(R(3)+0x00000012u),R(2),2);T();
AT(0x8002c504u);L(2,readmem(h,(R(29)+0x00000038u),2));
AT(0x8002c508u);W(0,R(0)<<0);
AT(0x8002c50cu);W(2,R(2)-R(6));
AT(0x8002c510u);writemem(h,(R(3)+0x00000018u),R(2),2);T();
AT(0x8002c514u);L(2,readmem(h,(R(29)+0x0000003au),2));
AT(0x8002c518u);W(0,R(0)<<0);
AT(0x8002c51cu);writemem(h,(R(3)+0x0000001au),R(2),2);T();
AT(0x8002c520u);L(2,readmem(h,(R(29)+0x00000038u),2));
AT(0x8002c524u);W(0,R(0)<<0);
AT(0x8002c528u);W(2,R(2)+R(6));
AT(0x8002c52cu);writemem(h,(R(3)+0x00000020u),R(2),2);T();
AT(0x8002c530u);L(2,readmem(h,(R(29)+0x0000003au),2));
AT(0x8002c534u);W(0,R(0)<<0);
AT(0x8002c538u);writemem(h,(R(3)+0x00000022u),R(2),2);T();
AT(0x8002c53cu);L(2,readmem(h,(R(5)+0x0000000au),2));
AT(0x8002c540u);W(0,R(0)<<0);
AT(0x8002c544u);writemem(h,(R(3)+0x0000000cu),R(2),1);T();
AT(0x8002c548u);L(2,readmem(h,(R(5)+0x0000000cu),2));
AT(0x8002c54cu);W(0,R(0)<<0);
AT(0x8002c550u);writemem(h,(R(3)+0x0000000du),R(2),1);T();
AT(0x8002c554u);L(2,readmem(h,(R(5)+0x0000000au),1));
AT(0x8002c558u);W(0,R(0)<<0);
AT(0x8002c55cu);W(2,R(2)+R(7));
AT(0x8002c560u);W(2,R(2)+0xffffffffu);
AT(0x8002c564u);writemem(h,(R(3)+0x00000014u),R(2),1);T();
AT(0x8002c568u);L(2,readmem(h,(R(5)+0x0000000cu),2));
AT(0x8002c56cu);W(0,R(0)<<0);
AT(0x8002c570u);writemem(h,(R(3)+0x00000015u),R(2),1);T();
AT(0x8002c574u);L(2,readmem(h,(R(5)+0x0000000au),2));
AT(0x8002c578u);W(0,R(0)<<0);
AT(0x8002c57cu);writemem(h,(R(3)+0x0000001cu),R(2),1);T();
AT(0x8002c580u);L(2,readmem(h,(R(5)+0x0000000cu),1));
AT(0x8002c584u);W(0,R(0)<<0);
AT(0x8002c588u);W(2,R(2)+R(8));
AT(0x8002c58cu);W(2,R(2)+0xffffffffu);
AT(0x8002c590u);writemem(h,(R(3)+0x0000001du),R(2),1);T();
AT(0x8002c594u);L(2,readmem(h,(R(5)+0x0000000au),1));
AT(0x8002c598u);W(0,R(0)<<0);
AT(0x8002c59cu);W(2,R(2)+R(7));
AT(0x8002c5a0u);W(2,R(2)+0xffffffffu);
AT(0x8002c5a4u);writemem(h,(R(3)+0x00000024u),R(2),1);T();
AT(0x8002c5a8u);L(2,readmem(h,(R(5)+0x0000000cu),1));
AT(0x8002c5acu);W(6,0xff000000u);
AT(0x8002c5b0u);W(2,R(2)+R(8));
AT(0x8002c5b4u);W(2,R(2)+0xffffffffu);
AT(0x8002c5b8u);writemem(h,(R(3)+0x00000025u),R(2),1);T();
AT(0x8002c5bcu);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002c5c0u);W(7,0x00ff0000u);
AT(0x8002c5c4u);writemem(h,(R(3)+0x00000004u),R(2),4);T();
AT(0x8002c5c8u);W(2,R(0)+0x0000002eu);
AT(0x8002c5ccu);writemem(h,(R(3)+0x00000007u),R(2),1);T();
AT(0x8002c5d0u);L(2,readmem(h,(R(5)+0x00000008u),2));
AT(0x8002c5d4u);L(4,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002c5d8u);W(2,R(2)&0x0000ff9fu);
AT(0x8002c5dcu);W(2,R(2)|0x00000020u);
AT(0x8002c5e0u);writemem(h,(R(3)+0x00000016u),R(2),2);T();
AT(0x8002c5e4u);L(2,readmem(h,(R(5)+0x00000006u),2));
AT(0x8002c5e8u);W(5,0x800a0000u);
AT(0x8002c5ecu);L(5,readmem(h,(R(5)+0xffffe78cu),4));
AT(0x8002c5f0u);W(7,R(7)|0x0000ffffu);
AT(0x8002c5f4u);writemem(h,(R(3)+0x0000000eu),R(2),2);T();
AT(0x8002c5f8u);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x8002c5fcu);W(4,R(4)&R(6));
AT(0x8002c600u);W(2,R(2)&R(7));
AT(0x8002c604u);W(4,R(4)|R(2));
AT(0x8002c608u);writemem(h,(R(3)+0x00000000u),R(4),4);T();
AT(0x8002c60cu);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x8002c610u);W(3,R(3)&R(7));
AT(0x8002c614u);W(2,R(2)&R(6));
AT(0x8002c618u);W(2,R(2)|R(3));
AT(0x8002c61cu);writemem(h,(R(5)+0x00000080u),R(2),4);T();
h->pc=0x8002c620u;return 1;
}
case 0x8002c674u:{
AT(0x8002c674u);W(29,R(29)+0xffffffe8u);
AT(0x8002c678u);W(6,R(4)+R(0));
AT(0x8002c67cu);W(2,R(5)+R(0));
AT(0x8002c680u);writemem(h,(R(29)+0x00000010u),R(31),4);T();
AT(0x8002c684u);L(4,(int16_t)readmem(h,(R(2)+0x00000004u),2));
AT(0x8002c688u);L(5,(int16_t)readmem(h,(R(2)+0x00000002u),2));
AT(0x8002c68cu);L(7,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x8002c690u);{uint32_t dest=0x8002bae4u;W(31,0x8002c698u);
AT(0x8002c694u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c718u:{
AT(0x8002c718u);W(4,R(4)<<16);
AT(0x8002c71cu);W(4,(int32_t)(R(4))>>16);
AT(0x8002c720u);L(7,readmem(h,(R(17)+0x00000000u),2));
AT(0x8002c724u);W(6,R(16)+R(0));
AT(0x8002c728u);W(7,R(7)^0x00002000u);
AT(0x8002c72cu);W(7,R(7)<<16);
AT(0x8002c730u);{uint32_t dest=0x8002c748u;W(0,0x8002c738u);
AT(0x8002c734u);W(7,(int32_t)(R(7))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c768u:{
AT(0x8002c768u);W(2,0x800a0000u);
AT(0x8002c76cu);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002c770u);W(3,0x800a0000u);
AT(0x8002c774u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002c778u);W(29,R(29)+0xffffff58u);
AT(0x8002c77cu);writemem(h,(R(29)+0x00000094u),R(21),4);T();
AT(0x8002c780u);W(21,R(4)+R(0));
AT(0x8002c784u);writemem(h,(R(29)+0x000000a0u),R(30),4);T();
AT(0x8002c788u);W(30,R(5)+R(0));
AT(0x8002c78cu);writemem(h,(R(29)+0x000000a4u),R(31),4);T();
AT(0x8002c790u);writemem(h,(R(29)+0x0000009cu),R(23),4);T();
AT(0x8002c794u);writemem(h,(R(29)+0x00000098u),R(22),4);T();
AT(0x8002c798u);writemem(h,(R(29)+0x00000090u),R(20),4);T();
AT(0x8002c79cu);writemem(h,(R(29)+0x0000008cu),R(19),4);T();
AT(0x8002c7a0u);writemem(h,(R(29)+0x00000088u),R(18),4);T();
AT(0x8002c7a4u);writemem(h,(R(29)+0x00000084u),R(17),4);T();
AT(0x8002c7a8u);W(2,R(2)<R(3));
AT(0x8002c7acu);{uint32_t dest=(R(2)==R(0))?0x8002cd34u:0x8002c7b4u;W(0,0x8002c7b4u);
AT(0x8002c7b0u);writemem(h,(R(29)+0x00000080u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c884u:{
AT(0x8002c884u);W(4,R(16)+R(0));
AT(0x8002c888u);W(5,R(29)+0x00000018u);
AT(0x8002c88cu);writemem(h,(R(29)+0x00000018u),R(0),4);T();
AT(0x8002c890u);writemem(h,(R(29)+0x0000001cu),R(0),4);T();
AT(0x8002c894u);{uint32_t dest=0x8006e69cu;W(31,0x8002c89cu);
AT(0x8002c898u);writemem(h,(R(29)+0x00000020u),R(0),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c974u:{
AT(0x8002c974u);L(4,readmem(h,(R(21)+0x00000014u),2));
AT(0x8002c978u);W(2,0x800a0000u);
AT(0x8002c97cu);L(2,readmem(h,(R(2)+0xffffe8c4u),2));
AT(0x8002c980u);L(3,readmem(h,(R(29)+0x00000050u),2));
AT(0x8002c984u);W(4,R(4)-R(2));
AT(0x8002c988u);L(2,readmem(h,(R(29)+0x00000048u),2));
AT(0x8002c98cu);W(3,R(3)+R(4));
AT(0x8002c990u);writemem(h,(R(29)+0x00000050u),R(3),2);T();
AT(0x8002c994u);L(3,readmem(h,(R(29)+0x00000060u),2));
AT(0x8002c998u);W(2,R(2)+R(4));
AT(0x8002c99cu);writemem(h,(R(29)+0x00000048u),R(2),2);T();
AT(0x8002c9a0u);L(2,readmem(h,(R(29)+0x00000058u),2));
AT(0x8002c9a4u);W(3,R(3)+R(4));
AT(0x8002c9a8u);writemem(h,(R(29)+0x00000060u),R(3),2);T();
AT(0x8002c9acu);W(2,R(2)+R(4));
AT(0x8002c9b0u);writemem(h,(R(29)+0x00000058u),R(2),2);T();
AT(0x8002c9b4u);L(4,readmem(h,(R(21)+0x00000016u),2));
AT(0x8002c9b8u);W(2,0x800a0000u);
AT(0x8002c9bcu);L(2,readmem(h,(R(2)+0xffffe8cau),2));
AT(0x8002c9c0u);L(3,readmem(h,(R(29)+0x00000054u),2));
AT(0x8002c9c4u);W(4,R(4)-R(2));
AT(0x8002c9c8u);L(2,readmem(h,(R(29)+0x0000004cu),2));
AT(0x8002c9ccu);W(3,R(3)+R(4));
AT(0x8002c9d0u);writemem(h,(R(29)+0x00000054u),R(3),2);T();
AT(0x8002c9d4u);L(3,readmem(h,(R(29)+0x00000064u),2));
AT(0x8002c9d8u);W(2,R(2)+R(4));
AT(0x8002c9dcu);writemem(h,(R(29)+0x0000004cu),R(2),2);T();
AT(0x8002c9e0u);L(2,readmem(h,(R(29)+0x0000005cu),2));
AT(0x8002c9e4u);W(3,R(3)+R(4));
AT(0x8002c9e8u);writemem(h,(R(29)+0x00000064u),R(3),2);T();
AT(0x8002c9ecu);W(2,R(2)+R(4));
AT(0x8002c9f0u);writemem(h,(R(29)+0x0000005cu),R(2),2);T();
AT(0x8002c9f4u);gte_write(h,0,0,readmem(h,(R(20)+0x00000000u),4));T();
AT(0x8002c9f8u);gte_write(h,1,0,readmem(h,(R(20)+0x00000004u),4));T();
AT(0x8002c9fcu);gte_write(h,2,0,readmem(h,(R(18)+0x00000000u),4));T();
AT(0x8002ca00u);gte_write(h,3,0,readmem(h,(R(18)+0x00000004u),4));T();
AT(0x8002ca04u);gte_write(h,4,0,readmem(h,(R(16)+0x00000000u),4));T();
AT(0x8002ca08u);gte_write(h,5,0,readmem(h,(R(16)+0x00000004u),4));T();
AT(0x8002ca0cu);W(0,R(0)<<0);
AT(0x8002ca10u);W(0,R(0)<<0);
AT(0x8002ca14u);gte_cmd(h,0x00280030u);T();
AT(0x8002ca18u);W(3,R(29)+0x00000070u);
AT(0x8002ca1cu);L(12,gte_read(h,31,1));
AT(0x8002ca20u);W(0,R(0)<<0);
AT(0x8002ca24u);writemem(h,(R(3)+0x00000000u),R(12),4);T();
AT(0x8002ca28u);L(2,readmem(h,(R(29)+0x00000070u),4));
AT(0x8002ca2cu);W(4,0x00040000u);
AT(0x8002ca30u);W(2,R(2)&R(4));
AT(0x8002ca34u);{uint32_t dest=(R(2)!=R(0))?0x8002cd34u:0x8002ca3cu;W(0,0x8002ca3cu);
AT(0x8002ca38u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cad4u:{
AT(0x8002cad4u);W(2,R(5)&0x00000100u);
AT(0x8002cad8u);{uint32_t dest=(R(2)==R(0))?0x8002cb10u:0x8002cae0u;W(0,0x8002cae0u);
AT(0x8002cadcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cb10u:{
AT(0x8002cb10u);W(8,0x800a0000u);
AT(0x8002cb14u);W(8,R(8)+0xffffe84cu);
AT(0x8002cb18u);gte_write(h,6,0,readmem(h,(R(8)+0x00000000u),4));T();
AT(0x8002cb1cu);L(2,readmem(h,(R(29)+0x00000074u),4));
AT(0x8002cb20u);W(0,R(0)<<0);
AT(0x8002cb24u);W(2,R(2)<<1);
AT(0x8002cb28u);gte_write(h,8,0,R(2));T();
AT(0x8002cb2cu);W(0,R(0)<<0);
AT(0x8002cb30u);W(0,R(0)<<0);
AT(0x8002cb34u);gte_cmd(h,0x00780010u);T();
AT(0x8002cb38u);W(2,R(29)+0x00000068u);
AT(0x8002cb3cu);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002cb40u);L(2,readmem(h,(R(29)+0x00000068u),4));
AT(0x8002cb44u);W(0,R(0)<<0);
AT(0x8002cb48u);writemem(h,(R(7)+0x00000004u),R(2),4);T();
h->pc=0x8002cb4cu;return 1;
}
case 0x8002cb8cu:{
AT(0x8002cb8cu);W(2,R(5)&0x00000800u);
AT(0x8002cb90u);{uint32_t dest=(R(2)==R(0))?0x8002cbb8u:0x8002cb98u;W(0,0x8002cb98u);
AT(0x8002cb94u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cc00u:{
AT(0x8002cc00u);W(0,R(0)<<0);
AT(0x8002cc04u);writemem(h,(R(7)+0x00000016u),R(2),2);T();
AT(0x8002cc08u);L(2,readmem(h,(R(29)+0x00000048u),2));
AT(0x8002cc0cu);W(0,R(0)<<0);
AT(0x8002cc10u);writemem(h,(R(7)+0x00000008u),R(2),2);T();
AT(0x8002cc14u);L(2,readmem(h,(R(29)+0x0000004au),2));
AT(0x8002cc18u);W(0,R(0)<<0);
AT(0x8002cc1cu);writemem(h,(R(7)+0x0000000au),R(2),2);T();
AT(0x8002cc20u);L(2,readmem(h,(R(29)+0x00000050u),2));
AT(0x8002cc24u);W(0,R(0)<<0);
AT(0x8002cc28u);writemem(h,(R(7)+0x00000010u),R(2),2);T();
AT(0x8002cc2cu);L(2,readmem(h,(R(29)+0x00000052u),2));
AT(0x8002cc30u);W(0,R(0)<<0);
AT(0x8002cc34u);writemem(h,(R(7)+0x00000012u),R(2),2);T();
AT(0x8002cc38u);L(2,readmem(h,(R(29)+0x00000058u),2));
AT(0x8002cc3cu);W(0,R(0)<<0);
AT(0x8002cc40u);writemem(h,(R(7)+0x00000018u),R(2),2);T();
AT(0x8002cc44u);L(2,readmem(h,(R(29)+0x0000005au),2));
AT(0x8002cc48u);W(3,R(19)<<2);
AT(0x8002cc4cu);writemem(h,(R(7)+0x0000001au),R(2),2);T();
AT(0x8002cc50u);L(2,readmem(h,(R(29)+0x00000060u),2));
AT(0x8002cc54u);W(3,R(3)+R(19));
AT(0x8002cc58u);writemem(h,(R(7)+0x00000020u),R(2),2);T();
AT(0x8002cc5cu);L(2,readmem(h,(R(29)+0x00000062u),2));
AT(0x8002cc60u);W(3,R(3)<<2);
AT(0x8002cc64u);writemem(h,(R(7)+0x00000022u),R(2),2);T();
AT(0x8002cc68u);W(2,0x80100000u);
AT(0x8002cc6cu);W(2,R(2)+0x00001d90u);
AT(0x8002cc70u);W(3,R(3)+R(2));
AT(0x8002cc74u);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x8002cc78u);W(0,R(0)<<0);
AT(0x8002cc7cu);writemem(h,(R(7)+0x0000000eu),R(2),2);T();
AT(0x8002cc80u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x8002cc84u);W(0,R(0)<<0);
AT(0x8002cc88u);writemem(h,(R(7)+0x0000000cu),R(2),1);T();
AT(0x8002cc8cu);L(2,readmem(h,(R(3)+0x0000000cu),2));
AT(0x8002cc90u);W(0,R(0)<<0);
AT(0x8002cc94u);writemem(h,(R(7)+0x0000000du),R(2),1);T();
AT(0x8002cc98u);L(2,readmem(h,(R(3)+0x0000000au),1));
AT(0x8002cc9cu);W(0,R(0)<<0);
AT(0x8002cca0u);W(2,R(2)+R(22));
AT(0x8002cca4u);W(2,R(2)+0xffffffffu);
AT(0x8002cca8u);writemem(h,(R(7)+0x00000014u),R(2),1);T();
AT(0x8002ccacu);L(2,readmem(h,(R(3)+0x0000000cu),2));
AT(0x8002ccb0u);W(0,R(0)<<0);
AT(0x8002ccb4u);writemem(h,(R(7)+0x00000015u),R(2),1);T();
AT(0x8002ccb8u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x8002ccbcu);W(0,R(0)<<0);
AT(0x8002ccc0u);writemem(h,(R(7)+0x0000001cu),R(2),1);T();
AT(0x8002ccc4u);L(2,readmem(h,(R(3)+0x0000000cu),1));
AT(0x8002ccc8u);W(5,0x00ff0000u);
AT(0x8002ccccu);W(2,R(2)+R(23));
AT(0x8002ccd0u);W(2,R(2)+0xffffffffu);
AT(0x8002ccd4u);writemem(h,(R(7)+0x0000001du),R(2),1);T();
AT(0x8002ccd8u);L(2,readmem(h,(R(3)+0x0000000au),1));
AT(0x8002ccdcu);W(5,R(5)|0x0000ffffu);
AT(0x8002cce0u);W(2,R(2)+R(22));
AT(0x8002cce4u);W(2,R(2)+0xffffffffu);
AT(0x8002cce8u);writemem(h,(R(7)+0x00000024u),R(2),1);T();
AT(0x8002ccecu);L(2,readmem(h,(R(3)+0x0000000cu),1));
AT(0x8002ccf0u);W(6,0xff000000u);
AT(0x8002ccf4u);W(2,R(2)+R(23));
AT(0x8002ccf8u);W(2,R(2)+0xffffffffu);
AT(0x8002ccfcu);writemem(h,(R(7)+0x00000025u),R(2),1);T();
AT(0x8002cd00u);W(4,0x800a0000u);
AT(0x8002cd04u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002cd08u);L(3,readmem(h,(R(7)+0x00000000u),4));
AT(0x8002cd0cu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002cd10u);W(3,R(3)&R(6));
AT(0x8002cd14u);W(2,R(2)&R(5));
AT(0x8002cd18u);W(3,R(3)|R(2));
AT(0x8002cd1cu);writemem(h,(R(7)+0x00000000u),R(3),4);T();
AT(0x8002cd20u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002cd24u);W(5,R(7)&R(5));
AT(0x8002cd28u);W(2,R(2)&R(6));
AT(0x8002cd2cu);W(2,R(2)|R(5));
AT(0x8002cd30u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
h->pc=0x8002cd34u;return 1;
}
case 0x8002cdd4u:{
AT(0x8002cdd4u);W(3,R(0)+0x0000005bu);
AT(0x8002cdd8u);L(2,(int16_t)readmem(h,(R(18)+0x0000001au),2));
AT(0x8002cddcu);L(6,(int16_t)readmem(h,(R(5)+0x00000000u),2));
AT(0x8002cde0u);{uint32_t dest=(R(2)==R(3))?0x8002ce20u:0x8002cde8u;W(0,0x8002cde8u);
AT(0x8002cde4u);W(2,R(6)&0x00000040u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ce24u:{
AT(0x8002ce24u);W(3,0x800a0000u);
AT(0x8002ce28u);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002ce2cu);W(0,R(0)<<0);
AT(0x8002ce30u);W(2,R(2)-R(3));
AT(0x8002ce34u);W(1,0x800a0000u);
AT(0x8002ce38u);writemem(h,(R(1)+0x0000046au),R(2),2);T();
AT(0x8002ce3cu);L(2,readmem(h,(R(18)+0x00000014u),2));
AT(0x8002ce40u);W(3,0x800a0000u);
AT(0x8002ce44u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002ce48u);W(0,R(0)<<0);
AT(0x8002ce4cu);W(2,R(2)-R(3));
AT(0x8002ce50u);W(1,0x800a0000u);
AT(0x8002ce54u);writemem(h,(R(1)+0x00000468u),R(2),2);T();
AT(0x8002ce58u);L(2,readmem(h,(R(18)+0x00000016u),2));
AT(0x8002ce5cu);W(3,0x800a0000u);
AT(0x8002ce60u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002ce64u);W(11,0x800a0000u);
AT(0x8002ce68u);W(11,R(11)+0x00000468u);
AT(0x8002ce6cu);W(2,R(2)-R(3));
AT(0x8002ce70u);W(1,0x800a0000u);
AT(0x8002ce74u);writemem(h,(R(1)+0x0000046cu),R(2),2);T();
AT(0x8002ce78u);gte_write(h,0,0,readmem(h,(R(11)+0x00000000u),4));T();
AT(0x8002ce7cu);gte_write(h,1,0,readmem(h,(R(11)+0x00000004u),4));T();
AT(0x8002ce80u);W(0,R(0)<<0);
AT(0x8002ce84u);W(0,R(0)<<0);
AT(0x8002ce88u);gte_cmd(h,0x00180001u);T();
AT(0x8002ce8cu);W(2,R(29)+0x00000070u);
AT(0x8002ce90u);L(12,gte_read(h,31,1));
AT(0x8002ce94u);W(0,R(0)<<0);
AT(0x8002ce98u);writemem(h,(R(2)+0x00000000u),R(12),4);T();
AT(0x8002ce9cu);L(2,readmem(h,(R(29)+0x00000070u),4));
AT(0x8002cea0u);W(3,0x00040000u);
AT(0x8002cea4u);W(2,R(2)&R(3));
AT(0x8002cea8u);{uint32_t dest=(R(2)!=R(0))?0x8002d42cu:0x8002ceb0u;W(0,0x8002ceb0u);
AT(0x8002ceacu);W(2,R(29)+0x00000074u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cef8u:{
AT(0x8002cef8u);W(2,0x800a0000u);
AT(0x8002cefcu);L(2,(int16_t)readmem(h,(R(2)+0xffffe748u),2));
AT(0x8002cf00u);W(0,R(0)<<0);
AT(0x8002cf04u);W(3,R(2)+R(0));
AT(0x8002cf08u);W(2,(int32_t)(R(2))<113);
AT(0x8002cf0cu);{uint32_t dest=(R(2)!=R(0))?0x8002cf18u:0x8002cf14u;W(0,0x8002cf14u);
AT(0x8002cf10u);W(2,R(0)+0x00000080u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cf88u:{
AT(0x8002cf88u);W(3,(int32_t)(R(3))>>16);
AT(0x8002cf8cu);W(2,R(3)<<2);
AT(0x8002cf90u);W(2,R(2)+R(3));
AT(0x8002cf94u);W(2,R(2)<<2);
AT(0x8002cf98u);W(3,0x80100000u);
AT(0x8002cf9cu);W(3,R(3)+0x00001d90u);
AT(0x8002cfa0u);W(2,R(2)+R(3));
AT(0x8002cfa4u);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002cfa8u);W(0,R(0)<<0);
AT(0x8002cfacu);writemem(h,(R(29)+0x0000005au),R(3),2);T();
AT(0x8002cfb0u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002cfb4u);W(4,R(6)&0x00001800u);
AT(0x8002cfb8u);{uint32_t dest=(R(4)==R(0))?0x8002cfe8u:0x8002cfc0u;W(0,0x8002cfc0u);
AT(0x8002cfbcu);writemem(h,(R(29)+0x00000058u),R(3),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cfe0u:{
AT(0x8002cfe0u);{uint32_t dest=0x8002cfecu;W(0,0x8002cfe8u);
AT(0x8002cfe4u);W(2,R(2)|0x00000040u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d118u:{
AT(0x8002d118u);{uint32_t dest=0x8006e44cu;W(31,0x8002d120u);
AT(0x8002d11cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d160u:{
AT(0x8002d160u);{uint32_t dest=0x8006e72cu;W(31,0x8002d168u);
AT(0x8002d164u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d218u:{
AT(0x8002d218u);W(7,R(0)+R(0));
AT(0x8002d21cu);W(8,R(29)+0x00000070u);
AT(0x8002d220u);W(10,0x00040000u);
AT(0x8002d224u);W(9,R(0)+0x00000011u);
AT(0x8002d228u);W(6,0x800a0000u);
AT(0x8002d22cu);W(6,R(6)+0x00000448u);
AT(0x8002d230u);L(5,readmem(h,(R(18)+0x00000014u),2));
AT(0x8002d234u);W(3,0x800a0000u);
AT(0x8002d238u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002d23cu);L(4,readmem(h,(R(18)+0x00000016u),2));
AT(0x8002d240u);W(2,0x800a0000u);
AT(0x8002d244u);L(2,readmem(h,(R(2)+0xffffe8cau),2));
AT(0x8002d248u);W(5,R(5)-R(3));
AT(0x8002d24cu);W(4,R(4)-R(2));
h->pc=0x8002d250u;return 1;
}
case 0x8002d338u:{
AT(0x8002d338u);L(2,readmem(h,(R(29)+0x0000005eu),2));
AT(0x8002d33cu);W(0,R(0)<<0);
AT(0x8002d340u);writemem(h,(R(29)+0x0000005cu),R(2),2);T();
AT(0x8002d344u);L(2,readmem(h,(R(16)+0x0000000au),2));
AT(0x8002d348u);W(0,R(0)<<0);
AT(0x8002d34cu);W(2,R(2)+R(19));
AT(0x8002d350u);W(2,R(2)+0xffffffffu);
AT(0x8002d354u);writemem(h,(R(29)+0x0000005eu),R(2),2);T();
AT(0x8002d358u);W(2,R(17)&0x00000026u);
AT(0x8002d35cu);{uint32_t dest=(R(2)!=R(0))?0x8002d380u:0x8002d364u;W(0,0x8002d364u);
AT(0x8002d360u);W(4,R(29)+0x00000058u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d3c8u:{
AT(0x8002d3c8u);L(2,readmem(h,(R(16)+0x0000000au),2));
AT(0x8002d3ccu);W(0,R(0)<<0);
AT(0x8002d3d0u);writemem(h,(R(29)+0x0000005cu),R(2),2);T();
AT(0x8002d3d4u);L(2,readmem(h,(R(16)+0x0000000au),2));
AT(0x8002d3d8u);W(0,R(0)<<0);
AT(0x8002d3dcu);W(2,R(2)+R(18));
AT(0x8002d3e0u);W(2,R(2)+0xffffffffu);
AT(0x8002d3e4u);writemem(h,(R(29)+0x0000005eu),R(2),2);T();
AT(0x8002d3e8u);W(2,R(17)&0x000000c8u);
AT(0x8002d3ecu);{uint32_t dest=(R(2)!=R(0))?0x8002d410u:0x8002d3f4u;W(0,0x8002d3f4u);
AT(0x8002d3f0u);W(4,R(29)+0x00000058u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d454u:{
AT(0x8002d454u);W(2,0x800a0000u);
AT(0x8002d458u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002d45cu);W(3,0x800a0000u);
AT(0x8002d460u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002d464u);W(29,R(29)+0xffffffa0u);
AT(0x8002d468u);writemem(h,(R(29)+0x00000058u),R(20),4);T();
AT(0x8002d46cu);W(20,R(5)+R(0));
AT(0x8002d470u);writemem(h,(R(29)+0x00000054u),R(19),4);T();
AT(0x8002d474u);W(19,R(6)+R(0));
AT(0x8002d478u);writemem(h,(R(29)+0x00000050u),R(18),4);T();
AT(0x8002d47cu);W(18,R(7)+R(0));
AT(0x8002d480u);writemem(h,(R(29)+0x0000005cu),R(21),4);T();
AT(0x8002d484u);writemem(h,(R(29)+0x0000004cu),R(17),4);T();
AT(0x8002d488u);W(2,R(2)<R(3));
AT(0x8002d48cu);{uint32_t dest=(R(2)==R(0))?0x8002d73cu:0x8002d494u;W(0,0x8002d494u);
AT(0x8002d490u);writemem(h,(R(29)+0x00000048u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d4f0u:{
AT(0x8002d4f0u);W(2,R(0)-R(2));
h->pc=0x8002d4f4u;return 1;
}
case 0x8002d518u:{
AT(0x8002d518u);{uint32_t dest=(R(9)==R(0))?0x8002d544u:0x8002d520u;W(0,0x8002d520u);
AT(0x8002d51cu);W(2,R(29)+0x00000018u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d53cu:{
AT(0x8002d53cu);{uint32_t dest=0x8002d5d4u;W(0,0x8002d544u);
AT(0x8002d540u);W(6,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d564u:{
AT(0x8002d564u);writemem(h,(R(2)+0x00000000u),R(17),2);T();
AT(0x8002d568u);writemem(h,(R(2)+0xfffffff8u),R(17),2);T();
AT(0x8002d56cu);W(6,R(6)+0xfffffffeu);
AT(0x8002d570u);{uint32_t dest=((int32_t)(R(6))>=0)?0x8002d564u:0x8002d578u;W(0,0x8002d578u);
AT(0x8002d574u);W(2,R(2)+0xfffffff0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d598u:{
AT(0x8002d598u);writemem(h,(R(29)+0x00000018u),R(24),2);T();
h->pc=0x8002d59cu;return 1;
}
case 0x8002d5c4u:{
AT(0x8002d5c4u);writemem(h,(R(29)+0x00000004u),R(14),2);T();
AT(0x8002d5c8u);writemem(h,(R(29)+0x00000014u),R(13),2);T();
AT(0x8002d5ccu);writemem(h,(R(29)+0x0000000cu),R(13),2);T();
h->pc=0x8002d5d0u;return 1;
}
case 0x8002d664u:{
AT(0x8002d664u);W(6,R(6)+0x00000001u);
AT(0x8002d668u);W(2,(int32_t)(R(6))<4);
AT(0x8002d66cu);{uint32_t dest=(R(2)!=R(0))?0x8002d5e4u:0x8002d674u;W(0,0x8002d674u);
AT(0x8002d670u);W(5,R(5)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d73cu:{
AT(0x8002d73cu);L(21,readmem(h,(R(29)+0x0000005cu),4));
AT(0x8002d740u);L(20,readmem(h,(R(29)+0x00000058u),4));
AT(0x8002d744u);L(19,readmem(h,(R(29)+0x00000054u),4));
AT(0x8002d748u);L(18,readmem(h,(R(29)+0x00000050u),4));
AT(0x8002d74cu);L(17,readmem(h,(R(29)+0x0000004cu),4));
AT(0x8002d750u);L(16,readmem(h,(R(29)+0x00000048u),4));
AT(0x8002d754u);W(29,R(29)+0x00000060u);
AT(0x8002d758u);{uint32_t dest=R(31);W(0,0x8002d760u);
AT(0x8002d75cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d850u:{
AT(0x8002d850u);L(2,(int16_t)readmem(h,(R(29)+0x00000012u),2));
AT(0x8002d854u);L(3,(int16_t)readmem(h,(R(29)+0x0000001au),2));
AT(0x8002d858u);W(0,R(0)<<0);
AT(0x8002d85cu);W(2,R(2)-R(3));
AT(0x8002d860u);md(h,R(4),R(2),1,0);
AT(0x8002d864u);W(2,h->lo);
AT(0x8002d868u);W(0,R(0)<<0);
AT(0x8002d86cu);W(0,R(0)<<0);
AT(0x8002d870u);md(h,R(2),R(5),1,1);
AT(0x8002d874u);{uint32_t dest=(R(5)!=R(0))?0x8002d880u:0x8002d87cu;W(0,0x8002d87cu);
AT(0x8002d878u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d894u:{
AT(0x8002d894u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x8002d898u;return 1;
}
case 0x8002daecu:{
AT(0x8002daecu);W(29,R(29)+0x00000028u);
AT(0x8002daf0u);{uint32_t dest=R(31);W(0,0x8002daf8u);
AT(0x8002daf4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002db4cu:{
AT(0x8002db4cu);W(2,R(5)+0x00000001u);
AT(0x8002db50u);W(5,R(2)+R(0));
AT(0x8002db54u);W(2,R(2)<<16);
AT(0x8002db58u);W(2,(int32_t)(R(2))>>16);
AT(0x8002db5cu);W(2,(int32_t)(R(2))<3);
AT(0x8002db60u);{uint32_t dest=(R(2)!=R(0))?0x8002db08u:0x8002db68u;W(0,0x8002db68u);
AT(0x8002db64u);W(4,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dbc0u:{
AT(0x8002dbc0u);W(2,R(5)+0x00000001u);
AT(0x8002dbc4u);W(5,R(2)+R(0));
AT(0x8002dbc8u);W(2,R(2)<<16);
AT(0x8002dbccu);W(2,(int32_t)(R(2))>>16);
AT(0x8002dbd0u);W(2,(int32_t)(R(2))<3);
AT(0x8002dbd4u);{uint32_t dest=(R(2)!=R(0))?0x8002db78u:0x8002dbdcu;W(0,0x8002dbdcu);
AT(0x8002dbd8u);W(3,R(0)+0x000007d0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dd0cu:{
AT(0x8002dd0cu);W(4,R(16)+R(0));
AT(0x8002dd10u);W(5,R(29)+0x00000028u);
AT(0x8002dd14u);writemem(h,(R(29)+0x00000028u),R(0),4);T();
AT(0x8002dd18u);writemem(h,(R(29)+0x0000002cu),R(0),4);T();
AT(0x8002dd1cu);{uint32_t dest=0x8006e69cu;W(31,0x8002dd24u);
AT(0x8002dd20u);writemem(h,(R(29)+0x00000030u),R(0),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dd3cu:{
AT(0x8002dd3cu);W(17,R(17)<<16);
AT(0x8002dd40u);W(2,0x800a0000u);
AT(0x8002dd44u);L(2,readmem(h,(R(2)+0xffffe78cu),4));
AT(0x8002dd48u);W(17,(int32_t)(R(17))>>16);
AT(0x8002dd4cu);L(4,readmem(h,(R(2)+0x00000098u),4));
AT(0x8002dd50u);W(5,R(17)+0x00000080u);
AT(0x8002dd54u);{uint32_t dest=0x8006e87cu;W(31,0x8002dd5cu);
AT(0x8002dd58u);W(4,(int32_t)(R(4))>>1);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dde8u:{
AT(0x8002dde8u);W(4,0x800a0000u);
AT(0x8002ddecu);W(4,R(4)+0x00000500u);
AT(0x8002ddf0u);L(18,readmem(h,(R(29)+0x000000c8u),1));
AT(0x8002ddf4u);W(21,R(21)<<5);
AT(0x8002ddf8u);W(2,R(18)<<5);
AT(0x8002ddfcu);writemem(h,(R(29)+0x00000098u),R(2),4);T();
AT(0x8002de00u);writemem(h,(R(4)+0x00000000u),R(2),2);T();
AT(0x8002de04u);L(17,readmem(h,(R(29)+0x000000d0u),1));
AT(0x8002de08u);L(16,readmem(h,(R(29)+0x000000d8u),1));
AT(0x8002de0cu);L(8,readmem(h,(R(29)+0x000000e0u),1));
AT(0x8002de10u);W(22,R(22)<<5);
AT(0x8002de14u);W(1,0x800a0000u);
AT(0x8002de18u);writemem(h,(R(1)+0x00000502u),R(20),2);T();
AT(0x8002de1cu);W(1,0x800a0000u);
AT(0x8002de20u);writemem(h,(R(1)+0x00000508u),R(21),2);T();
AT(0x8002de24u);W(1,0x800a0000u);
AT(0x8002de28u);writemem(h,(R(1)+0x0000050eu),R(22),2);T();
AT(0x8002de2cu);W(8,R(8)<<5);
AT(0x8002de30u);writemem(h,(R(29)+0x000000f8u),R(8),4);T();
AT(0x8002de34u);L(8,readmem(h,(R(29)+0x000000f8u),2));
AT(0x8002de38u);W(2,R(17)<<5);
AT(0x8002de3cu);writemem(h,(R(29)+0x0000009cu),R(2),4);T();
AT(0x8002de40u);W(1,0x800a0000u);
AT(0x8002de44u);writemem(h,(R(1)+0x00000506u),R(2),2);T();
AT(0x8002de48u);W(1,0x800a0000u);
AT(0x8002de4cu);writemem(h,(R(1)+0x00000504u),R(8),2);T();
AT(0x8002de50u);L(8,readmem(h,(R(29)+0x000000e8u),1));
AT(0x8002de54u);W(2,R(16)<<5);
AT(0x8002de58u);writemem(h,(R(29)+0x000000a0u),R(2),4);T();
AT(0x8002de5cu);W(1,0x800a0000u);
AT(0x8002de60u);writemem(h,(R(1)+0x0000050cu),R(2),2);T();
AT(0x8002de64u);W(2,R(8)<<5);
AT(0x8002de68u);L(8,readmem(h,(R(29)+0x000000f0u),1));
AT(0x8002de6cu);W(1,0x800a0000u);
AT(0x8002de70u);writemem(h,(R(1)+0x0000050au),R(2),2);T();
AT(0x8002de74u);W(2,R(8)<<5);
AT(0x8002de78u);W(1,0x800a0000u);
AT(0x8002de7cu);writemem(h,(R(1)+0x00000510u),R(2),2);T();
AT(0x8002de80u);{uint32_t dest=0x8006e6fcu;W(31,0x8002de88u);
AT(0x8002de84u);W(18,R(18)>>1);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002df04u:{
AT(0x8002df04u);W(4,R(17)+R(0));
AT(0x8002df08u);{uint32_t dest=0x8006e58cu;W(31,0x8002df10u);
AT(0x8002df0cu);W(5,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dfa0u:{
AT(0x8002dfa0u);W(5,0x800a0000u);
AT(0x8002dfa4u);W(5,R(5)+0x00000520u);
AT(0x8002dfa8u);{uint32_t dest=0x8006e58cu;W(31,0x8002dfb0u);
AT(0x8002dfacu);W(4,R(17)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dfd4u:{
AT(0x8002dfd4u);L(8,readmem(h,(R(29)+0x000000c8u),1));
AT(0x8002dfd8u);W(0,R(0)<<0);
AT(0x8002dfdcu);W(4,R(8)>>2);
AT(0x8002dfe0u);L(8,readmem(h,(R(29)+0x000000d0u),1));
AT(0x8002dfe4u);W(0,R(0)<<0);
AT(0x8002dfe8u);W(3,R(8)>>2);
AT(0x8002dfecu);L(8,readmem(h,(R(29)+0x000000d8u),1));
AT(0x8002dff0u);W(0,R(0)<<0);
AT(0x8002dff4u);W(2,R(8)>>2);
AT(0x8002dff8u);W(12,R(4)<<4);
AT(0x8002dffcu);W(13,R(3)<<4);
AT(0x8002e000u);W(14,R(2)<<4);
AT(0x8002e004u);gte_write(h,21,1,R(12));T();
AT(0x8002e008u);gte_write(h,22,1,R(13));T();
AT(0x8002e00cu);gte_write(h,23,1,R(14));T();
AT(0x8002e010u);W(6,R(16)+R(0));
AT(0x8002e014u);L(8,readmem(h,(R(29)+0x000000b0u),2));
AT(0x8002e018u);L(7,(int16_t)readmem(h,(R(29)+0x000000a8u),2));
AT(0x8002e01cu);W(2,R(29)+0x00000098u);
AT(0x8002e020u);writemem(h,(R(29)+0x00000010u),R(18),4);T();
AT(0x8002e024u);writemem(h,(R(29)+0x00000014u),R(2),4);T();
AT(0x8002e028u);writemem(h,(R(29)+0x00000018u),R(17),4);T();
AT(0x8002e02cu);W(4,R(8)<<16);
AT(0x8002e030u);L(8,readmem(h,(R(29)+0x000000b8u),2));
AT(0x8002e034u);W(4,(int32_t)(R(4))>>16);
AT(0x8002e038u);W(5,R(8)<<16);
AT(0x8002e03cu);{uint32_t dest=0x8002a304u;W(31,0x8002e044u);
AT(0x8002e040u);W(5,(int32_t)(R(5))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e0ecu:{
AT(0x8002e0ecu);L(2,readmem(h,(R(18)+0x00000014u),2));
AT(0x8002e0f0u);W(3,0x800a0000u);
AT(0x8002e0f4u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002e0f8u);W(0,R(0)<<0);
AT(0x8002e0fcu);W(2,R(2)-R(3));
AT(0x8002e100u);writemem(h,(R(28)+0x00001510u),R(2),2);T();
AT(0x8002e104u);L(2,readmem(h,(R(18)+0x00000018u),2));
AT(0x8002e108u);W(3,0x800a0000u);
AT(0x8002e10cu);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002e110u);W(0,R(0)<<0);
AT(0x8002e114u);W(2,R(2)-R(3));
AT(0x8002e118u);writemem(h,(R(28)+0x00001512u),R(2),2);T();
AT(0x8002e11cu);L(2,readmem(h,(R(18)+0x00000016u),2));
AT(0x8002e120u);W(3,0x800a0000u);
AT(0x8002e124u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002e128u);W(8,0x800a0000u);
AT(0x8002e12cu);W(8,R(8)+0xffffe564u);
AT(0x8002e130u);W(2,R(2)-R(3));
AT(0x8002e134u);writemem(h,(R(28)+0x00001514u),R(2),2);T();
AT(0x8002e138u);gte_write(h,0,0,readmem(h,(R(8)+0x00000000u),4));T();
AT(0x8002e13cu);gte_write(h,1,0,readmem(h,(R(8)+0x00000004u),4));T();
AT(0x8002e140u);W(0,R(0)<<0);
AT(0x8002e144u);W(0,R(0)<<0);
AT(0x8002e148u);gte_cmd(h,0x00180001u);T();
AT(0x8002e14cu);W(8,0x800a0000u);
AT(0x8002e150u);W(8,R(8)+0xffffe574u);
AT(0x8002e154u);writemem(h,(R(8)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002e158u);L(7,readmem(h,(R(28)+0x00001520u),4));
AT(0x8002e15cu);W(0,R(0)<<0);
AT(0x8002e160u);W(2,(int32_t)(R(7))<81);
AT(0x8002e164u);{uint32_t dest=(R(2)!=R(0))?0x8002e4d4u:0x8002e16cu;W(0,0x8002e16cu);
AT(0x8002e168u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e1d8u:{
AT(0x8002e1d8u);L(3,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x8002e1dcu);W(4,0x800a0000u);
AT(0x8002e1e0u);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c4u),2));
AT(0x8002e1e4u);L(2,(int16_t)readmem(h,(R(18)+0x00000016u),2));
AT(0x8002e1e8u);W(5,0x800a0000u);
AT(0x8002e1ecu);L(5,(int16_t)readmem(h,(R(5)+0xffffe8cau),2));
AT(0x8002e1f0u);W(4,R(3)-R(4));
AT(0x8002e1f4u);{uint32_t dest=0x8009d5b4u;W(31,0x8002e1fcu);
AT(0x8002e1f8u);W(5,R(2)-R(5));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e238u:{
AT(0x8002e238u);W(2,0x80100000u);
AT(0x8002e23cu);L(2,readmem(h,(R(2)+0x00001005u),1));
AT(0x8002e240u);{uint32_t dest=0x8002e274u;W(0,0x8002e248u);
AT(0x8002e244u);W(2,R(2)+0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e274u:{
AT(0x8002e274u);writemem(h,(R(28)+0x00001526u),R(2),1);T();
AT(0x8002e278u);writemem(h,(R(28)+0x00001525u),R(2),1);T();
AT(0x8002e27cu);writemem(h,(R(28)+0x00001524u),R(2),1);T();
AT(0x8002e280u);{uint32_t dest=0x8002e2acu;W(0,0x8002e288u);
AT(0x8002e284u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e334u:{
AT(0x8002e334u);{uint32_t dest=0x8006e6fcu;W(31,0x8002e33cu);
AT(0x8002e338u);W(4,R(5)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e410u:{
AT(0x8002e410u);L(3,readmem(h,(R(18)+0x00000008u),4));
AT(0x8002e414u);W(0,R(0)<<0);
AT(0x8002e418u);W(2,R(3)<<3);
AT(0x8002e41cu);W(2,R(2)-R(3));
AT(0x8002e420u);W(2,R(2)<<3);
AT(0x8002e424u);W(2,R(2)-R(3));
AT(0x8002e428u);W(2,R(2)<<2);
AT(0x8002e42cu);W(16,(int32_t)(R(2))>>8);
AT(0x8002e430u);{uint32_t dest=0x8002e444u;W(0,0x8002e438u);
AT(0x8002e434u);W(2,(int32_t)(R(2))>>13);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e46cu:{
AT(0x8002e46cu);W(5,R(20)+R(0));
AT(0x8002e470u);L(3,readmem(h,(R(19)+0x00000002u),2));
AT(0x8002e474u);L(2,readmem(h,(R(19)+0x00000004u),2));
AT(0x8002e478u);W(4,R(3)<<16);
AT(0x8002e47cu);writemem(h,(R(28)+0x0000150cu),R(3),2);T();
AT(0x8002e480u);writemem(h,(R(28)+0x00001508u),R(2),2);T();
AT(0x8002e484u);{uint32_t dest=0x8002a1fcu;W(31,0x8002e48cu);
AT(0x8002e488u);W(4,(int32_t)(R(4))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e4d4u:{
AT(0x8002e4d4u);L(31,readmem(h,(R(29)+0x0000004cu),4));
AT(0x8002e4d8u);L(20,readmem(h,(R(29)+0x00000048u),4));
AT(0x8002e4dcu);L(19,readmem(h,(R(29)+0x00000044u),4));
AT(0x8002e4e0u);L(18,readmem(h,(R(29)+0x00000040u),4));
AT(0x8002e4e4u);L(17,readmem(h,(R(29)+0x0000003cu),4));
AT(0x8002e4e8u);L(16,readmem(h,(R(29)+0x00000038u),4));
AT(0x8002e4ecu);W(29,R(29)+0x00000050u);
AT(0x8002e4f0u);{uint32_t dest=R(31);W(0,0x8002e4f8u);
AT(0x8002e4f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e54cu:{
AT(0x8002e54cu);L(5,(int16_t)readmem(h,(R(17)+0x00000002u),2));
AT(0x8002e550u);L(6,(int16_t)readmem(h,(R(17)+0x00000004u),2));
AT(0x8002e554u);W(4,0x80010000u);
AT(0x8002e558u);W(4,R(4)+0x00001cecu);
AT(0x8002e55cu);{uint32_t dest=0x80084d78u;W(31,0x8002e564u);
AT(0x8002e560u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e5acu:{
AT(0x8002e5acu);L(2,readmem(h,(R(4)+0x00000000u),2));
AT(0x8002e5b0u);W(3,0x800a0000u);
AT(0x8002e5b4u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002e5b8u);W(0,R(0)<<0);
AT(0x8002e5bcu);W(2,R(2)-R(3));
AT(0x8002e5c0u);writemem(h,(R(29)+0x00000010u),R(2),2);T();
AT(0x8002e5c4u);L(2,readmem(h,(R(4)+0x00000004u),2));
AT(0x8002e5c8u);W(3,0x800a0000u);
AT(0x8002e5ccu);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002e5d0u);W(0,R(0)<<0);
AT(0x8002e5d4u);W(2,R(2)-R(3));
AT(0x8002e5d8u);writemem(h,(R(29)+0x00000014u),R(2),2);T();
AT(0x8002e5dcu);L(2,readmem(h,(R(4)+0x00000002u),2));
AT(0x8002e5e0u);W(3,0x800a0000u);
AT(0x8002e5e4u);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002e5e8u);W(0,R(0)<<0);
AT(0x8002e5ecu);W(2,R(2)-R(3));
AT(0x8002e5f0u);writemem(h,(R(29)+0x00000012u),R(2),2);T();
AT(0x8002e5f4u);W(2,R(29)+0x00000010u);
AT(0x8002e5f8u);gte_write(h,0,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002e5fcu);gte_write(h,1,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002e600u);W(0,R(0)<<0);
AT(0x8002e604u);W(0,R(0)<<0);
AT(0x8002e608u);gte_cmd(h,0x00180001u);T();
AT(0x8002e60cu);W(2,R(29)+0x00000018u);
AT(0x8002e610u);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x8002e614u);W(2,R(29)+0x00000030u);
AT(0x8002e618u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002e61cu);L(2,readmem(h,(R(29)+0x00000030u),4));
AT(0x8002e620u);W(0,R(0)<<0);
AT(0x8002e624u);W(2,(int32_t)(R(2))<81);
AT(0x8002e628u);{uint32_t dest=(R(2)!=R(0))?0x8002e650u:0x8002e630u;W(0,0x8002e630u);
AT(0x8002e62cu);W(16,R(29)+0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e664u:{
AT(0x8002e664u);W(29,R(29)+0xffffffd8u);
AT(0x8002e668u);W(8,R(4)+R(0));
AT(0x8002e66cu);W(9,R(5)+R(0));
AT(0x8002e670u);W(2,0x800a0000u);
AT(0x8002e674u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002e678u);W(3,0x800a0000u);
AT(0x8002e67cu);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002e680u);L(10,readmem(h,(R(29)+0x00000038u),1));
AT(0x8002e684u);W(2,R(2)<R(3));
AT(0x8002e688u);{uint32_t dest=(R(2)==R(0))?0x8002e7f0u:0x8002e690u;W(0,0x8002e690u);
AT(0x8002e68cu);W(11,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e7fcu:{
AT(0x8002e7fcu);W(29,R(29)+0xffffffd0u);
AT(0x8002e800u);W(3,R(4)+R(0));
AT(0x8002e804u);writemem(h,(R(29)+0x00000028u),R(31),4);T();
AT(0x8002e808u);L(2,readmem(h,(R(3)+0x00000004u),4));
AT(0x8002e80cu);W(0,R(0)<<0);
AT(0x8002e810u);{uint32_t dest=(R(2)==R(0))?0x8002e87cu:0x8002e818u;W(0,0x8002e818u);
AT(0x8002e814u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e88cu:{
AT(0x8002e88cu);W(29,R(29)+0xffffff80u);
AT(0x8002e890u);W(2,0x800a0000u);
AT(0x8002e894u);L(2,readmem(h,(R(2)+0xffffe78cu),4));
AT(0x8002e898u);W(3,0x800a0000u);
AT(0x8002e89cu);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002e8a0u);W(8,R(4)+R(0));
AT(0x8002e8a4u);writemem(h,(R(29)+0x00000060u),R(18),4);T();
AT(0x8002e8a8u);W(18,R(5)+R(0));
AT(0x8002e8acu);writemem(h,(R(29)+0x00000058u),R(16),4);T();
AT(0x8002e8b0u);W(16,R(0)+0x00000030u);
AT(0x8002e8b4u);writemem(h,(R(29)+0x0000005cu),R(17),4);T();
AT(0x8002e8b8u);W(17,R(0)+0x00000070u);
AT(0x8002e8bcu);writemem(h,(R(29)+0x0000007cu),R(31),4);T();
AT(0x8002e8c0u);writemem(h,(R(29)+0x00000078u),R(30),4);T();
AT(0x8002e8c4u);writemem(h,(R(29)+0x00000074u),R(23),4);T();
AT(0x8002e8c8u);writemem(h,(R(29)+0x00000070u),R(22),4);T();
AT(0x8002e8ccu);writemem(h,(R(29)+0x0000006cu),R(21),4);T();
AT(0x8002e8d0u);writemem(h,(R(29)+0x00000068u),R(20),4);T();
AT(0x8002e8d4u);writemem(h,(R(29)+0x00000064u),R(19),4);T();
AT(0x8002e8d8u);L(4,readmem(h,(R(2)+0x00000094u),4));
AT(0x8002e8dcu);W(2,0x800a0000u);
AT(0x8002e8e0u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002e8e4u);W(0,R(0)<<0);
AT(0x8002e8e8u);W(2,R(2)<R(3));
AT(0x8002e8ecu);{uint32_t dest=(R(2)==R(0))?0x8002eeecu:0x8002e8f4u;W(0,0x8002e8f4u);
AT(0x8002e8f0u);W(9,R(4)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e97cu:{
AT(0x8002e97cu);W(17,R(0)+0x00000090u);
AT(0x8002e980u);{uint32_t dest=0x8002e9c4u;W(0,0x8002e988u);
AT(0x8002e984u);W(16,R(0)+0x0000003cu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e9e4u:{
AT(0x8002e9e4u);W(2,0x800a0000u);
AT(0x8002e9e8u);L(2,readmem(h,(R(2)+0xffffe8d0u),4));
AT(0x8002e9ecu);W(0,R(0)<<0);
AT(0x8002e9f0u);{uint32_t dest=(R(2)==R(0))?0x8002eeecu:0x8002e9f8u;W(0,0x8002e9f8u);
AT(0x8002e9f4u);W(2,R(2)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ea5cu:{
AT(0x8002ea5cu);{uint32_t dest=(R(2)!=R(0))?0x8002ea68u:0x8002ea64u;W(0,0x8002ea64u);
AT(0x8002ea60u);W(2,R(0)+0x0000013fu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ea88u:{
AT(0x8002ea88u);{uint32_t dest=(R(2)==R(0))?0x8002ea94u:0x8002ea90u;W(0,0x8002ea90u);
AT(0x8002ea8cu);W(2,(int32_t)(R(8))<32);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eaa4u:{
AT(0x8002eaa4u);{uint32_t dest=0x8002eab0u;W(0,0x8002eaacu);
AT(0x8002eaa8u);W(23,R(8)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eac8u:{
AT(0x8002eac8u);W(2,R(2)-R(4));
AT(0x8002eaccu);W(2,R(2)<<16);
AT(0x8002ead0u);W(3,(int32_t)(R(3))>>4);
AT(0x8002ead4u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002eae0u:0x8002eadcu;W(0,0x8002eadcu);
AT(0x8002ead8u);writemem(h,(R(29)+0x00000030u),R(3),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eaf8u:{
AT(0x8002eaf8u);W(2,R(9)-R(4));
AT(0x8002eafcu);W(2,R(2)<<16);
AT(0x8002eb00u);W(3,(int32_t)(R(3))>>4);
AT(0x8002eb04u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002eb10u:0x8002eb0cu;W(0,0x8002eb0cu);
AT(0x8002eb08u);writemem(h,(R(29)+0x00000040u),R(3),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eb38u:{
AT(0x8002eb38u);W(14,R(0)+0x00000003u);
AT(0x8002eb3cu);W(13,R(0)+0x00000042u);
AT(0x8002eb40u);W(10,0x00ff0000u);
AT(0x8002eb44u);W(10,R(10)|0x0000ffffu);
AT(0x8002eb48u);W(11,0xff000000u);
h->pc=0x8002eb4cu;return 1;
}
case 0x8002ed50u:{
AT(0x8002ed50u);{uint32_t dest=0x8004790cu;W(31,0x8002ed58u);
AT(0x8002ed54u);W(4,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ed88u:{
AT(0x8002ed88u);L(2,(int16_t)readmem(h,(R(18)+0x00000048u),2));
AT(0x8002ed8cu);W(0,R(0)<<0);
AT(0x8002ed90u);{uint32_t dest=((int32_t)(R(2))<=0)?0x8002eda0u:0x8002ed98u;W(0,0x8002ed98u);
AT(0x8002ed94u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eeecu:{
AT(0x8002eeecu);L(31,readmem(h,(R(29)+0x0000007cu),4));
AT(0x8002eef0u);L(30,readmem(h,(R(29)+0x00000078u),4));
AT(0x8002eef4u);L(23,readmem(h,(R(29)+0x00000074u),4));
AT(0x8002eef8u);L(22,readmem(h,(R(29)+0x00000070u),4));
AT(0x8002eefcu);L(21,readmem(h,(R(29)+0x0000006cu),4));
AT(0x8002ef00u);L(20,readmem(h,(R(29)+0x00000068u),4));
AT(0x8002ef04u);L(19,readmem(h,(R(29)+0x00000064u),4));
AT(0x8002ef08u);L(18,readmem(h,(R(29)+0x00000060u),4));
AT(0x8002ef0cu);L(17,readmem(h,(R(29)+0x0000005cu),4));
AT(0x8002ef10u);L(16,readmem(h,(R(29)+0x00000058u),4));
AT(0x8002ef14u);W(29,R(29)+0x00000080u);
AT(0x8002ef18u);{uint32_t dest=R(31);W(0,0x8002ef20u);
AT(0x8002ef1cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eff4u:{
AT(0x8002eff4u);L(2,(int16_t)readmem(h,(R(16)+0x0000004cu),2));
AT(0x8002eff8u);W(0,R(0)<<0);
AT(0x8002effcu);W(2,R(2)<<2);
AT(0x8002f000u);W(1,0x80090000u);
AT(0x8002f004u);W(1,R(1)+R(2));
AT(0x8002f008u);L(2,readmem(h,(R(1)+0xffffe55cu),4));
AT(0x8002f00cu);W(0,R(0)<<0);
AT(0x8002f010u);writemem(h,(R(28)+0x00001534u),R(2),4);T();
AT(0x8002f014u);L(2,readmem(h,(R(2)+0x00000000u),2));
AT(0x8002f018u);W(0,R(0)<<0);
AT(0x8002f01cu);W(3,R(2)&0x0000000fu);
AT(0x8002f020u);W(2,R(3)<0x0000000eu);
AT(0x8002f024u);{uint32_t dest=(R(2)==R(0))?0x8002f6d0u:0x8002f02cu;W(0,0x8002f02cu);
AT(0x8002f028u);W(2,R(3)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f070u:{
AT(0x8002f070u);{uint32_t dest=0x8006c9b0u;W(31,0x8002f078u);
AT(0x8002f074u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f0c8u:{
AT(0x8002f0c8u);W(2,0x80150000u);
AT(0x8002f0ccu);L(2,readmem(h,(R(2)+0x00006da0u),4));
AT(0x8002f0d0u);W(0,R(0)<<0);
AT(0x8002f0d4u);{uint32_t dest=(R(2)==R(0))?0x8002f100u:0x8002f0dcu;W(0,0x8002f0dcu);
AT(0x8002f0d8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f128u:{
AT(0x8002f128u);L(3,readmem(h,(R(16)+0x0000001eu),2));
AT(0x8002f12cu);W(4,R(17)+0x00000012u);
AT(0x8002f130u);W(3,R(3)-R(2));
AT(0x8002f134u);W(3,R(3)&0x00000fffu);
AT(0x8002f138u);W(3,R(3)+0x00000040u);
AT(0x8002f13cu);W(3,R(3)&0x00000fffu);
AT(0x8002f140u);W(3,R(3)>>9);
AT(0x8002f144u);W(2,R(3)<<1);
AT(0x8002f148u);W(2,R(2)+R(4));
AT(0x8002f14cu);W(3,(int32_t)(R(3))<5);
AT(0x8002f150u);L(4,readmem(h,(R(2)+0x00000002u),2));
AT(0x8002f154u);{uint32_t dest=(R(3)!=R(0))?0x8002f180u:0x8002f15cu;W(0,0x8002f15cu);
AT(0x8002f158u);W(6,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f198u:{
AT(0x8002f198u);L(3,(int16_t)readmem(h,(R(16)+0x00000014u),2));
AT(0x8002f19cu);W(4,0x800a0000u);
AT(0x8002f1a0u);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c4u),2));
AT(0x8002f1a4u);L(2,(int16_t)readmem(h,(R(16)+0x00000016u),2));
AT(0x8002f1a8u);W(5,0x800a0000u);
AT(0x8002f1acu);L(5,(int16_t)readmem(h,(R(5)+0xffffe8cau),2));
AT(0x8002f1b0u);L(17,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f1b4u);W(4,R(3)-R(4));
AT(0x8002f1b8u);{uint32_t dest=0x8009d5b4u;W(31,0x8002f1c0u);
AT(0x8002f1bcu);W(5,R(2)-R(5));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f224u:{
AT(0x8002f224u);{uint32_t dest=0x8002bae4u;W(31,0x8002f22cu);
AT(0x8002f228u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f260u:{
AT(0x8002f260u);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f264u);W(5,R(0)+R(0));
AT(0x8002f268u);L(4,(int16_t)readmem(h,(R(2)+0x0000000cu),2));
AT(0x8002f26cu);L(7,(int16_t)readmem(h,(R(2)+0x0000000au),2));
AT(0x8002f270u);{uint32_t dest=0x8002bae4u;W(31,0x8002f278u);
AT(0x8002f274u);W(6,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f2e0u:{
AT(0x8002f2e0u);L(2,readmem(h,(R(16)+0x00000004u),4));
AT(0x8002f2e4u);W(0,R(0)<<0);
AT(0x8002f2e8u);W(2,R(2)&0x00000040u);
AT(0x8002f2ecu);{uint32_t dest=(R(2)==R(0))?0x8002f304u:0x8002f2f4u;W(0,0x8002f2f4u);
AT(0x8002f2f0u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f360u:{
AT(0x8002f360u);W(4,R(4)<<16);
AT(0x8002f364u);W(4,(int32_t)(R(4))>>16);
AT(0x8002f368u);L(7,readmem(h,(R(17)+0x00000000u),2));
AT(0x8002f36cu);W(6,R(16)+R(0));
AT(0x8002f370u);W(7,R(7)^0x00002000u);
AT(0x8002f374u);W(7,R(7)<<16);
AT(0x8002f378u);{uint32_t dest=0x8002bae4u;W(31,0x8002f380u);
AT(0x8002f37cu);W(7,(int32_t)(R(7))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f39cu:{
AT(0x8002f39cu);{uint32_t dest=0x8002f70cu;W(0,0x8002f3a4u);
AT(0x8002f3a0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f3e4u:{
AT(0x8002f3e4u);W(2,R(0)+0x00000005u);
AT(0x8002f3e8u);{uint32_t dest=(R(3)!=R(2))?0x8002f40cu:0x8002f3f0u;W(0,0x8002f3f0u);
AT(0x8002f3ecu);W(2,R(4)&0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f420u:{
AT(0x8002f420u);writemem(h,(R(3)+0x00000000u),R(2),2);T();
h->pc=0x8002f424u;return 1;
}
case 0x8002f468u:{
AT(0x8002f468u);W(6,R(0)+0x000000ffu);
AT(0x8002f46cu);{uint32_t dest=0x8002d760u;W(31,0x8002f474u);
AT(0x8002f470u);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f4a0u:{
AT(0x8002f4a0u);L(6,(int16_t)readmem(h,(R(5)+0x00000006u),2));
AT(0x8002f4a4u);{uint32_t dest=0x8002f538u;W(0,0x8002f4acu);
AT(0x8002f4a8u);W(5,R(5)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f4f0u:{
AT(0x8002f4f0u);W(5,R(0)+0x00000040u);
AT(0x8002f4f4u);W(6,R(0)+0x000000ffu);
AT(0x8002f4f8u);{uint32_t dest=0x8002d760u;W(31,0x8002f500u);
AT(0x8002f4fcu);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f538u:{
AT(0x8002f538u);{uint32_t dest=0x8002cd68u;W(31,0x8002f540u);
AT(0x8002f53cu);W(6,R(6)<<8);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f570u:{
AT(0x8002f570u);W(5,R(0)+0x00000040u);
AT(0x8002f574u);W(6,R(0)+0x000000ffu);
AT(0x8002f578u);{uint32_t dest=0x8002d760u;W(31,0x8002f580u);
AT(0x8002f57cu);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f5b4u:{
AT(0x8002f5b4u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f5b8u);W(0,R(0)<<0);
AT(0x8002f5bcu);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x8002f5c0u);W(0,R(0)<<0);
AT(0x8002f5c4u);W(2,R(2)&0x00004000u);
AT(0x8002f5c8u);{uint32_t dest=(R(2)==R(0))?0x8002f730u:0x8002f5d0u;W(0,0x8002f5d0u);
AT(0x8002f5ccu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f5f4u:{
AT(0x8002f5f4u);{uint32_t dest=0x8002f70cu;W(0,0x8002f5fcu);
AT(0x8002f5f8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f63cu:{
AT(0x8002f63cu);W(4,R(16)+R(0));
AT(0x8002f640u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f644u);L(2,readmem(h,(R(16)+0x00000018u),2));
AT(0x8002f648u);L(6,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f64cu);W(2,R(2)+0x0000000cu);
AT(0x8002f650u);{uint32_t dest=0x8002cd68u;W(31,0x8002f658u);
AT(0x8002f654u);writemem(h,(R(16)+0x00000018u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f6bcu:{
AT(0x8002f6bcu);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f6c0u);{uint32_t dest=0x8002b32cu;W(31,0x8002f6c8u);
AT(0x8002f6c4u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f6ecu:{
AT(0x8002f6ecu);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f6f0u);W(1,0x800a0000u);
AT(0x8002f6f4u);writemem(h,(R(1)+0xffffd5a0u),R(0),4);T();
AT(0x8002f6f8u);L(5,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x8002f6fcu);W(4,0x80010000u);
AT(0x8002f700u);W(4,R(4)+0x00001d0cu);
h->pc=0x8002f704u;return 1;
}
case 0x8002f728u:{
AT(0x8002f728u);W(1,0x800a0000u);
AT(0x8002f72cu);writemem(h,(R(1)+0xffffd5a0u),R(0),4);T();
h->pc=0x8002f730u;return 1;
}
case 0x8002f77cu:{
AT(0x8002f77cu);L(4,readmem(h,(R(16)+0x00000000u),4));
AT(0x8002f780u);W(16,R(16)+0x00000008u);
AT(0x8002f784u);{uint32_t dest=0x8002f7a0u;W(0,0x8002f78cu);
AT(0x8002f788u);W(17,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f7a8u:{
AT(0x8002f7a8u);W(2,(int32_t)(R(17))<(int32_t)(R(19)));
AT(0x8002f7acu);{uint32_t dest=(R(2)!=R(0))?0x8002f78cu:0x8002f7b4u;W(0,0x8002f7b4u);
AT(0x8002f7b0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f7d4u:{
AT(0x8002f7d4u);L(31,readmem(h,(R(29)+0x00000028u),4));
AT(0x8002f7d8u);L(19,readmem(h,(R(29)+0x00000024u),4));
AT(0x8002f7dcu);L(18,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002f7e0u);L(17,readmem(h,(R(29)+0x0000001cu),4));
AT(0x8002f7e4u);L(16,readmem(h,(R(29)+0x00000018u),4));
AT(0x8002f7e8u);W(29,R(29)+0x00000030u);
AT(0x8002f7ecu);{uint32_t dest=R(31);W(0,0x8002f7f4u);
AT(0x8002f7f0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f884u:{
AT(0x8002f884u);W(4,R(18)+R(0));
AT(0x8002f888u);{uint32_t dest=0x8006e69cu;W(31,0x8002f890u);
AT(0x8002f88cu);W(5,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f918u:{
AT(0x8002f918u);W(3,0x800a0000u);
AT(0x8002f91cu);L(3,readmem(h,(R(3)+0xffffe888u),4));
AT(0x8002f920u);W(9,0x00ff0000u);
AT(0x8002f924u);W(2,R(3)+0x0000000cu);
AT(0x8002f928u);W(1,0x800a0000u);
AT(0x8002f92cu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002f930u);W(2,R(0)+0x00000002u);
AT(0x8002f934u);writemem(h,(R(3)+0x00000003u),R(2),1);T();
AT(0x8002f938u);W(2,R(0)+0x00000068u);
AT(0x8002f93cu);writemem(h,(R(3)+0x00000007u),R(2),1);T();
AT(0x8002f940u);L(2,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002f944u);W(9,R(9)|0x0000ffffu);
AT(0x8002f948u);writemem(h,(R(3)+0x00000004u),R(5),1);T();
AT(0x8002f94cu);W(5,0xff000000u);
AT(0x8002f950u);writemem(h,(R(3)+0x00000005u),R(6),1);T();
AT(0x8002f954u);writemem(h,(R(3)+0x00000006u),R(7),1);T();
AT(0x8002f958u);writemem(h,(R(3)+0x00000008u),R(2),4);T();
AT(0x8002f95cu);W(4,0x800a0000u);
AT(0x8002f960u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002f964u);L(8,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002f968u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002f96cu);W(8,R(8)&R(5));
AT(0x8002f970u);W(2,R(2)&R(9));
AT(0x8002f974u);W(8,R(8)|R(2));
AT(0x8002f978u);writemem(h,(R(3)+0x00000000u),R(8),4);T();
AT(0x8002f97cu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002f980u);W(3,R(3)&R(9));
AT(0x8002f984u);W(2,R(2)&R(5));
AT(0x8002f988u);W(2,R(2)|R(3));
AT(0x8002f98cu);{uint32_t dest=R(31);W(0,0x8002f994u);
AT(0x8002f990u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fa6cu:{
AT(0x8002fa6cu);W(2,(int32_t)(R(2))<160);
AT(0x8002fa70u);{uint32_t dest=(R(2)==R(0))?0x8002fb7cu:0x8002fa78u;W(0,0x8002fa78u);
AT(0x8002fa74u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fb88u:{
AT(0x8002fb88u);W(29,R(29)+0xffffffd8u);
AT(0x8002fb8cu);W(4,R(4)<<16);
AT(0x8002fb90u);W(4,(int32_t)(R(4))>>16);
AT(0x8002fb94u);W(6,R(6)<<16);
AT(0x8002fb98u);W(6,(int32_t)(R(6))>>16);
AT(0x8002fb9cu);W(5,R(5)<<16);
AT(0x8002fba0u);W(5,(int32_t)(R(5))>>16);
AT(0x8002fba4u);L(2,(int16_t)readmem(h,(R(7)+0x00000000u),2));
AT(0x8002fba8u);L(8,readmem(h,(R(29)+0x00000038u),4));
AT(0x8002fbacu);L(9,readmem(h,(R(29)+0x0000003cu),1));
AT(0x8002fbb0u);L(10,readmem(h,(R(29)+0x00000040u),1));
AT(0x8002fbb4u);L(11,readmem(h,(R(29)+0x00000044u),1));
AT(0x8002fbb8u);W(2,R(2)-R(4));
AT(0x8002fbbcu);W(2,(int32_t)(R(2))>>(R(6)&31));
AT(0x8002fbc0u);writemem(h,(R(29)+0x00000020u),R(2),2);T();
AT(0x8002fbc4u);L(2,(int16_t)readmem(h,(R(7)+0x00000004u),2));
AT(0x8002fbc8u);W(3,R(29)+0x00000020u);
AT(0x8002fbccu);W(2,R(2)-R(5));
AT(0x8002fbd0u);W(2,(int32_t)(R(2))>>(R(6)&31));
AT(0x8002fbd4u);writemem(h,(R(29)+0x00000024u),R(2),2);T();
AT(0x8002fbd8u);gte_write(h,0,0,readmem(h,(R(3)+0x00000000u),4));T();
AT(0x8002fbdcu);gte_write(h,1,0,readmem(h,(R(3)+0x00000004u),4));T();
AT(0x8002fbe0u);W(0,R(0)<<0);
AT(0x8002fbe4u);W(0,R(0)<<0);
AT(0x8002fbe8u);gte_cmd(h,0x00486012u);T();
AT(0x8002fbecu);L(2,(int16_t)readmem(h,(R(8)+0x00000000u),2));
AT(0x8002fbf0u);W(0,R(0)<<0);
AT(0x8002fbf4u);W(2,R(2)-R(4));
AT(0x8002fbf8u);W(2,(int32_t)(R(2))>>(R(6)&31));
AT(0x8002fbfcu);writemem(h,(R(29)+0x00000020u),R(2),2);T();
AT(0x8002fc00u);L(2,(int16_t)readmem(h,(R(8)+0x00000004u),2));
AT(0x8002fc04u);W(0,R(0)<<0);
AT(0x8002fc08u);W(2,R(2)-R(5));
AT(0x8002fc0cu);W(2,(int32_t)(R(2))>>(R(6)&31));
AT(0x8002fc10u);writemem(h,(R(29)+0x00000024u),R(2),2);T();
AT(0x8002fc14u);writemem(h,(R(29)+0x00000000u),gte_read(h,25,0),4);T();
AT(0x8002fc18u);writemem(h,(R(29)+0x00000004u),gte_read(h,26,0),4);T();
AT(0x8002fc1cu);writemem(h,(R(29)+0x00000008u),gte_read(h,27,0),4);T();
AT(0x8002fc20u);gte_write(h,0,0,readmem(h,(R(3)+0x00000000u),4));T();
AT(0x8002fc24u);gte_write(h,1,0,readmem(h,(R(3)+0x00000004u),4));T();
AT(0x8002fc28u);W(0,R(0)<<0);
AT(0x8002fc2cu);W(0,R(0)<<0);
AT(0x8002fc30u);gte_cmd(h,0x00486012u);T();
AT(0x8002fc34u);W(2,R(29)+0x00000010u);
AT(0x8002fc38u);writemem(h,(R(2)+0x00000000u),gte_read(h,25,0),4);T();
AT(0x8002fc3cu);writemem(h,(R(2)+0x00000004u),gte_read(h,26,0),4);T();
AT(0x8002fc40u);writemem(h,(R(2)+0x00000008u),gte_read(h,27,0),4);T();
AT(0x8002fc44u);L(2,readmem(h,(R(29)+0x00000000u),4));
AT(0x8002fc48u);W(0,R(0)<<0);
AT(0x8002fc4cu);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fc58u:0x8002fc54u;W(0,0x8002fc54u);
AT(0x8002fc50u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fc7cu:{
AT(0x8002fc7cu);L(3,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002fc80u);W(0,R(0)<<0);
AT(0x8002fc84u);{uint32_t dest=((int32_t)(R(3))>=0)?0x8002fc90u:0x8002fc8cu;W(0,0x8002fc8cu);
AT(0x8002fc88u);W(2,R(3)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fca4u:{
AT(0x8002fca4u);L(2,readmem(h,(R(29)+0x00000018u),4));
AT(0x8002fca8u);W(0,R(0)<<0);
AT(0x8002fcacu);W(2,(int32_t)(R(2))<-89);
AT(0x8002fcb0u);{uint32_t dest=(R(2)!=R(0))?0x8002fd70u:0x8002fcb8u;W(0,0x8002fcb8u);
AT(0x8002fcb4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fd8cu:{
AT(0x8002fd8cu);L(2,(int16_t)readmem(h,(R(6)+0x00000000u),2));
AT(0x8002fd90u);W(0,R(0)<<0);
AT(0x8002fd94u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fe08u:0x8002fd9cu;W(0,0x8002fd9cu);
AT(0x8002fd98u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fdc4u:{
AT(0x8002fdc4u);{uint32_t dest=(R(2)!=R(0))?0x8002fe08u:0x8002fdccu;W(0,0x8002fdccu);
AT(0x8002fdc8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe08u:{
AT(0x8002fe08u);L(2,(int16_t)readmem(h,(R(5)+0x00000002u),2));
AT(0x8002fe0cu);W(0,R(0)<<0);
AT(0x8002fe10u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fe50u:0x8002fe18u;W(0,0x8002fe18u);
AT(0x8002fe14u);W(2,(int32_t)(R(2))<240);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe48u:{
AT(0x8002fe48u);{uint32_t dest=0x8002fe94u;W(0,0x8002fe50u);
AT(0x8002fe4cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe80u:{
AT(0x8002fe80u);L(2,(int16_t)readmem(h,(R(8)+0x00000002u),2));
AT(0x8002fe84u);W(0,R(0)<<0);
AT(0x8002fe88u);W(2,(int32_t)(R(2))<240);
AT(0x8002fe8cu);{uint32_t dest=(R(2)==R(0))?0x8002ffd4u:0x8002fe94u;W(0,0x8002fe94u);
AT(0x8002fe90u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030004u:{
AT(0x80030004u);W(1,0x80100000u);
AT(0x80030008u);W(1,R(1)+R(3));
AT(0x8003000cu);L(6,readmem(h,(R(1)+0x00001000u),1));
AT(0x80030010u);L(5,readmem(h,(R(4)+0x00000038u),1));
AT(0x80030014u);W(0,R(0)<<0);
AT(0x80030018u);W(2,(int32_t)(R(5))<(int32_t)(R(6)));
AT(0x8003001cu);{uint32_t dest=(R(2)==R(0))?0x80030028u:0x80030024u;W(0,0x80030024u);
AT(0x80030020u);W(2,R(0)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030044u:{
AT(0x80030044u);W(6,R(5)+0x00000020u);
AT(0x80030048u);W(2,R(0)+0x00000060u);
AT(0x8003004cu);writemem(h,(R(4)+0x0000003cu),R(2),1);T();
AT(0x80030050u);W(2,R(0)+0x000000f8u);
AT(0x80030054u);writemem(h,(R(4)+0x0000003du),R(2),1);T();
AT(0x80030058u);W(2,R(0)+0x00000090u);
AT(0x8003005cu);{uint32_t dest=0x8003020cu;W(0,0x80030064u);
AT(0x80030060u);writemem(h,(R(4)+0x0000003eu),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030080u:{
AT(0x80030080u);L(6,readmem(h,(R(4)+0x00000038u),1));
AT(0x80030084u);W(3,R(3)+0xfffffff9u);
AT(0x80030088u);W(2,R(3)<0x0000000au);
AT(0x8003008cu);{uint32_t dest=(R(2)==R(0))?0x8003020cu:0x80030094u;W(0,0x80030094u);
AT(0x80030090u);W(2,R(3)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800300c8u:{
AT(0x800300c8u);{uint32_t dest=0x800301acu;W(0,0x800300d0u);
AT(0x800300ccu);W(2,R(2)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030100u:{
AT(0x80030100u);{uint32_t dest=0x80030210u;W(0,0x80030108u);
AT(0x80030104u);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003012cu:{
AT(0x8003012cu);W(2,0x80100000u);
AT(0x80030130u);L(2,readmem(h,(R(2)+0x0000100au),1));
AT(0x80030134u);W(0,R(0)<<0);
AT(0x80030138u);{uint32_t dest=(R(2)!=R(0))?0x80030210u:0x80030140u;W(0,0x80030140u);
AT(0x8003013cu);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030164u:{
AT(0x80030164u);W(3,0x80100000u);
AT(0x80030168u);L(3,readmem(h,(R(3)+0x0000100du),1));
AT(0x8003016cu);W(2,R(0)+0x00000001u);
AT(0x80030170u);{uint32_t dest=(R(3)!=R(2))?0x80030210u:0x80030178u;W(0,0x80030178u);
AT(0x80030174u);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800301a8u:{
AT(0x800301a8u);W(2,R(2)<<16);
h->pc=0x800301acu;return 1;
}
case 0x800301f4u:{
AT(0x800301f4u);{uint32_t dest=0x8003020cu;W(0,0x800301fcu);
AT(0x800301f8u);W(6,R(0)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030210u:{
AT(0x80030210u);L(31,readmem(h,(R(29)+0x00000014u),4));
AT(0x80030214u);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x80030218u);W(29,R(29)+0x00000018u);
AT(0x8003021cu);{uint32_t dest=R(31);W(0,0x80030224u);
AT(0x80030220u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003029cu:{
AT(0x8003029cu);writemem(h,(R(29)+0x00000048u),R(15),4);T();
h->pc=0x800302a0u;return 1;
}
case 0x800302f0u:{
AT(0x800302f0u);W(15,0x80100000u);
AT(0x800302f4u);W(15,R(15)+0x000014c8u);
AT(0x800302f8u);L(12,readmem(h,(R(15)+0x00000000u),4));
AT(0x800302fcu);L(13,readmem(h,(R(15)+0x00000004u),4));
AT(0x80030300u);gte_write(h,0,1,R(12));T();
AT(0x80030304u);gte_write(h,1,1,R(13));T();
AT(0x80030308u);L(12,readmem(h,(R(15)+0x00000008u),4));
AT(0x8003030cu);L(13,readmem(h,(R(15)+0x0000000cu),4));
AT(0x80030310u);L(14,readmem(h,(R(15)+0x00000010u),4));
AT(0x80030314u);gte_write(h,2,1,R(12));T();
AT(0x80030318u);gte_write(h,3,1,R(13));T();
AT(0x8003031cu);gte_write(h,4,1,R(14));T();
AT(0x80030320u);W(2,R(4)<<16);
AT(0x80030324u);W(4,(int32_t)(R(2))>>16);
AT(0x80030328u);W(3,0x80150000u);
AT(0x8003032cu);W(3,R(3)+0x000075a0u);
AT(0x80030330u);W(2,R(4)<<1);
AT(0x80030334u);W(2,R(2)+R(4));
AT(0x80030338u);W(2,R(2)<<2);
AT(0x8003033cu);W(2,R(2)+R(4));
AT(0x80030340u);W(2,R(2)<<3);
AT(0x80030344u);W(18,R(2)+R(3));
AT(0x80030348u);L(15,readmem(h,(R(29)+0x00000050u),4));
AT(0x8003034cu);L(2,readmem(h,(R(18)+0x00000046u),2));
AT(0x80030350u);W(15,R(15)+0x00000002u);
AT(0x80030354u);W(2,R(2)&0x00001000u);
AT(0x80030358u);{uint32_t dest=(R(2)==R(0))?0x80030370u:0x80030360u;W(0,0x80030360u);
AT(0x8003035cu);writemem(h,(R(29)+0x00000050u),R(15),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030374u:{
AT(0x80030374u);W(0,R(0)<<0);
AT(0x80030378u);writemem(h,(R(28)+0x000016f4u),R(2),2);T();
AT(0x8003037cu);L(2,(int8_t)readmem(h,(R(18)+0x0000002fu),1));
AT(0x80030380u);W(0,R(0)<<0);
AT(0x80030384u);{uint32_t dest=(R(2)==R(0))?0x800303ccu:0x8003038cu;W(0,0x8003038cu);
AT(0x80030388u);W(3,R(2)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800303ccu:{
AT(0x800303ccu);L(2,readmem(h,(R(28)+0x000016f4u),2));
AT(0x800303d0u);W(4,R(18)+0x0000003cu);
AT(0x800303d4u);writemem(h,(R(18)+0x0000002eu),R(2),1);T();
h->pc=0x800303d8u;return 1;
}
case 0x80030478u:{
AT(0x80030478u);L(15,readmem(h,(R(29)+0x00000058u),4));
AT(0x8003047cu);W(0,R(0)<<0);
AT(0x80030480u);L(2,(int8_t)readmem(h,(R(15)+0x00000000u),1));
AT(0x80030484u);W(0,R(0)<<0);
AT(0x80030488u);{uint32_t dest=(R(2)!=R(0))?0x800305c4u:0x80030490u;W(0,0x80030490u);
AT(0x8003048cu);W(12,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800304fcu:{
AT(0x800304fcu);L(3,readmem(h,(R(3)+0x00000000u),4));
AT(0x80030500u);W(0,R(0)<<0);
AT(0x80030504u);{uint32_t dest=(R(3)!=R(0))?0x800304bcu:0x8003050cu;W(0,0x8003050cu);
AT(0x80030508u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030520u:{
AT(0x80030520u);{uint32_t dest=((int32_t)(R(17))<=0)?0x800305a4u:0x80030528u;W(0,0x80030528u);
AT(0x80030524u);W(8,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030594u:{
AT(0x80030594u);W(8,R(9)+R(0));
AT(0x80030598u);W(2,(int32_t)(R(9))<(int32_t)(R(17)));
AT(0x8003059cu);{uint32_t dest=(R(2)!=R(0))?0x8003052cu:0x800305a4u;W(0,0x800305a4u);
AT(0x800305a0u);W(6,R(8)<<3);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030624u:{
AT(0x80030624u);W(6,0x1f800000u);
AT(0x80030628u);W(6,R(6)+0x000000b4u);
AT(0x8003062cu);W(5,R(22)+R(0));
AT(0x80030630u);L(3,(int16_t)readmem(h,(R(18)+0x00000020u),2));
AT(0x80030634u);W(4,0x800a0000u);
AT(0x80030638u);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c6u),2));
AT(0x8003063cu);L(2,(int16_t)readmem(h,(R(18)+0x00000022u),2));
AT(0x80030640u);W(3,R(3)-R(4));
AT(0x80030644u);W(2,R(2)-R(4));
AT(0x80030648u);W(4,R(2)+R(0));
AT(0x8003064cu);writemem(h,(R(28)+0x00001550u),R(3),4);T();
AT(0x80030650u);writemem(h,(R(28)+0x00001554u),R(4),4);T();
h->pc=0x80030654u;return 1;
}
case 0x800307a0u:{
AT(0x800307a0u);W(2,R(29)+0x00000020u);
AT(0x800307a4u);L(12,readmem(h,(R(2)+0x00000000u),4));
AT(0x800307a8u);L(13,readmem(h,(R(2)+0x00000004u),4));
AT(0x800307acu);gte_write(h,0,1,R(12));T();
AT(0x800307b0u);gte_write(h,1,1,R(13));T();
AT(0x800307b4u);L(12,readmem(h,(R(2)+0x00000008u),4));
AT(0x800307b8u);L(13,readmem(h,(R(2)+0x0000000cu),4));
AT(0x800307bcu);L(14,readmem(h,(R(2)+0x00000010u),4));
AT(0x800307c0u);gte_write(h,2,1,R(12));T();
AT(0x800307c4u);gte_write(h,3,1,R(13));T();
AT(0x800307c8u);gte_write(h,4,1,R(14));T();
AT(0x800307ccu);W(4,R(17)<<3);
AT(0x800307d0u);W(17,R(0)+0x00000001u);
AT(0x800307d4u);W(5,R(22)+0x00000008u);
AT(0x800307d8u);W(4,R(4)+R(22));
AT(0x800307dcu);L(3,readmem(h,(R(18)+0x00000040u),4));
AT(0x800307e0u);L(2,readmem(h,(R(18)+0x00000040u),4));
AT(0x800307e4u);L(4,(int16_t)readmem(h,(R(4)+0x00000004u),2));
AT(0x800307e8u);W(3,R(3)>>12);
AT(0x800307ecu);W(3,R(3)&0x000000ffu);
AT(0x800307f0u);W(2,R(2)>>8);
AT(0x800307f4u);W(2,R(2)&0x0000000fu);
AT(0x800307f8u);W(1,0x1f800000u);
AT(0x800307fcu);writemem(h,(R(1)+0x00000130u),R(2),4);T();
AT(0x80030800u);W(2,R(2)<<4);
AT(0x80030804u);W(2,R(2)|0x0000000fu);
AT(0x80030808u);W(1,0x1f800000u);
AT(0x8003080cu);writemem(h,(R(1)+0x0000012cu),R(3),4);T();
AT(0x80030810u);W(3,R(3)&R(2));
AT(0x80030814u);W(1,0x1f800000u);
AT(0x80030818u);writemem(h,(R(1)+0x0000012cu),R(3),4);T();
AT(0x8003081cu);writemem(h,(R(28)+0x0000154cu),R(4),4);T();
h->pc=0x80030820u;return 1;
}
case 0x8003084cu:{
AT(0x8003084cu);W(2,0x800a0000u);
AT(0x80030850u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x80030854u);W(3,0x800a0000u);
AT(0x80030858u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8003085cu);W(0,R(0)<<0);
AT(0x80030860u);W(2,R(2)<R(3));
AT(0x80030864u);{uint32_t dest=(R(2)==R(0))?0x80032018u:0x8003086cu;W(0,0x8003086cu);
AT(0x80030868u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800308a4u:{
AT(0x800308a4u);L(2,readmem(h,(R(28)+0x00001554u),4));
AT(0x800308a8u);W(0,R(0)<<0);
AT(0x800308acu);{uint32_t dest=((int32_t)(R(2))>0)?0x800308dcu:0x800308b4u;W(0,0x800308b4u);
AT(0x800308b0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800308f0u:{
AT(0x800308f0u);W(21,0x1f800000u);
AT(0x800308f4u);W(21,R(21)+0x000000f4u);
AT(0x800308f8u);W(23,R(29)+0x00000040u);
AT(0x800308fcu);W(16,0x1f800000u);
AT(0x80030900u);W(16,R(16)+0x000000d4u);
AT(0x80030904u);W(20,0x1f800000u);
AT(0x80030908u);W(20,R(20)+0x000000b4u);
AT(0x8003090cu);W(19,R(18)+R(0));
AT(0x80030910u);W(2,0x80090000u);
AT(0x80030914u);W(2,R(2)+0xffffa3f0u);
AT(0x80030918u);W(30,R(2)+0x00000004u);
AT(0x8003091cu);W(17,R(30)+R(0));
AT(0x80030920u);W(18,R(2)+R(0));
h->pc=0x80030924u;return 1;
}
case 0x800309a0u:{
AT(0x800309a0u);L(2,readmem(h,(R(18)+0x00000000u),4));
AT(0x800309a4u);W(0,R(0)<<0);
AT(0x800309a8u);W(2,R(2)<<3);
AT(0x800309acu);W(2,R(2)+R(20));
AT(0x800309b0u);L(3,merge_load(h,(R(2)+0x00000003u),R(3),3,1));
AT(0x800309b4u);L(3,merge_load(h,(R(2)+0x00000000u),R(3),3,0));
AT(0x800309b8u);L(4,merge_load(h,(R(2)+0x00000007u),R(4),4,1));
AT(0x800309bcu);L(4,merge_load(h,(R(2)+0x00000004u),R(4),4,0));
AT(0x800309c0u);merge_store(h,(R(16)+0x00000003u),R(3),1);T();
AT(0x800309c4u);merge_store(h,(R(16)+0x00000000u),R(3),0);T();
AT(0x800309c8u);merge_store(h,(R(16)+0x00000007u),R(4),1);T();
AT(0x800309ccu);merge_store(h,(R(16)+0x00000004u),R(4),0);T();
AT(0x800309d0u);L(2,readmem(h,(R(17)+0x00000000u),4));
AT(0x800309d4u);W(3,0x1f800000u);
AT(0x800309d8u);L(3,readmem(h,(R(3)+0x00000130u),4));
AT(0x800309dcu);W(2,R(2)<<3);
AT(0x800309e0u);W(2,R(2)+R(20));
AT(0x800309e4u);L(4,merge_load(h,(R(2)+0x00000003u),R(4),4,1));
AT(0x800309e8u);L(4,merge_load(h,(R(2)+0x00000000u),R(4),4,0));
AT(0x800309ecu);L(5,merge_load(h,(R(2)+0x00000007u),R(5),5,1));
AT(0x800309f0u);L(5,merge_load(h,(R(2)+0x00000004u),R(5),5,0));
AT(0x800309f4u);merge_store(h,(R(16)+0x0000000bu),R(4),1);T();
AT(0x800309f8u);merge_store(h,(R(16)+0x00000008u),R(4),0);T();
AT(0x800309fcu);merge_store(h,(R(16)+0x0000000fu),R(5),1);T();
AT(0x80030a00u);merge_store(h,(R(16)+0x0000000cu),R(5),0);T();
AT(0x80030a04u);W(3,R(3)&0x00000001u);
AT(0x80030a08u);{uint32_t dest=(R(3)==R(0))?0x80030a2cu:0x80030a10u;W(0,0x80030a10u);
AT(0x80030a0cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030aacu:{
AT(0x80030aacu);L(2,readmem(h,(R(18)+0x00000000u),4));
AT(0x80030ab0u);W(0,R(0)<<0);
AT(0x80030ab4u);W(2,R(2)<<3);
AT(0x80030ab8u);W(2,R(2)+R(20));
AT(0x80030abcu);L(3,merge_load(h,(R(2)+0x00000003u),R(3),3,1));
AT(0x80030ac0u);L(3,merge_load(h,(R(2)+0x00000000u),R(3),3,0));
AT(0x80030ac4u);L(4,merge_load(h,(R(2)+0x00000007u),R(4),4,1));
AT(0x80030ac8u);L(4,merge_load(h,(R(2)+0x00000004u),R(4),4,0));
AT(0x80030accu);merge_store(h,(R(16)+0x00000003u),R(3),1);T();
AT(0x80030ad0u);merge_store(h,(R(16)+0x00000000u),R(3),0);T();
AT(0x80030ad4u);merge_store(h,(R(16)+0x00000007u),R(4),1);T();
AT(0x80030ad8u);merge_store(h,(R(16)+0x00000004u),R(4),0);T();
AT(0x80030adcu);L(2,merge_load(h,(R(16)+0x00000003u),R(2),2,1));
AT(0x80030ae0u);L(2,merge_load(h,(R(16)+0x00000000u),R(2),2,0));
AT(0x80030ae4u);L(3,merge_load(h,(R(16)+0x00000007u),R(3),3,1));
AT(0x80030ae8u);L(3,merge_load(h,(R(16)+0x00000004u),R(3),3,0));
AT(0x80030aecu);merge_store(h,(R(16)+0x00000013u),R(2),1);T();
AT(0x80030af0u);merge_store(h,(R(16)+0x00000010u),R(2),0);T();
AT(0x80030af4u);merge_store(h,(R(16)+0x00000017u),R(3),1);T();
AT(0x80030af8u);merge_store(h,(R(16)+0x00000014u),R(3),0);T();
AT(0x80030afcu);L(2,readmem(h,(R(17)+0x00000000u),4));
AT(0x80030b00u);W(4,R(16)+R(0));
AT(0x80030b04u);W(2,R(2)<<3);
AT(0x80030b08u);W(2,R(2)+R(20));
AT(0x80030b0cu);L(3,merge_load(h,(R(2)+0x00000003u),R(3),3,1));
AT(0x80030b10u);L(3,merge_load(h,(R(2)+0x00000000u),R(3),3,0));
AT(0x80030b14u);L(5,merge_load(h,(R(2)+0x00000007u),R(5),5,1));
AT(0x80030b18u);L(5,merge_load(h,(R(2)+0x00000004u),R(5),5,0));
AT(0x80030b1cu);merge_store(h,(R(16)+0x0000000bu),R(3),1);T();
AT(0x80030b20u);merge_store(h,(R(16)+0x00000008u),R(3),0);T();
AT(0x80030b24u);merge_store(h,(R(16)+0x0000000fu),R(5),1);T();
AT(0x80030b28u);merge_store(h,(R(16)+0x0000000cu),R(5),0);T();
AT(0x80030b2cu);L(2,merge_load(h,(R(16)+0x0000000bu),R(2),2,1));
AT(0x80030b30u);L(2,merge_load(h,(R(16)+0x00000008u),R(2),2,0));
AT(0x80030b34u);L(3,merge_load(h,(R(16)+0x0000000fu),R(3),3,1));
AT(0x80030b38u);L(3,merge_load(h,(R(16)+0x0000000cu),R(3),3,0));
AT(0x80030b3cu);merge_store(h,(R(16)+0x0000001bu),R(2),1);T();
AT(0x80030b40u);merge_store(h,(R(16)+0x00000018u),R(2),0);T();
AT(0x80030b44u);merge_store(h,(R(16)+0x0000001fu),R(3),1);T();
AT(0x80030b48u);merge_store(h,(R(16)+0x0000001cu),R(3),0);T();
AT(0x80030b4cu);L(2,(int16_t)readmem(h,(R(19)+0x00000006u),2));
AT(0x80030b50u);W(3,0x800a0000u);
AT(0x80030b54u);L(3,(int16_t)readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x80030b58u);W(5,R(0)+R(0));
AT(0x80030b5cu);W(2,R(2)-R(3));
AT(0x80030b60u);writemem(h,(R(28)+0x00001558u),R(2),4);T();
AT(0x80030b64u);writemem(h,(R(16)+0x00000012u),R(2),2);T();
AT(0x80030b68u);{uint32_t dest=0x8003213cu;W(31,0x80030b70u);
AT(0x80030b6cu);writemem(h,(R(16)+0x0000001au),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030bccu:{
AT(0x80030bccu);W(2,0x80100000u);
AT(0x80030bd0u);W(2,R(2)+0x00001038u);
AT(0x80030bd4u);W(2,R(2)-R(3));
AT(0x80030bd8u);L(3,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x80030bdcu);W(4,0x80100000u);
AT(0x80030be0u);W(4,R(4)+0x00001d90u);
AT(0x80030be4u);W(2,R(3)<<2);
AT(0x80030be8u);W(2,R(2)+R(3));
AT(0x80030becu);W(2,R(2)<<2);
AT(0x80030bf0u);{uint32_t dest=0x80030c10u;W(0,0x80030bf8u);
AT(0x80030bf4u);W(2,R(2)+R(4));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030ca0u:{
AT(0x80030ca0u);W(3,0x80100000u);
AT(0x80030ca4u);W(3,R(3)+0x00001d90u);
AT(0x80030ca8u);W(2,R(4)<<2);
AT(0x80030cacu);W(2,R(2)+R(4));
AT(0x80030cb0u);W(2,R(2)<<2);
AT(0x80030cb4u);W(2,R(2)+R(3));
h->pc=0x80030cb8u;return 1;
}
case 0x80030d84u:{
AT(0x80030d84u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x80030d88u;return 1;
}
case 0x80030da0u:{
AT(0x80030da0u);W(3,h->lo);
AT(0x80030da4u);W(4,0x1f800000u);
AT(0x80030da8u);L(4,readmem(h,(R(4)+0x00000014u),4));
AT(0x80030dacu);W(2,0x1f800000u);
AT(0x80030db0u);L(2,readmem(h,(R(2)+0x0000002cu),4));
AT(0x80030db4u);W(0,R(0)<<0);
AT(0x80030db8u);W(2,R(4)-R(2));
AT(0x80030dbcu);W(1,0x1f800000u);
AT(0x80030dc0u);writemem(h,(R(1)+0x00000044u),R(2),4);T();
AT(0x80030dc4u);W(1,0x1f800000u);
AT(0x80030dc8u);writemem(h,(R(1)+0x00000040u),R(3),4);T();
AT(0x80030dccu);{uint32_t dest=((int32_t)(R(2))<=0)?0x80030de0u:0x80030dd4u;W(0,0x80030dd4u);
AT(0x80030dd0u);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030dfcu:{
AT(0x80030dfcu);W(1,R(0)+0xffffffffu);
AT(0x80030e00u);{uint32_t dest=(R(5)!=R(1))?0x80030e14u:0x80030e08u;W(0,0x80030e08u);
AT(0x80030e04u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030e68u:{
AT(0x80030e68u);W(3,0x1f800000u);
AT(0x80030e6cu);L(3,readmem(h,(R(3)+0x00000138u),4));
AT(0x80030e70u);W(0,R(0)<<0);
AT(0x80030e74u);W(2,R(2)+R(3));
AT(0x80030e78u);W(1,0x1f800000u);
AT(0x80030e7cu);writemem(h,(R(1)+0x00000048u),R(2),4);T();
h->pc=0x80030e80u;return 1;
}
case 0x80030eb0u:{
AT(0x80030eb0u);{uint32_t dest=(R(3)!=R(1))?0x80030ebcu:0x80030eb8u;W(0,0x80030eb8u);
AT(0x80030eb4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030efcu:{
AT(0x80030efcu);W(2,0x1f800000u);
AT(0x80030f00u);L(2,readmem(h,(R(2)+0x0000004cu),4));
AT(0x80030f04u);W(0,R(0)<<0);
AT(0x80030f08u);md(h,R(2),R(5),1,1);
AT(0x80030f0cu);{uint32_t dest=(R(5)!=R(0))?0x80030f18u:0x80030f14u;W(0,0x80030f14u);
AT(0x80030f10u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030f2cu:{
AT(0x80030f2cu);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80030f30u;return 1;
}
case 0x80031024u:{
AT(0x80031024u);W(3,0x1f800000u);
AT(0x80031028u);L(3,readmem(h,(R(3)+0x00000134u),4));
AT(0x8003102cu);W(0,R(0)<<0);
AT(0x80031030u);W(2,R(2)+R(3));
AT(0x80031034u);W(1,0x1f800000u);
AT(0x80031038u);writemem(h,(R(1)+0x00000070u),R(2),4);T();
h->pc=0x8003103cu;return 1;
}
case 0x8003106cu:{
AT(0x8003106cu);{uint32_t dest=(R(3)!=R(1))?0x80031078u:0x80031074u;W(0,0x80031074u);
AT(0x80031070u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800310b0u:{
AT(0x800310b0u);W(2,0x1f800000u);
AT(0x800310b4u);L(2,readmem(h,(R(2)+0x00000074u),4));
AT(0x800310b8u);W(0,R(0)<<0);
AT(0x800310bcu);md(h,R(2),R(4),1,1);
AT(0x800310c0u);{uint32_t dest=(R(4)!=R(0))?0x800310ccu:0x800310c8u;W(0,0x800310c8u);
AT(0x800310c4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800310e0u:{
AT(0x800310e0u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x800310e4u;return 1;
}
case 0x8003116cu:{
AT(0x8003116cu);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x80031170u;return 1;
}
case 0x80031188u:{
AT(0x80031188u);W(3,h->lo);
AT(0x8003118cu);W(4,0x1f800000u);
AT(0x80031190u);L(4,readmem(h,(R(4)+0x0000003cu),4));
AT(0x80031194u);W(2,0x1f800000u);
AT(0x80031198u);L(2,readmem(h,(R(2)+0x0000002cu),4));
AT(0x8003119cu);W(0,R(0)<<0);
AT(0x800311a0u);W(2,R(4)-R(2));
AT(0x800311a4u);W(1,0x1f800000u);
AT(0x800311a8u);writemem(h,(R(1)+0x0000007cu),R(2),4);T();
AT(0x800311acu);W(1,0x1f800000u);
AT(0x800311b0u);writemem(h,(R(1)+0x00000078u),R(3),4);T();
AT(0x800311b4u);{uint32_t dest=((int32_t)(R(2))<=0)?0x800311c8u:0x800311bcu;W(0,0x800311bcu);
AT(0x800311b8u);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800311e4u:{
AT(0x800311e4u);W(1,R(0)+0xffffffffu);
AT(0x800311e8u);{uint32_t dest=(R(5)!=R(1))?0x800311fcu:0x800311f0u;W(0,0x800311f0u);
AT(0x800311ecu);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031244u:{
AT(0x80031244u);W(2,0x1f800000u);
AT(0x80031248u);L(2,readmem(h,(R(2)+0x00000134u),4));
AT(0x8003124cu);W(1,0x1f800000u);
AT(0x80031250u);writemem(h,(R(1)+0x00000120u),R(0),4);T();
AT(0x80031254u);{uint32_t dest=(R(2)==R(0))?0x80031480u:0x8003125cu;W(0,0x8003125cu);
AT(0x80031258u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800313a0u:{
AT(0x800313a0u);W(3,R(0)-R(3));
h->pc=0x800313a4u;return 1;
}
case 0x800313f8u:{
AT(0x800313f8u);L(3,(int16_t)readmem(h,(R(17)+0x00000000u),2));
AT(0x800313fcu);W(0,R(0)<<0);
AT(0x80031400u);{uint32_t dest=((int32_t)(R(3))<=0)?0x80031428u:0x80031408u;W(0,0x80031408u);
AT(0x80031404u);W(3,R(3)+0x000002d0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031428u:{
AT(0x80031428u);W(1,0x1f800000u);
AT(0x8003142cu);L(2,merge_load(h,(R(1)+0x0000011bu),R(2),2,1));
AT(0x80031430u);W(1,0x1f800000u);
AT(0x80031434u);L(2,merge_load(h,(R(1)+0x00000118u),R(2),2,0));
AT(0x80031438u);W(1,0x800a0000u);
AT(0x8003143cu);merge_store(h,(R(1)+0xffffe973u),R(2),1);T();
AT(0x80031440u);merge_store(h,(R(28)+0x0000191cu),R(2),0);T();
AT(0x80031444u);W(4,R(17)+0xfffffffcu);
AT(0x80031448u);W(6,0x1f800000u);
AT(0x8003144cu);W(6,R(6)+0x00000114u);
AT(0x80031450u);{uint32_t dest=0x80032610u;W(31,0x80031458u);
AT(0x80031454u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800314bcu:{
AT(0x800314bcu);W(17,R(0)+R(0));
AT(0x800314c0u);W(21,0x1f800000u);
AT(0x800314c4u);W(21,R(21)+0x00000000u);
AT(0x800314c8u);W(30,0x800a0000u);
AT(0x800314ccu);W(30,R(30)+0xffffe5b8u);
AT(0x800314d0u);W(23,0x80100000u);
AT(0x800314d4u);W(23,R(23)+0x00001d90u);
AT(0x800314d8u);W(16,0x1f800000u);
AT(0x800314dcu);W(16,R(16)+0x000000d4u);
AT(0x800314e0u);W(2,0x80090000u);
AT(0x800314e4u);W(2,R(2)+0xffffa3f0u);
AT(0x800314e8u);W(19,R(2)+R(0));
AT(0x800314ecu);W(20,R(2)+0x00000004u);
h->pc=0x800314f0u;return 1;
}
case 0x80031568u:{
AT(0x80031568u);W(2,0x1f800000u);
AT(0x8003156cu);L(2,readmem(h,(R(2)+0x00000138u),4));
AT(0x80031570u);{uint32_t dest=0x80031580u;W(0,0x80031578u);
AT(0x80031574u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800315d8u:{
AT(0x800315d8u);W(2,0x1f800000u);
AT(0x800315dcu);L(2,readmem(h,(R(2)+0x00000040u),4));
AT(0x800315e0u);W(4,0x1f800000u);
AT(0x800315e4u);L(4,readmem(h,(R(4)+0x00000108u),4));
AT(0x800315e8u);W(0,R(0)<<0);
AT(0x800315ecu);md(h,R(2),R(4),1,1);
AT(0x800315f0u);{uint32_t dest=(R(4)!=R(0))?0x800315fcu:0x800315f8u;W(0,0x800315f8u);
AT(0x800315f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031610u:{
AT(0x80031610u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80031614u;return 1;
}
case 0x8003167cu:{
AT(0x8003167cu);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x80031680u;return 1;
}
case 0x80031698u:{
AT(0x80031698u);W(2,h->lo);
AT(0x8003169cu);W(3,0x1f800000u);
AT(0x800316a0u);L(3,readmem(h,(R(3)+0x0000012cu),4));
AT(0x800316a4u);W(1,0x1f800000u);
AT(0x800316a8u);writemem(h,(R(1)+0x00000044u),R(2),4);T();
AT(0x800316acu);L(2,readmem(h,(R(19)+0x00000000u),4));
AT(0x800316b0u);W(3,R(3)&0x00000001u);
AT(0x800316b4u);W(2,R(2)<<3);
AT(0x800316b8u);W(2,R(2)+R(21));
AT(0x800316bcu);L(4,readmem(h,(R(2)+0x00000000u),4));
AT(0x800316c0u);L(5,readmem(h,(R(2)+0x00000004u),4));
AT(0x800316c4u);W(1,0x1f800000u);
AT(0x800316c8u);writemem(h,(R(1)+0x00000030u),R(4),4);T();
AT(0x800316ccu);W(1,0x1f800000u);
AT(0x800316d0u);writemem(h,(R(1)+0x00000034u),R(5),4);T();
AT(0x800316d4u);{uint32_t dest=(R(3)==R(0))?0x80031b04u:0x800316dcu;W(0,0x800316dcu);
AT(0x800316d8u);W(2,R(18)+R(17));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031778u:{
AT(0x80031778u);W(2,R(18)+R(2));
AT(0x8003177cu);L(3,(int16_t)readmem(h,(R(2)+0x00000002u),2));
AT(0x80031780u);W(4,0x800a0000u);
AT(0x80031784u);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c6u),2));
AT(0x80031788u);L(2,readmem(h,(R(28)+0x00001550u),4));
AT(0x8003178cu);{uint32_t dest=0x8003179cu;W(0,0x80031794u);
AT(0x80031790u);W(3,R(3)-R(4));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031804u:{
AT(0x80031804u);W(2,0x1f800000u);
AT(0x80031808u);L(2,readmem(h,(R(2)+0x00000108u),4));
AT(0x8003180cu);W(3,0x1f800000u);
AT(0x80031810u);L(3,readmem(h,(R(3)+0x00000030u),4));
AT(0x80031814u);W(4,0x1f800000u);
AT(0x80031818u);L(4,readmem(h,(R(4)+0x00000034u),4));
AT(0x8003181cu);W(1,0x1f800000u);
AT(0x80031820u);writemem(h,(R(1)+0x00000028u),R(3),4);T();
AT(0x80031824u);W(1,0x1f800000u);
AT(0x80031828u);writemem(h,(R(1)+0x0000002cu),R(4),4);T();
AT(0x8003182cu);W(1,0x1f800000u);
AT(0x80031830u);writemem(h,(R(1)+0x00000120u),R(0),4);T();
AT(0x80031834u);{uint32_t dest=(R(2)==R(0))?0x80031934u:0x8003183cu;W(0,0x8003183cu);
AT(0x80031838u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800318ecu:{
AT(0x800318ecu);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x800318f0u);{uint32_t dest=(R(3)==R(0))?0x8003190cu:0x800318f8u;W(0,0x800318f8u);
AT(0x800318f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003197cu:{
AT(0x8003197cu);W(2,0x800a0000u);
AT(0x80031980u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x80031984u);W(3,0x800a0000u);
AT(0x80031988u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8003198cu);W(0,R(0)<<0);
AT(0x80031990u);W(2,R(2)<R(3));
AT(0x80031994u);{uint32_t dest=(R(2)==R(0))?0x80032018u:0x8003199cu;W(0,0x8003199cu);
AT(0x80031998u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800319d4u:{
AT(0x800319d4u);W(2,0x1f800000u);
AT(0x800319d8u);L(2,readmem(h,(R(2)+0x00000108u),4));
AT(0x800319dcu);W(3,0x1f800000u);
AT(0x800319e0u);L(3,readmem(h,(R(3)+0x00000030u),4));
AT(0x800319e4u);W(4,0x1f800000u);
AT(0x800319e8u);L(4,readmem(h,(R(4)+0x00000034u),4));
AT(0x800319ecu);W(1,0x1f800000u);
AT(0x800319f0u);writemem(h,(R(1)+0x00000028u),R(3),4);T();
AT(0x800319f4u);W(1,0x1f800000u);
AT(0x800319f8u);writemem(h,(R(1)+0x0000002cu),R(4),4);T();
AT(0x800319fcu);W(1,0x1f800000u);
AT(0x80031a00u);writemem(h,(R(1)+0x00000120u),R(0),4);T();
AT(0x80031a04u);{uint32_t dest=(R(2)==R(0))?0x80031b04u:0x80031a0cu;W(0,0x80031a0cu);
AT(0x80031a08u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031abcu:{
AT(0x80031abcu);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80031ac0u);{uint32_t dest=(R(3)==R(0))?0x80031adcu:0x80031ac8u;W(0,0x80031ac8u);
AT(0x80031ac4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031b1cu:{
AT(0x80031b1cu);L(3,(int8_t)readmem(h,(R(2)+0x0000002au),1));
AT(0x80031b20u);W(0,R(0)<<0);
AT(0x80031b24u);{uint32_t dest=((int32_t)(R(3))>=0)?0x80031b48u:0x80031b2cu;W(0,0x80031b2cu);
AT(0x80031b28u);W(2,R(3)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031c20u:{
AT(0x80031c20u);W(2,0x1f800000u);
AT(0x80031c24u);L(2,readmem(h,(R(2)+0x00000108u),4));
AT(0x80031c28u);W(3,0x1f800000u);
AT(0x80031c2cu);L(3,readmem(h,(R(3)+0x00000030u),4));
AT(0x80031c30u);W(4,0x1f800000u);
AT(0x80031c34u);L(4,readmem(h,(R(4)+0x00000034u),4));
AT(0x80031c38u);W(1,0x1f800000u);
AT(0x80031c3cu);writemem(h,(R(1)+0x00000028u),R(3),4);T();
AT(0x80031c40u);W(1,0x1f800000u);
AT(0x80031c44u);writemem(h,(R(1)+0x0000002cu),R(4),4);T();
AT(0x80031c48u);W(1,0x1f800000u);
AT(0x80031c4cu);writemem(h,(R(1)+0x00000120u),R(0),4);T();
AT(0x80031c50u);{uint32_t dest=(R(2)==R(0))?0x80031d50u:0x80031c58u;W(0,0x80031c58u);
AT(0x80031c54u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031d08u:{
AT(0x80031d08u);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80031d0cu);{uint32_t dest=(R(3)==R(0))?0x80031d28u:0x80031d14u;W(0,0x80031d14u);
AT(0x80031d10u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031d98u:{
AT(0x80031d98u);W(2,0x800a0000u);
AT(0x80031d9cu);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x80031da0u);W(3,0x800a0000u);
AT(0x80031da4u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x80031da8u);W(0,R(0)<<0);
AT(0x80031dacu);W(2,R(2)<R(3));
AT(0x80031db0u);{uint32_t dest=(R(2)==R(0))?0x80032018u:0x80031db8u;W(0,0x80031db8u);
AT(0x80031db4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031e18u:{
AT(0x80031e18u);W(2,0x1f800000u);
AT(0x80031e1cu);L(2,readmem(h,(R(2)+0x00000108u),4));
AT(0x80031e20u);W(3,0x1f800000u);
AT(0x80031e24u);L(3,readmem(h,(R(3)+0x00000030u),4));
AT(0x80031e28u);W(4,0x1f800000u);
AT(0x80031e2cu);L(4,readmem(h,(R(4)+0x00000034u),4));
AT(0x80031e30u);W(1,0x1f800000u);
AT(0x80031e34u);writemem(h,(R(1)+0x00000028u),R(3),4);T();
AT(0x80031e38u);W(1,0x1f800000u);
AT(0x80031e3cu);writemem(h,(R(1)+0x0000002cu),R(4),4);T();
AT(0x80031e40u);W(1,0x1f800000u);
AT(0x80031e44u);writemem(h,(R(1)+0x00000120u),R(0),4);T();
AT(0x80031e48u);{uint32_t dest=(R(2)==R(0))?0x80031f48u:0x80031e50u;W(0,0x80031e50u);
AT(0x80031e4cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031f00u:{
AT(0x80031f00u);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80031f04u);{uint32_t dest=(R(3)==R(0))?0x80031f20u:0x80031f0cu;W(0,0x80031f0cu);
AT(0x80031f08u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031f84u:{
AT(0x80031f84u);W(5,R(0)+0x00000001u);
AT(0x80031f88u);W(6,R(0)+0x00000001u);
AT(0x80031f8cu);W(16,0x800a0000u);
AT(0x80031f90u);L(16,readmem(h,(R(16)+0xffffe888u),4));
AT(0x80031f94u);W(7,R(0)+R(0));
AT(0x80031f98u);writemem(h,(R(29)+0x00000010u),R(0),4);T();
AT(0x80031f9cu);W(2,R(16)+0x0000000cu);
AT(0x80031fa0u);W(1,0x800a0000u);
AT(0x80031fa4u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x80031fa8u);{uint32_t dest=0x80070bdcu;W(31,0x80031fb0u);
AT(0x80031facu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032610u:{
AT(0x80032610u);W(29,R(29)+0xffffffa8u);
AT(0x80032614u);writemem(h,(R(29)+0x00000048u),R(18),4);T();
AT(0x80032618u);W(18,R(4)+R(0));
AT(0x8003261cu);writemem(h,(R(29)+0x0000004cu),R(19),4);T();
AT(0x80032620u);W(19,R(5)+R(0));
AT(0x80032624u);W(2,(int32_t)(R(19))<2);
AT(0x80032628u);writemem(h,(R(29)+0x00000050u),R(31),4);T();
AT(0x8003262cu);writemem(h,(R(29)+0x00000044u),R(17),4);T();
AT(0x80032630u);{uint32_t dest=(R(2)==R(0))?0x80032aa0u:0x80032638u;W(0,0x80032638u);
AT(0x80032634u);writemem(h,(R(29)+0x00000040u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032674u:{
AT(0x80032674u);L(2,(int16_t)readmem(h,(R(18)+0x0000001cu),2));
AT(0x80032678u);W(0,R(0)<<0);
AT(0x8003267cu);W(2,(int32_t)(R(2))<160);
AT(0x80032680u);{uint32_t dest=(R(2)==R(0))?0x8003268cu:0x80032688u;W(0,0x80032688u);
AT(0x80032684u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800326b4u:{
AT(0x800326b4u);{uint32_t dest=(R(3)==R(0))?0x80032aa0u:0x800326bcu;W(0,0x800326bcu);
AT(0x800326b8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003291cu:{
AT(0x8003291cu);L(2,merge_load(h,(R(29)+0x00000023u),R(2),2,1));
AT(0x80032920u);L(2,merge_load(h,(R(29)+0x00000020u),R(2),2,0));
AT(0x80032924u);L(3,merge_load(h,(R(29)+0x00000027u),R(3),3,1));
AT(0x80032928u);L(3,merge_load(h,(R(29)+0x00000024u),R(3),3,0));
AT(0x8003292cu);merge_store(h,(R(29)+0x00000013u),R(2),1);T();
AT(0x80032930u);merge_store(h,(R(29)+0x00000010u),R(2),0);T();
AT(0x80032934u);merge_store(h,(R(29)+0x00000017u),R(3),1);T();
AT(0x80032938u);merge_store(h,(R(29)+0x00000014u),R(3),0);T();
AT(0x8003293cu);L(2,merge_load(h,(R(29)+0x0000002bu),R(2),2,1));
AT(0x80032940u);L(2,merge_load(h,(R(29)+0x00000028u),R(2),2,0));
AT(0x80032944u);L(3,merge_load(h,(R(29)+0x0000002fu),R(3),3,1));
AT(0x80032948u);L(3,merge_load(h,(R(29)+0x0000002cu),R(3),3,0));
AT(0x8003294cu);merge_store(h,(R(29)+0x0000001bu),R(2),1);T();
AT(0x80032950u);merge_store(h,(R(29)+0x00000018u),R(2),0);T();
AT(0x80032954u);merge_store(h,(R(29)+0x0000001fu),R(3),1);T();
AT(0x80032958u);merge_store(h,(R(29)+0x0000001cu),R(3),0);T();
AT(0x8003295cu);L(2,(int16_t)readmem(h,(R(18)+0x00000010u),2));
AT(0x80032960u);L(3,(int16_t)readmem(h,(R(18)+0x00000018u),2));
AT(0x80032964u);W(0,R(0)<<0);
AT(0x80032968u);W(2,R(2)+R(3));
AT(0x8003296cu);W(2,(int32_t)(R(2))>>1);
AT(0x80032970u);writemem(h,(R(29)+0x00000020u),R(2),2);T();
AT(0x80032974u);L(2,(int16_t)readmem(h,(R(18)+0x00000012u),2));
AT(0x80032978u);L(3,(int16_t)readmem(h,(R(18)+0x0000001au),2));
AT(0x8003297cu);W(4,R(16)+R(0));
AT(0x80032980u);W(2,R(2)+R(3));
AT(0x80032984u);W(2,(int32_t)(R(2))>>1);
AT(0x80032988u);writemem(h,(R(29)+0x00000022u),R(2),2);T();
AT(0x8003298cu);L(2,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x80032990u);L(3,(int16_t)readmem(h,(R(18)+0x0000001cu),2));
AT(0x80032994u);W(5,R(19)+R(0));
AT(0x80032998u);W(2,R(2)+R(3));
AT(0x8003299cu);W(2,(int32_t)(R(2))>>1);
AT(0x800329a0u);writemem(h,(R(29)+0x00000024u),R(2),2);T();
AT(0x800329a4u);L(2,merge_load(h,(R(18)+0x0000001bu),R(2),2,1));
AT(0x800329a8u);L(2,merge_load(h,(R(18)+0x00000018u),R(2),2,0));
AT(0x800329acu);L(3,merge_load(h,(R(18)+0x0000001fu),R(3),3,1));
AT(0x800329b0u);L(3,merge_load(h,(R(18)+0x0000001cu),R(3),3,0));
AT(0x800329b4u);merge_store(h,(R(29)+0x0000002bu),R(2),1);T();
AT(0x800329b8u);merge_store(h,(R(29)+0x00000028u),R(2),0);T();
AT(0x800329bcu);merge_store(h,(R(29)+0x0000002fu),R(3),1);T();
AT(0x800329c0u);merge_store(h,(R(29)+0x0000002cu),R(3),0);T();
AT(0x800329c4u);L(2,readmem(h,(R(29)+0x00000031u),1));
AT(0x800329c8u);L(3,readmem(h,(R(29)+0x00000033u),1));
AT(0x800329ccu);W(6,R(17)+R(0));
AT(0x800329d0u);W(2,R(2)+R(3));
AT(0x800329d4u);{uint32_t dest=0x80032610u;W(31,0x800329dcu);
AT(0x800329d8u);writemem(h,(R(29)+0x00000031u),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032b6cu:{
AT(0x80032b6cu);gte_write(h,0,0,readmem(h,(R(18)+0x00000000u),4));T();
AT(0x80032b70u);gte_write(h,1,0,readmem(h,(R(18)+0x00000004u),4));T();
AT(0x80032b74u);gte_write(h,2,0,readmem(h,(R(18)+0x00000008u),4));T();
AT(0x80032b78u);gte_write(h,3,0,readmem(h,(R(18)+0x0000000cu),4));T();
AT(0x80032b7cu);gte_write(h,4,0,readmem(h,(R(18)+0x00000010u),4));T();
AT(0x80032b80u);gte_write(h,5,0,readmem(h,(R(18)+0x00000014u),4));T();
AT(0x80032b84u);W(0,R(0)<<0);
AT(0x80032b88u);W(0,R(0)<<0);
AT(0x80032b8cu);gte_cmd(h,0x00280030u);T();
AT(0x80032b90u);W(7,0x800a0000u);
AT(0x80032b94u);L(7,readmem(h,(R(7)+0xffffe888u),4));
AT(0x80032b98u);W(5,R(29)+0x00000038u);
AT(0x80032b9cu);W(2,R(7)+0x00000034u);
AT(0x80032ba0u);W(1,0x800a0000u);
AT(0x80032ba4u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x80032ba8u);W(2,R(0)+0x0000000cu);
AT(0x80032bacu);writemem(h,(R(7)+0x00000003u),R(2),1);T();
AT(0x80032bb0u);L(12,gte_read(h,31,1));
AT(0x80032bb4u);W(0,R(0)<<0);
AT(0x80032bb8u);writemem(h,(R(5)+0x00000000u),R(12),4);T();
AT(0x80032bbcu);pc_store_sxy(h,(R(7)+0x00000008u),12);T();
AT(0x80032bc0u);pc_store_sxy(h,(R(7)+0x00000014u),13);T();
AT(0x80032bc4u);pc_store_sxy(h,(R(7)+0x00000020u),14);T();
AT(0x80032bc8u);L(2,readmem(h,(R(29)+0x00000038u),4));
AT(0x80032bccu);W(8,0x00040000u);
AT(0x80032bd0u);W(2,R(2)&R(8));
AT(0x80032bd4u);{uint32_t dest=(R(2)!=R(0))?0x80032d58u:0x80032bdcu;W(0,0x80032bdcu);
AT(0x80032bd8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032db4u:{
AT(0x80032db4u);L(31,readmem(h,(R(29)+0x00000050u),4));
AT(0x80032db8u);L(19,readmem(h,(R(29)+0x0000004cu),4));
AT(0x80032dbcu);L(18,readmem(h,(R(29)+0x00000048u),4));
AT(0x80032dc0u);L(17,readmem(h,(R(29)+0x00000044u),4));
AT(0x80032dc4u);L(16,readmem(h,(R(29)+0x00000040u),4));
AT(0x80032dc8u);W(29,R(29)+0x00000058u);
AT(0x80032dccu);{uint32_t dest=R(31);W(0,0x80032dd4u);
AT(0x80032dd0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800339e8u:{
AT(0x800339e8u);W(18,R(18)+0xffffffffu);
AT(0x800339ecu);W(16,R(16)+0x00000024u);
AT(0x800339f0u);{uint32_t dest=(R(18)!=R(0))?0x80033940u:0x800339f8u;W(0,0x800339f8u);
AT(0x800339f4u);W(19,R(19)+0x00000024u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80034cecu:{
AT(0x80034cecu);L(2,readmem(h,(R(19)+0x00000004u),4));
AT(0x80034cf0u);W(0,R(0)<<0);
AT(0x80034cf4u);W(2,R(2)&0x00000080u);
AT(0x80034cf8u);{uint32_t dest=(R(2)==R(0))?0x80034d0cu:0x80034d00u;W(0,0x80034d00u);
AT(0x80034cfcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003b5a8u:{
AT(0x8003b5a8u);L(3,readmem(h,(R(16)+0x00000000u),4));
AT(0x8003b5acu);W(0,R(0)<<0);
AT(0x8003b5b0u);{uint32_t dest=(R(3)==R(0))?0x8003b5dcu:0x8003b5b8u;W(0,0x8003b5b8u);
AT(0x8003b5b4u);W(2,R(18)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80042dc0u:{
AT(0x80042dc0u);W(2,R(19)+0x00000001u);
AT(0x80042dc4u);W(19,R(2)+R(0));
AT(0x80042dc8u);W(2,R(2)<<16);
AT(0x80042dccu);W(2,(int32_t)(R(2))>>16);
AT(0x80042dd0u);W(2,(int32_t)(R(2))<3);
AT(0x80042dd4u);{uint32_t dest=(R(2)!=R(0))?0x80042d60u:0x80042ddcu;W(0,0x80042ddcu);
AT(0x80042dd8u);W(2,R(18)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80045198u:{
AT(0x80045198u);L(4,readmem(h,(R(17)+0x00000000u),2));
AT(0x8004519cu);W(17,R(17)+0x00000002u);
AT(0x800451a0u);{uint32_t dest=0x8006ca50u;W(31,0x800451a8u);
AT(0x800451a4u);W(4,R(4)|0x00008000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800451e8u:{
AT(0x800451e8u);W(2,R(5)&0x00000080u);
AT(0x800451ecu);W(2,R(0)<R(2));
AT(0x800451f0u);W(2,R(0)-R(2));
AT(0x800451f4u);W(4,R(2)&R(11));
AT(0x800451f8u);W(2,R(5)&0x00000040u);
AT(0x800451fcu);{uint32_t dest=(R(2)==R(0))?0x80045208u:0x80045204u;W(0,0x80045204u);
AT(0x80045200u);W(3,R(4)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8004522cu:{
AT(0x8004522cu);W(2,R(5)&0x00000080u);
AT(0x80045230u);W(2,R(0)<R(2));
AT(0x80045234u);W(2,R(0)-R(2));
AT(0x80045238u);W(4,R(2)&R(11));
AT(0x8004523cu);W(2,R(5)&0x00000040u);
AT(0x80045240u);{uint32_t dest=(R(2)==R(0))?0x8004524cu:0x80045248u;W(0,0x80045248u);
AT(0x80045244u);W(3,R(4)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80045270u:{
AT(0x80045270u);L(2,readmem(h,(R(17)+0x00000000u),2));
AT(0x80045274u);W(0,R(0)<<0);
AT(0x80045278u);{uint32_t dest=(R(2)!=R(0))?0x8004515cu:0x80045280u;W(0,0x80045280u);
AT(0x8004527cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80047634u:{
AT(0x80047634u);L(3,readmem(h,(R(28)+0x00001834u),4));
AT(0x80047638u);W(29,R(29)+0xffffffd8u);
AT(0x8004763cu);writemem(h,(R(29)+0x00000024u),R(31),4);T();
AT(0x80047640u);writemem(h,(R(29)+0x00000020u),R(18),4);T();
AT(0x80047644u);writemem(h,(R(29)+0x0000001cu),R(17),4);T();
AT(0x80047648u);writemem(h,(R(29)+0x00000018u),R(16),4);T();
AT(0x8004764cu);W(2,R(3)+0x00000014u);
AT(0x80047650u);writemem(h,(R(28)+0x00001834u),R(2),4);T();
AT(0x80047654u);W(2,R(0)+0x00000004u);
AT(0x80047658u);writemem(h,(R(3)+0x00000003u),R(2),1);T();
AT(0x8004765cu);W(2,R(0)+0x00000065u);
AT(0x80047660u);writemem(h,(R(3)+0x00000008u),R(4),2);T();
AT(0x80047664u);W(4,R(6)<<2);
AT(0x80047668u);W(4,R(4)+R(6));
AT(0x8004766cu);W(4,R(4)<<2);
AT(0x80047670u);writemem(h,(R(3)+0x00000007u),R(2),1);T();
AT(0x80047674u);W(2,0x80100000u);
AT(0x80047678u);W(2,R(2)+0x00001d90u);
AT(0x8004767cu);L(7,readmem(h,(R(3)+0x00000000u),4));
AT(0x80047680u);W(4,R(4)+R(2));
AT(0x80047684u);writemem(h,(R(3)+0x0000000au),R(5),2);T();
AT(0x80047688u);L(2,readmem(h,(R(4)+0x0000000eu),2));
AT(0x8004768cu);W(17,0x00ff0000u);
AT(0x80047690u);writemem(h,(R(3)+0x00000010u),R(2),2);T();
AT(0x80047694u);L(2,readmem(h,(R(4)+0x00000010u),2));
AT(0x80047698u);W(17,R(17)|0x0000ffffu);
AT(0x8004769cu);writemem(h,(R(3)+0x00000012u),R(2),2);T();
AT(0x800476a0u);L(2,readmem(h,(R(4)+0x0000000au),2));
AT(0x800476a4u);W(18,0xff000000u);
AT(0x800476a8u);writemem(h,(R(3)+0x0000000cu),R(2),1);T();
AT(0x800476acu);L(2,readmem(h,(R(4)+0x0000000cu),2));
AT(0x800476b0u);W(6,R(0)+0x00000001u);
AT(0x800476b4u);writemem(h,(R(3)+0x0000000du),R(2),1);T();
AT(0x800476b8u);L(2,readmem(h,(R(4)+0x00000006u),2));
AT(0x800476bcu);L(5,readmem(h,(R(28)+0x00001738u),4));
AT(0x800476c0u);W(7,R(7)&R(18));
AT(0x800476c4u);writemem(h,(R(3)+0x0000000eu),R(2),2);T();
AT(0x800476c8u);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x800476ccu);L(16,readmem(h,(R(28)+0x00001834u),4));
AT(0x800476d0u);W(2,R(2)&R(17));
AT(0x800476d4u);W(7,R(7)|R(2));
AT(0x800476d8u);writemem(h,(R(3)+0x00000000u),R(7),4);T();
AT(0x800476dcu);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x800476e0u);W(3,R(3)&R(17));
AT(0x800476e4u);W(2,R(2)&R(18));
AT(0x800476e8u);W(2,R(2)|R(3));
AT(0x800476ecu);writemem(h,(R(5)+0x00000080u),R(2),4);T();
AT(0x800476f0u);W(2,R(16)+0x0000000cu);
AT(0x800476f4u);L(7,readmem(h,(R(4)+0x00000008u),2));
AT(0x800476f8u);W(4,R(16)+R(0));
AT(0x800476fcu);W(5,R(0)+R(0));
AT(0x80047700u);writemem(h,(R(28)+0x00001834u),R(2),4);T();
AT(0x80047704u);{uint32_t dest=0x80070bdcu;W(31,0x8004770cu);
AT(0x80047708u);writemem(h,(R(29)+0x00000010u),R(0),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800478b0u:{
AT(0x800478b0u);L(4,readmem(h,(R(28)+0x00001738u),4));
AT(0x800478b4u);L(3,readmem(h,(R(22)+0x00000000u),4));
AT(0x800478b8u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x800478bcu);W(3,R(3)&R(17));
AT(0x800478c0u);W(2,R(2)&R(16));
AT(0x800478c4u);W(3,R(3)|R(2));
AT(0x800478c8u);writemem(h,(R(22)+0x00000000u),R(3),4);T();
AT(0x800478ccu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x800478d0u);W(16,R(22)&R(16));
AT(0x800478d4u);W(2,R(2)&R(17));
AT(0x800478d8u);W(2,R(2)|R(16));
AT(0x800478dcu);writemem(h,(R(4)+0x00000080u),R(2),4);T();
AT(0x800478e0u);L(31,readmem(h,(R(29)+0x00000034u),4));
AT(0x800478e4u);L(22,readmem(h,(R(29)+0x00000030u),4));
AT(0x800478e8u);L(21,readmem(h,(R(29)+0x0000002cu),4));
AT(0x800478ecu);L(20,readmem(h,(R(29)+0x00000028u),4));
AT(0x800478f0u);L(19,readmem(h,(R(29)+0x00000024u),4));
AT(0x800478f4u);L(18,readmem(h,(R(29)+0x00000020u),4));
AT(0x800478f8u);L(17,readmem(h,(R(29)+0x0000001cu),4));
AT(0x800478fcu);L(16,readmem(h,(R(29)+0x00000018u),4));
AT(0x80047900u);W(29,R(29)+0x00000038u);
AT(0x80047904u);{uint32_t dest=R(31);W(0,0x8004790cu);
AT(0x80047908u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800494b0u:{
AT(0x800494b0u);writemem(h,(R(5)+0x00000000u),R(0),4);T();
AT(0x800494b4u);W(4,R(4)+0xffffffffu);
AT(0x800494b8u);{uint32_t dest=(R(4)!=R(0))?0x800494b0u:0x800494c0u;W(0,0x800494c0u);
AT(0x800494bcu);W(5,R(5)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80055e40u:{
AT(0x80055e40u);{uint32_t dest=0x8004cdf4u;W(31,0x80055e48u);
AT(0x80055e44u);W(4,R(18)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80055e98u:{
AT(0x80055e98u);W(16,R(16)+0x00000001u);
AT(0x80055e9cu);W(2,(int32_t)(R(16))<(int32_t)(R(17)));
AT(0x80055ea0u);{uint32_t dest=(R(2)==R(0))?0x80055ef0u:0x80055ea8u;W(0,0x80055ea8u);
AT(0x80055ea4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006259cu:{
AT(0x8006259cu);W(2,R(0)+0x00000010u);
AT(0x800625a0u);L(3,readmem(h,(R(17)+0x00000040u),4));
AT(0x800625a4u);W(2,R(2)<<(R(18)&31));
AT(0x800625a8u);W(3,R(3)&R(2));
AT(0x800625acu);{uint32_t dest=(R(3)==R(0))?0x80062c2cu:0x800625b4u;W(0,0x800625b4u);
AT(0x800625b0u);W(2,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063b44u:{
AT(0x80063b44u);{uint32_t dest=((int32_t)(R(6))<=0)?0x80063b74u:0x80063b4cu;W(0,0x80063b4cu);
AT(0x80063b48u);W(3,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063b74u:{
AT(0x80063b74u);{uint32_t dest=(R(3)!=R(6))?0x80063b90u:0x80063b7cu;W(0,0x80063b7cu);
AT(0x80063b78u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063fecu:{
AT(0x80063fecu);{uint32_t dest=((int32_t)(R(12))<=0)?0x8006401cu:0x80063ff4u;W(0,0x80063ff4u);
AT(0x80063ff0u);W(8,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006401cu:{
AT(0x8006401cu);{uint32_t dest=(R(8)!=R(12))?0x80064040u:0x80064024u;W(0,0x80064024u);
AT(0x80064020u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006418cu:{
AT(0x8006418cu);W(4,R(4)+0x00000001u);
AT(0x80064190u);W(2,(int32_t)(R(4))<(int32_t)(R(8)));
AT(0x80064194u);{uint32_t dest=(R(2)!=R(0))?0x8006417cu:0x8006419cu;W(0,0x8006419cu);
AT(0x80064198u);W(3,R(3)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064424u:{
AT(0x80064424u);W(10,R(0)+0x00000001u);
h->pc=0x80064428u;return 1;
}
case 0x80064440u:{
AT(0x80064440u);W(9,R(0)+0x00000001u);
h->pc=0x80064444u;return 1;
}
case 0x80064634u:{
AT(0x80064634u);W(29,R(29)+0x00000008u);
AT(0x80064638u);{uint32_t dest=R(31);W(0,0x80064640u);
AT(0x8006463cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800659e8u:{
AT(0x800659e8u);W(19,0xffbf0000u);
AT(0x800659ecu);W(19,R(19)|0x0000ffffu);
AT(0x800659f0u);W(17,R(16)+0x00000040u);
h->pc=0x800659f4u;return 1;
}
case 0x80065a20u:{
AT(0x80065a20u);W(18,R(18)+0xffffffffu);
AT(0x80065a24u);W(17,R(17)+0x00000068u);
AT(0x80065a28u);{uint32_t dest=(R(18)!=R(0))?0x800659f4u:0x80065a30u;W(0,0x80065a30u);
AT(0x80065a2cu);W(16,R(16)+0x00000068u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065ba8u:{
AT(0x80065ba8u);W(4,0x80150000u);
AT(0x80065bacu);W(4,R(4)+0x000075a0u);
AT(0x80065bb0u);W(3,R(11)<<16);
AT(0x80065bb4u);W(3,(int32_t)(R(3))>>16);
AT(0x80065bb8u);W(2,R(3)<<1);
AT(0x80065bbcu);W(2,R(2)+R(3));
AT(0x80065bc0u);W(2,R(2)<<2);
AT(0x80065bc4u);W(2,R(2)+R(3));
AT(0x80065bc8u);W(2,R(2)<<3);
AT(0x80065bccu);W(3,0x800a0000u);
AT(0x80065bd0u);if((pc_options & PC_FPS)){L(3,1);}else{L(3,readmem(h,(R(3)+0xffffe774u),4));}
AT(0x80065bd4u);W(0,R(0)<<0);
AT(0x80065bd8u);{uint32_t dest=(R(3)==R(0))?0x80065bfcu:0x80065be0u;W(0,0x80065be0u);
AT(0x80065bdcu);W(16,R(2)+R(4));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065c0cu:{
AT(0x80065c0cu);L(2,(int16_t)readmem(h,(R(16)+0x00000004u),2));
AT(0x80065c10u);L(3,readmem(h,(R(16)+0x00000000u),2));
AT(0x80065c14u);W(2,R(2)<<16);
AT(0x80065c18u);W(3,R(3)|R(2));
AT(0x80065c1cu);gte_write(h,12,0,R(20));T();
AT(0x80065c20u);gte_write(h,14,0,R(3));T();
AT(0x80065c24u);gte_write(h,13,0,R(18));T();
AT(0x80065c28u);W(0,R(0)<<0);
AT(0x80065c2cu);W(0,R(0)<<0);
AT(0x80065c30u);gte_cmd(h,0x01400006u);T();
AT(0x80065c34u);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065c38u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065c3cu);W(0,R(0)<<0);
AT(0x80065c40u);{uint32_t dest=((int32_t)(R(2))<0)?0x80065cfcu:0x80065c48u;W(0,0x80065c48u);
AT(0x80065c44u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065cfcu:{
AT(0x80065cfcu);L(2,(int16_t)readmem(h,(R(6)+0x00000004u),2));
AT(0x80065d00u);L(3,readmem(h,(R(6)+0x00000000u),2));
AT(0x80065d04u);W(2,R(2)<<16);
AT(0x80065d08u);W(3,R(3)|R(2));
AT(0x80065d0cu);gte_write(h,12,0,R(18));T();
AT(0x80065d10u);gte_write(h,14,0,R(3));T();
AT(0x80065d14u);gte_write(h,13,0,R(21));T();
AT(0x80065d18u);W(0,R(0)<<0);
AT(0x80065d1cu);W(0,R(0)<<0);
AT(0x80065d20u);gte_cmd(h,0x01400006u);T();
AT(0x80065d24u);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065d28u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065d2cu);W(0,R(0)<<0);
AT(0x80065d30u);{uint32_t dest=((int32_t)(R(2))<0)?0x80065decu:0x80065d38u;W(0,0x80065d38u);
AT(0x80065d34u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065decu:{
AT(0x80065decu);L(3,(int16_t)readmem(h,(R(6)+0x00000000u),2));
AT(0x80065df0u);W(11,0x800a0000u);
AT(0x80065df4u);L(11,(int16_t)readmem(h,(R(11)+0xffffe8c4u),2));
AT(0x80065df8u);writemem(h,(R(29)+0x00000010u),R(3),4);T();
AT(0x80065dfcu);L(4,(int16_t)readmem(h,(R(6)+0x00000004u),2));
AT(0x80065e00u);W(0,R(0)<<0);
AT(0x80065e04u);writemem(h,(R(29)+0x00000018u),R(4),4);T();
AT(0x80065e08u);L(2,(int16_t)readmem(h,(R(6)+0x00000000u),2));
AT(0x80065e0cu);W(0,R(0)<<0);
AT(0x80065e10u);W(2,R(2)-R(11));
AT(0x80065e14u);md(h,R(2),R(2),1,0);
AT(0x80065e18u);W(10,0x800a0000u);
AT(0x80065e1cu);L(10,(int16_t)readmem(h,(R(10)+0xffffe8cau),2));
AT(0x80065e20u);L(2,(int16_t)readmem(h,(R(6)+0x00000004u),2));
AT(0x80065e24u);W(12,h->lo);
AT(0x80065e28u);W(5,R(2)-R(10));
AT(0x80065e2cu);W(0,R(0)<<0);
AT(0x80065e30u);md(h,R(5),R(5),1,0);
AT(0x80065e34u);L(2,(int16_t)readmem(h,(R(6)+0x00000008u),2));
AT(0x80065e38u);W(0,R(0)<<0);
AT(0x80065e3cu);W(9,R(3)+R(2));
AT(0x80065e40u);writemem(h,(R(29)+0x00000010u),R(9),4);T();
AT(0x80065e44u);L(2,(int16_t)readmem(h,(R(6)+0x0000000cu),2));
AT(0x80065e48u);W(0,R(0)<<0);
AT(0x80065e4cu);W(4,R(4)+R(2));
AT(0x80065e50u);writemem(h,(R(29)+0x00000018u),R(4),4);T();
AT(0x80065e54u);L(2,(int16_t)readmem(h,(R(6)+0x00000008u),2));
AT(0x80065e58u);W(8,h->lo);
AT(0x80065e5cu);W(2,R(2)-R(11));
AT(0x80065e60u);W(0,R(0)<<0);
AT(0x80065e64u);md(h,R(2),R(2),1,0);
AT(0x80065e68u);L(2,(int16_t)readmem(h,(R(6)+0x0000000cu),2));
AT(0x80065e6cu);W(7,h->lo);
AT(0x80065e70u);W(5,R(2)-R(10));
AT(0x80065e74u);W(0,R(0)<<0);
AT(0x80065e78u);md(h,R(5),R(5),1,0);
AT(0x80065e7cu);W(8,R(12)+R(8));
AT(0x80065e80u);W(2,h->lo);
AT(0x80065e84u);W(3,R(7)+R(2));
AT(0x80065e88u);W(2,(int32_t)(R(3))<(int32_t)(R(8)));
AT(0x80065e8cu);{uint32_t dest=(R(2)==R(0))?0x80065e98u:0x80065e94u;W(0,0x80065e94u);
AT(0x80065e90u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065ef4u:{
AT(0x80065ef4u);L(2,(int16_t)readmem(h,(R(6)+0x00000018u),2));
AT(0x80065ef8u);W(0,R(0)<<0);
AT(0x80065efcu);W(9,R(9)+R(2));
AT(0x80065f00u);writemem(h,(R(29)+0x00000010u),R(9),4);T();
AT(0x80065f04u);L(2,(int16_t)readmem(h,(R(6)+0x0000001cu),2));
AT(0x80065f08u);W(0,R(0)<<0);
AT(0x80065f0cu);W(4,R(4)+R(2));
AT(0x80065f10u);writemem(h,(R(29)+0x00000018u),R(4),4);T();
AT(0x80065f14u);L(2,(int16_t)readmem(h,(R(6)+0x00000018u),2));
AT(0x80065f18u);W(0,R(0)<<0);
AT(0x80065f1cu);W(2,R(2)-R(11));
AT(0x80065f20u);md(h,R(2),R(2),1,0);
AT(0x80065f24u);L(2,(int16_t)readmem(h,(R(6)+0x0000001cu),2));
AT(0x80065f28u);W(7,h->lo);
AT(0x80065f2cu);W(5,R(2)-R(10));
AT(0x80065f30u);W(0,R(0)<<0);
AT(0x80065f34u);md(h,R(5),R(5),1,0);
AT(0x80065f38u);W(2,h->lo);
AT(0x80065f3cu);W(3,R(7)+R(2));
AT(0x80065f40u);W(2,(int32_t)(R(3))<(int32_t)(R(8)));
AT(0x80065f44u);{uint32_t dest=(R(2)==R(0))?0x80065f50u:0x80065f4cu;W(0,0x80065f4cu);
AT(0x80065f48u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065f8cu:{
AT(0x80065f8cu);W(3,R(23)+R(0));
AT(0x80065f90u);L(2,readmem(h,(R(19)+0x00000000u),2));
AT(0x80065f94u);W(23,R(23)+0x00000001u);
AT(0x80065f98u);writemem(h,(R(22)+0x00000000u),R(2),2);T();
AT(0x80065f9cu);W(22,R(22)+0x00000002u);
AT(0x80065fa0u);W(2,0x00400000u);
AT(0x80065fa4u);W(2,(int32_t)(R(2))<(int32_t)(R(8)));
AT(0x80065fa8u);writemem(h,(R(3)+0x00000000u),R(2),1);T();
h->pc=0x80065facu;return 1;
}
case 0x80065fecu:{
AT(0x80065fecu);W(19,0x80100000u);
AT(0x80065ff0u);W(19,R(19)+0x000010c8u);
AT(0x80065ff4u);L(2,(int16_t)readmem(h,(R(19)+0x00000000u),2));
AT(0x80065ff8u);L(3,readmem(h,(R(19)+0x00000000u),2));
AT(0x80065ffcu);{uint32_t dest=((int32_t)(R(2))<0)?0x80066074u:0x80066004u;W(0,0x80066004u);
AT(0x80066000u);W(3,R(3)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80066058u:{
AT(0x80066058u);{uint32_t dest=0x800353f4u;W(31,0x80066060u);
AT(0x8006605cu);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80069944u:{
AT(0x80069944u);L(3,readmem(h,(R(16)+0x00000000u),2));
AT(0x80069948u);W(0,R(0)<<0);
AT(0x8006994cu);{uint32_t dest=(R(3)==R(0))?0x80069c80u:0x80069954u;W(0,0x80069954u);
AT(0x80069950u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006c23cu:{
AT(0x8006c23cu);writemem(h,(R(3)+0x00000000u),R(0),4);T();
AT(0x8006c240u);W(16,R(16)+0xffffffffu);
AT(0x8006c244u);{uint32_t dest=(R(16)!=R(0))?0x8006c23cu:0x8006c24cu;W(0,0x8006c24cu);
AT(0x8006c248u);W(3,R(3)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006d55cu:{
AT(0x8006d55cu);W(2,0x80090000u);
AT(0x8006d560u);L(2,readmem(h,(R(2)+0x00007dccu),4));
AT(0x8006d564u);{uint32_t dest=0x8006d64cu;W(0,0x8006d56cu);
AT(0x8006d568u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006d864u:{
AT(0x8006d864u);W(2,0x80090000u);
AT(0x8006d868u);L(2,readmem(h,(R(2)+0x00006d12u),2));
AT(0x8006d86cu);{uint32_t dest=R(31);W(0,0x8006d874u);
AT(0x8006d870u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006fd3cu:{
AT(0x8006fd3cu);W(29,R(29)+0xffffffe0u);
AT(0x8006fd40u);W(8,R(4)+R(0));
AT(0x8006fd44u);writemem(h,(R(29)+0x00000018u),R(16),4);T();
AT(0x8006fd48u);W(16,R(5)+R(0));
AT(0x8006fd4cu);W(3,0x800a0000u);
AT(0x8006fd50u);L(3,readmem(h,(R(3)+0xffffc172u),1));
AT(0x8006fd54u);W(2,R(0)+0x00000001u);
AT(0x8006fd58u);{uint32_t dest=(R(3)==R(2))?0x8006fd74u:0x8006fd60u;W(0,0x8006fd60u);
AT(0x8006fd5cu);writemem(h,(R(29)+0x0000001cu),R(31),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006ff94u:{
AT(0x8006ff94u);W(29,R(29)+0xffffffe0u);
AT(0x8006ff98u);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x8006ff9cu);W(16,R(4)+R(0));
AT(0x8006ffa0u);writemem(h,(R(29)+0x00000014u),R(17),4);T();
AT(0x8006ffa4u);W(17,R(5)+R(0));
AT(0x8006ffa8u);W(4,0x80010000u);
AT(0x8006ffacu);W(4,R(4)+0x00005c90u);
AT(0x8006ffb0u);writemem(h,(R(29)+0x00000018u),R(31),4);T();
AT(0x8006ffb4u);{uint32_t dest=0x8006fd3cu;W(31,0x8006ffbcu);
AT(0x8006ffb8u);W(5,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80070c0cu:{
AT(0x80070c0cu);writemem(h,(R(16)+0x00000004u),R(2),4);T();
AT(0x80070c10u);{uint32_t dest=0x80071310u;W(31,0x80070c18u);
AT(0x80070c14u);W(4,R(17)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007111cu:{
AT(0x8007111cu);W(3,R(3)|0x00000200u);
h->pc=0x80071120u;return 1;
}
case 0x80071310u:{
AT(0x80071310u);{uint32_t dest=(R(4)!=R(0))?0x80071320u:0x80071318u;W(0,0x80071318u);
AT(0x80071314u);W(29,R(29)+0xfffffff0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800717ccu:{
AT(0x800717ccu);L(5,(int16_t)readmem(h,(R(17)+0x00000004u),2));
AT(0x800717d0u);W(21,R(0)+R(0));
AT(0x800717d4u);{uint32_t dest=((int32_t)(R(5))<0)?0x80071800u:0x800717dcu;W(0,0x800717dcu);
AT(0x800717d8u);W(3,R(5)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071840u:{
AT(0x80071840u);L(3,(int16_t)readmem(h,(R(17)+0x00000004u),2));
AT(0x80071844u);W(2,(int32_t)(R(2))>>16);
AT(0x80071848u);md(h,R(3),R(2),1,0);
AT(0x8007184cu);writemem(h,(R(17)+0x00000006u),R(4),2);T();
AT(0x80071850u);W(6,h->lo);
AT(0x80071854u);W(3,R(6)+0x00000001u);
AT(0x80071858u);W(2,R(3)>>31);
AT(0x8007185cu);W(3,R(3)+R(2));
AT(0x80071860u);W(4,(int32_t)(R(3))>>1);
AT(0x80071864u);{uint32_t dest=((int32_t)(R(4))>0)?0x80071874u:0x8007186cu;W(0,0x8007186cu);
AT(0x80071868u);W(16,(int32_t)(R(3))>>5);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071964u:{
AT(0x80071964u);{uint32_t dest=(R(20)==R(0))?0x800719b0u:0x8007196cu;W(0,0x8007196cu);
AT(0x80071968u);W(3,0x04000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071d8cu:{
AT(0x80071d8cu);W(29,R(29)+0xffffffd8u);
AT(0x80071d90u);writemem(h,(R(29)+0x0000001cu),R(19),4);T();
AT(0x80071d94u);W(19,R(4)+R(0));
AT(0x80071d98u);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x80071d9cu);W(16,R(5)+R(0));
AT(0x80071da0u);writemem(h,(R(29)+0x00000014u),R(17),4);T();
AT(0x80071da4u);W(17,R(6)+R(0));
AT(0x80071da8u);writemem(h,(R(29)+0x00000018u),R(18),4);T();
AT(0x80071dacu);writemem(h,(R(29)+0x00000020u),R(31),4);T();
AT(0x80071db0u);{uint32_t dest=0x800725fcu;W(31,0x80071db8u);
AT(0x80071db4u);W(18,R(7)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071e00u:{
AT(0x80071e00u);W(3,0x800a0000u);
AT(0x80071e04u);L(3,readmem(h,(R(3)+0xffffc171u),1));
AT(0x80071e08u);W(1,0x800a0000u);
AT(0x80071e0cu);writemem(h,(R(1)+0xffffc27cu),R(2),4);T();
AT(0x80071e10u);W(2,R(0)+0x00000001u);
AT(0x80071e14u);W(1,0x800a0000u);
AT(0x80071e18u);writemem(h,(R(1)+0xffffc178u),R(2),4);T();
AT(0x80071e1cu);{uint32_t dest=(R(3)==R(0))?0x80071e74u:0x80071e24u;W(0,0x80071e24u);
AT(0x80071e20u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071e74u:{
AT(0x80071e74u);W(3,0x800a0000u);
AT(0x80071e78u);L(3,readmem(h,(R(3)+0xffffc244u),4));
AT(0x80071e7cu);W(4,0x04000000u);
h->pc=0x80071e80u;return 1;
}
case 0x80071eccu:{
AT(0x80071eccu);{uint32_t dest=0x8007204cu;W(0,0x80071ed4u);
AT(0x80071ed0u);W(2,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d804u:{
AT(0x8007d804u);L(2,readmem(h,(R(5)+0x0000000cu),2));
AT(0x8007d808u);W(1,0x800f0000u);
AT(0x8007d80cu);W(1,R(1)+R(4));
AT(0x8007d810u);writemem(h,(R(1)+0xffffaf8eu),R(2),2);T();
AT(0x8007d814u);{uint32_t dest=(R(2)!=R(0))?0x8007d82cu:0x8007d81cu;W(0,0x8007d81cu);
AT(0x8007d818u);W(3,R(8)<<(R(16)&31));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d898u:{
AT(0x8007d898u);W(2,R(20)<<(R(16)&31));
AT(0x8007d89cu);W(2,R(18)&R(2));
AT(0x8007d8a0u);{uint32_t dest=(R(2)==R(0))?0x8007d8d8u:0x8007d8a8u;W(0,0x8007d8a8u);
AT(0x8007d8a4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d938u:{
AT(0x8007d938u);W(1,0x800f0000u);
AT(0x8007d93cu);W(1,R(1)+R(17));
AT(0x8007d940u);L(2,(int16_t)readmem(h,(R(1)+0xffffafa4u),2));
AT(0x8007d944u);W(0,R(0)<<0);
AT(0x8007d948u);{uint32_t dest=(R(2)==R(0))?0x8007d964u:0x8007d950u;W(0,0x8007d950u);
AT(0x8007d94cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d9fcu:{
AT(0x8007d9fcu);L(2,readmem(h,(R(5)+0x00000000u),1));
AT(0x8007da00u);W(0,R(0)<<0);
AT(0x8007da04u);W(2,R(2)&0x00000004u);
AT(0x8007da08u);{uint32_t dest=(R(2)==R(0))?0x8007da2cu:0x8007da10u;W(0,0x8007da10u);
AT(0x8007da0cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80081cb8u:{
AT(0x80081cb8u);W(29,R(29)+0xffffffe8u);
AT(0x80081cbcu);writemem(h,(R(29)+0x00000010u),R(31),4);T();
AT(0x80081cc0u);{uint32_t dest=0x80082ae0u;W(31,0x80081cc8u);
AT(0x80081cc4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082ae0u:{
AT(0x80082ae0u);W(29,R(29)+0xffffffc0u);
AT(0x80082ae4u);writemem(h,(R(29)+0x00000034u),R(23),4);T();
AT(0x80082ae8u);W(23,R(4)+R(0));
AT(0x80082aecu);writemem(h,(R(29)+0x00000028u),R(20),4);T();
AT(0x80082af0u);W(20,R(5)+R(0));
AT(0x80082af4u);W(4,R(0)+0xffffffffu);
AT(0x80082af8u);writemem(h,(R(29)+0x00000038u),R(31),4);T();
AT(0x80082afcu);writemem(h,(R(29)+0x00000030u),R(22),4);T();
AT(0x80082b00u);writemem(h,(R(29)+0x0000002cu),R(21),4);T();
AT(0x80082b04u);writemem(h,(R(29)+0x00000024u),R(19),4);T();
AT(0x80082b08u);writemem(h,(R(29)+0x00000020u),R(18),4);T();
AT(0x80082b0cu);writemem(h,(R(29)+0x0000001cu),R(17),4);T();
AT(0x80082b10u);{uint32_t dest=0x8006d51cu;W(31,0x80082b18u);
AT(0x80082b14u);writemem(h,(R(29)+0x00000018u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082b74u:{
AT(0x80082b74u);W(3,0x800e0000u);
AT(0x80082b78u);L(3,readmem(h,(R(3)+0xffff8164u),4));
AT(0x80082b7cu);W(0,R(0)<<0);
AT(0x80082b80u);W(2,R(3)+0x00000001u);
AT(0x80082b84u);W(1,0x800e0000u);
AT(0x80082b88u);writemem(h,(R(1)+0xffff8164u),R(2),4);T();
AT(0x80082b8cu);W(2,0x003c0000u);
AT(0x80082b90u);W(2,(int32_t)(R(2))<(int32_t)(R(3)));
AT(0x80082b94u);{uint32_t dest=(R(2)==R(0))?0x80082c10u:0x80082b9cu;W(0,0x80082b9cu);
AT(0x80082b98u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082c24u:{
AT(0x80082c24u);{uint32_t dest=(R(2)==R(0))?0x80082cd4u:0x80082c2cu;W(0,0x80082c2cu);
AT(0x80082c28u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082d7cu:{
AT(0x80082d7cu);L(31,readmem(h,(R(29)+0x00000038u),4));
AT(0x80082d80u);L(23,readmem(h,(R(29)+0x00000034u),4));
AT(0x80082d84u);L(22,readmem(h,(R(29)+0x00000030u),4));
AT(0x80082d88u);L(21,readmem(h,(R(29)+0x0000002cu),4));
AT(0x80082d8cu);L(20,readmem(h,(R(29)+0x00000028u),4));
AT(0x80082d90u);L(19,readmem(h,(R(29)+0x00000024u),4));
AT(0x80082d94u);L(18,readmem(h,(R(29)+0x00000020u),4));
AT(0x80082d98u);L(17,readmem(h,(R(29)+0x0000001cu),4));
AT(0x80082d9cu);L(16,readmem(h,(R(29)+0x00000018u),4));
AT(0x80082da0u);W(29,R(29)+0x00000040u);
AT(0x80082da4u);{uint32_t dest=R(31);W(0,0x80082dacu);
AT(0x80082da8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80083080u:{
AT(0x80083080u);W(2,R(0)+R(0));
h->pc=0x80083084u;return 1;
}
case 0x80083144u:{
AT(0x80083144u);L(2,readmem(h,(R(18)+0x00000000u),1));
AT(0x80083148u);W(0,R(0)<<0);
AT(0x8008314cu);{uint32_t dest=(R(2)==R(0))?0x80082fc4u:0x80083154u;W(0,0x80083154u);
AT(0x80083150u);W(6,R(21)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084c14u:{
AT(0x80084c14u);{uint32_t dest=0x8006d51cu;W(31,0x80084c1cu);
AT(0x80084c18u);W(4,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084c54u:{
AT(0x80084c54u);{uint32_t dest=((int32_t)(R(16))>0)?0x80084be4u:0x80084c5cu;W(0,0x80084c5cu);
AT(0x80084c58u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
default:return 0;}}
