#include "micro_ops.h"
#include <limits.h>
#undef AT
#define AT(a) do { h->at=(a); if(h->stopped || h->steps>=h->limit) { if(!h->stopped) stop(h,"instruction budget",h->at); return 1; } } while(0)
int micro_group_3(H*h){switch(h->pc){
case 0x8001d3f8u:{
AT(0x8001d3f8u);W(2,(int32_t)(R(3))<(int32_t)(R(17)));
AT(0x8001d3fcu);{uint32_t dest=(R(2)!=R(0))?0x8001d3f8u:0x8001d404u;W(0,0x8001d404u);
AT(0x8001d400u);W(3,R(3)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fb44u:{
AT(0x8001fb44u);L(16,readmem(h,(R(10)+0x00000000u),4));
AT(0x8001fb48u);gte_write(h,12,0,R(25));T();
AT(0x8001fb4cu);gte_write(h,14,0,R(16));T();
AT(0x8001fb50u);gte_write(h,13,0,R(4));T();
AT(0x8001fb54u);W(0,R(0)<<0);
AT(0x8001fb58u);W(0,R(0)<<0);
AT(0x8001fb5cu);gte_cmd(h,0x01400006u);T();
AT(0x8001fb60u);writemem(h,(R(29)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x8001fb64u);W(2,R(9)<<2);
AT(0x8001fb68u);W(2,R(2)+R(24));
AT(0x8001fb6cu);L(6,readmem(h,(R(29)+0x00000000u),4));
AT(0x8001fb70u);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x8001fb74u);gte_write(h,12,0,R(25));T();
AT(0x8001fb78u);gte_write(h,14,0,R(2));T();
AT(0x8001fb7cu);gte_write(h,13,0,R(4));T();
AT(0x8001fb80u);W(0,R(0)<<0);
AT(0x8001fb84u);W(0,R(0)<<0);
AT(0x8001fb88u);gte_cmd(h,0x01400006u);T();
AT(0x8001fb8cu);writemem(h,(R(29)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x8001fb90u);L(5,readmem(h,(R(29)+0x00000000u),4));
AT(0x8001fb94u);{uint32_t dest=((int32_t)(R(6))>=0)?0x8001fba4u:0x8001fb9cu;W(0,0x8001fb9cu);
AT(0x8001fb98u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fbb0u:{
AT(0x8001fbb0u);{uint32_t dest=((int32_t)(R(5))>=0)?0x8001fbc0u:0x8001fbb8u;W(0,0x8001fbb8u);
AT(0x8001fbb4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fbccu:{
AT(0x8001fbccu);{uint32_t dest=(R(6)==R(0))?0x8001fbe4u:0x8001fbd4u;W(0,0x8001fbd4u);
AT(0x8001fbd0u);W(2,R(9)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fd70u:{
AT(0x8001fd70u);L(2,(int16_t)readmem(h,(R(28)+0x000014dcu),2));
AT(0x8001fd74u);L(7,readmem(h,(R(28)+0x000014dcu),2));
AT(0x8001fd78u);W(2,(int32_t)(R(13))<(int32_t)(R(2)));
AT(0x8001fd7cu);{uint32_t dest=(R(2)!=R(0))?0x8001fb2cu:0x8001fd84u;W(0,0x8001fd84u);
AT(0x8001fd80u);W(10,R(10)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002a52cu:{
AT(0x8002a52cu);gte_write(h,0,0,readmem(h,(R(3)+0x00000000u),4));T();
AT(0x8002a530u);gte_write(h,1,0,readmem(h,(R(3)+0x00000004u),4));T();
AT(0x8002a534u);gte_write(h,2,0,readmem(h,(R(3)+0x00000008u),4));T();
AT(0x8002a538u);gte_write(h,3,0,readmem(h,(R(3)+0x0000000cu),4));T();
AT(0x8002a53cu);gte_write(h,4,0,readmem(h,(R(3)+0x00000010u),4));T();
AT(0x8002a540u);gte_write(h,5,0,readmem(h,(R(3)+0x00000014u),4));T();
AT(0x8002a544u);W(0,R(0)<<0);
AT(0x8002a548u);W(0,R(0)<<0);
AT(0x8002a54cu);gte_cmd(h,0x00280030u);T();
AT(0x8002a550u);W(3,R(3)+0x00000018u);
AT(0x8002a554u);W(4,R(4)+0x0000000cu);
AT(0x8002a558u);pc_store_sxy(h,(R(4)+0x00000000u),12);T();
AT(0x8002a55cu);pc_store_sxy(h,(R(4)+0x00000004u),13);T();
AT(0x8002a560u);pc_store_sxy(h,(R(4)+0x00000008u),14);T();
AT(0x8002a564u);L(2,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002a568u);W(0,R(0)<<0);
AT(0x8002a56cu);W(2,R(2)+0xffffffffu);
AT(0x8002a570u);{uint32_t dest=(R(2)!=R(0))?0x8002a52cu:0x8002a578u;W(0,0x8002a578u);
AT(0x8002a574u);writemem(h,(R(29)+0x00000010u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002a72cu:{
AT(0x8002a72cu);L(23,readmem(h,(R(29)+0x00000018u),4));
AT(0x8002a730u);W(0,R(0)<<0);
AT(0x8002a734u);W(3,R(10)&R(23));
AT(0x8002a738u);W(2,R(3)<0x00000008u);
AT(0x8002a73cu);{uint32_t dest=(R(2)==R(0))?0x8002b2e8u:0x8002a744u;W(0,0x8002a744u);
AT(0x8002a740u);W(2,R(3)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b2e8u:{
AT(0x8002b2e8u);L(5,readmem(h,(R(19)+0x00000000u),1));
AT(0x8002b2ecu);W(2,R(0)+0x000000ffu);
AT(0x8002b2f0u);W(3,R(5)&0x000000ffu);
AT(0x8002b2f4u);{uint32_t dest=(R(3)!=R(2))?0x8002a670u:0x8002b2fcu;W(0,0x8002b2fcu);
AT(0x8002b2f8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b3c4u:{
AT(0x8002b3c4u);L(20,(int16_t)readmem(h,(R(5)+0x0000000cu),2));
h->pc=0x8002b3c8u;return 1;
}
case 0x8002b478u:{
AT(0x8002b478u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x8002b47cu;return 1;
}
case 0x8002b494u:{
AT(0x8002b494u);W(19,h->lo);
AT(0x8002b498u);L(18,(int16_t)readmem(h,(R(29)+0x00000018u),2));
AT(0x8002b49cu);L(17,(int16_t)readmem(h,(R(29)+0x0000001au),2));
AT(0x8002b4a0u);W(2,(int32_t)(R(19))<161);
AT(0x8002b4a4u);{uint32_t dest=(R(2)==R(0))?0x8002b9f4u:0x8002b4acu;W(0,0x8002b4acu);
AT(0x8002b4a8u);W(5,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b6b4u:{
AT(0x8002b6b4u);W(1,R(0)+0xffffffffu);
AT(0x8002b6b8u);{uint32_t dest=(R(23)!=R(1))?0x8002b6ccu:0x8002b6c0u;W(0,0x8002b6c0u);
AT(0x8002b6bcu);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b6fcu:{
AT(0x8002b6fcu);W(13,R(13)&0x00000fffu);
AT(0x8002b700u);W(5,R(13)<<2);
AT(0x8002b704u);W(5,R(5)+R(25));
AT(0x8002b708u);L(23,readmem(h,(R(29)+0x00000038u),4));
AT(0x8002b70cu);W(4,0x800a0000u);
AT(0x8002b710u);L(4,readmem(h,(R(4)+0xffffe888u),4));
AT(0x8002b714u);W(2,R(13)+R(23));
AT(0x8002b718u);W(9,R(2)&0x00000fffu);
AT(0x8002b71cu);W(2,R(4)+0x00000014u);
AT(0x8002b720u);W(23,R(0)+0x00000400u);
AT(0x8002b724u);W(3,R(23)-R(13));
AT(0x8002b728u);W(1,0x800a0000u);
AT(0x8002b72cu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002b730u);W(2,R(9)<<2);
AT(0x8002b734u);W(2,R(2)+R(25));
AT(0x8002b738u);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x8002b73cu);W(3,R(3)&0x00000fffu);
AT(0x8002b740u);md(h,R(14),R(2),1,0);
AT(0x8002b744u);W(3,R(3)<<2);
AT(0x8002b748u);W(3,R(3)+R(25));
AT(0x8002b74cu);L(10,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002b750u);W(2,R(23)-R(9));
AT(0x8002b754u);W(2,R(2)&0x00000fffu);
AT(0x8002b758u);W(2,R(2)<<2);
AT(0x8002b75cu);W(2,R(2)+R(25));
AT(0x8002b760u);L(9,readmem(h,(R(5)+0x00000000u),4));
AT(0x8002b764u);L(3,readmem(h,(R(2)+0x00000000u),4));
AT(0x8002b768u);W(2,R(0)+0x00000004u);
AT(0x8002b76cu);writemem(h,(R(4)+0x00000003u),R(2),1);T();
AT(0x8002b770u);W(7,h->lo);
AT(0x8002b774u);L(6,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002b778u);L(2,readmem(h,(R(24)+0x00000000u),4));
AT(0x8002b77cu);md(h,R(14),R(3),1,0);
AT(0x8002b780u);W(6,R(6)&R(15));
AT(0x8002b784u);writemem(h,(R(4)+0x00000004u),R(2),4);T();
AT(0x8002b788u);L(3,readmem(h,(R(20)+0x00000000u),4));
AT(0x8002b78cu);W(2,R(0)+0x00000052u);
AT(0x8002b790u);writemem(h,(R(4)+0x00000007u),R(2),1);T();
AT(0x8002b794u);W(2,(int32_t)(R(7))>>16);
AT(0x8002b798u);writemem(h,(R(4)+0x00000008u),R(18),2);T();
AT(0x8002b79cu);writemem(h,(R(4)+0x0000000au),R(17),2);T();
AT(0x8002b7a0u);writemem(h,(R(4)+0x0000000cu),R(3),4);T();
AT(0x8002b7a4u);W(11,0x800a0000u);
AT(0x8002b7a8u);L(11,readmem(h,(R(11)+0xffffe888u),4));
AT(0x8002b7acu);W(5,0x800a0000u);
AT(0x8002b7b0u);L(5,readmem(h,(R(5)+0xffffe78cu),4));
AT(0x8002b7b4u);W(8,h->lo);
AT(0x8002b7b8u);W(7,(int32_t)(R(8))>>16);
AT(0x8002b7bcu);W(8,R(18)+R(2));
AT(0x8002b7c0u);W(7,R(17)+R(7));
AT(0x8002b7c4u);W(2,R(11)+0x0000001cu);
AT(0x8002b7c8u);writemem(h,(R(4)+0x00000010u),R(8),2);T();
AT(0x8002b7ccu);writemem(h,(R(4)+0x00000012u),R(7),2);T();
AT(0x8002b7d0u);L(3,readmem(h,(R(5)+0x0000007cu),4));
AT(0x8002b7d4u);md(h,R(19),R(9),1,0);
AT(0x8002b7d8u);W(1,0x800a0000u);
AT(0x8002b7dcu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002b7e0u);W(3,R(3)&R(12));
AT(0x8002b7e4u);W(6,R(6)|R(3));
AT(0x8002b7e8u);writemem(h,(R(4)+0x00000000u),R(6),4);T();
AT(0x8002b7ecu);L(2,readmem(h,(R(5)+0x0000007cu),4));
AT(0x8002b7f0u);W(4,R(4)&R(12));
AT(0x8002b7f4u);W(2,R(2)&R(15));
AT(0x8002b7f8u);W(2,R(2)|R(4));
AT(0x8002b7fcu);writemem(h,(R(5)+0x0000007cu),R(2),4);T();
AT(0x8002b800u);W(23,R(0)+0x00000006u);
AT(0x8002b804u);writemem(h,(R(11)+0x00000003u),R(23),1);T();
AT(0x8002b808u);L(2,readmem(h,(R(24)+0x00000000u),4));
AT(0x8002b80cu);W(0,R(0)<<0);
AT(0x8002b810u);writemem(h,(R(11)+0x00000004u),R(2),4);T();
AT(0x8002b814u);L(2,readmem(h,(R(22)+0x00000000u),4));
AT(0x8002b818u);W(0,R(0)<<0);
AT(0x8002b81cu);writemem(h,(R(11)+0x0000000cu),R(2),4);T();
AT(0x8002b820u);L(23,readmem(h,(R(29)+0x00000038u),4));
AT(0x8002b824u);L(3,readmem(h,(R(20)+0x00000000u),4));
AT(0x8002b828u);W(2,R(13)-R(23));
AT(0x8002b82cu);W(23,R(0)+0x00000032u);
AT(0x8002b830u);writemem(h,(R(11)+0x00000007u),R(23),1);T();
AT(0x8002b834u);W(6,h->lo);
AT(0x8002b838u);writemem(h,(R(11)+0x00000008u),R(30),2);T();
AT(0x8002b83cu);writemem(h,(R(11)+0x00000014u),R(3),4);T();
AT(0x8002b840u);md(h,R(19),R(10),1,0);
AT(0x8002b844u);L(23,readmem(h,(R(29)+0x00000040u),2));
AT(0x8002b848u);W(9,R(2)&0x00000fffu);
AT(0x8002b84cu);writemem(h,(R(11)+0x0000000au),R(23),2);T();
AT(0x8002b850u);L(3,readmem(h,(R(11)+0x00000000u),4));
AT(0x8002b854u);W(4,0x800a0000u);
AT(0x8002b858u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002b85cu);W(23,R(0)+0x00000400u);
AT(0x8002b860u);writemem(h,(R(11)+0x00000018u),R(8),2);T();
AT(0x8002b864u);writemem(h,(R(11)+0x0000001au),R(7),2);T();
AT(0x8002b868u);W(6,(int32_t)(R(6))>>16);
AT(0x8002b86cu);W(6,R(18)+R(6));
AT(0x8002b870u);writemem(h,(R(11)+0x00000010u),R(6),2);T();
AT(0x8002b874u);W(10,h->lo);
AT(0x8002b878u);W(5,(int32_t)(R(10))>>16);
AT(0x8002b87cu);W(5,R(17)+R(5));
AT(0x8002b880u);writemem(h,(R(11)+0x00000012u),R(5),2);T();
AT(0x8002b884u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002b888u);W(3,R(3)&R(15));
AT(0x8002b88cu);W(2,R(2)&R(12));
AT(0x8002b890u);W(3,R(3)|R(2));
AT(0x8002b894u);writemem(h,(R(11)+0x00000000u),R(3),4);T();
AT(0x8002b898u);W(3,R(11)&R(12));
AT(0x8002b89cu);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002b8a0u);W(11,0x800a0000u);
AT(0x8002b8a4u);L(11,readmem(h,(R(11)+0xffffe888u),4));
AT(0x8002b8a8u);W(2,R(2)&R(15));
AT(0x8002b8acu);W(2,R(2)|R(3));
AT(0x8002b8b0u);writemem(h,(R(4)+0x0000007cu),R(2),4);T();
AT(0x8002b8b4u);W(2,R(9)<<2);
AT(0x8002b8b8u);W(2,R(2)+R(25));
AT(0x8002b8bcu);L(3,readmem(h,(R(2)+0x00000000u),4));
AT(0x8002b8c0u);W(2,R(23)-R(9));
AT(0x8002b8c4u);W(2,R(2)&0x00000fffu);
AT(0x8002b8c8u);W(2,R(2)<<2);
AT(0x8002b8ccu);W(2,R(2)+R(25));
AT(0x8002b8d0u);L(4,readmem(h,(R(2)+0x00000000u),4));
AT(0x8002b8d4u);W(2,R(11)+0x0000001cu);
AT(0x8002b8d8u);md(h,R(14),R(3),1,0);
AT(0x8002b8dcu);W(1,0x800a0000u);
AT(0x8002b8e0u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002b8e4u);W(23,R(0)+0x00000006u);
AT(0x8002b8e8u);writemem(h,(R(11)+0x00000003u),R(23),1);T();
AT(0x8002b8ecu);L(2,readmem(h,(R(24)+0x00000000u),4));
AT(0x8002b8f0u);L(3,readmem(h,(R(11)+0x00000000u),4));
AT(0x8002b8f4u);writemem(h,(R(11)+0x00000004u),R(2),4);T();
AT(0x8002b8f8u);L(2,readmem(h,(R(22)+0x00000000u),4));
AT(0x8002b8fcu);W(21,R(21)+R(16));
AT(0x8002b900u);writemem(h,(R(11)+0x0000000cu),R(2),4);T();
AT(0x8002b904u);L(2,readmem(h,(R(20)+0x00000000u),4));
AT(0x8002b908u);W(7,h->lo);
AT(0x8002b90cu);W(23,R(0)+0x00000032u);
AT(0x8002b910u);writemem(h,(R(11)+0x00000007u),R(23),1);T();
AT(0x8002b914u);md(h,R(14),R(4),1,0);
AT(0x8002b918u);writemem(h,(R(11)+0x00000008u),R(30),2);T();
AT(0x8002b91cu);L(23,readmem(h,(R(29)+0x00000040u),2));
AT(0x8002b920u);W(13,R(13)+R(16));
AT(0x8002b924u);writemem(h,(R(11)+0x00000010u),R(6),2);T();
AT(0x8002b928u);writemem(h,(R(11)+0x00000012u),R(5),2);T();
AT(0x8002b92cu);writemem(h,(R(11)+0x0000000au),R(23),2);T();
AT(0x8002b930u);writemem(h,(R(11)+0x00000014u),R(2),4);T();
AT(0x8002b934u);W(2,(int32_t)(R(7))>>16);
AT(0x8002b938u);W(4,0x800a0000u);
AT(0x8002b93cu);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002b940u);W(2,R(18)+R(2));
AT(0x8002b944u);writemem(h,(R(11)+0x00000018u),R(2),2);T();
AT(0x8002b948u);W(8,h->lo);
AT(0x8002b94cu);W(7,(int32_t)(R(8))>>16);
AT(0x8002b950u);W(2,R(17)+R(7));
AT(0x8002b954u);writemem(h,(R(11)+0x0000001au),R(2),2);T();
AT(0x8002b958u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002b95cu);W(3,R(3)&R(15));
AT(0x8002b960u);W(2,R(2)&R(12));
AT(0x8002b964u);W(3,R(3)|R(2));
AT(0x8002b968u);writemem(h,(R(11)+0x00000000u),R(3),4);T();
AT(0x8002b96cu);L(3,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002b970u);W(2,R(11)&R(12));
AT(0x8002b974u);W(3,R(3)&R(15));
AT(0x8002b978u);W(3,R(3)|R(2));
AT(0x8002b97cu);W(2,(int32_t)(R(21))<4096);
AT(0x8002b980u);{uint32_t dest=(R(2)!=R(0))?0x8002b6fcu:0x8002b988u;W(0,0x8002b988u);
AT(0x8002b984u);writemem(h,(R(4)+0x0000007cu),R(3),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ba28u:{
AT(0x8002ba28u);W(2,0x80150000u);
AT(0x8002ba2cu);L(2,readmem(h,(R(2)+0x00006e7cu),4));
AT(0x8002ba30u);W(3,0x800a0000u);
AT(0x8002ba34u);L(3,(int16_t)readmem(h,(R(3)+0xffffe826u),2));
AT(0x8002ba38u);W(29,R(29)+0xffffffe8u);
AT(0x8002ba3cu);writemem(h,(R(29)+0x00000010u),R(31),4);T();
AT(0x8002ba40u);W(2,R(2)&0x00000fffu);
AT(0x8002ba44u);W(2,R(2)<<2);
AT(0x8002ba48u);W(4,R(4)-R(3));
AT(0x8002ba4cu);W(4,R(4)+0x00000400u);
AT(0x8002ba50u);W(1,0x80090000u);
AT(0x8002ba54u);W(1,R(1)+R(2));
AT(0x8002ba58u);L(3,readmem(h,(R(1)+0xfffff91cu),4));
AT(0x8002ba5cu);W(4,R(4)&0x00000fffu);
AT(0x8002ba60u);W(2,R(3)<<2);
AT(0x8002ba64u);W(2,R(2)+R(3));
AT(0x8002ba68u);W(2,R(2)<<5);
AT(0x8002ba6cu);W(2,(int32_t)(R(2))>>16);
AT(0x8002ba70u);W(5,R(5)-R(2));
AT(0x8002ba74u);W(2,R(6)<<2);
AT(0x8002ba78u);W(2,R(2)+R(6));
AT(0x8002ba7cu);W(2,R(2)<<2);
AT(0x8002ba80u);W(3,(int32_t)(R(4))<2048);
AT(0x8002ba84u);W(1,0x80100000u);
AT(0x8002ba88u);W(1,R(1)+R(2));
AT(0x8002ba8cu);L(7,readmem(h,(R(1)+0x00001d9eu),2));
AT(0x8002ba90u);{uint32_t dest=(R(3)!=R(0))?0x8002baa0u:0x8002ba98u;W(0,0x8002ba98u);
AT(0x8002ba94u);W(2,R(4)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002baccu:{
AT(0x8002baccu);{uint32_t dest=0x80047758u;W(31,0x8002bad4u);
AT(0x8002bad0u);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bc10u:{
AT(0x8002bc10u);pc_store_sxy(h,(R(2)+0x00000000u),12);T();
AT(0x8002bc14u);W(2,R(29)+0x00000018u);
AT(0x8002bc18u);pc_store_sxy(h,(R(2)+0x00000000u),13);T();
AT(0x8002bc1cu);W(2,R(29)+0x00000024u);
AT(0x8002bc20u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002bc24u);L(2,(int16_t)readmem(h,(R(29)+0x00000012u),2));
AT(0x8002bc28u);L(3,(int16_t)readmem(h,(R(29)+0x0000001au),2));
AT(0x8002bc2cu);W(0,R(0)<<0);
AT(0x8002bc30u);W(2,R(2)-R(3));
AT(0x8002bc34u);md(h,R(5),R(2),1,0);
AT(0x8002bc38u);W(8,0x800a0000u);
AT(0x8002bc3cu);L(8,readmem(h,(R(8)+0xffffe888u),4));
AT(0x8002bc40u);W(0,R(0)<<0);
AT(0x8002bc44u);W(2,R(8)+0x00000028u);
AT(0x8002bc48u);W(1,0x800a0000u);
AT(0x8002bc4cu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002bc50u);W(3,h->lo);
AT(0x8002bc54u);W(2,R(0)+0x00000009u);
AT(0x8002bc58u);writemem(h,(R(8)+0x00000003u),R(2),1);T();
AT(0x8002bc5cu);md(h,R(3),R(4),1,1);
AT(0x8002bc60u);{uint32_t dest=(R(4)!=R(0))?0x8002bc6cu:0x8002bc68u;W(0,0x8002bc68u);
AT(0x8002bc64u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bc80u:{
AT(0x8002bc80u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x8002bc84u;return 1;
}
case 0x8002bcb0u:{
AT(0x8002bcb0u);W(2,0x800a0000u);
AT(0x8002bcb4u);L(2,(int16_t)readmem(h,(R(2)+0xffffe748u),2));
AT(0x8002bcb8u);W(0,R(0)<<0);
AT(0x8002bcbcu);W(3,R(2)+R(0));
AT(0x8002bcc0u);W(2,(int32_t)(R(2))<113);
AT(0x8002bcc4u);{uint32_t dest=(R(2)!=R(0))?0x8002bcd0u:0x8002bcccu;W(0,0x8002bcccu);
AT(0x8002bcc8u);W(2,R(0)+0x00000080u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bd1cu:{
AT(0x8002bd1cu);W(3,R(11)&0x00001800u);
AT(0x8002bd20u);{uint32_t dest=(R(3)==R(0))?0x8002bdc8u:0x8002bd28u;W(0,0x8002bd28u);
AT(0x8002bd24u);W(2,R(0)+0x0000002eu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bd70u:{
AT(0x8002bd70u);W(2,R(10)<<16);
AT(0x8002bd74u);W(2,(int32_t)(R(2))>>16);
AT(0x8002bd78u);W(3,R(2)<<2);
AT(0x8002bd7cu);W(3,R(3)+R(2));
AT(0x8002bd80u);W(3,R(3)<<2);
AT(0x8002bd84u);W(1,0x80100000u);
AT(0x8002bd88u);W(1,R(1)+R(3));
AT(0x8002bd8cu);L(2,readmem(h,(R(1)+0x00001d98u),2));
AT(0x8002bd90u);{uint32_t dest=0x8002bdf0u;W(0,0x8002bd98u);
AT(0x8002bd94u);W(2,R(2)&0x0000ff9fu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002be04u:{
AT(0x8002be04u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002be08u);W(0,R(0)<<0);
AT(0x8002be0cu);W(2,R(2)+R(5));
AT(0x8002be10u);writemem(h,(R(8)+0x00000008u),R(2),2);T();
AT(0x8002be14u);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002be18u);W(0,R(0)<<0);
AT(0x8002be1cu);writemem(h,(R(8)+0x0000000au),R(2),2);T();
AT(0x8002be20u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002be24u);W(0,R(0)<<0);
AT(0x8002be28u);W(2,R(2)-R(5));
AT(0x8002be2cu);writemem(h,(R(8)+0x00000010u),R(2),2);T();
AT(0x8002be30u);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002be34u);W(0,R(0)<<0);
AT(0x8002be38u);writemem(h,(R(8)+0x00000012u),R(2),2);T();
AT(0x8002be3cu);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002be40u);W(0,R(0)<<0);
AT(0x8002be44u);W(2,R(2)+R(5));
AT(0x8002be48u);writemem(h,(R(8)+0x00000018u),R(2),2);T();
AT(0x8002be4cu);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002be50u);W(0,R(0)<<0);
AT(0x8002be54u);writemem(h,(R(8)+0x0000001au),R(2),2);T();
AT(0x8002be58u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002be5cu);{uint32_t dest=0x8002bec4u;W(0,0x8002be64u);
AT(0x8002be60u);W(2,R(2)-R(5));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bfc0u:{
AT(0x8002bfc0u);W(2,0x800a0000u);
AT(0x8002bfc4u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002bfc8u);W(3,0x800a0000u);
AT(0x8002bfccu);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002bfd0u);W(29,R(29)+0xffffff88u);
AT(0x8002bfd4u);writemem(h,(R(29)+0x00000064u),R(17),4);T();
AT(0x8002bfd8u);W(17,R(4)+R(0));
AT(0x8002bfdcu);writemem(h,(R(29)+0x00000070u),R(20),4);T();
AT(0x8002bfe0u);W(20,R(5)+R(0));
AT(0x8002bfe4u);writemem(h,(R(29)+0x00000074u),R(31),4);T();
AT(0x8002bfe8u);writemem(h,(R(29)+0x0000006cu),R(19),4);T();
AT(0x8002bfecu);writemem(h,(R(29)+0x00000068u),R(18),4);T();
AT(0x8002bff0u);W(2,R(2)<R(3));
AT(0x8002bff4u);{uint32_t dest=(R(2)==R(0))?0x8002c620u:0x8002bffcu;W(0,0x8002bffcu);
AT(0x8002bff8u);writemem(h,(R(29)+0x00000060u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c10cu:{
AT(0x8002c10cu);W(2,0x80100000u);
AT(0x8002c110u);L(2,readmem(h,(R(2)+0x00001005u),1));
AT(0x8002c114u);{uint32_t dest=0x8002c148u;W(0,0x8002c11cu);
AT(0x8002c118u);W(2,R(2)+0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c148u:{
AT(0x8002c148u);writemem(h,(R(29)+0x00000022u),R(2),1);T();
AT(0x8002c14cu);writemem(h,(R(29)+0x00000021u),R(2),1);T();
AT(0x8002c150u);{uint32_t dest=0x8002c1a8u;W(0,0x8002c158u);
AT(0x8002c154u);writemem(h,(R(29)+0x00000020u),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c1a8u:{
AT(0x8002c1a8u);L(2,readmem(h,(R(29)+0x00000020u),1));
AT(0x8002c1acu);L(3,readmem(h,(R(29)+0x00000021u),1));
AT(0x8002c1b0u);L(4,readmem(h,(R(29)+0x00000022u),1));
AT(0x8002c1b4u);W(2,R(2)+R(3));
AT(0x8002c1b8u);W(2,R(2)+R(4));
AT(0x8002c1bcu);md(h,R(2),R(18),1,0);
AT(0x8002c1c0u);L(2,readmem(h,(R(29)+0x0000004cu),4));
AT(0x8002c1c4u);W(13,h->lo);
AT(0x8002c1c8u);{uint32_t dest=((int32_t)(R(2))>0)?0x8002c1d8u:0x8002c1d0u;W(0,0x8002c1d0u);
AT(0x8002c1ccu);W(16,(int32_t)(R(13))>>17);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c208u:{
AT(0x8002c208u);W(1,R(0)+0xffffffffu);
AT(0x8002c20cu);{uint32_t dest=(R(2)!=R(1))?0x8002c220u:0x8002c214u;W(0,0x8002c214u);
AT(0x8002c210u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c22cu:{
AT(0x8002c22cu);L(3,(int16_t)readmem(h,(R(17)+0x00000014u),2));
AT(0x8002c230u);W(4,0x800a0000u);
AT(0x8002c234u);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c4u),2));
AT(0x8002c238u);L(2,(int16_t)readmem(h,(R(17)+0x00000016u),2));
AT(0x8002c23cu);W(5,0x800a0000u);
AT(0x8002c240u);L(5,(int16_t)readmem(h,(R(5)+0xffffe8cau),2));
AT(0x8002c244u);W(4,R(3)-R(4));
AT(0x8002c248u);{uint32_t dest=0x8009d5b4u;W(31,0x8002c250u);
AT(0x8002c24cu);W(5,R(2)-R(5));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c374u:{
AT(0x8002c374u);L(2,(int16_t)readmem(h,(R(20)+0x00000006u),2));
AT(0x8002c378u);W(0,R(0)<<0);
AT(0x8002c37cu);md(h,R(18),R(2),1,0);
AT(0x8002c380u);L(2,(int16_t)readmem(h,(R(20)+0x00000002u),2));
AT(0x8002c384u);W(0,R(0)<<0);
AT(0x8002c388u);W(5,R(2)<<2);
AT(0x8002c38cu);W(5,R(5)+R(2));
AT(0x8002c390u);W(5,R(5)<<2);
AT(0x8002c394u);W(2,0x80100000u);
AT(0x8002c398u);W(2,R(2)+0x00001d90u);
AT(0x8002c39cu);W(5,R(5)+R(2));
AT(0x8002c3a0u);L(8,readmem(h,(R(5)+0x00000010u),2));
AT(0x8002c3a4u);W(3,h->lo);
AT(0x8002c3a8u);L(2,readmem(h,(R(17)+0x00000014u),2));
AT(0x8002c3acu);W(18,(int32_t)(R(3))>>8);
AT(0x8002c3b0u);md(h,R(8),R(18),1,0);
AT(0x8002c3b4u);W(3,0x800a0000u);
AT(0x8002c3b8u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002c3bcu);L(7,readmem(h,(R(5)+0x0000000eu),2));
AT(0x8002c3c0u);W(2,R(2)-R(3));
AT(0x8002c3c4u);writemem(h,(R(29)+0x00000028u),R(2),2);T();
AT(0x8002c3c8u);writemem(h,(R(29)+0x00000030u),R(2),2);T();
AT(0x8002c3ccu);L(2,readmem(h,(R(17)+0x00000016u),2));
AT(0x8002c3d0u);W(3,0x800a0000u);
AT(0x8002c3d4u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002c3d8u);W(0,R(0)<<0);
AT(0x8002c3dcu);W(2,R(2)-R(3));
AT(0x8002c3e0u);writemem(h,(R(29)+0x0000002cu),R(2),2);T();
AT(0x8002c3e4u);writemem(h,(R(29)+0x00000034u),R(2),2);T();
AT(0x8002c3e8u);W(6,h->lo);
AT(0x8002c3ecu);L(2,readmem(h,(R(17)+0x00000018u),2));
AT(0x8002c3f0u);W(3,0x800a0000u);
AT(0x8002c3f4u);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002c3f8u);md(h,R(7),R(18),1,0);
AT(0x8002c3fcu);W(2,R(2)-R(3));
AT(0x8002c400u);W(3,R(29)+0x00000028u);
AT(0x8002c404u);W(4,(int32_t)(R(6))>>16);
AT(0x8002c408u);W(19,R(19)-R(4));
AT(0x8002c40cu);W(2,R(2)-R(19));
AT(0x8002c410u);W(6,(int32_t)(R(6))>>15);
AT(0x8002c414u);writemem(h,(R(29)+0x0000002au),R(2),2);T();
AT(0x8002c418u);W(2,R(2)-R(6));
AT(0x8002c41cu);writemem(h,(R(29)+0x00000032u),R(2),2);T();
AT(0x8002c420u);W(2,R(29)+0x00000030u);
AT(0x8002c424u);W(9,h->lo);
AT(0x8002c428u);W(4,(int32_t)(R(9))>>16);
AT(0x8002c42cu);gte_write(h,0,0,readmem(h,(R(3)+0x00000000u),4));T();
AT(0x8002c430u);gte_write(h,1,0,readmem(h,(R(3)+0x00000004u),4));T();
AT(0x8002c434u);gte_write(h,2,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002c438u);gte_write(h,3,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002c43cu);gte_write(h,4,0,readmem(h,(R(3)+0x00000000u),4));T();
AT(0x8002c440u);gte_write(h,5,0,readmem(h,(R(3)+0x00000004u),4));T();
AT(0x8002c444u);W(0,R(0)<<0);
AT(0x8002c448u);W(0,R(0)<<0);
AT(0x8002c44cu);gte_cmd(h,0x00280030u);T();
AT(0x8002c450u);W(2,R(29)+0x00000038u);
AT(0x8002c454u);pc_store_sxy(h,(R(2)+0x00000000u),12);T();
AT(0x8002c458u);W(2,R(29)+0x00000040u);
AT(0x8002c45cu);pc_store_sxy(h,(R(2)+0x00000000u),13);T();
AT(0x8002c460u);L(2,(int16_t)readmem(h,(R(29)+0x0000003au),2));
AT(0x8002c464u);L(3,(int16_t)readmem(h,(R(29)+0x00000042u),2));
AT(0x8002c468u);W(0,R(0)<<0);
AT(0x8002c46cu);W(2,R(2)-R(3));
AT(0x8002c470u);md(h,R(4),R(2),1,0);
AT(0x8002c474u);W(2,h->lo);
AT(0x8002c478u);W(0,R(0)<<0);
AT(0x8002c47cu);W(0,R(0)<<0);
AT(0x8002c480u);md(h,R(2),R(6),1,1);
AT(0x8002c484u);{uint32_t dest=(R(6)!=R(0))?0x8002c490u:0x8002c48cu;W(0,0x8002c48cu);
AT(0x8002c488u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c4a4u:{
AT(0x8002c4a4u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x8002c4a8u;return 1;
}
case 0x8002c664u:{
AT(0x8002c664u);L(31,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002c668u);W(29,R(29)+0x00000018u);
AT(0x8002c66cu);{uint32_t dest=R(31);W(0,0x8002c674u);
AT(0x8002c670u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c6e4u:{
AT(0x8002c6e4u);L(3,readmem(h,(R(16)+0x0000001eu),2));
AT(0x8002c6e8u);W(0,R(0)<<0);
AT(0x8002c6ecu);W(3,R(3)-R(2));
AT(0x8002c6f0u);W(3,R(3)&0x00000fffu);
AT(0x8002c6f4u);W(3,R(3)+0x00000040u);
AT(0x8002c6f8u);W(3,R(3)&0x00000fffu);
AT(0x8002c6fcu);W(3,R(3)>>9);
AT(0x8002c700u);W(2,R(3)<<1);
AT(0x8002c704u);W(2,R(2)+R(17));
AT(0x8002c708u);W(3,(int32_t)(R(3))<5);
AT(0x8002c70cu);L(4,readmem(h,(R(2)+0x00000002u),2));
AT(0x8002c710u);{uint32_t dest=(R(3)!=R(0))?0x8002c738u:0x8002c718u;W(0,0x8002c718u);
AT(0x8002c714u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c750u:{
AT(0x8002c750u);L(31,readmem(h,(R(29)+0x00000018u),4));
AT(0x8002c754u);L(17,readmem(h,(R(29)+0x00000014u),4));
AT(0x8002c758u);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002c75cu);W(29,R(29)+0x00000020u);
AT(0x8002c760u);{uint32_t dest=R(31);W(0,0x8002c768u);
AT(0x8002c764u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c864u:{
AT(0x8002c864u);W(4,R(29)+0x00000010u);
AT(0x8002c868u);W(16,R(29)+0x00000028u);
AT(0x8002c86cu);writemem(h,(R(29)+0x00000010u),R(0),2);T();
AT(0x8002c870u);L(2,readmem(h,(R(21)+0x0000001eu),2));
AT(0x8002c874u);W(5,R(16)+R(0));
AT(0x8002c878u);writemem(h,(R(29)+0x00000014u),R(0),2);T();
AT(0x8002c87cu);{uint32_t dest=0x8006e8acu;W(31,0x8002c884u);
AT(0x8002c880u);writemem(h,(R(29)+0x00000012u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c8acu:{
AT(0x8002c8acu);W(20,R(29)+0x00000048u);
AT(0x8002c8b0u);gte_write(h,0,0,readmem(h,(R(20)+0x00000000u),4));T();
AT(0x8002c8b4u);gte_write(h,1,0,readmem(h,(R(20)+0x00000004u),4));T();
AT(0x8002c8b8u);W(0,R(0)<<0);
AT(0x8002c8bcu);W(0,R(0)<<0);
AT(0x8002c8c0u);gte_cmd(h,0x00486012u);T();
AT(0x8002c8c4u);L(12,gte_read(h,9,0));
AT(0x8002c8c8u);L(13,gte_read(h,10,0));
AT(0x8002c8ccu);L(14,gte_read(h,11,0));
AT(0x8002c8d0u);writemem(h,(R(20)+0x00000000u),R(12),2);T();
AT(0x8002c8d4u);writemem(h,(R(20)+0x00000002u),R(13),2);T();
AT(0x8002c8d8u);writemem(h,(R(20)+0x00000004u),R(14),2);T();
AT(0x8002c8dcu);W(18,R(29)+0x00000050u);
AT(0x8002c8e0u);gte_write(h,0,0,readmem(h,(R(18)+0x00000000u),4));T();
AT(0x8002c8e4u);gte_write(h,1,0,readmem(h,(R(18)+0x00000004u),4));T();
AT(0x8002c8e8u);W(0,R(0)<<0);
AT(0x8002c8ecu);W(0,R(0)<<0);
AT(0x8002c8f0u);gte_cmd(h,0x00486012u);T();
AT(0x8002c8f4u);L(12,gte_read(h,9,0));
AT(0x8002c8f8u);L(13,gte_read(h,10,0));
AT(0x8002c8fcu);L(14,gte_read(h,11,0));
AT(0x8002c900u);writemem(h,(R(18)+0x00000000u),R(12),2);T();
AT(0x8002c904u);writemem(h,(R(18)+0x00000002u),R(13),2);T();
AT(0x8002c908u);writemem(h,(R(18)+0x00000004u),R(14),2);T();
AT(0x8002c90cu);W(16,R(29)+0x00000058u);
AT(0x8002c910u);gte_write(h,0,0,readmem(h,(R(16)+0x00000000u),4));T();
AT(0x8002c914u);gte_write(h,1,0,readmem(h,(R(16)+0x00000004u),4));T();
AT(0x8002c918u);W(0,R(0)<<0);
AT(0x8002c91cu);W(0,R(0)<<0);
AT(0x8002c920u);gte_cmd(h,0x00486012u);T();
AT(0x8002c924u);L(12,gte_read(h,9,0));
AT(0x8002c928u);L(13,gte_read(h,10,0));
AT(0x8002c92cu);L(14,gte_read(h,11,0));
AT(0x8002c930u);writemem(h,(R(16)+0x00000000u),R(12),2);T();
AT(0x8002c934u);writemem(h,(R(16)+0x00000002u),R(13),2);T();
AT(0x8002c938u);writemem(h,(R(16)+0x00000004u),R(14),2);T();
AT(0x8002c93cu);W(17,R(29)+0x00000060u);
AT(0x8002c940u);gte_write(h,0,0,readmem(h,(R(17)+0x00000000u),4));T();
AT(0x8002c944u);gte_write(h,1,0,readmem(h,(R(17)+0x00000004u),4));T();
AT(0x8002c948u);W(0,R(0)<<0);
AT(0x8002c94cu);W(0,R(0)<<0);
AT(0x8002c950u);gte_cmd(h,0x00486012u);T();
AT(0x8002c954u);L(12,gte_read(h,9,0));
AT(0x8002c958u);L(13,gte_read(h,10,0));
AT(0x8002c95cu);L(14,gte_read(h,11,0));
AT(0x8002c960u);writemem(h,(R(17)+0x00000000u),R(12),2);T();
AT(0x8002c964u);writemem(h,(R(17)+0x00000002u),R(13),2);T();
AT(0x8002c968u);writemem(h,(R(17)+0x00000004u),R(14),2);T();
AT(0x8002c96cu);{uint32_t dest=0x8006e4ecu;W(31,0x8002c974u);
AT(0x8002c970u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cac4u:{
AT(0x8002cac4u);W(2,0x80100000u);
AT(0x8002cac8u);L(2,readmem(h,(R(2)+0x00001005u),1));
AT(0x8002caccu);{uint32_t dest=0x8002cb00u;W(0,0x8002cad4u);
AT(0x8002cad0u);W(2,R(2)+0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cb00u:{
AT(0x8002cb00u);writemem(h,(R(7)+0x00000004u),R(2),1);T();
AT(0x8002cb04u);writemem(h,(R(7)+0x00000005u),R(2),1);T();
AT(0x8002cb08u);{uint32_t dest=0x8002cb4cu;W(0,0x8002cb10u);
AT(0x8002cb0cu);writemem(h,(R(7)+0x00000006u),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cb68u:{
AT(0x8002cb68u);W(2,R(2)+R(19));
AT(0x8002cb6cu);W(2,R(2)<<2);
AT(0x8002cb70u);W(1,0x80100000u);
AT(0x8002cb74u);W(1,R(1)+R(2));
AT(0x8002cb78u);L(2,readmem(h,(R(1)+0x00001d98u),2));
AT(0x8002cb7cu);W(0,R(0)<<0);
AT(0x8002cb80u);W(2,R(2)&0x0000ff9fu);
AT(0x8002cb84u);{uint32_t dest=0x8002cc00u;W(0,0x8002cb8cu);
AT(0x8002cb88u);W(2,R(2)|0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cbe0u:{
AT(0x8002cbe0u);W(2,R(0)+0x0000002cu);
AT(0x8002cbe4u);writemem(h,(R(7)+0x00000007u),R(2),1);T();
AT(0x8002cbe8u);W(2,R(19)<<2);
AT(0x8002cbecu);W(2,R(2)+R(19));
AT(0x8002cbf0u);W(2,R(2)<<2);
AT(0x8002cbf4u);W(1,0x80100000u);
AT(0x8002cbf8u);W(1,R(1)+R(2));
AT(0x8002cbfcu);L(2,readmem(h,(R(1)+0x00001d98u),2));
h->pc=0x8002cc00u;return 1;
}
case 0x8002cda8u:{
AT(0x8002cda8u);L(2,(int16_t)readmem(h,(R(5)+0x00000002u),2));
AT(0x8002cdacu);W(0,R(0)<<0);
AT(0x8002cdb0u);W(3,R(2)<<2);
AT(0x8002cdb4u);W(3,R(3)+R(2));
AT(0x8002cdb8u);W(3,R(3)<<2);
AT(0x8002cdbcu);W(1,0x80100000u);
AT(0x8002cdc0u);W(1,R(1)+R(3));
AT(0x8002cdc4u);L(3,readmem(h,(R(1)+0x00001d90u),4));
AT(0x8002cdc8u);W(0,R(0)<<0);
AT(0x8002cdccu);{uint32_t dest=(R(3)==R(0))?0x8002d42cu:0x8002cdd4u;W(0,0x8002cdd4u);
AT(0x8002cdd0u);W(21,R(2)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ce20u:{
AT(0x8002ce20u);L(2,readmem(h,(R(18)+0x00000018u),2));
h->pc=0x8002ce24u;return 1;
}
case 0x8002ceecu:{
AT(0x8002ceecu);W(2,R(6)&0x00000100u);
AT(0x8002cef0u);{uint32_t dest=(R(2)==R(0))?0x8002cf38u:0x8002cef8u;W(0,0x8002cef8u);
AT(0x8002cef4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cf38u:{
AT(0x8002cf38u);W(11,0x800a0000u);
AT(0x8002cf3cu);W(11,R(11)+0xffffe84cu);
AT(0x8002cf40u);gte_write(h,6,0,readmem(h,(R(11)+0x00000000u),4));T();
AT(0x8002cf44u);L(2,readmem(h,(R(29)+0x00000074u),4));
AT(0x8002cf48u);W(0,R(0)<<0);
AT(0x8002cf4cu);W(2,R(2)<<1);
AT(0x8002cf50u);gte_write(h,8,0,R(2));T();
AT(0x8002cf54u);W(0,R(0)<<0);
AT(0x8002cf58u);W(0,R(0)<<0);
AT(0x8002cf5cu);gte_cmd(h,0x00780010u);T();
AT(0x8002cf60u);W(2,R(29)+0x00000068u);
AT(0x8002cf64u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002cf68u);W(5,0x800a0000u);
AT(0x8002cf6cu);W(5,R(5)+0xffffe84cu);
AT(0x8002cf70u);L(2,merge_load(h,(R(29)+0x0000006bu),R(2),2,1));
AT(0x8002cf74u);L(2,merge_load(h,(R(29)+0x00000068u),R(2),2,0));
AT(0x8002cf78u);W(0,R(0)<<0);
AT(0x8002cf7cu);merge_store(h,(R(5)+0x00000003u),R(2),1);T();
AT(0x8002cf80u);merge_store(h,(R(5)+0x00000000u),R(2),0);T();
AT(0x8002cf84u);W(3,R(21)<<16);
h->pc=0x8002cf88u;return 1;
}
case 0x8002cfd4u:{
AT(0x8002cfd4u);W(2,R(6)&0x00000800u);
AT(0x8002cfd8u);{uint32_t dest=(R(2)!=R(0))?0x8002cfe8u:0x8002cfe0u;W(0,0x8002cfe0u);
AT(0x8002cfdcu);W(2,R(3)&0x0000ff9fu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d0f4u:{
AT(0x8002d0f4u);L(2,readmem(h,(R(9)+0x00000022u),2));
AT(0x8002d0f8u);W(0,R(0)<<0);
AT(0x8002d0fcu);writemem(h,(R(8)+0x00000002u),R(2),2);T();
AT(0x8002d100u);L(2,readmem(h,(R(9)+0x00000022u),2));
AT(0x8002d104u);W(7,R(7)+0x00000002u);
AT(0x8002d108u);writemem(h,(R(8)+0x0000000au),R(2),2);T();
AT(0x8002d10cu);W(2,R(7)<0x00000009u);
AT(0x8002d110u);{uint32_t dest=(R(2)!=R(0))?0x8002d0f4u:0x8002d118u;W(0,0x8002d118u);
AT(0x8002d114u);W(8,R(8)+0x00000010u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d158u:{
AT(0x8002d158u);{uint32_t dest=0x8006e6ccu;W(31,0x8002d160u);
AT(0x8002d15cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d210u:{
AT(0x8002d210u);{uint32_t dest=0x8006e4ecu;W(31,0x8002d218u);
AT(0x8002d214u);W(17,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d31cu:{
AT(0x8002d31cu);W(5,0x800a0000u);
AT(0x8002d320u);W(5,R(5)+0x00000448u);
AT(0x8002d324u);W(2,R(5)+0x00000020u);
AT(0x8002d328u);writemem(h,(R(29)+0x00000010u),R(2),4);T();
AT(0x8002d32cu);W(6,R(5)+0x00000008u);
AT(0x8002d330u);{uint32_t dest=0x8002fd7cu;W(31,0x8002d338u);
AT(0x8002d334u);W(7,R(5)+0x00000018u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d3acu:{
AT(0x8002d3acu);W(5,0x800a0000u);
AT(0x8002d3b0u);W(5,R(5)+0x00000468u);
AT(0x8002d3b4u);W(2,R(5)+0x00000020u);
AT(0x8002d3b8u);writemem(h,(R(29)+0x00000010u),R(2),4);T();
AT(0x8002d3bcu);W(6,R(5)+0x00000008u);
AT(0x8002d3c0u);{uint32_t dest=0x8002fd7cu;W(31,0x8002d3c8u);
AT(0x8002d3c4u);W(7,R(5)+0x00000018u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d42cu:{
AT(0x8002d42cu);L(31,readmem(h,(R(29)+0x000000b0u),4));
AT(0x8002d430u);L(21,readmem(h,(R(29)+0x000000acu),4));
AT(0x8002d434u);L(20,readmem(h,(R(29)+0x000000a8u),4));
AT(0x8002d438u);L(19,readmem(h,(R(29)+0x000000a4u),4));
AT(0x8002d43cu);L(18,readmem(h,(R(29)+0x000000a0u),4));
AT(0x8002d440u);L(17,readmem(h,(R(29)+0x0000009cu),4));
AT(0x8002d444u);L(16,readmem(h,(R(29)+0x00000098u),4));
AT(0x8002d448u);W(29,R(29)+0x000000b8u);
AT(0x8002d44cu);{uint32_t dest=R(31);W(0,0x8002d454u);
AT(0x8002d450u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d4b0u:{
AT(0x8002d4b0u);W(21,R(0)+0x00000003u);
AT(0x8002d4b4u);W(17,R(3)-R(2));
AT(0x8002d4b8u);W(24,R(17)+R(0));
AT(0x8002d4bcu);W(16,R(3)+R(2));
AT(0x8002d4c0u);W(15,R(16)+R(0));
AT(0x8002d4c4u);W(7,R(5)-R(2));
AT(0x8002d4c8u);W(14,R(7)+R(0));
AT(0x8002d4ccu);W(25,R(5)+R(2));
AT(0x8002d4d0u);W(13,R(25)+R(0));
AT(0x8002d4d4u);W(11,R(29)+0x00000020u);
AT(0x8002d4d8u);L(2,(int16_t)readmem(h,(R(4)+0x00000056u),2));
AT(0x8002d4dcu);W(3,R(6)+R(0));
AT(0x8002d4e0u);writemem(h,(R(29)+0x0000001au),R(3),2);T();
AT(0x8002d4e4u);writemem(h,(R(29)+0x00000012u),R(3),2);T();
AT(0x8002d4e8u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002d4f4u:0x8002d4f0u;W(0,0x8002d4f0u);
AT(0x8002d4ecu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d50cu:{
AT(0x8002d50cu);W(2,(int32_t)(R(9))<2);
AT(0x8002d510u);{uint32_t dest=(R(2)==R(0))?0x8002d528u:0x8002d518u;W(0,0x8002d518u);
AT(0x8002d514u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d534u:{
AT(0x8002d534u);{uint32_t dest=(R(9)==R(21))?0x8002d5acu:0x8002d53cu;W(0,0x8002d53cu);
AT(0x8002d538u);W(2,R(29)+0x00000018u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d560u:{
AT(0x8002d560u);W(2,R(29)+0x00000018u);
h->pc=0x8002d564u;return 1;
}
case 0x8002d584u:{
AT(0x8002d584u);writemem(h,(R(2)+0x00000004u),R(25),2);T();
AT(0x8002d588u);writemem(h,(R(2)+0xfffffffcu),R(25),2);T();
AT(0x8002d58cu);W(6,R(6)+0xfffffffeu);
AT(0x8002d590u);{uint32_t dest=((int32_t)(R(6))>=0)?0x8002d584u:0x8002d598u;W(0,0x8002d598u);
AT(0x8002d594u);W(2,R(2)+0xfffffff0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d5c0u:{
AT(0x8002d5c0u);writemem(h,(R(29)+0x0000001cu),R(14),2);T();
h->pc=0x8002d5c4u;return 1;
}
case 0x8002d5e4u:{
AT(0x8002d5e4u);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x8002d5e8u);W(3,0x800a0000u);
AT(0x8002d5ecu);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002d5f0u);W(0,R(0)<<0);
AT(0x8002d5f4u);W(2,R(2)-R(3));
AT(0x8002d5f8u);writemem(h,(R(4)+0x00000000u),R(2),2);T();
AT(0x8002d5fcu);L(2,readmem(h,(R(5)+0x00000002u),2));
AT(0x8002d600u);W(3,0x800a0000u);
AT(0x8002d604u);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002d608u);W(0,R(0)<<0);
AT(0x8002d60cu);W(2,R(2)-R(3));
AT(0x8002d610u);writemem(h,(R(4)+0x00000002u),R(2),2);T();
AT(0x8002d614u);L(2,readmem(h,(R(5)+0x00000004u),2));
AT(0x8002d618u);W(3,0x800a0000u);
AT(0x8002d61cu);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002d620u);W(0,R(0)<<0);
AT(0x8002d624u);W(2,R(2)-R(3));
AT(0x8002d628u);writemem(h,(R(4)+0x00000004u),R(2),2);T();
AT(0x8002d62cu);gte_write(h,0,0,readmem(h,(R(4)+0x00000000u),4));T();
AT(0x8002d630u);gte_write(h,1,0,readmem(h,(R(4)+0x00000004u),4));T();
AT(0x8002d634u);W(0,R(0)<<0);
AT(0x8002d638u);W(0,R(0)<<0);
AT(0x8002d63cu);gte_cmd(h,0x00180001u);T();
AT(0x8002d640u);pc_store_sxy(h,(R(4)+0x00000000u),14);T();
AT(0x8002d644u);L(12,gte_read(h,31,1));
AT(0x8002d648u);W(0,R(0)<<0);
AT(0x8002d64cu);writemem(h,(R(8)+0x00000000u),R(12),4);T();
AT(0x8002d650u);L(2,readmem(h,(R(29)+0x00000040u),4));
AT(0x8002d654u);W(0,R(0)<<0);
AT(0x8002d658u);W(2,R(2)&R(10));
AT(0x8002d65cu);{uint32_t dest=(R(2)!=R(0))?0x8002d73cu:0x8002d664u;W(0,0x8002d664u);
AT(0x8002d660u);W(4,R(4)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d72cu:{
AT(0x8002d72cu);W(9,R(9)+0x00000001u);
AT(0x8002d730u);W(2,(int32_t)(R(9))<4);
AT(0x8002d734u);{uint32_t dest=(R(2)!=R(0))?0x8002d504u:0x8002d73cu;W(0,0x8002d73cu);
AT(0x8002d738u);W(2,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d828u:{
AT(0x8002d828u);gte_write(h,0,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002d82cu);gte_write(h,1,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002d830u);W(0,R(0)<<0);
AT(0x8002d834u);W(0,R(0)<<0);
AT(0x8002d838u);gte_cmd(h,0x00180001u);T();
AT(0x8002d83cu);W(2,R(29)+0x00000018u);
AT(0x8002d840u);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x8002d844u);L(4,(int16_t)readmem(h,(R(4)+0x0000001cu),2));
AT(0x8002d848u);{uint32_t dest=(R(5)==R(0))?0x8002d8a4u:0x8002d850u;W(0,0x8002d850u);
AT(0x8002d84cu);W(10,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d88cu:{
AT(0x8002d88cu);{uint32_t dest=(R(2)!=R(1))?0x8002d898u:0x8002d894u;W(0,0x8002d894u);
AT(0x8002d890u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d8a8u:{
AT(0x8002d8a8u);W(9,0x800a0000u);
AT(0x8002d8acu);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002d8b0u);W(7,R(0)+0x00000040u);
AT(0x8002d8b4u);W(2,R(9)+0x00000010u);
AT(0x8002d8b8u);W(1,0x800a0000u);
AT(0x8002d8bcu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002d8c0u);writemem(h,(R(9)+0x00000003u),R(8),1);T();
AT(0x8002d8c4u);writemem(h,(R(9)+0x00000007u),R(7),1);T();
AT(0x8002d8c8u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002d8ccu);W(0,R(0)<<0);
AT(0x8002d8d0u);W(2,R(2)-R(10));
AT(0x8002d8d4u);writemem(h,(R(9)+0x00000008u),R(2),2);T();
AT(0x8002d8d8u);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002d8dcu);W(5,0x00ff0000u);
AT(0x8002d8e0u);writemem(h,(R(9)+0x0000000au),R(2),2);T();
AT(0x8002d8e4u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002d8e8u);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002d8ecu);W(2,R(2)+R(10));
AT(0x8002d8f0u);writemem(h,(R(9)+0x0000000cu),R(2),2);T();
AT(0x8002d8f4u);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002d8f8u);W(5,R(5)|0x0000ffffu);
AT(0x8002d8fcu);writemem(h,(R(9)+0x00000004u),R(12),1);T();
AT(0x8002d900u);writemem(h,(R(9)+0x00000005u),R(13),1);T();
AT(0x8002d904u);writemem(h,(R(9)+0x00000006u),R(11),1);T();
AT(0x8002d908u);W(4,0x800a0000u);
AT(0x8002d90cu);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002d910u);W(6,0xff000000u);
AT(0x8002d914u);writemem(h,(R(9)+0x0000000eu),R(2),2);T();
AT(0x8002d918u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002d91cu);W(3,R(3)&R(6));
AT(0x8002d920u);W(2,R(2)&R(5));
AT(0x8002d924u);W(3,R(3)|R(2));
AT(0x8002d928u);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002d92cu);W(3,R(9)&R(5));
AT(0x8002d930u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002d934u);W(9,0x800a0000u);
AT(0x8002d938u);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002d93cu);W(2,R(2)&R(6));
AT(0x8002d940u);W(2,R(2)|R(3));
AT(0x8002d944u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
AT(0x8002d948u);W(2,R(9)+0x00000010u);
AT(0x8002d94cu);W(1,0x800a0000u);
AT(0x8002d950u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002d954u);writemem(h,(R(9)+0x00000003u),R(8),1);T();
AT(0x8002d958u);writemem(h,(R(9)+0x00000007u),R(7),1);T();
AT(0x8002d95cu);L(2,readmem(h,(R(29)+0x00000018u),2));
AT(0x8002d960u);W(0,R(0)<<0);
AT(0x8002d964u);W(2,R(2)-R(10));
AT(0x8002d968u);writemem(h,(R(9)+0x00000008u),R(2),2);T();
AT(0x8002d96cu);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002d970u);W(0,R(0)<<0);
AT(0x8002d974u);writemem(h,(R(9)+0x0000000au),R(2),2);T();
AT(0x8002d978u);L(2,readmem(h,(R(29)+0x00000018u),2));
AT(0x8002d97cu);W(0,R(0)<<0);
AT(0x8002d980u);W(2,R(2)+R(10));
AT(0x8002d984u);writemem(h,(R(9)+0x0000000cu),R(2),2);T();
AT(0x8002d988u);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002d98cu);W(0,R(0)<<0);
AT(0x8002d990u);writemem(h,(R(9)+0x0000000eu),R(2),2);T();
AT(0x8002d994u);writemem(h,(R(9)+0x00000004u),R(12),1);T();
AT(0x8002d998u);writemem(h,(R(9)+0x00000005u),R(13),1);T();
AT(0x8002d99cu);writemem(h,(R(9)+0x00000006u),R(11),1);T();
AT(0x8002d9a0u);W(4,0x800a0000u);
AT(0x8002d9a4u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002d9a8u);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002d9acu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002d9b0u);W(3,R(3)&R(6));
AT(0x8002d9b4u);W(2,R(2)&R(5));
AT(0x8002d9b8u);W(3,R(3)|R(2));
AT(0x8002d9bcu);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002d9c0u);W(3,R(9)&R(5));
AT(0x8002d9c4u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002d9c8u);W(9,0x800a0000u);
AT(0x8002d9ccu);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002d9d0u);W(2,R(2)&R(6));
AT(0x8002d9d4u);W(2,R(2)|R(3));
AT(0x8002d9d8u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
AT(0x8002d9dcu);W(2,R(9)+0x00000010u);
AT(0x8002d9e0u);W(1,0x800a0000u);
AT(0x8002d9e4u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002d9e8u);writemem(h,(R(9)+0x00000003u),R(8),1);T();
AT(0x8002d9ecu);writemem(h,(R(9)+0x00000007u),R(7),1);T();
AT(0x8002d9f0u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002d9f4u);W(0,R(0)<<0);
AT(0x8002d9f8u);W(2,R(2)-R(10));
AT(0x8002d9fcu);writemem(h,(R(9)+0x00000008u),R(2),2);T();
AT(0x8002da00u);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002da04u);W(0,R(0)<<0);
AT(0x8002da08u);writemem(h,(R(9)+0x0000000au),R(2),2);T();
AT(0x8002da0cu);L(2,readmem(h,(R(29)+0x00000018u),2));
AT(0x8002da10u);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002da14u);W(2,R(2)-R(10));
AT(0x8002da18u);writemem(h,(R(9)+0x0000000cu),R(2),2);T();
AT(0x8002da1cu);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002da20u);writemem(h,(R(9)+0x00000004u),R(12),1);T();
AT(0x8002da24u);writemem(h,(R(9)+0x00000005u),R(13),1);T();
AT(0x8002da28u);writemem(h,(R(9)+0x00000006u),R(11),1);T();
AT(0x8002da2cu);W(4,0x800a0000u);
AT(0x8002da30u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002da34u);writemem(h,(R(9)+0x0000000eu),R(2),2);T();
AT(0x8002da38u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002da3cu);W(3,R(3)&R(6));
AT(0x8002da40u);W(2,R(2)&R(5));
AT(0x8002da44u);W(3,R(3)|R(2));
AT(0x8002da48u);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002da4cu);W(3,R(9)&R(5));
AT(0x8002da50u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002da54u);W(9,0x800a0000u);
AT(0x8002da58u);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002da5cu);W(2,R(2)&R(6));
AT(0x8002da60u);W(2,R(2)|R(3));
AT(0x8002da64u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
AT(0x8002da68u);W(2,R(9)+0x00000010u);
AT(0x8002da6cu);W(1,0x800a0000u);
AT(0x8002da70u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002da74u);writemem(h,(R(9)+0x00000003u),R(8),1);T();
AT(0x8002da78u);writemem(h,(R(9)+0x00000007u),R(7),1);T();
AT(0x8002da7cu);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002da80u);W(0,R(0)<<0);
AT(0x8002da84u);W(2,R(2)+R(10));
AT(0x8002da88u);writemem(h,(R(9)+0x00000008u),R(2),2);T();
AT(0x8002da8cu);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002da90u);W(0,R(0)<<0);
AT(0x8002da94u);writemem(h,(R(9)+0x0000000au),R(2),2);T();
AT(0x8002da98u);L(2,readmem(h,(R(29)+0x00000018u),2));
AT(0x8002da9cu);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002daa0u);W(2,R(2)+R(10));
AT(0x8002daa4u);writemem(h,(R(9)+0x0000000cu),R(2),2);T();
AT(0x8002daa8u);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002daacu);writemem(h,(R(9)+0x00000004u),R(12),1);T();
AT(0x8002dab0u);writemem(h,(R(9)+0x00000005u),R(13),1);T();
AT(0x8002dab4u);writemem(h,(R(9)+0x00000006u),R(11),1);T();
AT(0x8002dab8u);W(4,0x800a0000u);
AT(0x8002dabcu);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002dac0u);writemem(h,(R(9)+0x0000000eu),R(2),2);T();
AT(0x8002dac4u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002dac8u);W(3,R(3)&R(6));
AT(0x8002daccu);W(2,R(2)&R(5));
AT(0x8002dad0u);W(3,R(3)|R(2));
AT(0x8002dad4u);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002dad8u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002dadcu);W(5,R(9)&R(5));
AT(0x8002dae0u);W(2,R(2)&R(6));
AT(0x8002dae4u);W(2,R(2)|R(5));
AT(0x8002dae8u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
h->pc=0x8002daecu;return 1;
}
case 0x8002db24u:{
AT(0x8002db24u);W(2,(int32_t)(R(2))>>15);
AT(0x8002db28u);W(2,R(2)+R(3));
AT(0x8002db2cu);writemem(h,(R(2)+0x00000000u),R(0),2);T();
AT(0x8002db30u);W(2,R(4)+0x00000001u);
AT(0x8002db34u);W(4,R(2)+R(0));
AT(0x8002db38u);W(2,R(2)<<16);
AT(0x8002db3cu);W(2,(int32_t)(R(2))>>16);
AT(0x8002db40u);W(2,(int32_t)(R(2))<3);
AT(0x8002db44u);{uint32_t dest=(R(2)!=R(0))?0x8002db24u:0x8002db4cu;W(0,0x8002db4cu);
AT(0x8002db48u);W(2,R(4)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002db98u:{
AT(0x8002db98u);W(2,(int32_t)(R(2))>>15);
AT(0x8002db9cu);W(2,R(2)+R(3));
AT(0x8002dba0u);writemem(h,(R(2)+0x00000000u),R(6),2);T();
AT(0x8002dba4u);W(2,R(4)+0x00000001u);
AT(0x8002dba8u);W(4,R(2)+R(0));
AT(0x8002dbacu);W(2,R(2)<<16);
AT(0x8002dbb0u);W(2,(int32_t)(R(2))>>16);
AT(0x8002dbb4u);W(2,(int32_t)(R(2))<3);
AT(0x8002dbb8u);{uint32_t dest=(R(2)!=R(0))?0x8002db98u:0x8002dbc0u;W(0,0x8002dbc0u);
AT(0x8002dbbcu);W(2,R(4)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dcecu:{
AT(0x8002dcecu);W(4,R(29)+0x00000020u);
AT(0x8002dcf0u);W(16,0x80100000u);
AT(0x8002dcf4u);W(16,R(16)+0x000014c8u);
AT(0x8002dcf8u);W(5,R(16)+R(0));
AT(0x8002dcfcu);writemem(h,(R(29)+0x00000020u),R(0),2);T();
AT(0x8002dd00u);writemem(h,(R(29)+0x00000022u),R(0),2);T();
AT(0x8002dd04u);{uint32_t dest=0x8006e8acu;W(31,0x8002dd0cu);
AT(0x8002dd08u);writemem(h,(R(29)+0x00000024u),R(0),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dd34u:{
AT(0x8002dd34u);{uint32_t dest=0x8006e89cu;W(31,0x8002dd3cu);
AT(0x8002dd38u);W(4,R(0)+0x000000a0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dde0u:{
AT(0x8002dde0u);{uint32_t dest=0x8006e44cu;W(31,0x8002dde8u);
AT(0x8002dde4u);W(20,R(20)<<5);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002def8u:{
AT(0x8002def8u);W(4,R(16)+R(0));
AT(0x8002defcu);{uint32_t dest=0x8006e69cu;W(31,0x8002df04u);
AT(0x8002df00u);W(5,R(30)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002df90u:{
AT(0x8002df90u);L(18,readmem(h,(R(29)+0x00000164u),4));
AT(0x8002df94u);W(1,0x800a0000u);
AT(0x8002df98u);writemem(h,(R(1)+0x00000528u),R(3),2);T();
AT(0x8002df9cu);W(17,R(29)+0x00000058u);
h->pc=0x8002dfa0u;return 1;
}
case 0x8002dfccu:{
AT(0x8002dfccu);{uint32_t dest=0x8006e4ecu;W(31,0x8002dfd4u);
AT(0x8002dfd0u);W(16,(int32_t)(R(2))>>10);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e0acu:{
AT(0x8002e0acu);W(2,0x800a0000u);
AT(0x8002e0b0u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002e0b4u);W(3,0x800a0000u);
AT(0x8002e0b8u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002e0bcu);W(29,R(29)+0xffffffb0u);
AT(0x8002e0c0u);writemem(h,(R(29)+0x00000040u),R(18),4);T();
AT(0x8002e0c4u);W(18,R(4)+R(0));
AT(0x8002e0c8u);writemem(h,(R(29)+0x00000044u),R(19),4);T();
AT(0x8002e0ccu);W(19,R(5)+R(0));
AT(0x8002e0d0u);writemem(h,(R(29)+0x00000048u),R(20),4);T();
AT(0x8002e0d4u);W(20,R(6)+R(0));
AT(0x8002e0d8u);writemem(h,(R(29)+0x0000004cu),R(31),4);T();
AT(0x8002e0dcu);writemem(h,(R(29)+0x0000003cu),R(17),4);T();
AT(0x8002e0e0u);W(2,R(2)<R(3));
AT(0x8002e0e4u);{uint32_t dest=(R(2)==R(0))?0x8002e4d4u:0x8002e0ecu;W(0,0x8002e0ecu);
AT(0x8002e0e8u);writemem(h,(R(29)+0x00000038u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e1d0u:{
AT(0x8002e1d0u);{uint32_t dest=0x8006e44cu;W(31,0x8002e1d8u);
AT(0x8002e1d4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e220u:{
AT(0x8002e220u);writemem(h,(R(28)+0x00001504u),R(2),2);T();
AT(0x8002e224u);L(3,readmem(h,(R(19)+0x00000000u),2));
AT(0x8002e228u);W(0,R(0)<<0);
AT(0x8002e22cu);W(2,R(3)&0x00000200u);
AT(0x8002e230u);{uint32_t dest=(R(2)==R(0))?0x8002e248u:0x8002e238u;W(0,0x8002e238u);
AT(0x8002e234u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e270u:{
AT(0x8002e270u);W(2,R(3)+0x00000010u);
h->pc=0x8002e274u;return 1;
}
case 0x8002e32cu:{
AT(0x8002e32cu);W(1,0x800a0000u);
AT(0x8002e330u);writemem(h,(R(1)+0x0000050eu),R(2),2);T();
h->pc=0x8002e334u;return 1;
}
case 0x8002e3fcu:{
AT(0x8002e3fcu);W(2,0x800a0000u);
AT(0x8002e400u);L(2,(int16_t)readmem(h,(R(2)+0xffffe74au),2));
AT(0x8002e404u);W(0,R(0)<<0);
AT(0x8002e408u);{uint32_t dest=(R(2)!=R(0))?0x8002e438u:0x8002e410u;W(0,0x8002e410u);
AT(0x8002e40cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e464u:{
AT(0x8002e464u);{uint32_t dest=0x8006e4ecu;W(31,0x8002e46cu);
AT(0x8002e468u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e4b0u:{
AT(0x8002e4b0u);L(4,(int16_t)readmem(h,(R(28)+0x0000150cu),2));
AT(0x8002e4b4u);L(5,(int16_t)readmem(h,(R(28)+0x00001508u),2));
AT(0x8002e4b8u);L(6,(int16_t)readmem(h,(R(28)+0x00001504u),2));
AT(0x8002e4bcu);L(7,(int16_t)readmem(h,(R(28)+0x00001520u),2));
AT(0x8002e4c0u);W(2,R(29)+0x00000020u);
AT(0x8002e4c4u);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x8002e4c8u);writemem(h,(R(29)+0x00000014u),R(2),4);T();
AT(0x8002e4ccu);{uint32_t dest=0x8002a304u;W(31,0x8002e4d4u);
AT(0x8002e4d0u);writemem(h,(R(29)+0x00000018u),R(17),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e52cu:{
AT(0x8002e52cu);L(6,readmem(h,(R(17)+0x00000000u),2));
AT(0x8002e530u);W(4,0x80010000u);
AT(0x8002e534u);W(4,R(4)+0x00001cd4u);
AT(0x8002e538u);W(5,R(6)&0x0000000fu);
AT(0x8002e53cu);W(6,R(6)&0x0000fff0u);
AT(0x8002e540u);W(6,R(6)<<16);
AT(0x8002e544u);{uint32_t dest=0x80084d78u;W(31,0x8002e54cu);
AT(0x8002e548u);W(6,(int32_t)(R(6))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e584u:{
AT(0x8002e584u);W(29,R(29)+0xffffffc0u);
AT(0x8002e588u);W(2,0x800a0000u);
AT(0x8002e58cu);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002e590u);W(3,0x800a0000u);
AT(0x8002e594u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002e598u);W(6,R(5)+R(0));
AT(0x8002e59cu);writemem(h,(R(29)+0x0000003cu),R(31),4);T();
AT(0x8002e5a0u);W(2,R(2)<R(3));
AT(0x8002e5a4u);{uint32_t dest=(R(2)==R(0))?0x8002e650u:0x8002e5acu;W(0,0x8002e5acu);
AT(0x8002e5a8u);writemem(h,(R(29)+0x00000038u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e650u:{
AT(0x8002e650u);L(31,readmem(h,(R(29)+0x0000003cu),4));
AT(0x8002e654u);L(16,readmem(h,(R(29)+0x00000038u),4));
AT(0x8002e658u);W(29,R(29)+0x00000040u);
AT(0x8002e65cu);{uint32_t dest=R(31);W(0,0x8002e664u);
AT(0x8002e660u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e7f0u:{
AT(0x8002e7f0u);W(29,R(29)+0x00000028u);
AT(0x8002e7f4u);{uint32_t dest=R(31);W(0,0x8002e7fcu);
AT(0x8002e7f8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e87cu:{
AT(0x8002e87cu);L(31,readmem(h,(R(29)+0x00000028u),4));
AT(0x8002e880u);W(29,R(29)+0x00000030u);
AT(0x8002e884u);{uint32_t dest=R(31);W(0,0x8002e88cu);
AT(0x8002e888u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e90cu:{
AT(0x8002e90cu);L(6,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x8002e910u);L(7,(int16_t)readmem(h,(R(18)+0x00000016u),2));
AT(0x8002e914u);L(5,(int16_t)readmem(h,(R(18)+0x00000018u),2));
AT(0x8002e918u);L(4,readmem(h,(R(18)+0x00000056u),2));
AT(0x8002e91cu);W(2,0x800a0000u);
AT(0x8002e920u);L(2,readmem(h,(R(2)+0xffffe8c4u),2));
AT(0x8002e924u);W(3,0x800a0000u);
AT(0x8002e928u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002e92cu);W(2,R(6)-R(2));
AT(0x8002e930u);W(3,R(7)-R(3));
AT(0x8002e934u);W(4,R(4)<<16);
AT(0x8002e938u);W(4,(int32_t)(R(4))>>17);
AT(0x8002e93cu);writemem(h,(R(29)+0x00000018u),R(2),2);T();
AT(0x8002e940u);W(2,0x800a0000u);
AT(0x8002e944u);L(2,readmem(h,(R(2)+0xffffe8c6u),2));
AT(0x8002e948u);W(5,R(5)-R(4));
AT(0x8002e94cu);writemem(h,(R(29)+0x0000001cu),R(3),2);T();
AT(0x8002e950u);writemem(h,(R(28)+0x00001528u),R(6),4);T();
AT(0x8002e954u);writemem(h,(R(28)+0x0000152cu),R(7),4);T();
AT(0x8002e958u);writemem(h,(R(28)+0x00001530u),R(5),4);T();
AT(0x8002e95cu);W(2,R(5)-R(2));
AT(0x8002e960u);writemem(h,(R(29)+0x0000001au),R(2),2);T();
AT(0x8002e964u);L(3,(int16_t)readmem(h,(R(18)+0x00000048u),2));
AT(0x8002e968u);W(2,R(0)+0x00000001u);
AT(0x8002e96cu);W(1,0x800a0000u);
AT(0x8002e970u);writemem(h,(R(1)+0xffffe8d0u),R(2),4);T();
AT(0x8002e974u);{uint32_t dest=((int32_t)(R(3))<=0)?0x8002e9c4u:0x8002e97cu;W(0,0x8002e97cu);
AT(0x8002e978u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e9dcu:{
AT(0x8002e9dcu);W(1,0x800a0000u);
AT(0x8002e9e0u);writemem(h,(R(1)+0xffffe8d0u),R(0),4);T();
h->pc=0x8002e9e4u;return 1;
}
case 0x8002ea4cu:{
AT(0x8002ea4cu);writemem(h,(R(29)+0x00000020u),R(0),2);T();
AT(0x8002ea50u);L(2,(int16_t)readmem(h,(R(29)+0x00000020u),2));
AT(0x8002ea54u);W(0,R(0)<<0);
AT(0x8002ea58u);W(2,(int32_t)(R(2))<320);
h->pc=0x8002ea5cu;return 1;
}
case 0x8002ea78u:{
AT(0x8002ea78u);writemem(h,(R(29)+0x00000022u),R(0),2);T();
AT(0x8002ea7cu);L(2,(int16_t)readmem(h,(R(29)+0x00000022u),2));
AT(0x8002ea80u);W(0,R(0)<<0);
AT(0x8002ea84u);W(2,(int32_t)(R(9))<(int32_t)(R(2)));
h->pc=0x8002ea88u;return 1;
}
case 0x8002ea9cu:{
AT(0x8002ea9cu);{uint32_t dest=(R(2)==R(0))?0x8002eaacu:0x8002eaa4u;W(0,0x8002eaa4u);
AT(0x8002eaa0u);W(30,R(8)+0xfffffff7u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eac4u:{
AT(0x8002eac4u);W(3,R(3)+0x0000000fu);
h->pc=0x8002eac8u;return 1;
}
case 0x8002eaf4u:{
AT(0x8002eaf4u);W(3,R(3)+0x0000000fu);
h->pc=0x8002eaf8u;return 1;
}
case 0x8002eb30u:{
AT(0x8002eb30u);{uint32_t dest=((int32_t)(R(23))<=0)?0x8002ed50u:0x8002eb38u;W(0,0x8002eb38u);
AT(0x8002eb34u);W(12,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ed1cu:{
AT(0x8002ed1cu);L(15,readmem(h,(R(29)+0x00000030u),4));
AT(0x8002ed20u);W(0,R(0)<<0);
AT(0x8002ed24u);W(22,R(22)+R(15));
AT(0x8002ed28u);L(15,readmem(h,(R(29)+0x00000038u),4));
AT(0x8002ed2cu);W(0,R(0)<<0);
AT(0x8002ed30u);W(21,R(21)-R(15));
AT(0x8002ed34u);L(15,readmem(h,(R(29)+0x00000040u),4));
AT(0x8002ed38u);W(12,R(12)+0x00000001u);
AT(0x8002ed3cu);W(20,R(20)+R(15));
AT(0x8002ed40u);L(15,readmem(h,(R(29)+0x00000048u),4));
AT(0x8002ed44u);W(2,(int32_t)(R(12))<(int32_t)(R(23)));
AT(0x8002ed48u);{uint32_t dest=(R(2)!=R(0))?0x8002eb4cu:0x8002ed50u;W(0,0x8002ed50u);
AT(0x8002ed4cu);W(19,R(19)-R(15));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ed78u:{
AT(0x8002ed78u);L(2,readmem(h,(R(18)+0x00000004u),4));
AT(0x8002ed7cu);W(0,R(0)<<0);
AT(0x8002ed80u);{uint32_t dest=(R(2)==R(0))?0x8002eda0u:0x8002ed88u;W(0,0x8002ed88u);
AT(0x8002ed84u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eeb8u:{
AT(0x8002eeb8u);W(4,0x800a0000u);
AT(0x8002eebcu);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002eec0u);L(3,readmem(h,(R(16)+0x00000000u),4));
AT(0x8002eec4u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002eec8u);W(3,R(3)&R(18));
AT(0x8002eeccu);W(2,R(2)&R(17));
AT(0x8002eed0u);W(3,R(3)|R(2));
AT(0x8002eed4u);writemem(h,(R(16)+0x00000000u),R(3),4);T();
AT(0x8002eed8u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002eedcu);W(16,R(16)&R(17));
AT(0x8002eee0u);W(2,R(2)&R(18));
AT(0x8002eee4u);W(2,R(2)|R(16));
AT(0x8002eee8u);writemem(h,(R(4)+0x0000007cu),R(2),4);T();
h->pc=0x8002eeecu;return 1;
}
case 0x8002ef54u:{
AT(0x8002ef54u);writemem(h,(R(28)+0x0000153cu),R(16),4);T();
AT(0x8002ef58u);L(3,readmem(h,(R(28)+0x0000153cu),4));
AT(0x8002ef5cu);W(0,R(0)<<0);
AT(0x8002ef60u);L(2,readmem(h,(R(3)+0x00000014u),2));
AT(0x8002ef64u);W(1,0x800a0000u);
AT(0x8002ef68u);writemem(h,(R(1)+0x00000554u),R(2),2);T();
AT(0x8002ef6cu);L(2,readmem(h,(R(3)+0x00000016u),2));
AT(0x8002ef70u);W(1,0x800a0000u);
AT(0x8002ef74u);writemem(h,(R(1)+0x00000556u),R(2),2);T();
AT(0x8002ef78u);L(2,readmem(h,(R(3)+0x00000018u),2));
AT(0x8002ef7cu);W(1,0x800a0000u);
AT(0x8002ef80u);writemem(h,(R(1)+0x00000558u),R(2),2);T();
AT(0x8002ef84u);L(2,readmem(h,(R(3)+0x00000008u),4));
AT(0x8002ef88u);W(1,0x800a0000u);
AT(0x8002ef8cu);writemem(h,(R(1)+0x00000548u),R(2),4);T();
AT(0x8002ef90u);L(2,readmem(h,(R(3)+0x00000012u),2));
AT(0x8002ef94u);W(1,0x800a0000u);
AT(0x8002ef98u);writemem(h,(R(1)+0x00000552u),R(2),2);T();
AT(0x8002ef9cu);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x8002efa0u);W(1,0x800a0000u);
AT(0x8002efa4u);writemem(h,(R(1)+0x0000055cu),R(2),2);T();
AT(0x8002efa8u);L(2,readmem(h,(R(3)+0x0000000cu),4));
AT(0x8002efacu);W(0,R(0)<<0);
AT(0x8002efb0u);L(2,readmem(h,(R(2)+0x00000000u),2));
AT(0x8002efb4u);W(16,0x800a0000u);
AT(0x8002efb8u);W(16,R(16)+0x00000540u);
AT(0x8002efbcu);writemem(h,(R(28)+0x0000153cu),R(0),4);T();
AT(0x8002efc0u);W(1,0x800a0000u);
AT(0x8002efc4u);writemem(h,(R(1)+0x0000058cu),R(2),2);T();
AT(0x8002efc8u);L(3,readmem(h,(R(3)+0x0000001cu),2));
AT(0x8002efccu);W(2,R(0)+0x00000040u);
AT(0x8002efd0u);W(1,0x800a0000u);
AT(0x8002efd4u);writemem(h,(R(1)+0x00000596u),R(2),2);T();
AT(0x8002efd8u);W(2,R(0)+0x00000001u);
AT(0x8002efdcu);W(1,0x800a0000u);
AT(0x8002efe0u);writemem(h,(R(1)+0x0000055au),R(0),2);T();
AT(0x8002efe4u);W(1,0x800a0000u);
AT(0x8002efe8u);writemem(h,(R(1)+0x00000544u),R(2),4);T();
AT(0x8002efecu);W(1,0x800a0000u);
AT(0x8002eff0u);writemem(h,(R(1)+0x0000055eu),R(3),2);T();
h->pc=0x8002eff4u;return 1;
}
case 0x8002f05cu:{
AT(0x8002f05cu);W(4,0x800a0000u);
AT(0x8002f060u);L(4,readmem(h,(R(4)+0xffffd5a0u),4));
AT(0x8002f064u);W(0,R(0)<<0);
AT(0x8002f068u);{uint32_t dest=(R(4)==R(0))?0x8002f078u:0x8002f070u;W(0,0x8002f070u);
AT(0x8002f06cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f0acu:{
AT(0x8002f0acu);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f0b0u);W(0,R(0)<<0);
AT(0x8002f0b4u);L(4,(int16_t)readmem(h,(R(2)+0x00000004u),2));
AT(0x8002f0b8u);L(5,(int16_t)readmem(h,(R(2)+0x00000002u),2));
AT(0x8002f0bcu);L(7,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x8002f0c0u);{uint32_t dest=0x8002f394u;W(0,0x8002f0c8u);
AT(0x8002f0c4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f100u:{
AT(0x8002f100u);L(3,(int16_t)readmem(h,(R(16)+0x00000014u),2));
AT(0x8002f104u);W(4,0x800a0000u);
AT(0x8002f108u);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c4u),2));
AT(0x8002f10cu);L(2,(int16_t)readmem(h,(R(16)+0x00000016u),2));
AT(0x8002f110u);W(5,0x800a0000u);
AT(0x8002f114u);L(5,(int16_t)readmem(h,(R(5)+0xffffe8cau),2));
AT(0x8002f118u);L(17,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f11cu);W(4,R(3)-R(4));
AT(0x8002f120u);{uint32_t dest=0x8009d5b4u;W(31,0x8002f128u);
AT(0x8002f124u);W(5,R(2)-R(5));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f190u:{
AT(0x8002f190u);{uint32_t dest=0x8002bae4u;W(31,0x8002f198u);
AT(0x8002f194u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f214u:{
AT(0x8002f214u);W(4,R(4)<<16);
AT(0x8002f218u);W(4,(int32_t)(R(4))>>16);
AT(0x8002f21cu);L(7,(int16_t)readmem(h,(R(17)+0x00000000u),2));
AT(0x8002f220u);W(6,R(16)+R(0));
h->pc=0x8002f224u;return 1;
}
case 0x8002f254u:{
AT(0x8002f254u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f258u);{uint32_t dest=0x8002bfc0u;W(31,0x8002f260u);
AT(0x8002f25cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f2ccu:{
AT(0x8002f2ccu);W(2,0x80150000u);
AT(0x8002f2d0u);L(2,readmem(h,(R(2)+0x00006da0u),4));
AT(0x8002f2d4u);W(0,R(0)<<0);
AT(0x8002f2d8u);{uint32_t dest=(R(2)==R(0))?0x8002f304u:0x8002f2e0u;W(0,0x8002f2e0u);
AT(0x8002f2dcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f32cu:{
AT(0x8002f32cu);L(3,readmem(h,(R(16)+0x0000001eu),2));
AT(0x8002f330u);W(0,R(0)<<0);
AT(0x8002f334u);W(3,R(3)-R(2));
AT(0x8002f338u);W(3,R(3)&0x00000fffu);
AT(0x8002f33cu);W(3,R(3)+0x00000040u);
AT(0x8002f340u);W(3,R(3)&0x00000fffu);
AT(0x8002f344u);W(3,R(3)>>9);
AT(0x8002f348u);W(2,R(3)<<1);
AT(0x8002f34cu);W(2,R(2)+R(17));
AT(0x8002f350u);W(3,(int32_t)(R(3))<5);
AT(0x8002f354u);L(4,readmem(h,(R(2)+0x00000002u),2));
AT(0x8002f358u);{uint32_t dest=(R(3)!=R(0))?0x8002f388u:0x8002f360u;W(0,0x8002f360u);
AT(0x8002f35cu);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f394u:{
AT(0x8002f394u);{uint32_t dest=0x8002bae4u;W(31,0x8002f39cu);
AT(0x8002f398u);W(6,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f3d0u:{
AT(0x8002f3d0u);W(4,0x800a0000u);
AT(0x8002f3d4u);L(4,readmem(h,(R(4)+0xffffe97cu),4));
AT(0x8002f3d8u);W(0,R(0)<<0);
AT(0x8002f3dcu);{uint32_t dest=(R(3)==R(4))?0x8002f3f8u:0x8002f3e4u;W(0,0x8002f3e4u);
AT(0x8002f3e0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f40cu:{
AT(0x8002f40cu);L(3,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f410u);W(0,R(0)<<0);
AT(0x8002f414u);L(2,readmem(h,(R(3)+0x00000000u),2));
AT(0x8002f418u);W(0,R(0)<<0);
AT(0x8002f41cu);W(2,R(2)&0x0000fbffu);
h->pc=0x8002f420u;return 1;
}
case 0x8002f454u:{
AT(0x8002f454u);L(2,readmem(h,(R(16)+0x00000004u),4));
AT(0x8002f458u);W(0,R(0)<<0);
AT(0x8002f45cu);W(2,R(2)&0x00000040u);
AT(0x8002f460u);{uint32_t dest=(R(2)==R(0))?0x8002f478u:0x8002f468u;W(0,0x8002f468u);
AT(0x8002f464u);W(5,R(0)+0x00000040u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f484u:{
AT(0x8002f484u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f488u);W(0,R(0)<<0);
AT(0x8002f48cu);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x8002f490u);W(0,R(0)<<0);
AT(0x8002f494u);W(2,R(2)&0x00004000u);
AT(0x8002f498u);{uint32_t dest=(R(2)==R(0))?0x8002f70cu:0x8002f4a0u;W(0,0x8002f4a0u);
AT(0x8002f49cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f4dcu:{
AT(0x8002f4dcu);L(2,readmem(h,(R(16)+0x00000004u),4));
AT(0x8002f4e0u);W(0,R(0)<<0);
AT(0x8002f4e4u);W(2,R(2)&0x00000040u);
AT(0x8002f4e8u);{uint32_t dest=(R(2)==R(0))?0x8002f500u:0x8002f4f0u;W(0,0x8002f4f0u);
AT(0x8002f4ecu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f530u:{
AT(0x8002f530u);L(6,(int16_t)readmem(h,(R(5)+0x00000008u),2));
AT(0x8002f534u);W(5,R(5)+0x0000000au);
h->pc=0x8002f538u;return 1;
}
case 0x8002f55cu:{
AT(0x8002f55cu);L(2,readmem(h,(R(16)+0x00000004u),4));
AT(0x8002f560u);W(0,R(0)<<0);
AT(0x8002f564u);W(2,R(2)&0x00000040u);
AT(0x8002f568u);{uint32_t dest=(R(2)==R(0))?0x8002f580u:0x8002f570u;W(0,0x8002f570u);
AT(0x8002f56cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f59cu:{
AT(0x8002f59cu);W(4,R(16)+R(0));
AT(0x8002f5a0u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f5a4u);W(1,0x800a0000u);
AT(0x8002f5a8u);writemem(h,(R(1)+0xffffd5a0u),R(0),4);T();
AT(0x8002f5acu);{uint32_t dest=0x8002e0acu;W(31,0x8002f5b4u);
AT(0x8002f5b0u);W(6,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f5e8u:{
AT(0x8002f5e8u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f5ecu);{uint32_t dest=0x8002c768u;W(31,0x8002f5f4u);
AT(0x8002f5f0u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f614u:{
AT(0x8002f614u);W(4,R(16)+R(0));
AT(0x8002f618u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f61cu);L(6,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f620u);L(2,readmem(h,(R(16)+0x00000018u),2));
AT(0x8002f624u);W(3,0x800a0000u);
AT(0x8002f628u);L(3,readmem(h,(R(3)+0xffffe7f4u),2));
AT(0x8002f62cu);W(2,R(2)+0xfffffff4u);
AT(0x8002f630u);W(2,R(2)-R(3));
AT(0x8002f634u);{uint32_t dest=0x8002cd68u;W(31,0x8002f63cu);
AT(0x8002f638u);writemem(h,(R(16)+0x00000018u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f6a0u:{
AT(0x8002f6a0u);L(2,readmem(h,(R(16)+0x00000018u),2));
AT(0x8002f6a4u);W(3,0x800a0000u);
AT(0x8002f6a8u);L(3,readmem(h,(R(3)+0xffffe7f4u),2));
AT(0x8002f6acu);W(2,R(2)+0x000000f4u);
AT(0x8002f6b0u);W(2,R(2)-R(3));
AT(0x8002f6b4u);{uint32_t dest=0x8002f70cu;W(0,0x8002f6bcu);
AT(0x8002f6b8u);writemem(h,(R(16)+0x00000018u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f6e4u:{
AT(0x8002f6e4u);{uint32_t dest=0x8006c9b0u;W(31,0x8002f6ecu);
AT(0x8002f6e8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f720u:{
AT(0x8002f720u);{uint32_t dest=0x8006c9b0u;W(31,0x8002f728u);
AT(0x8002f724u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f770u:{
AT(0x8002f770u);W(2,R(19)&0x00000001u);
AT(0x8002f774u);{uint32_t dest=(R(2)==R(0))?0x8002f78cu:0x8002f77cu;W(0,0x8002f77cu);
AT(0x8002f778u);W(16,R(4)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f7a0u:{
AT(0x8002f7a0u);{uint32_t dest=0x8002ef20u;W(31,0x8002f7a8u);
AT(0x8002f7a4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f7c4u:{
AT(0x8002f7c4u);L(18,readmem(h,(R(18)+0x00000000u),4));
AT(0x8002f7c8u);W(0,R(0)<<0);
AT(0x8002f7ccu);{uint32_t dest=(R(18)!=R(0))?0x8002f7bcu:0x8002f7d4u;W(0,0x8002f7d4u);
AT(0x8002f7d0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f868u:{
AT(0x8002f868u);W(4,R(17)+R(0));
AT(0x8002f86cu);W(16,R(29)+0x00000018u);
AT(0x8002f870u);W(5,R(16)+R(0));
AT(0x8002f874u);writemem(h,(R(29)+0x00000018u),R(0),4);T();
AT(0x8002f878u);writemem(h,(R(29)+0x0000001cu),R(0),4);T();
AT(0x8002f87cu);{uint32_t dest=0x8006e69cu;W(31,0x8002f884u);
AT(0x8002f880u);writemem(h,(R(29)+0x00000020u),R(0),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f8fcu:{
AT(0x8002f8fcu);L(31,readmem(h,(R(29)+0x00000034u),4));
AT(0x8002f900u);L(18,readmem(h,(R(29)+0x00000030u),4));
AT(0x8002f904u);L(17,readmem(h,(R(29)+0x0000002cu),4));
AT(0x8002f908u);L(16,readmem(h,(R(29)+0x00000028u),4));
AT(0x8002f90cu);W(29,R(29)+0x00000038u);
AT(0x8002f910u);{uint32_t dest=R(31);W(0,0x8002f918u);
AT(0x8002f914u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fa68u:{
AT(0x8002fa68u);W(2,R(0)-R(2));
h->pc=0x8002fa6cu;return 1;
}
case 0x8002fb7cu:{
AT(0x8002fb7cu);W(29,R(29)+0x00000010u);
AT(0x8002fb80u);{uint32_t dest=R(31);W(0,0x8002fb88u);
AT(0x8002fb84u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fc64u:{
AT(0x8002fc64u);L(2,readmem(h,(R(29)+0x00000008u),4));
AT(0x8002fc68u);W(0,R(0)<<0);
AT(0x8002fc6cu);W(2,R(2)+0x00000059u);
AT(0x8002fc70u);W(2,R(2)<0x000000efu);
AT(0x8002fc74u);{uint32_t dest=(R(2)!=R(0))?0x8002fcb8u:0x8002fc7cu;W(0,0x8002fc7cu);
AT(0x8002fc78u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fc9cu:{
AT(0x8002fc9cu);{uint32_t dest=(R(2)==R(0))?0x8002fd70u:0x8002fca4u;W(0,0x8002fca4u);
AT(0x8002fca0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fd7cu:{
AT(0x8002fd7cu);L(2,(int16_t)readmem(h,(R(5)+0x00000000u),2));
AT(0x8002fd80u);L(8,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002fd84u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fdc4u:0x8002fd8cu;W(0,0x8002fd8cu);
AT(0x8002fd88u);W(2,(int32_t)(R(2))<320);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fdbcu:{
AT(0x8002fdbcu);{uint32_t dest=0x8002fe08u;W(0,0x8002fdc4u);
AT(0x8002fdc0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fdf4u:{
AT(0x8002fdf4u);L(2,(int16_t)readmem(h,(R(8)+0x00000000u),2));
AT(0x8002fdf8u);W(0,R(0)<<0);
AT(0x8002fdfcu);W(2,(int32_t)(R(2))<320);
AT(0x8002fe00u);{uint32_t dest=(R(2)==R(0))?0x8002ffd4u:0x8002fe08u;W(0,0x8002fe08u);
AT(0x8002fe04u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe38u:{
AT(0x8002fe38u);L(2,(int16_t)readmem(h,(R(8)+0x00000002u),2));
AT(0x8002fe3cu);W(0,R(0)<<0);
AT(0x8002fe40u);{uint32_t dest=((int32_t)(R(2))<0)?0x8002ffd4u:0x8002fe48u;W(0,0x8002fe48u);
AT(0x8002fe44u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe6cu:{
AT(0x8002fe6cu);L(2,(int16_t)readmem(h,(R(7)+0x00000002u),2));
AT(0x8002fe70u);W(0,R(0)<<0);
AT(0x8002fe74u);W(2,(int32_t)(R(2))<240);
AT(0x8002fe78u);{uint32_t dest=(R(2)!=R(0))?0x8002fe94u:0x8002fe80u;W(0,0x8002fe80u);
AT(0x8002fe7cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ffdcu:{
AT(0x8002ffdcu);W(29,R(29)+0xffffffe8u);
AT(0x8002ffe0u);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x8002ffe4u);W(16,R(4)+R(0));
AT(0x8002ffe8u);W(4,R(5)+R(0));
AT(0x8002ffecu);writemem(h,(R(29)+0x00000014u),R(31),4);T();
AT(0x8002fff0u);L(3,readmem(h,(R(4)+0x00000046u),1));
AT(0x8002fff4u);W(0,R(0)<<0);
AT(0x8002fff8u);W(2,(int32_t)(R(3))<7);
AT(0x8002fffcu);{uint32_t dest=(R(2)==R(0))?0x80030080u:0x80030004u;W(0,0x80030004u);
AT(0x80030000u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030030u:{
AT(0x80030030u);W(3,0x80100000u);
AT(0x80030034u);L(3,(int16_t)readmem(h,(R(3)+0x00001044u),2));
AT(0x80030038u);W(2,R(0)+0x0000005cu);
AT(0x8003003cu);{uint32_t dest=(R(3)!=R(2))?0x80030064u:0x80030044u;W(0,0x80030044u);
AT(0x80030040u);W(6,R(5)+0xffffffe8u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030070u:{
AT(0x80030070u);writemem(h,(R(4)+0x0000003cu),R(2),1);T();
AT(0x80030074u);writemem(h,(R(4)+0x0000003du),R(2),1);T();
AT(0x80030078u);{uint32_t dest=0x8003020cu;W(0,0x80030080u);
AT(0x8003007cu);writemem(h,(R(4)+0x0000003eu),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800300c0u:{
AT(0x800300c0u);{uint32_t dest=0x8003c004u;W(31,0x800300c8u);
AT(0x800300c4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800300ecu:{
AT(0x800300ecu);W(2,0x80100000u);
AT(0x800300f0u);L(2,readmem(h,(R(2)+0x00001009u),1));
AT(0x800300f4u);W(0,R(0)<<0);
AT(0x800300f8u);{uint32_t dest=(R(2)==R(0))?0x80030178u:0x80030100u;W(0,0x80030100u);
AT(0x800300fcu);W(6,R(0)+0x00000010u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030124u:{
AT(0x80030124u);{uint32_t dest=0x800301acu;W(0,0x8003012cu);
AT(0x80030128u);W(2,R(2)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003015cu:{
AT(0x8003015cu);{uint32_t dest=0x8003017cu;W(0,0x80030164u);
AT(0x80030160u);W(2,R(16)<<1);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800301a0u:{
AT(0x800301a0u);{uint32_t dest=0x8003c078u;W(31,0x800301a8u);
AT(0x800301a4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800301bcu:{
AT(0x800301bcu);W(2,R(2)<<16);
AT(0x800301c0u);W(3,R(16)<<1);
AT(0x800301c4u);W(3,R(3)+R(16));
AT(0x800301c8u);W(3,R(3)<<2);
AT(0x800301ccu);W(3,R(3)+R(16));
AT(0x800301d0u);W(3,R(3)<<3);
AT(0x800301d4u);W(1,0x80150000u);
AT(0x800301d8u);W(1,R(1)+R(3));
AT(0x800301dcu);L(3,(int16_t)readmem(h,(R(1)+0x000075eau),2));
AT(0x800301e0u);W(6,(int32_t)(R(2))>>16);
AT(0x800301e4u);W(6,R(6)-R(3));
AT(0x800301e8u);W(2,(int32_t)(R(6))<8);
AT(0x800301ecu);{uint32_t dest=(R(2)==R(0))?0x80030210u:0x800301f4u;W(0,0x800301f4u);
AT(0x800301f0u);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003020cu:{
AT(0x8003020cu);W(2,R(6)+R(0));
h->pc=0x80030210u;return 1;
}
case 0x80030284u:{
AT(0x80030284u);W(2,0x800a0000u);
AT(0x80030288u);L(2,readmem(h,(R(2)+0xffffe980u),4));
AT(0x8003028cu);W(0,R(0)<<0);
AT(0x80030290u);W(2,R(2)&0x00000010u);
AT(0x80030294u);{uint32_t dest=(R(2)==R(0))?0x800302a0u:0x8003029cu;W(0,0x8003029cu);
AT(0x80030298u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800302d0u:{
AT(0x800302d0u);W(2,0x800a0000u);
AT(0x800302d4u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x800302d8u);W(3,0x800a0000u);
AT(0x800302dcu);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x800302e0u);W(0,R(0)<<0);
AT(0x800302e4u);W(2,R(2)<R(3));
AT(0x800302e8u);{uint32_t dest=(R(2)==R(0))?0x80032018u:0x800302f0u;W(0,0x800302f0u);
AT(0x800302ecu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030370u:{
AT(0x80030370u);L(2,readmem(h,(R(18)+0x00000038u),1));
h->pc=0x80030374u;return 1;
}
case 0x800303c0u:{
AT(0x800303c0u);L(12,readmem(h,(R(3)+0x00000000u),4));
AT(0x800303c4u);{uint32_t dest=0x80030510u;W(0,0x800303ccu);
AT(0x800303c8u);W(17,R(10)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030458u:{
AT(0x80030458u);W(2,0x800a0000u);
AT(0x8003045cu);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x80030460u);W(3,0x800a0000u);
AT(0x80030464u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x80030468u);W(0,R(0)<<0);
AT(0x8003046cu);W(2,R(2)<R(3));
AT(0x80030470u);{uint32_t dest=(R(2)==R(0))?0x80032018u:0x80030478u;W(0,0x80030478u);
AT(0x80030474u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800304bcu:{
AT(0x800304bcu);L(2,(int16_t)readmem(h,(R(3)+0x00000014u),2));
AT(0x800304c0u);W(0,R(0)<<0);
AT(0x800304c4u);W(2,R(2)-R(7));
AT(0x800304c8u);md(h,R(2),R(2),1,0);
AT(0x800304ccu);L(2,(int16_t)readmem(h,(R(3)+0x00000016u),2));
AT(0x800304d0u);W(5,h->lo);
AT(0x800304d4u);W(2,R(2)-R(6));
AT(0x800304d8u);W(0,R(0)<<0);
AT(0x800304dcu);md(h,R(2),R(2),1,0);
AT(0x800304e0u);W(10,R(10)+0x00000001u);
AT(0x800304e4u);writemem(h,(R(4)+0x00000000u),R(3),4);T();
AT(0x800304e8u);W(9,h->lo);
AT(0x800304ecu);W(2,R(5)+R(9));
AT(0x800304f0u);writemem(h,(R(4)+0x00000004u),R(2),4);T();
AT(0x800304f4u);{uint32_t dest=(R(10)==R(8))?0x800303c0u:0x800304fcu;W(0,0x800304fcu);
AT(0x800304f8u);W(4,R(4)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030518u:{
AT(0x80030518u);W(11,0x800a0000u);
AT(0x8003051cu);W(11,R(11)+0x000005c8u);
h->pc=0x80030520u;return 1;
}
case 0x8003055cu:{
AT(0x8003055cu);L(2,readmem(h,(R(7)+0x00000000u),4));
AT(0x80030560u);L(3,readmem(h,(R(7)+0x00000004u),4));
AT(0x80030564u);writemem(h,(R(28)+0x00001544u),R(2),4);T();
AT(0x80030568u);writemem(h,(R(28)+0x00001548u),R(3),4);T();
AT(0x8003056cu);W(2,R(6)+R(11));
AT(0x80030570u);L(3,readmem(h,(R(2)+0x00000000u),4));
AT(0x80030574u);L(4,readmem(h,(R(2)+0x00000004u),4));
AT(0x80030578u);writemem(h,(R(7)+0x00000000u),R(3),4);T();
AT(0x8003057cu);writemem(h,(R(7)+0x00000004u),R(4),4);T();
AT(0x80030580u);L(3,readmem(h,(R(28)+0x00001544u),4));
AT(0x80030584u);L(4,readmem(h,(R(28)+0x00001548u),4));
AT(0x80030588u);writemem(h,(R(2)+0x00000000u),R(3),4);T();
AT(0x8003058cu);writemem(h,(R(2)+0x00000004u),R(4),4);T();
AT(0x80030590u);W(4,R(8)+R(0));
h->pc=0x80030594u;return 1;
}
case 0x800305c4u:{
AT(0x800305c4u);W(2,0x800a0000u);
AT(0x800305c8u);L(2,(int16_t)readmem(h,(R(2)+0xffffe824u),2));
AT(0x800305ccu);W(0,R(0)<<0);
AT(0x800305d0u);W(2,R(2)<<2);
AT(0x800305d4u);W(1,0x80090000u);
AT(0x800305d8u);W(1,R(1)+R(2));
AT(0x800305dcu);L(2,readmem(h,(R(1)+0xffffa3c4u),4));
AT(0x800305e0u);W(4,R(29)+0x00000018u);
AT(0x800305e4u);W(1,0x1f800000u);
AT(0x800305e8u);writemem(h,(R(1)+0x00000140u),R(2),4);T();
AT(0x800305ecu);L(2,readmem(h,(R(18)+0x00000039u),1));
AT(0x800305f0u);W(5,R(29)+0x00000020u);
AT(0x800305f4u);W(1,0x1f800000u);
AT(0x800305f8u);writemem(h,(R(1)+0x00000134u),R(2),4);T();
AT(0x800305fcu);L(3,readmem(h,(R(18)+0x0000003au),1));
AT(0x80030600u);W(2,0x800a0000u);
AT(0x80030604u);L(2,readmem(h,(R(2)+0xffffe7b8u),4));
AT(0x80030608u);writemem(h,(R(29)+0x0000001au),R(0),2);T();
AT(0x8003060cu);writemem(h,(R(29)+0x0000001cu),R(0),2);T();
AT(0x80030610u);writemem(h,(R(29)+0x00000018u),R(2),2);T();
AT(0x80030614u);W(1,0x1f800000u);
AT(0x80030618u);writemem(h,(R(1)+0x00000138u),R(3),4);T();
AT(0x8003061cu);{uint32_t dest=0x8006e8acu;W(31,0x80030624u);
AT(0x80030620u);W(17,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800306c0u:{
AT(0x800306c0u);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x800306c4u);W(3,0x800a0000u);
AT(0x800306c8u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x800306ccu);W(0,R(0)<<0);
AT(0x800306d0u);W(2,R(2)-R(3));
AT(0x800306d4u);W(1,0x1f800000u);
AT(0x800306d8u);writemem(h,(R(1)+0x0000008cu),R(2),2);T();
AT(0x800306dcu);L(2,readmem(h,(R(5)+0x00000004u),2));
AT(0x800306e0u);W(3,0x800a0000u);
AT(0x800306e4u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x800306e8u);W(1,0x1f800000u);
AT(0x800306ecu);writemem(h,(R(1)+0x0000008eu),R(0),2);T();
AT(0x800306f0u);W(2,R(2)-R(3));
AT(0x800306f4u);W(3,R(17)<<3);
AT(0x800306f8u);W(1,0x1f800000u);
AT(0x800306fcu);writemem(h,(R(1)+0x00000090u),R(2),2);T();
AT(0x80030700u);gte_write(h,0,0,readmem(h,(R(8)+0x00000000u),4));T();
AT(0x80030704u);gte_write(h,1,0,readmem(h,(R(8)+0x00000004u),4));T();
AT(0x80030708u);W(0,R(0)<<0);
AT(0x8003070cu);W(0,R(0)<<0);
AT(0x80030710u);gte_cmd(h,0x00486012u);T();
AT(0x80030714u);L(12,gte_read(h,9,0));
AT(0x80030718u);L(13,gte_read(h,10,0));
AT(0x8003071cu);L(14,gte_read(h,11,0));
AT(0x80030720u);writemem(h,(R(8)+0x00000000u),R(12),2);T();
AT(0x80030724u);writemem(h,(R(8)+0x00000002u),R(13),2);T();
AT(0x80030728u);writemem(h,(R(8)+0x00000004u),R(14),2);T();
AT(0x8003072cu);W(5,R(5)+0x00000008u);
AT(0x80030730u);W(4,0x1f800000u);
AT(0x80030734u);W(4,R(4)+0x000000b4u);
AT(0x80030738u);W(4,R(3)+R(4));
AT(0x8003073cu);W(2,0x1f800000u);
AT(0x80030740u);L(2,readmem(h,(R(2)+0x0000008cu),2));
AT(0x80030744u);W(3,R(3)+R(22));
AT(0x80030748u);writemem(h,(R(4)+0x00000000u),R(2),2);T();
AT(0x8003074cu);writemem(h,(R(3)+0x00000000u),R(2),2);T();
AT(0x80030750u);W(2,R(2)<<16);
AT(0x80030754u);writemem(h,(R(6)+0x00000000u),R(2),4);T();
AT(0x80030758u);W(2,0x1f800000u);
AT(0x8003075cu);L(2,readmem(h,(R(2)+0x00000090u),2));
AT(0x80030760u);W(17,R(17)+0x00000001u);
AT(0x80030764u);writemem(h,(R(4)+0x00000004u),R(2),2);T();
AT(0x80030768u);writemem(h,(R(3)+0x00000004u),R(2),2);T();
AT(0x8003076cu);W(2,R(2)<<16);
AT(0x80030770u);writemem(h,(R(6)+0x00000004u),R(2),4);T();
AT(0x80030774u);W(6,R(6)+0x00000008u);
AT(0x80030778u);W(2,0x1f800000u);
AT(0x8003077cu);L(2,(int16_t)readmem(h,(R(2)+0x00000090u),2));
AT(0x80030780u);W(3,0x1f800000u);
AT(0x80030784u);L(3,readmem(h,(R(3)+0x0000008cu),2));
AT(0x80030788u);W(2,R(2)<<16);
AT(0x8003078cu);W(3,R(3)|R(2));
AT(0x80030790u);writemem(h,(R(7)+0x00000000u),R(3),4);T();
AT(0x80030794u);W(2,(int32_t)(R(17))<4);
AT(0x80030798u);{uint32_t dest=(R(2)!=R(0))?0x800306c0u:0x800307a0u;W(0,0x800307a0u);
AT(0x8003079cu);W(7,R(7)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003083cu:{
AT(0x8003083cu);W(17,R(17)+0x00000001u);
AT(0x80030840u);W(2,(int32_t)(R(17))<4);
AT(0x80030844u);{uint32_t dest=(R(2)!=R(0))?0x80030820u:0x8003084cu;W(0,0x8003084cu);
AT(0x80030848u);W(5,R(5)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030894u:{
AT(0x80030894u);W(4,0x1f800000u);
AT(0x80030898u);W(4,R(4)+0x00000094u);
AT(0x8003089cu);{uint32_t dest=0x8003213cu;W(31,0x800308a4u);
AT(0x800308a0u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800308dcu:{
AT(0x800308dcu);W(2,0x1f800000u);
AT(0x800308e0u);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x800308e4u);W(0,R(0)<<0);
AT(0x800308e8u);{uint32_t dest=(R(2)==R(0))?0x80031f84u:0x800308f0u;W(0,0x800308f0u);
AT(0x800308ecu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030988u:{
AT(0x80030988u);W(2,0x1f800000u);
AT(0x8003098cu);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x80030990u);W(0,R(0)<<0);
AT(0x80030994u);W(2,R(2)&0x00000001u);
AT(0x80030998u);{uint32_t dest=(R(2)==R(0))?0x80030a94u:0x800309a0u;W(0,0x800309a0u);
AT(0x8003099cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030a94u:{
AT(0x80030a94u);W(2,0x1f800000u);
AT(0x80030a98u);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x80030a9cu);W(0,R(0)<<0);
AT(0x80030aa0u);W(2,R(2)&0x00000010u);
AT(0x80030aa4u);{uint32_t dest=(R(2)==R(0))?0x80030b70u:0x80030aacu;W(0,0x80030aacu);
AT(0x80030aa8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030bb8u:{
AT(0x80030bb8u);L(4,(int8_t)readmem(h,(R(18)+0x00000024u),1));
AT(0x80030bbcu);W(5,0x800a0000u);
AT(0x80030bc0u);W(5,R(5)+0xffffe5b8u);
AT(0x80030bc4u);{uint32_t dest=((int32_t)(R(4))>=0)?0x80030bf8u:0x80030bccu;W(0,0x80030bccu);
AT(0x80030bc8u);W(3,R(4)<<1);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030c74u:{
AT(0x80030c74u);W(2,0x80100000u);
AT(0x80030c78u);W(2,R(2)+0x00001038u);
AT(0x80030c7cu);W(2,R(2)-R(3));
AT(0x80030c80u);L(3,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x80030c84u);W(4,0x80100000u);
AT(0x80030c88u);W(4,R(4)+0x00001d90u);
AT(0x80030c8cu);W(2,R(3)<<2);
AT(0x80030c90u);W(2,R(2)+R(3));
AT(0x80030c94u);W(2,R(2)<<2);
AT(0x80030c98u);{uint32_t dest=0x80030cb8u;W(0,0x80030ca0u);
AT(0x80030c9cu);W(2,R(2)+R(4));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030d64u:{
AT(0x80030d64u);W(3,0x1f800000u);
AT(0x80030d68u);L(3,readmem(h,(R(3)+0x00000040u),4));
AT(0x80030d6cu);W(5,0x1f800000u);
AT(0x80030d70u);L(5,readmem(h,(R(5)+0x00000138u),4));
AT(0x80030d74u);W(0,R(0)<<0);
AT(0x80030d78u);md(h,R(3),R(5),1,1);
AT(0x80030d7cu);{uint32_t dest=(R(5)!=R(0))?0x80030d88u:0x80030d84u;W(0,0x80030d84u);
AT(0x80030d80u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030d9cu:{
AT(0x80030d9cu);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80030da0u;return 1;
}
case 0x80030df8u:{
AT(0x80030df8u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x80030dfcu;return 1;
}
case 0x80030e14u:{
AT(0x80030e14u);W(3,h->lo);
AT(0x80030e18u);W(2,0x1f800000u);
AT(0x80030e1cu);L(2,readmem(h,(R(2)+0x00000008u),4));
AT(0x80030e20u);W(4,0x1f800000u);
AT(0x80030e24u);L(4,readmem(h,(R(4)+0x0000000cu),4));
AT(0x80030e28u);W(1,0x1f800000u);
AT(0x80030e2cu);writemem(h,(R(1)+0x00000038u),R(2),4);T();
AT(0x80030e30u);W(1,0x1f800000u);
AT(0x80030e34u);writemem(h,(R(1)+0x0000003cu),R(4),4);T();
AT(0x80030e38u);W(4,0x1f800000u);
AT(0x80030e3cu);L(4,readmem(h,(R(4)+0x00000018u),4));
AT(0x80030e40u);W(2,0x1f800000u);
AT(0x80030e44u);L(2,readmem(h,(R(2)+0x00000038u),4));
AT(0x80030e48u);W(0,R(0)<<0);
AT(0x80030e4cu);W(2,R(4)-R(2));
AT(0x80030e50u);W(1,0x1f800000u);
AT(0x80030e54u);writemem(h,(R(1)+0x00000048u),R(2),4);T();
AT(0x80030e58u);W(1,0x1f800000u);
AT(0x80030e5cu);writemem(h,(R(1)+0x00000044u),R(3),4);T();
AT(0x80030e60u);{uint32_t dest=((int32_t)(R(2))<=0)?0x80030e80u:0x80030e68u;W(0,0x80030e68u);
AT(0x80030e64u);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030ea4u:{
AT(0x80030ea4u);W(1,R(0)+0xffffffffu);
AT(0x80030ea8u);{uint32_t dest=(R(5)!=R(1))?0x80030ebcu:0x80030eb0u;W(0,0x80030eb0u);
AT(0x80030eacu);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030ef0u:{
AT(0x80030ef0u);W(2,R(2)+R(5));
AT(0x80030ef4u);W(1,0x1f800000u);
AT(0x80030ef8u);writemem(h,(R(1)+0x0000004cu),R(2),4);T();
h->pc=0x80030efcu;return 1;
}
case 0x80030f24u:{
AT(0x80030f24u);{uint32_t dest=(R(2)!=R(1))?0x80030f30u:0x80030f2cu;W(0,0x80030f2cu);
AT(0x80030f28u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030f58u:{
AT(0x80030f58u);W(2,0x1f800000u);
AT(0x80030f5cu);L(2,readmem(h,(R(2)+0x00000028u),4));
AT(0x80030f60u);W(3,0x1f800000u);
AT(0x80030f64u);L(3,readmem(h,(R(3)+0x0000002cu),4));
AT(0x80030f68u);W(1,0x1f800000u);
AT(0x80030f6cu);writemem(h,(R(1)+0x00000020u),R(2),4);T();
AT(0x80030f70u);W(1,0x1f800000u);
AT(0x80030f74u);writemem(h,(R(1)+0x00000024u),R(3),4);T();
AT(0x80030f78u);W(4,0x1f800000u);
AT(0x80030f7cu);L(4,readmem(h,(R(4)+0x00000038u),4));
AT(0x80030f80u);W(5,0x1f800000u);
AT(0x80030f84u);L(5,readmem(h,(R(5)+0x0000003cu),4));
AT(0x80030f88u);W(1,0x1f800000u);
AT(0x80030f8cu);writemem(h,(R(1)+0x00000030u),R(4),4);T();
AT(0x80030f90u);W(1,0x1f800000u);
AT(0x80030f94u);writemem(h,(R(1)+0x00000034u),R(5),4);T();
AT(0x80030f98u);W(2,0x1f800000u);
AT(0x80030f9cu);L(2,readmem(h,(R(2)+0x00000028u),4));
AT(0x80030fa0u);W(3,0x1f800000u);
AT(0x80030fa4u);L(3,readmem(h,(R(3)+0x00000040u),4));
AT(0x80030fa8u);W(4,0x1f800000u);
AT(0x80030facu);L(4,readmem(h,(R(4)+0x00000044u),4));
AT(0x80030fb0u);W(5,0x1f800000u);
AT(0x80030fb4u);L(5,readmem(h,(R(5)+0x00000030u),4));
AT(0x80030fb8u);W(6,0x1f800000u);
AT(0x80030fbcu);L(6,readmem(h,(R(6)+0x00000034u),4));
AT(0x80030fc0u);W(2,R(2)+R(3));
AT(0x80030fc4u);W(1,0x1f800000u);
AT(0x80030fc8u);writemem(h,(R(1)+0x00000028u),R(2),4);T();
AT(0x80030fccu);W(2,0x1f800000u);
AT(0x80030fd0u);L(2,readmem(h,(R(2)+0x00000048u),4));
AT(0x80030fd4u);W(3,0x1f800000u);
AT(0x80030fd8u);L(3,readmem(h,(R(3)+0x0000002cu),4));
AT(0x80030fdcu);W(2,R(5)+R(2));
AT(0x80030fe0u);W(1,0x1f800000u);
AT(0x80030fe4u);writemem(h,(R(1)+0x00000038u),R(2),4);T();
AT(0x80030fe8u);W(2,0x1f800000u);
AT(0x80030fecu);L(2,readmem(h,(R(2)+0x0000004cu),4));
AT(0x80030ff0u);W(3,R(3)+R(4));
AT(0x80030ff4u);W(1,0x1f800000u);
AT(0x80030ff8u);writemem(h,(R(1)+0x0000002cu),R(3),4);T();
AT(0x80030ffcu);W(3,0x1f800000u);
AT(0x80031000u);L(3,readmem(h,(R(3)+0x00000020u),4));
AT(0x80031004u);W(2,R(6)+R(2));
AT(0x80031008u);W(1,0x1f800000u);
AT(0x8003100cu);writemem(h,(R(1)+0x0000003cu),R(2),4);T();
AT(0x80031010u);W(2,R(5)-R(3));
AT(0x80031014u);W(1,0x1f800000u);
AT(0x80031018u);writemem(h,(R(1)+0x00000070u),R(2),4);T();
AT(0x8003101cu);{uint32_t dest=((int32_t)(R(2))<=0)?0x8003103cu:0x80031024u;W(0,0x80031024u);
AT(0x80031020u);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031060u:{
AT(0x80031060u);W(1,R(0)+0xffffffffu);
AT(0x80031064u);{uint32_t dest=(R(4)!=R(1))?0x80031078u:0x8003106cu;W(0,0x8003106cu);
AT(0x80031068u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800310a4u:{
AT(0x800310a4u);W(2,R(2)+R(4));
AT(0x800310a8u);W(1,0x1f800000u);
AT(0x800310acu);writemem(h,(R(1)+0x00000074u),R(2),4);T();
h->pc=0x800310b0u;return 1;
}
case 0x800310d8u:{
AT(0x800310d8u);{uint32_t dest=(R(2)!=R(1))?0x800310e4u:0x800310e0u;W(0,0x800310e0u);
AT(0x800310dcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003114cu:{
AT(0x8003114cu);W(3,0x1f800000u);
AT(0x80031150u);L(3,readmem(h,(R(3)+0x00000078u),4));
AT(0x80031154u);W(5,0x1f800000u);
AT(0x80031158u);L(5,readmem(h,(R(5)+0x00000134u),4));
AT(0x8003115cu);W(0,R(0)<<0);
AT(0x80031160u);md(h,R(3),R(5),1,1);
AT(0x80031164u);{uint32_t dest=(R(5)!=R(0))?0x80031170u:0x8003116cu;W(0,0x8003116cu);
AT(0x80031168u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031184u:{
AT(0x80031184u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80031188u;return 1;
}
case 0x800311e0u:{
AT(0x800311e0u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x800311e4u;return 1;
}
case 0x800311fcu:{
AT(0x800311fcu);W(2,h->lo);
AT(0x80031200u);W(4,0x800a0000u);
AT(0x80031204u);L(4,readmem(h,(R(4)+0xffffe860u),4));
AT(0x80031208u);W(3,0x800a0000u);
AT(0x8003120cu);L(3,readmem(h,(R(3)+0xffffe888u),4));
AT(0x80031210u);W(5,0x1f800000u);
AT(0x80031214u);L(5,readmem(h,(R(5)+0x00000028u),4));
AT(0x80031218u);W(6,0x1f800000u);
AT(0x8003121cu);L(6,readmem(h,(R(6)+0x0000002cu),4));
AT(0x80031220u);W(1,0x1f800000u);
AT(0x80031224u);writemem(h,(R(1)+0x00000068u),R(5),4);T();
AT(0x80031228u);W(1,0x1f800000u);
AT(0x8003122cu);writemem(h,(R(1)+0x0000006cu),R(6),4);T();
AT(0x80031230u);W(3,R(3)<R(4));
AT(0x80031234u);W(1,0x1f800000u);
AT(0x80031238u);writemem(h,(R(1)+0x0000007cu),R(2),4);T();
AT(0x8003123cu);{uint32_t dest=(R(3)==R(0))?0x80032018u:0x80031244u;W(0,0x80031244u);
AT(0x80031240u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031398u:{
AT(0x80031398u);{uint32_t dest=((int32_t)(R(10))>=0)?0x800313a4u:0x800313a0u;W(0,0x800313a0u);
AT(0x8003139cu);W(3,R(10)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800313e0u:{
AT(0x800313e0u);L(3,(int8_t)readmem(h,(R(18)+0x00000025u),1));
AT(0x800313e4u);W(2,0x1f800000u);
AT(0x800313e8u);L(2,readmem(h,(R(2)+0x00000140u),4));
AT(0x800313ecu);W(0,R(0)<<0);
AT(0x800313f0u);{uint32_t dest=(R(3)==R(2))?0x80031458u:0x800313f8u;W(0,0x800313f8u);
AT(0x800313f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003141cu:{
AT(0x8003141cu);W(2,(int32_t)(R(2))<(int32_t)(R(3)));
AT(0x80031420u);{uint32_t dest=(R(2)==R(0))?0x80031458u:0x80031428u;W(0,0x80031428u);
AT(0x80031424u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800314a8u:{
AT(0x800314a8u);W(2,0x1f800000u);
AT(0x800314acu);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x800314b0u);W(0,R(0)<<0);
AT(0x800314b4u);{uint32_t dest=(R(2)==R(0))?0x80031ff0u:0x800314bcu;W(0,0x800314bcu);
AT(0x800314b8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031560u:{
AT(0x80031560u);{uint32_t dest=(R(2)==R(0))?0x80031578u:0x80031568u;W(0,0x80031568u);
AT(0x80031564u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800315c0u:{
AT(0x800315c0u);W(3,0x1f800000u);
AT(0x800315c4u);L(3,readmem(h,(R(3)+0x00000108u),4));
AT(0x800315c8u);W(0,R(0)<<0);
AT(0x800315ccu);W(2,R(2)+R(3));
AT(0x800315d0u);W(1,0x1f800000u);
AT(0x800315d4u);writemem(h,(R(1)+0x00000040u),R(2),4);T();
h->pc=0x800315d8u;return 1;
}
case 0x80031608u:{
AT(0x80031608u);{uint32_t dest=(R(2)!=R(1))?0x80031614u:0x80031610u;W(0,0x80031610u);
AT(0x8003160cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031664u:{
AT(0x80031664u);W(2,0x1f800000u);
AT(0x80031668u);L(2,readmem(h,(R(2)+0x00000044u),4));
AT(0x8003166cu);W(0,R(0)<<0);
AT(0x80031670u);md(h,R(2),R(4),1,1);
AT(0x80031674u);{uint32_t dest=(R(4)!=R(0))?0x80031680u:0x8003167cu;W(0,0x8003167cu);
AT(0x80031678u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031694u:{
AT(0x80031694u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80031698u;return 1;
}
case 0x80031708u:{
AT(0x80031708u);W(2,R(2)+R(3));
AT(0x8003170cu);W(2,R(2)<<2);
AT(0x80031710u);W(2,R(2)+R(23));
AT(0x80031714u);writemem(h,(R(30)+0x00000000u),R(2),4);T();
AT(0x80031718u);L(3,readmem(h,(R(28)+0x00001564u),4));
AT(0x8003171cu);W(0,R(0)<<0);
AT(0x80031720u);L(2,readmem(h,(R(3)+0x00000008u),2));
AT(0x80031724u);W(0,R(0)<<0);
AT(0x80031728u);writemem(h,(R(28)+0x0000191cu),R(2),2);T();
AT(0x8003172cu);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x80031730u);W(1,0x800a0000u);
AT(0x80031734u);writemem(h,(R(1)+0xffffe972u),R(2),2);T();
AT(0x80031738u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x8003173cu);W(1,0x1f800000u);
AT(0x80031740u);writemem(h,(R(1)+0x0000011cu),R(2),1);T();
AT(0x80031744u);L(4,readmem(h,(R(3)+0x0000000cu),2));
AT(0x80031748u);W(3,0x1f800000u);
AT(0x8003174cu);L(3,readmem(h,(R(3)+0x00000130u),4));
AT(0x80031750u);W(2,R(0)+0x0000003fu);
AT(0x80031754u);W(1,0x1f800000u);
AT(0x80031758u);writemem(h,(R(1)+0x0000011eu),R(2),1);T();
AT(0x8003175cu);W(1,0x1f800000u);
AT(0x80031760u);writemem(h,(R(1)+0x0000011fu),R(2),1);T();
AT(0x80031764u);W(3,R(3)&0x00000001u);
AT(0x80031768u);W(1,0x1f800000u);
AT(0x8003176cu);writemem(h,(R(1)+0x0000011du),R(4),1);T();
AT(0x80031770u);{uint32_t dest=(R(3)==R(0))?0x80031794u:0x80031778u;W(0,0x80031778u);
AT(0x80031774u);W(2,R(17)<<3);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800317f4u:{
AT(0x800317f4u);W(1,0x1f800000u);
AT(0x800317f8u);writemem(h,(R(1)+0x00000128u),R(0),4);T();
AT(0x800317fcu);{uint32_t dest=(R(6)==R(0))?0x8003197cu:0x80031804u;W(0,0x80031804u);
AT(0x80031800u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800318e8u:{
AT(0x800318e8u);W(3,R(0)-R(3));
h->pc=0x800318ecu;return 1;
}
case 0x80031934u:{
AT(0x80031934u);L(2,readmem(h,(R(16)+0x0000000au),2));
AT(0x80031938u);L(3,readmem(h,(R(16)+0x0000001au),2));
AT(0x8003193cu);W(2,R(2)+0x00000100u);
AT(0x80031940u);writemem(h,(R(16)+0x0000000au),R(2),2);T();
AT(0x80031944u);writemem(h,(R(16)+0x00000002u),R(2),2);T();
AT(0x80031948u);W(2,0x1f800000u);
AT(0x8003194cu);L(2,readmem(h,(R(2)+0x00000128u),4));
AT(0x80031950u);W(3,R(3)+0x00000100u);
AT(0x80031954u);writemem(h,(R(16)+0x0000001au),R(3),2);T();
AT(0x80031958u);writemem(h,(R(16)+0x00000012u),R(3),2);T();
AT(0x8003195cu);W(3,0x1f800000u);
AT(0x80031960u);L(3,readmem(h,(R(3)+0x00000104u),4));
AT(0x80031964u);W(2,R(2)+0x00000001u);
AT(0x80031968u);W(1,0x1f800000u);
AT(0x8003196cu);writemem(h,(R(1)+0x00000128u),R(2),4);T();
AT(0x80031970u);W(2,R(2)<R(3));
AT(0x80031974u);{uint32_t dest=(R(2)!=R(0))?0x80031804u:0x8003197cu;W(0,0x8003197cu);
AT(0x80031978u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800319c8u:{
AT(0x800319c8u);W(2,R(0)+0x00000001u);
AT(0x800319ccu);W(1,0x1f800000u);
AT(0x800319d0u);writemem(h,(R(1)+0x0000011fu),R(2),1);T();
h->pc=0x800319d4u;return 1;
}
case 0x80031ab8u:{
AT(0x80031ab8u);W(3,R(0)-R(3));
h->pc=0x80031abcu;return 1;
}
case 0x80031b04u:{
AT(0x80031b04u);W(2,0x1f800000u);
AT(0x80031b08u);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x80031b0cu);W(0,R(0)<<0);
AT(0x80031b10u);W(2,R(2)&0x00000010u);
AT(0x80031b14u);{uint32_t dest=(R(2)==R(0))?0x80031f48u:0x80031b1cu;W(0,0x80031b1cu);
AT(0x80031b18u);W(2,R(18)+R(17));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031c10u:{
AT(0x80031c10u);W(1,0x1f800000u);
AT(0x80031c14u);writemem(h,(R(1)+0x00000128u),R(0),4);T();
AT(0x80031c18u);{uint32_t dest=(R(5)==R(0))?0x80031d98u:0x80031c20u;W(0,0x80031c20u);
AT(0x80031c1cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031d04u:{
AT(0x80031d04u);W(3,R(0)-R(3));
h->pc=0x80031d08u;return 1;
}
case 0x80031d50u:{
AT(0x80031d50u);L(2,readmem(h,(R(16)+0x0000000au),2));
AT(0x80031d54u);L(3,readmem(h,(R(16)+0x0000001au),2));
AT(0x80031d58u);W(2,R(2)+0xffffff00u);
AT(0x80031d5cu);writemem(h,(R(16)+0x0000000au),R(2),2);T();
AT(0x80031d60u);writemem(h,(R(16)+0x00000002u),R(2),2);T();
AT(0x80031d64u);W(2,0x1f800000u);
AT(0x80031d68u);L(2,readmem(h,(R(2)+0x00000128u),4));
AT(0x80031d6cu);W(3,R(3)+0xffffff00u);
AT(0x80031d70u);writemem(h,(R(16)+0x0000001au),R(3),2);T();
AT(0x80031d74u);writemem(h,(R(16)+0x00000012u),R(3),2);T();
AT(0x80031d78u);W(3,0x1f800000u);
AT(0x80031d7cu);L(3,readmem(h,(R(3)+0x00000104u),4));
AT(0x80031d80u);W(2,R(2)+0x00000001u);
AT(0x80031d84u);W(1,0x1f800000u);
AT(0x80031d88u);writemem(h,(R(1)+0x00000128u),R(2),4);T();
AT(0x80031d8cu);W(2,R(2)<R(3));
AT(0x80031d90u);{uint32_t dest=(R(2)!=R(0))?0x80031c20u:0x80031d98u;W(0,0x80031d98u);
AT(0x80031d94u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031e04u:{
AT(0x80031e04u);W(2,R(0)+0x00000001u);
AT(0x80031e08u);W(1,0x1f800000u);
AT(0x80031e0cu);writemem(h,(R(1)+0x0000011fu),R(2),1);T();
AT(0x80031e10u);W(1,0x1f800000u);
AT(0x80031e14u);writemem(h,(R(1)+0x0000011du),R(3),1);T();
h->pc=0x80031e18u;return 1;
}
case 0x80031efcu:{
AT(0x80031efcu);W(3,R(0)-R(3));
h->pc=0x80031f00u;return 1;
}
case 0x80031f48u:{
AT(0x80031f48u);W(19,R(19)+0x00000004u);
AT(0x80031f4cu);W(17,R(17)+0x00000001u);
AT(0x80031f50u);W(2,0x1f800000u);
AT(0x80031f54u);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x80031f58u);W(3,0x1f800000u);
AT(0x80031f5cu);L(3,readmem(h,(R(3)+0x00000130u),4));
AT(0x80031f60u);W(2,R(2)>>1);
AT(0x80031f64u);W(3,R(3)>>1);
AT(0x80031f68u);W(1,0x1f800000u);
AT(0x80031f6cu);writemem(h,(R(1)+0x0000012cu),R(2),4);T();
AT(0x80031f70u);W(2,(int32_t)(R(17))<4);
AT(0x80031f74u);W(1,0x1f800000u);
AT(0x80031f78u);writemem(h,(R(1)+0x00000130u),R(3),4);T();
AT(0x80031f7cu);{uint32_t dest=(R(2)!=R(0))?0x800314f0u:0x80031f84u;W(0,0x80031f84u);
AT(0x80031f80u);W(20,R(20)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032018u:{
AT(0x80032018u);W(15,0x80100000u);
AT(0x8003201cu);W(15,R(15)+0x000014c8u);
AT(0x80032020u);L(12,readmem(h,(R(15)+0x00000000u),4));
AT(0x80032024u);L(13,readmem(h,(R(15)+0x00000004u),4));
AT(0x80032028u);gte_write(h,0,1,R(12));T();
AT(0x8003202cu);gte_write(h,1,1,R(13));T();
AT(0x80032030u);L(12,readmem(h,(R(15)+0x00000008u),4));
AT(0x80032034u);L(13,readmem(h,(R(15)+0x0000000cu),4));
AT(0x80032038u);L(14,readmem(h,(R(15)+0x00000010u),4));
AT(0x8003203cu);gte_write(h,2,1,R(12));T();
AT(0x80032040u);gte_write(h,3,1,R(13));T();
AT(0x80032044u);gte_write(h,4,1,R(14));T();
AT(0x80032048u);L(31,readmem(h,(R(29)+0x000000a4u),4));
AT(0x8003204cu);L(30,readmem(h,(R(29)+0x000000a0u),4));
AT(0x80032050u);L(23,readmem(h,(R(29)+0x0000009cu),4));
AT(0x80032054u);L(22,readmem(h,(R(29)+0x00000098u),4));
AT(0x80032058u);L(21,readmem(h,(R(29)+0x00000094u),4));
AT(0x8003205cu);L(20,readmem(h,(R(29)+0x00000090u),4));
AT(0x80032060u);L(19,readmem(h,(R(29)+0x0000008cu),4));
AT(0x80032064u);L(18,readmem(h,(R(29)+0x00000088u),4));
AT(0x80032068u);L(17,readmem(h,(R(29)+0x00000084u),4));
AT(0x8003206cu);L(16,readmem(h,(R(29)+0x00000080u),4));
AT(0x80032070u);W(29,R(29)+0x000000a8u);
AT(0x80032074u);{uint32_t dest=R(31);W(0,0x8003207cu);
AT(0x80032078u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032660u:{
AT(0x80032660u);L(2,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x80032664u);W(0,R(0)<<0);
AT(0x80032668u);W(2,(int32_t)(R(2))<160);
AT(0x8003266cu);{uint32_t dest=(R(2)!=R(0))?0x80032688u:0x80032674u;W(0,0x80032674u);
AT(0x80032670u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032694u:{
AT(0x80032694u);{uint32_t dest=(R(19)!=R(0))?0x800326b4u:0x8003269cu;W(0,0x8003269cu);
AT(0x80032698u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032860u:{
AT(0x80032860u);L(2,merge_load(h,(R(29)+0x0000001bu),R(2),2,1));
AT(0x80032864u);L(2,merge_load(h,(R(29)+0x00000018u),R(2),2,0));
AT(0x80032868u);L(3,merge_load(h,(R(29)+0x0000001fu),R(3),3,1));
AT(0x8003286cu);L(3,merge_load(h,(R(29)+0x0000001cu),R(3),3,0));
AT(0x80032870u);merge_store(h,(R(29)+0x00000013u),R(2),1);T();
AT(0x80032874u);merge_store(h,(R(29)+0x00000010u),R(2),0);T();
AT(0x80032878u);merge_store(h,(R(29)+0x00000017u),R(3),1);T();
AT(0x8003287cu);merge_store(h,(R(29)+0x00000014u),R(3),0);T();
AT(0x80032880u);L(2,merge_load(h,(R(18)+0x0000000bu),R(2),2,1));
AT(0x80032884u);L(2,merge_load(h,(R(18)+0x00000008u),R(2),2,0));
AT(0x80032888u);L(3,merge_load(h,(R(18)+0x0000000fu),R(3),3,1));
AT(0x8003288cu);L(3,merge_load(h,(R(18)+0x0000000cu),R(3),3,0));
AT(0x80032890u);merge_store(h,(R(29)+0x0000001bu),R(2),1);T();
AT(0x80032894u);merge_store(h,(R(29)+0x00000018u),R(2),0);T();
AT(0x80032898u);merge_store(h,(R(29)+0x0000001fu),R(3),1);T();
AT(0x8003289cu);merge_store(h,(R(29)+0x0000001cu),R(3),0);T();
AT(0x800328a0u);L(2,merge_load(h,(R(29)+0x0000002bu),R(2),2,1));
AT(0x800328a4u);L(2,merge_load(h,(R(29)+0x00000028u),R(2),2,0));
AT(0x800328a8u);L(3,merge_load(h,(R(29)+0x0000002fu),R(3),3,1));
AT(0x800328acu);L(3,merge_load(h,(R(29)+0x0000002cu),R(3),3,0));
AT(0x800328b0u);merge_store(h,(R(29)+0x00000023u),R(2),1);T();
AT(0x800328b4u);merge_store(h,(R(29)+0x00000020u),R(2),0);T();
AT(0x800328b8u);merge_store(h,(R(29)+0x00000027u),R(3),1);T();
AT(0x800328bcu);merge_store(h,(R(29)+0x00000024u),R(3),0);T();
AT(0x800328c0u);W(4,R(16)+R(0));
AT(0x800328c4u);W(5,R(19)+R(0));
AT(0x800328c8u);L(2,(int16_t)readmem(h,(R(18)+0x00000008u),2));
AT(0x800328ccu);L(3,(int16_t)readmem(h,(R(18)+0x00000018u),2));
AT(0x800328d0u);W(6,R(17)+R(0));
AT(0x800328d4u);W(2,R(2)+R(3));
AT(0x800328d8u);W(2,(int32_t)(R(2))>>1);
AT(0x800328dcu);writemem(h,(R(29)+0x00000028u),R(2),2);T();
AT(0x800328e0u);L(2,(int16_t)readmem(h,(R(18)+0x0000000au),2));
AT(0x800328e4u);L(3,(int16_t)readmem(h,(R(18)+0x0000001au),2));
AT(0x800328e8u);L(7,readmem(h,(R(29)+0x00000032u),1));
AT(0x800328ecu);W(2,R(2)+R(3));
AT(0x800328f0u);W(2,(int32_t)(R(2))>>1);
AT(0x800328f4u);writemem(h,(R(29)+0x0000002au),R(2),2);T();
AT(0x800328f8u);L(3,(int16_t)readmem(h,(R(18)+0x0000000cu),2));
AT(0x800328fcu);L(2,readmem(h,(R(29)+0x00000030u),1));
AT(0x80032900u);L(8,(int16_t)readmem(h,(R(18)+0x0000001cu),2));
AT(0x80032904u);W(2,R(2)+R(7));
AT(0x80032908u);W(3,R(3)+R(8));
AT(0x8003290cu);W(3,(int32_t)(R(3))>>1);
AT(0x80032910u);writemem(h,(R(29)+0x00000030u),R(2),1);T();
AT(0x80032914u);{uint32_t dest=0x80032610u;W(31,0x8003291cu);
AT(0x80032918u);writemem(h,(R(29)+0x0000002cu),R(3),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032aa0u:{
AT(0x80032aa0u);L(2,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x80032aa4u);W(0,R(0)<<0);
AT(0x80032aa8u);W(2,(int32_t)(R(2))<2001);
AT(0x80032aacu);{uint32_t dest=(R(2)!=R(0))?0x80032b6cu:0x80032ab4u;W(0,0x80032ab4u);
AT(0x80032ab0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032dacu:{
AT(0x80032dacu);W(2,R(2)|R(4));
AT(0x80032db0u);writemem(h,(R(5)+0x00000080u),R(2),4);T();
h->pc=0x80032db4u;return 1;
}
case 0x80033940u:{
AT(0x80033940u);L(2,readmem(h,(R(16)+0xfffffff2u),1));
AT(0x80033944u);W(0,R(0)<<0);
AT(0x80033948u);{uint32_t dest=(R(2)==R(0))?0x800339e8u:0x80033950u;W(0,0x80033950u);
AT(0x8003394cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80034cd0u:{
AT(0x80034cd0u);W(16,R(16)+0x0000007cu);
AT(0x80034cd4u);{uint32_t dest=(R(20)!=R(0))?0x800348acu:0x80034cdcu;W(0,0x80034cdcu);
AT(0x80034cd8u);W(19,R(19)+0x0000007cu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003b578u:{
AT(0x8003b578u);W(3,R(18)+0xffffffffu);
AT(0x8003b57cu);W(18,R(3)+R(0));
AT(0x8003b580u);L(2,readmem(h,(R(4)+0x00000000u),4));
AT(0x8003b584u);W(3,R(3)<<16);
AT(0x8003b588u);W(2,R(2)+0xffffffffu);
AT(0x8003b58cu);writemem(h,(R(4)+0x00000000u),R(2),4);T();
AT(0x8003b590u);{uint32_t dest=(R(3)!=R(0))?0x8003b578u:0x8003b598u;W(0,0x8003b598u);
AT(0x8003b594u);W(4,R(4)+0x0000000cu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80042da8u:{
AT(0x80042da8u);W(16,R(16)+R(22));
AT(0x80042dacu);W(4,R(16)-R(20));
AT(0x80042db0u);W(5,R(17)+R(0));
AT(0x80042db4u);W(6,R(0)+0x0000010eu);
AT(0x80042db8u);{uint32_t dest=0x80047758u;W(31,0x80042dc0u);
AT(0x80042dbcu);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8004515cu:{
AT(0x8004515cu);L(2,readmem(h,(R(28)+0x000015bcu),4));
AT(0x80045160u);W(3,R(18)<<3);
AT(0x80045164u);W(2,R(2)<<2);
AT(0x80045168u);W(1,0x800a0000u);
AT(0x8004516cu);W(1,R(1)+R(2));
AT(0x80045170u);L(2,readmem(h,(R(1)+0x00005528u),4));
AT(0x80045174u);W(18,R(18)+0x00000001u);
AT(0x80045178u);W(16,R(2)+R(3));
AT(0x8004517cu);W(2,R(18)<0x00000011u);
AT(0x80045180u);{uint32_t dest=(R(2)!=R(0))?0x80045198u:0x80045188u;W(0,0x80045188u);
AT(0x80045184u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800451d4u:{
AT(0x800451d4u);W(11,R(8)+R(0));
AT(0x800451d8u);L(5,readmem(h,(R(7)+0x00000000u),1));
AT(0x800451dcu);W(7,R(7)+0x00000001u);
AT(0x800451e0u);W(6,R(0)+0x00000004u);
AT(0x800451e4u);W(10,R(9)+R(0));
h->pc=0x800451e8u;return 1;
}
case 0x8004521cu:{
AT(0x8004521cu);L(5,readmem(h,(R(7)+0x00000000u),1));
AT(0x80045220u);W(7,R(7)+0x00000001u);
AT(0x80045224u);W(6,R(0)+0x00000004u);
AT(0x80045228u);W(10,R(9)+R(0));
h->pc=0x8004522cu;return 1;
}
case 0x80045260u:{
AT(0x80045260u);W(16,R(16)+0x00000078u);
AT(0x80045264u);W(8,R(8)+0xffffffffu);
AT(0x80045268u);{uint32_t dest=(R(8)!=R(0))?0x800451d4u:0x80045270u;W(0,0x80045270u);
AT(0x8004526cu);W(9,R(9)+0xfffffff0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8004537cu:{
AT(0x8004537cu);L(2,readmem(h,(R(28)+0x000015bcu),4));
AT(0x80045380u);W(0,R(0)<<0);
AT(0x80045384u);W(2,R(16)<R(2));
AT(0x80045388u);{uint32_t dest=(R(2)!=R(0))?0x8004531cu:0x80045390u;W(0,0x80045390u);
AT(0x8004538cu);W(18,R(18)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800477b8u:{
AT(0x800477b8u);W(17,0xff000000u);
AT(0x800477bcu);L(3,readmem(h,(R(22)+0x00000000u),4));
AT(0x800477c0u);L(4,readmem(h,(R(28)+0x00001738u),4));
AT(0x800477c4u);L(7,readmem(h,(R(28)+0x00001834u),4));
AT(0x800477c8u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x800477ccu);W(3,R(3)&R(17));
AT(0x800477d0u);W(2,R(2)&R(16));
AT(0x800477d4u);W(3,R(3)|R(2));
AT(0x800477d8u);writemem(h,(R(22)+0x00000000u),R(3),4);T();
AT(0x800477dcu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x800477e0u);W(3,R(7)+0x00000014u);
AT(0x800477e4u);writemem(h,(R(28)+0x00001834u),R(3),4);T();
AT(0x800477e8u);W(3,R(22)&R(16));
AT(0x800477ecu);W(2,R(2)&R(17));
AT(0x800477f0u);W(2,R(2)|R(3));
AT(0x800477f4u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
AT(0x800477f8u);W(2,R(0)+0x00000004u);
AT(0x800477fcu);writemem(h,(R(7)+0x00000003u),R(2),1);T();
AT(0x80047800u);W(2,R(0)+0x00000067u);
AT(0x80047804u);W(3,R(19)<<2);
AT(0x80047808u);W(3,R(3)+R(19));
AT(0x8004780cu);W(3,R(3)<<2);
AT(0x80047810u);writemem(h,(R(7)+0x00000007u),R(2),1);T();
AT(0x80047814u);W(2,0x80100000u);
AT(0x80047818u);W(2,R(2)+0x00001d90u);
AT(0x8004781cu);W(3,R(3)+R(2));
AT(0x80047820u);writemem(h,(R(7)+0x00000008u),R(20),2);T();
AT(0x80047824u);writemem(h,(R(7)+0x0000000au),R(21),2);T();
AT(0x80047828u);L(2,readmem(h,(R(3)+0x0000000eu),2));
AT(0x8004782cu);L(4,readmem(h,(R(7)+0x00000000u),4));
AT(0x80047830u);writemem(h,(R(7)+0x00000010u),R(2),2);T();
AT(0x80047834u);L(2,readmem(h,(R(3)+0x00000010u),2));
AT(0x80047838u);W(5,R(0)+R(0));
AT(0x8004783cu);writemem(h,(R(7)+0x00000012u),R(2),2);T();
AT(0x80047840u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x80047844u);W(6,R(0)+0x00000001u);
AT(0x80047848u);writemem(h,(R(7)+0x0000000cu),R(2),1);T();
AT(0x8004784cu);L(2,readmem(h,(R(3)+0x0000000cu),2));
AT(0x80047850u);W(18,R(18)<<5);
AT(0x80047854u);writemem(h,(R(7)+0x0000000du),R(2),1);T();
AT(0x80047858u);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x8004785cu);L(8,readmem(h,(R(28)+0x00001738u),4));
AT(0x80047860u);W(4,R(4)&R(17));
AT(0x80047864u);writemem(h,(R(7)+0x0000000eu),R(2),2);T();
AT(0x80047868u);L(2,readmem(h,(R(8)+0x00000080u),4));
AT(0x8004786cu);L(22,readmem(h,(R(28)+0x00001834u),4));
AT(0x80047870u);W(2,R(2)&R(16));
AT(0x80047874u);W(4,R(4)|R(2));
AT(0x80047878u);writemem(h,(R(7)+0x00000000u),R(4),4);T();
AT(0x8004787cu);W(4,R(22)+R(0));
AT(0x80047880u);L(2,readmem(h,(R(8)+0x00000080u),4));
AT(0x80047884u);W(7,R(7)&R(16));
AT(0x80047888u);W(2,R(2)&R(17));
AT(0x8004788cu);W(2,R(2)|R(7));
AT(0x80047890u);writemem(h,(R(8)+0x00000080u),R(2),4);T();
AT(0x80047894u);L(7,readmem(h,(R(3)+0x00000008u),2));
AT(0x80047898u);W(2,R(22)+0x0000000cu);
AT(0x8004789cu);writemem(h,(R(28)+0x00001834u),R(2),4);T();
AT(0x800478a0u);writemem(h,(R(29)+0x00000010u),R(0),4);T();
AT(0x800478a4u);W(7,R(7)&0x0000ff9fu);
AT(0x800478a8u);{uint32_t dest=0x80070bdcu;W(31,0x800478b0u);
AT(0x800478acu);W(7,R(7)|R(18));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80049494u:{
AT(0x80049494u);writemem(h,(R(5)+0x00000000u),R(0),4);T();
AT(0x80049498u);W(4,R(4)+0xffffffffu);
AT(0x8004949cu);{uint32_t dest=(R(4)!=R(0))?0x80049494u:0x800494a4u;W(0,0x800494a4u);
AT(0x800494a0u);W(5,R(5)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8005580cu:{
AT(0x8005580cu);L(31,readmem(h,(R(29)+0x00000014u),4));
AT(0x80055810u);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x80055814u);W(29,R(29)+0x00000018u);
AT(0x80055818u);{uint32_t dest=R(31);W(0,0x80055820u);
AT(0x8005581cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80055e90u:{
AT(0x80055e90u);{uint32_t dest=0x8004cdf4u;W(31,0x80055e98u);
AT(0x80055e94u);W(4,R(18)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8005a744u:{
AT(0x8005a744u);W(17,R(17)+0x00000002u);
AT(0x8005a748u);L(3,readmem(h,(R(17)+0x00000000u),2));
AT(0x8005a74cu);W(0,R(0)<<0);
AT(0x8005a750u);{uint32_t dest=(R(3)!=R(0))?0x8005a73cu:0x8005a758u;W(0,0x8005a758u);
AT(0x8005a754u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80062c2cu:{
AT(0x80062c2cu);W(18,R(18)+0x00000001u);
AT(0x80062c30u);W(2,(int32_t)(R(18))<4);
AT(0x80062c34u);{uint32_t dest=(R(2)!=R(0))?0x8006259cu:0x80062c3cu;W(0,0x80062c3cu);
AT(0x80062c38u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063b64u:{
AT(0x80063b64u);W(3,R(3)+0x00000001u);
AT(0x80063b68u);W(2,(int32_t)(R(3))<(int32_t)(R(6)));
AT(0x80063b6cu);{uint32_t dest=(R(2)!=R(0))?0x80063b54u:0x80063b74u;W(0,0x80063b74u);
AT(0x80063b70u);W(4,R(4)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063c50u:{
AT(0x80063c50u);W(3,R(3)+0x00000001u);
AT(0x80063c54u);W(2,(int32_t)(R(3))<(int32_t)(R(6)));
AT(0x80063c58u);{uint32_t dest=(R(2)!=R(0))?0x80063c40u:0x80063c60u;W(0,0x80063c60u);
AT(0x80063c5cu);W(4,R(4)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006400cu:{
AT(0x8006400cu);W(8,R(8)+0x00000001u);
AT(0x80064010u);W(2,(int32_t)(R(8))<(int32_t)(R(12)));
AT(0x80064014u);{uint32_t dest=(R(2)!=R(0))?0x80063ffcu:0x8006401cu;W(0,0x8006401cu);
AT(0x80064018u);W(3,R(3)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006417cu:{
AT(0x8006417cu);L(2,(int16_t)readmem(h,(R(3)+0x00000000u),2));
AT(0x80064180u);W(0,R(0)<<0);
AT(0x80064184u);{uint32_t dest=(R(2)==R(6))?0x8006419cu:0x8006418cu;W(0,0x8006418cu);
AT(0x80064188u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006441cu:{
AT(0x8006441cu);{uint32_t dest=((int32_t)(R(10))<=0)?0x80064428u:0x80064424u;W(0,0x80064424u);
AT(0x80064420u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064438u:{
AT(0x80064438u);{uint32_t dest=((int32_t)(R(9))<=0)?0x80064444u:0x80064440u;W(0,0x80064440u);
AT(0x8006443cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064454u:{
AT(0x80064454u);{uint32_t dest=(R(10)==R(9))?0x80064634u:0x8006445cu;W(0,0x8006445cu);
AT(0x80064458u);W(2,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800659d4u:{
AT(0x800659d4u);L(18,readmem(h,(R(28)+0x00001924u),4));
AT(0x800659d8u);W(16,0x80150000u);
AT(0x800659dcu);W(16,R(16)+0x000075a0u);
AT(0x800659e0u);{uint32_t dest=(R(18)==R(0))?0x80065a30u:0x800659e8u;W(0,0x800659e8u);
AT(0x800659e4u);W(20,0x00400000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065a10u:{
AT(0x80065a10u);L(2,readmem(h,(R(17)+0x00000000u),4));
AT(0x80065a14u);W(0,R(0)<<0);
AT(0x80065a18u);W(2,R(2)&R(19));
AT(0x80065a1cu);writemem(h,(R(17)+0x00000000u),R(2),4);T();
h->pc=0x80065a20u;return 1;
}
case 0x80065ba4u:{
AT(0x80065ba4u);W(17,R(29)+0x00000020u);
h->pc=0x80065ba8u;return 1;
}
case 0x80065bfcu:{
AT(0x80065bfcu);L(2,(int16_t)readmem(h,(R(19)+0x00000000u),2));
AT(0x80065c00u);W(0,R(0)<<0);
AT(0x80065c04u);{uint32_t dest=(R(2)==R(30))?0x80065decu:0x80065c0cu;W(0,0x80065c0cu);
AT(0x80065c08u);W(6,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065cc0u:{
AT(0x80065cc0u);L(2,(int16_t)readmem(h,(R(16)+0x0000001cu),2));
AT(0x80065cc4u);L(3,readmem(h,(R(16)+0x00000018u),2));
AT(0x80065cc8u);W(2,R(2)<<16);
AT(0x80065cccu);W(3,R(3)|R(2));
AT(0x80065cd0u);gte_write(h,12,0,R(20));T();
AT(0x80065cd4u);gte_write(h,14,0,R(3));T();
AT(0x80065cd8u);gte_write(h,13,0,R(18));T();
AT(0x80065cdcu);W(0,R(0)<<0);
AT(0x80065ce0u);W(0,R(0)<<0);
AT(0x80065ce4u);gte_cmd(h,0x01400006u);T();
AT(0x80065ce8u);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065cecu);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065cf0u);W(0,R(0)<<0);
AT(0x80065cf4u);{uint32_t dest=((int32_t)(R(2))>=0)?0x80065facu:0x80065cfcu;W(0,0x80065cfcu);
AT(0x80065cf8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065db0u:{
AT(0x80065db0u);L(2,(int16_t)readmem(h,(R(6)+0x0000001cu),2));
AT(0x80065db4u);L(3,readmem(h,(R(6)+0x00000018u),2));
AT(0x80065db8u);W(2,R(2)<<16);
AT(0x80065dbcu);W(3,R(3)|R(2));
AT(0x80065dc0u);gte_write(h,12,0,R(18));T();
AT(0x80065dc4u);gte_write(h,14,0,R(3));T();
AT(0x80065dc8u);gte_write(h,13,0,R(21));T();
AT(0x80065dccu);W(0,R(0)<<0);
AT(0x80065dd0u);W(0,R(0)<<0);
AT(0x80065dd4u);gte_cmd(h,0x01400006u);T();
AT(0x80065dd8u);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065ddcu);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065de0u);W(0,R(0)<<0);
AT(0x80065de4u);{uint32_t dest=((int32_t)(R(2))>=0)?0x80065facu:0x80065decu;W(0,0x80065decu);
AT(0x80065de8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065ef0u:{
AT(0x80065ef0u);W(8,R(3)+R(0));
h->pc=0x80065ef4u;return 1;
}
case 0x80065f88u:{
AT(0x80065f88u);W(8,R(3)+R(0));
h->pc=0x80065f8cu;return 1;
}
case 0x80065fd8u:{
AT(0x80065fd8u);W(2,0x800a0000u);
AT(0x80065fdcu);L(2,readmem(h,(R(2)+0xffffe8dcu),1));
AT(0x80065fe0u);W(0,R(0)<<0);
AT(0x80065fe4u);{uint32_t dest=(R(2)!=R(0))?0x80066074u:0x80065fecu;W(0,0x80065fecu);
AT(0x80065fe8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006603cu:{
AT(0x8006603cu);L(2,(int16_t)readmem(h,(R(16)+0x00000020u),2));
AT(0x80066040u);L(3,(int16_t)readmem(h,(R(16)+0x00000022u),2));
AT(0x80066044u);W(0,R(0)<<0);
AT(0x80066048u);W(2,R(2)-R(3));
AT(0x8006604cu);W(2,(int32_t)(R(2))<33);
AT(0x80066050u);{uint32_t dest=(R(2)!=R(0))?0x80066060u:0x80066058u;W(0,0x80066058u);
AT(0x80066054u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80066084u:{
AT(0x80066084u);L(31,readmem(h,(R(29)+0x00000094u),4));
AT(0x80066088u);L(30,readmem(h,(R(29)+0x00000090u),4));
AT(0x8006608cu);L(23,readmem(h,(R(29)+0x0000008cu),4));
AT(0x80066090u);L(22,readmem(h,(R(29)+0x00000088u),4));
AT(0x80066094u);L(21,readmem(h,(R(29)+0x00000084u),4));
AT(0x80066098u);L(20,readmem(h,(R(29)+0x00000080u),4));
AT(0x8006609cu);L(19,readmem(h,(R(29)+0x0000007cu),4));
AT(0x800660a0u);L(18,readmem(h,(R(29)+0x00000078u),4));
AT(0x800660a4u);L(17,readmem(h,(R(29)+0x00000074u),4));
AT(0x800660a8u);L(16,readmem(h,(R(29)+0x00000070u),4));
AT(0x800660acu);W(29,R(29)+0x00000098u);
AT(0x800660b0u);{uint32_t dest=R(31);W(0,0x800660b8u);
AT(0x800660b4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006c220u:{
AT(0x8006c220u);W(2,(int32_t)(R(3))<(int32_t)(R(16)));
AT(0x8006c224u);{uint32_t dest=(R(2)==R(0))?0x8006c220u:0x8006c22cu;W(0,0x8006c22cu);
AT(0x8006c228u);W(16,R(16)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006d51cu:{
AT(0x8006d51cu);W(2,0x80090000u);
AT(0x8006d520u);L(2,readmem(h,(R(2)+0x00006ca8u),4));
AT(0x8006d524u);W(3,0x80090000u);
AT(0x8006d528u);L(3,readmem(h,(R(3)+0x00006cacu),4));
AT(0x8006d52cu);W(29,R(29)+0xffffffe0u);
AT(0x8006d530u);writemem(h,(R(29)+0x00000018u),R(31),4);T();
AT(0x8006d534u);writemem(h,(R(29)+0x00000014u),R(17),4);T();
AT(0x8006d538u);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x8006d53cu);L(16,readmem(h,(R(2)+0x00000000u),4));
AT(0x8006d540u);L(2,readmem(h,(R(3)+0x00000000u),4));
AT(0x8006d544u);W(3,0x80090000u);
AT(0x8006d548u);L(3,readmem(h,(R(3)+0x00006cb0u),4));
AT(0x8006d54cu);W(0,R(0)<<0);
AT(0x8006d550u);W(2,R(2)-R(3));
AT(0x8006d554u);{uint32_t dest=((int32_t)(R(4))>=0)?0x8006d56cu:0x8006d55cu;W(0,0x8006d55cu);
AT(0x8006d558u);W(17,R(2)&0x0000ffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006d6d8u:{
AT(0x8006d6d8u);W(2,0x80090000u);
AT(0x8006d6dcu);L(2,readmem(h,(R(2)+0x00007dccu),4));
AT(0x8006d6e0u);W(0,R(0)<<0);
AT(0x8006d6e4u);W(2,(int32_t)(R(2))<(int32_t)(R(4)));
AT(0x8006d6e8u);{uint32_t dest=(R(2)!=R(0))?0x8006d68cu:0x8006d6f0u;W(0,0x8006d6f0u);
AT(0x8006d6ecu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006def8u:{
AT(0x8006def8u);W(17,R(17)+0x00000001u);
AT(0x8006defcu);W(2,(int32_t)(R(17))<8);
AT(0x8006df00u);{uint32_t dest=(R(2)!=R(0))?0x8006dee0u:0x8006df08u;W(0,0x8006df08u);
AT(0x8006df04u);W(16,R(16)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006fe50u:{
AT(0x8006fe50u);L(31,readmem(h,(R(29)+0x0000001cu),4));
AT(0x8006fe54u);L(16,readmem(h,(R(29)+0x00000018u),4));
AT(0x8006fe58u);W(29,R(29)+0x00000020u);
AT(0x8006fe5cu);{uint32_t dest=R(31);W(0,0x8006fe64u);
AT(0x8006fe60u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80070bdcu:{
AT(0x80070bdcu);W(29,R(29)+0xffffffe0u);
AT(0x80070be0u);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x80070be4u);W(16,R(4)+R(0));
AT(0x80070be8u);W(4,R(5)+R(0));
AT(0x80070becu);W(2,R(0)+0x00000002u);
AT(0x80070bf0u);W(5,R(6)+R(0));
AT(0x80070bf4u);writemem(h,(R(29)+0x00000014u),R(17),4);T();
AT(0x80070bf8u);L(17,readmem(h,(R(29)+0x00000030u),4));
AT(0x80070bfcu);W(6,R(7)&0x0000ffffu);
AT(0x80070c00u);writemem(h,(R(29)+0x00000018u),R(31),4);T();
AT(0x80070c04u);{uint32_t dest=0x800710dcu;W(31,0x80070c0cu);
AT(0x80070c08u);writemem(h,(R(16)+0x00000003u),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071114u:{
AT(0x80071114u);{uint32_t dest=(R(5)==R(0))?0x80071120u:0x8007111cu;W(0,0x8007111cu);
AT(0x80071118u);W(3,0xe1000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007112cu:{
AT(0x8007112cu);{uint32_t dest=R(31);W(0,0x80071134u);
AT(0x80071130u);W(2,R(3)|R(2));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800717a0u:{
AT(0x800717a0u);W(29,R(29)+0xffffffb0u);
AT(0x800717a4u);writemem(h,(R(29)+0x00000034u),R(17),4);T();
AT(0x800717a8u);W(17,R(4)+R(0));
AT(0x800717acu);writemem(h,(R(29)+0x00000038u),R(18),4);T();
AT(0x800717b0u);W(18,R(5)+R(0));
AT(0x800717b4u);writemem(h,(R(29)+0x00000048u),R(31),4);T();
AT(0x800717b8u);writemem(h,(R(29)+0x00000044u),R(21),4);T();
AT(0x800717bcu);writemem(h,(R(29)+0x00000040u),R(20),4);T();
AT(0x800717c0u);writemem(h,(R(29)+0x0000003cu),R(19),4);T();
AT(0x800717c4u);{uint32_t dest=0x800725fcu;W(31,0x800717ccu);
AT(0x800717c8u);writemem(h,(R(29)+0x00000030u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071814u:{
AT(0x80071814u);W(2,0x800a0000u);
AT(0x80071818u);L(2,(int16_t)readmem(h,(R(2)+0xffffc176u),2));
AT(0x8007181cu);W(4,R(3)+R(0));
AT(0x80071820u);W(3,R(2)+R(0));
AT(0x80071824u);W(2,(int32_t)(R(2))<(int32_t)(R(5)));
AT(0x80071828u);{uint32_t dest=(R(2)==R(0))?0x80071840u:0x80071830u;W(0,0x80071830u);
AT(0x8007182cu);W(2,R(4)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071908u:{
AT(0x80071908u);writemem(h,(R(2)+0x00000000u),R(4),4);T();
AT(0x8007190cu);W(3,0x800a0000u);
AT(0x80071910u);L(3,readmem(h,(R(3)+0xffffc240u),4));
AT(0x80071914u);L(2,readmem(h,(R(17)+0x00000000u),4));
AT(0x80071918u);W(0,R(0)<<0);
AT(0x8007191cu);writemem(h,(R(3)+0x00000000u),R(2),4);T();
AT(0x80071920u);W(3,0x800a0000u);
AT(0x80071924u);L(3,readmem(h,(R(3)+0xffffc240u),4));
AT(0x80071928u);L(2,readmem(h,(R(17)+0x00000004u),4));
AT(0x8007192cu);W(16,R(16)+0xffffffffu);
AT(0x80071930u);writemem(h,(R(3)+0x00000000u),R(2),4);T();
AT(0x80071934u);W(2,R(0)+0xffffffffu);
AT(0x80071938u);{uint32_t dest=(R(16)==R(2))?0x80071964u:0x80071940u;W(0,0x80071940u);
AT(0x8007193cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800719b4u:{
AT(0x800719b4u);L(31,readmem(h,(R(29)+0x00000048u),4));
AT(0x800719b8u);L(21,readmem(h,(R(29)+0x00000044u),4));
AT(0x800719bcu);L(20,readmem(h,(R(29)+0x00000040u),4));
AT(0x800719c0u);L(19,readmem(h,(R(29)+0x0000003cu),4));
AT(0x800719c4u);L(18,readmem(h,(R(29)+0x00000038u),4));
AT(0x800719c8u);L(17,readmem(h,(R(29)+0x00000034u),4));
AT(0x800719ccu);L(16,readmem(h,(R(29)+0x00000030u),4));
AT(0x800719d0u);W(29,R(29)+0x00000050u);
AT(0x800719d4u);{uint32_t dest=R(31);W(0,0x800719dcu);
AT(0x800719d8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071df8u:{
AT(0x80071df8u);{uint32_t dest=0x8006d88cu;W(31,0x80071e00u);
AT(0x80071dfcu);W(4,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071e60u:{
AT(0x80071e60u);W(2,0x800a0000u);
AT(0x80071e64u);L(2,readmem(h,(R(2)+0xffffc17cu),4));
AT(0x80071e68u);W(0,R(0)<<0);
AT(0x80071e6cu);{uint32_t dest=(R(2)!=R(0))?0x80071ed4u:0x80071e74u;W(0,0x80071e74u);
AT(0x80071e70u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071ea0u:{
AT(0x80071ea0u);W(4,0x800a0000u);
AT(0x80071ea4u);L(4,readmem(h,(R(4)+0xffffc27cu),4));
AT(0x80071ea8u);W(2,0x800a0000u);
AT(0x80071eacu);W(2,R(2)+0xffffc264u);
AT(0x80071eb0u);writemem(h,(R(2)+0x00000000u),R(19),4);T();
AT(0x80071eb4u);W(1,0x800a0000u);
AT(0x80071eb8u);writemem(h,(R(1)+0xffffc268u),R(16),4);T();
AT(0x80071ebcu);W(1,0x800a0000u);
AT(0x80071ec0u);writemem(h,(R(1)+0xffffc26cu),R(18),4);T();
AT(0x80071ec4u);{uint32_t dest=0x8006d88cu;W(31,0x80071eccu);
AT(0x80071ec8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007260cu:{
AT(0x8007260cu);W(2,R(2)+0x000000f0u);
AT(0x80072610u);W(1,0x800a0000u);
AT(0x80072614u);writemem(h,(R(1)+0xffffc288u),R(2),4);T();
AT(0x80072618u);W(1,0x800a0000u);
AT(0x8007261cu);writemem(h,(R(1)+0xffffc28cu),R(0),4);T();
AT(0x80072620u);L(31,readmem(h,(R(29)+0x00000010u),4));
AT(0x80072624u);W(29,R(29)+0x00000018u);
AT(0x80072628u);{uint32_t dest=R(31);W(0,0x80072630u);
AT(0x8007262cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d860u:{
AT(0x8007d860u);L(2,readmem(h,(R(3)+0x00000000u),4));
AT(0x8007d864u);W(16,R(16)+0x00000001u);
AT(0x8007d868u);W(18,R(18)&R(2));
AT(0x8007d86cu);W(2,(int32_t)(R(16))<15);
AT(0x8007d870u);{uint32_t dest=(R(2)!=R(0))?0x8007d860u:0x8007d878u;W(0,0x8007d878u);
AT(0x8007d874u);W(3,R(3)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d8d8u:{
AT(0x8007d8d8u);W(2,0x80100000u);
AT(0x8007d8dcu);L(2,readmem(h,(R(2)+0x00000ff8u),1));
AT(0x8007d8e0u);W(16,R(16)+0x00000001u);
AT(0x8007d8e4u);W(2,(int32_t)(R(16))<(int32_t)(R(2)));
AT(0x8007d8e8u);{uint32_t dest=(R(2)!=R(0))?0x8007d898u:0x8007d8f0u;W(0,0x8007d8f0u);
AT(0x8007d8ecu);W(17,R(17)+0x00000034u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d9c8u:{
AT(0x8007d9c8u);L(2,readmem(h,(R(5)+0x00000000u),1));
AT(0x8007d9ccu);W(0,R(0)<<0);
AT(0x8007d9d0u);W(2,R(2)&0x00000001u);
AT(0x8007d9d4u);{uint32_t dest=(R(2)==R(0))?0x8007d9fcu:0x8007d9dcu;W(0,0x8007d9dcu);
AT(0x8007d9d8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007da90u:{
AT(0x8007da90u);writemem(h,(R(5)+0x00000000u),R(0),1);T();
AT(0x8007da94u);W(5,R(5)+0x00000001u);
AT(0x8007da98u);W(9,R(9)+0x00000010u);
AT(0x8007da9cu);W(8,R(8)+0x00000010u);
AT(0x8007daa0u);W(4,R(4)+0x00000010u);
AT(0x8007daa4u);W(7,R(7)+0x00000010u);
AT(0x8007daa8u);W(2,(int32_t)(R(5))<(int32_t)(R(10)));
AT(0x8007daacu);{uint32_t dest=(R(2)!=R(0))?0x8007d9c8u:0x8007dab4u;W(0,0x8007dab4u);
AT(0x8007dab0u);W(6,R(6)+0x00000010u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800826d4u:{
AT(0x800826d4u);L(2,readmem(h,(R(5)+0x00000000u),1));
AT(0x800826d8u);W(5,R(5)+0x00000001u);
AT(0x800826dcu);W(4,R(4)+0xffffffffu);
AT(0x800826e0u);writemem(h,(R(3)+0x00000000u),R(2),1);T();
AT(0x800826e4u);{uint32_t dest=(R(4)!=R(6))?0x800826d4u:0x800826ecu;W(0,0x800826ecu);
AT(0x800826e8u);W(3,R(3)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082b5cu:{
AT(0x80082b5cu);W(3,0x800e0000u);
AT(0x80082b60u);L(3,readmem(h,(R(3)+0xffff8160u),4));
AT(0x80082b64u);W(0,R(0)<<0);
AT(0x80082b68u);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80082b6cu);{uint32_t dest=(R(3)!=R(0))?0x80082b9cu:0x80082b74u;W(0,0x80082b74u);
AT(0x80082b70u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082c1cu:{
AT(0x80082c1cu);{uint32_t dest=0x8006d864u;W(31,0x80082c24u);
AT(0x80082c20u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082d74u:{
AT(0x80082d74u);{uint32_t dest=(R(23)==R(0))?0x80082b54u:0x80082d7cu;W(0,0x80082d7cu);
AT(0x80082d78u);W(2,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082fe4u:{
AT(0x80082fe4u);W(3,0x800e0000u);
AT(0x80082fe8u);L(3,readmem(h,(R(3)+0xffff8164u),4));
AT(0x80082fecu);W(0,R(0)<<0);
AT(0x80082ff0u);W(2,R(3)+0x00000001u);
AT(0x80082ff4u);W(1,0x800e0000u);
AT(0x80082ff8u);writemem(h,(R(1)+0xffff8164u),R(2),4);T();
AT(0x80082ffcu);W(2,0x003c0000u);
AT(0x80083000u);W(2,(int32_t)(R(2))<(int32_t)(R(3)));
AT(0x80083004u);{uint32_t dest=(R(2)==R(0))?0x80083080u:0x8008300cu;W(0,0x8008300cu);
AT(0x80083008u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80083094u:{
AT(0x80083094u);{uint32_t dest=(R(2)==R(0))?0x80083144u:0x8008309cu;W(0,0x8008309cu);
AT(0x80083098u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084c04u:{
AT(0x80084c04u);L(2,readmem(h,(R(17)+0xfffffff8u),4));
AT(0x80084c08u);W(0,R(0)<<0);
AT(0x80084c0cu);{uint32_t dest=((int32_t)(R(2))<0)?0x80084c34u:0x80084c14u;W(0,0x80084c14u);
AT(0x80084c10u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084c4cu:{
AT(0x80084c4cu);{uint32_t dest=(R(18)!=R(0))?0x80084c5cu:0x80084c54u;W(0,0x80084c54u);
AT(0x80084c50u);W(4,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
default:return 0;}}
