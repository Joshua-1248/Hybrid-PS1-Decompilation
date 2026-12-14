#include "micro_ops.h"
#include <limits.h>
#undef AT
#define AT(a) do { h->at=(a); if(h->stopped || h->steps>=h->limit) { if(!h->stopped) stop(h,"instruction budget",h->at); return 1; } } while(0)
int micro_group_2(H*h){switch(h->pc){
case 0x8001cd78u:{
AT(0x8001cd78u);{uint32_t dest=(R(4)==R(0))?0x8001cd50u:0x8001cd80u;W(0,0x8001cd80u);
AT(0x8001cd7cu);W(2,R(0)+0x00000005u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fb2cu:{
AT(0x8001fb2cu);W(9,R(13)+0x00000001u);
AT(0x8001fb30u);W(2,R(7)<<16);
AT(0x8001fb34u);W(2,(int32_t)(R(2))>>16);
AT(0x8001fb38u);{uint32_t dest=(R(9)!=R(2))?0x8001fb44u:0x8001fb40u;W(0,0x8001fb40u);
AT(0x8001fb3cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fbacu:{
AT(0x8001fbacu);W(6,R(0)+0x00000001u);
h->pc=0x8001fbb0u;return 1;
}
case 0x8001fbc8u:{
AT(0x8001fbc8u);W(5,R(0)+0x00000001u);
h->pc=0x8001fbccu;return 1;
}
case 0x8001fd6cu:{
AT(0x8001fd6cu);W(13,R(13)+0x00000001u);
h->pc=0x8001fd70u;return 1;
}
case 0x8002a46cu:{
AT(0x8002a46cu);gte_write(h,0,0,readmem(h,(R(24)+0x00000000u),4));T();
AT(0x8002a470u);gte_write(h,1,0,readmem(h,(R(24)+0x00000004u),4));T();
AT(0x8002a474u);W(0,R(0)<<0);
AT(0x8002a478u);W(0,R(0)<<0);
AT(0x8002a47cu);gte_cmd(h,0x00480012u);T();
AT(0x8002a480u);W(24,R(24)+0x0000000cu);
AT(0x8002a484u);W(3,R(3)+0x00000008u);
AT(0x8002a488u);L(12,gte_read(h,9,0));
AT(0x8002a48cu);L(13,gte_read(h,10,0));
AT(0x8002a490u);L(14,gte_read(h,11,0));
AT(0x8002a494u);writemem(h,(R(3)+0x00000000u),R(12),2);T();
AT(0x8002a498u);writemem(h,(R(3)+0x00000002u),R(13),2);T();
AT(0x8002a49cu);writemem(h,(R(3)+0x00000004u),R(14),2);T();
AT(0x8002a4a0u);L(2,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002a4a4u);W(0,R(0)<<0);
AT(0x8002a4a8u);W(2,R(2)+0xffffffffu);
AT(0x8002a4acu);{uint32_t dest=(R(2)!=R(0))?0x8002a46cu:0x8002a4b4u;W(0,0x8002a4b4u);
AT(0x8002a4b0u);writemem(h,(R(29)+0x00000010u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002a71cu:{
AT(0x8002a71cu);L(2,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002a720u);W(0,R(0)<<0);
AT(0x8002a724u);{uint32_t dest=((int32_t)(R(2))<=0)?0x8002b2e8u:0x8002a72cu;W(0,0x8002a72cu);
AT(0x8002a728u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b0a8u:{
AT(0x8002b0a8u);W(5,0x800a0000u);
AT(0x8002b0acu);L(5,readmem(h,(R(5)+0xffffe888u),4));
AT(0x8002b0b0u);W(8,R(7)&0x000000ffu);
AT(0x8002b0b4u);W(2,R(5)+0x00000034u);
AT(0x8002b0b8u);W(1,0x800a0000u);
AT(0x8002b0bcu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002b0c0u);W(2,R(0)+0x0000000cu);
AT(0x8002b0c4u);writemem(h,(R(5)+0x00000003u),R(2),1);T();
AT(0x8002b0c8u);W(2,R(8)<<1);
AT(0x8002b0ccu);W(2,R(2)+R(8));
AT(0x8002b0d0u);W(2,R(2)<<2);
AT(0x8002b0d4u);W(2,R(2)+R(24));
AT(0x8002b0d8u);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002b0dcu);W(0,R(0)<<0);
AT(0x8002b0e0u);writemem(h,(R(29)+0x00000000u),R(3),2);T();
AT(0x8002b0e4u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002b0e8u);W(0,R(0)<<0);
AT(0x8002b0ecu);writemem(h,(R(29)+0x00000002u),R(3),2);T();
AT(0x8002b0f0u);L(2,readmem(h,(R(2)+0x0000000au),2));
AT(0x8002b0f4u);W(0,R(0)<<0);
AT(0x8002b0f8u);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002b0fcu);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002b100u);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002b104u);W(2,R(9)+0x0000000cu);
AT(0x8002b108u);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002b10cu);W(0,R(0)<<0);
AT(0x8002b110u);W(0,R(0)<<0);
AT(0x8002b114u);gte_cmd(h,0x00e80413u);T();
AT(0x8002b118u);W(7,R(6)&0x000000ffu);
AT(0x8002b11cu);W(2,R(7)<<1);
AT(0x8002b120u);W(2,R(2)+R(7));
AT(0x8002b124u);W(2,R(2)<<2);
AT(0x8002b128u);W(2,R(2)+R(24));
AT(0x8002b12cu);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002b130u);W(0,R(0)<<0);
AT(0x8002b134u);writemem(h,(R(29)+0x00000000u),R(3),2);T();
AT(0x8002b138u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002b13cu);W(0,R(0)<<0);
AT(0x8002b140u);writemem(h,(R(29)+0x00000002u),R(3),2);T();
AT(0x8002b144u);L(2,readmem(h,(R(2)+0x0000000au),2));
AT(0x8002b148u);W(0,R(0)<<0);
AT(0x8002b14cu);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002b150u);L(2,readmem(h,(R(9)+0x00000004u),2));
AT(0x8002b154u);W(0,R(0)<<0);
AT(0x8002b158u);writemem(h,(R(5)+0x0000000cu),R(2),2);T();
AT(0x8002b15cu);L(2,readmem(h,(R(9)+0x00000006u),2));
AT(0x8002b160u);W(0,R(0)<<0);
AT(0x8002b164u);writemem(h,(R(5)+0x00000018u),R(2),2);T();
AT(0x8002b168u);L(2,readmem(h,(R(9)+0x00000008u),2));
AT(0x8002b16cu);W(0,R(0)<<0);
AT(0x8002b170u);writemem(h,(R(5)+0x00000024u),R(2),2);T();
AT(0x8002b174u);W(4,0x800a0000u);
AT(0x8002b178u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002b17cu);L(3,readmem(h,(R(5)+0x00000000u),4));
AT(0x8002b180u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002b184u);W(3,R(3)&R(16));
AT(0x8002b188u);W(2,R(2)&R(15));
AT(0x8002b18cu);W(3,R(3)|R(2));
AT(0x8002b190u);writemem(h,(R(5)+0x00000000u),R(3),4);T();
AT(0x8002b194u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002b198u);W(3,R(5)&R(15));
AT(0x8002b19cu);W(2,R(2)&R(16));
AT(0x8002b1a0u);W(2,R(2)|R(3));
AT(0x8002b1a4u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
AT(0x8002b1a8u);W(2,R(5)+0x00000004u);
AT(0x8002b1acu);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002b1b0u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002b1b4u);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002b1b8u);W(2,R(9)+0x00000010u);
AT(0x8002b1bcu);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002b1c0u);W(0,R(0)<<0);
AT(0x8002b1c4u);W(0,R(0)<<0);
AT(0x8002b1c8u);gte_cmd(h,0x00e80413u);T();
AT(0x8002b1ccu);W(6,R(25)&0x000000ffu);
AT(0x8002b1d0u);W(2,R(6)<<1);
AT(0x8002b1d4u);W(2,R(2)+R(6));
AT(0x8002b1d8u);W(2,R(2)<<2);
AT(0x8002b1dcu);W(2,R(2)+R(24));
AT(0x8002b1e0u);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002b1e4u);W(0,R(0)<<0);
AT(0x8002b1e8u);writemem(h,(R(29)+0x00000000u),R(3),2);T();
AT(0x8002b1ecu);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002b1f0u);W(0,R(0)<<0);
AT(0x8002b1f4u);writemem(h,(R(29)+0x00000002u),R(3),2);T();
AT(0x8002b1f8u);L(2,readmem(h,(R(2)+0x0000000au),2));
AT(0x8002b1fcu);W(0,R(0)<<0);
AT(0x8002b200u);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002b204u);W(2,R(0)+0x0000003eu);
AT(0x8002b208u);writemem(h,(R(5)+0x00000007u),R(2),1);T();
AT(0x8002b20cu);W(2,R(5)+0x00000010u);
AT(0x8002b210u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002b214u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002b218u);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002b21cu);W(2,R(9)+0x00000014u);
AT(0x8002b220u);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002b224u);W(0,R(0)<<0);
AT(0x8002b228u);W(0,R(0)<<0);
AT(0x8002b22cu);gte_cmd(h,0x00e80413u);T();
AT(0x8002b230u);L(2,readmem(h,(R(9)+0x0000000au),2));
AT(0x8002b234u);W(4,R(17)&0x000000ffu);
AT(0x8002b238u);writemem(h,(R(5)+0x00000030u),R(2),2);T();
AT(0x8002b23cu);W(2,R(4)<<1);
AT(0x8002b240u);W(2,R(2)+R(4));
AT(0x8002b244u);W(2,R(2)<<2);
AT(0x8002b248u);W(2,R(2)+R(24));
AT(0x8002b24cu);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002b250u);W(0,R(0)<<0);
AT(0x8002b254u);writemem(h,(R(29)+0x00000000u),R(3),2);T();
AT(0x8002b258u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002b25cu);W(0,R(0)<<0);
AT(0x8002b260u);writemem(h,(R(29)+0x00000002u),R(3),2);T();
AT(0x8002b264u);L(2,readmem(h,(R(2)+0x0000000au),2));
AT(0x8002b268u);W(0,R(0)<<0);
AT(0x8002b26cu);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002b270u);W(2,R(5)+0x0000001cu);
AT(0x8002b274u);writemem(h,(R(5)+0x0000000eu),R(21),2);T();
AT(0x8002b278u);writemem(h,(R(5)+0x0000001au),R(20),2);T();
AT(0x8002b27cu);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002b280u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002b284u);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002b288u);W(2,R(9)+0x00000018u);
AT(0x8002b28cu);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002b290u);W(0,R(0)<<0);
AT(0x8002b294u);W(0,R(0)<<0);
AT(0x8002b298u);gte_cmd(h,0x00e80413u);T();
AT(0x8002b29cu);W(8,R(8)<<2);
AT(0x8002b2a0u);W(8,R(8)+R(11));
AT(0x8002b2a4u);W(7,R(7)<<2);
AT(0x8002b2a8u);W(7,R(7)+R(11));
AT(0x8002b2acu);W(6,R(6)<<2);
AT(0x8002b2b0u);L(2,readmem(h,(R(8)+0x00000000u),4));
AT(0x8002b2b4u);W(6,R(6)+R(11));
AT(0x8002b2b8u);writemem(h,(R(5)+0x00000008u),R(2),4);T();
AT(0x8002b2bcu);L(2,readmem(h,(R(7)+0x00000000u),4));
AT(0x8002b2c0u);W(4,R(4)<<2);
AT(0x8002b2c4u);writemem(h,(R(5)+0x00000014u),R(2),4);T();
AT(0x8002b2c8u);L(2,readmem(h,(R(6)+0x00000000u),4));
AT(0x8002b2ccu);W(4,R(4)+R(11));
AT(0x8002b2d0u);writemem(h,(R(5)+0x00000020u),R(2),4);T();
AT(0x8002b2d4u);L(2,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002b2d8u);W(0,R(0)<<0);
AT(0x8002b2dcu);writemem(h,(R(5)+0x0000002cu),R(2),4);T();
AT(0x8002b2e0u);W(5,R(5)+0x00000028u);
AT(0x8002b2e4u);writemem(h,(R(5)+0x00000000u),gte_read(h,22,0),4);T();
h->pc=0x8002b2e8u;return 1;
}
case 0x8002b3a4u:{
AT(0x8002b3a4u);L(3,(int16_t)readmem(h,(R(4)+0x00000044u),2));
AT(0x8002b3a8u);W(0,R(0)<<0);
AT(0x8002b3acu);W(2,R(3)<<4);
AT(0x8002b3b0u);W(2,R(2)-R(3));
AT(0x8002b3b4u);W(2,R(2)<<2);
AT(0x8002b3b8u);W(2,R(2)+R(3));
AT(0x8002b3bcu);{uint32_t dest=0x8002b3c8u;W(0,0x8002b3c4u);
AT(0x8002b3c0u);W(20,R(2)&0x00000fffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b464u:{
AT(0x8002b464u);W(2,R(2)+R(19));
AT(0x8002b468u);W(2,R(2)<<5);
AT(0x8002b46cu);md(h,R(2),R(3),1,1);
AT(0x8002b470u);{uint32_t dest=(R(3)!=R(0))?0x8002b47cu:0x8002b478u;W(0,0x8002b478u);
AT(0x8002b474u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b490u:{
AT(0x8002b490u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x8002b494u;return 1;
}
case 0x8002b6b0u:{
AT(0x8002b6b0u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x8002b6b4u;return 1;
}
case 0x8002b6ccu:{
AT(0x8002b6ccu);W(16,h->lo);
AT(0x8002b6d0u);writemem(h,(R(4)+0x0000000eu),R(5),2);T();
AT(0x8002b6d4u);L(2,readmem(h,(R(6)+0x0000007cu),4));
AT(0x8002b6d8u);W(14,(int32_t)(R(7))>>16);
AT(0x8002b6dcu);W(2,R(2)&R(8));
AT(0x8002b6e0u);W(3,R(3)|R(2));
AT(0x8002b6e4u);writemem(h,(R(4)+0x00000000u),R(3),4);T();
AT(0x8002b6e8u);L(2,readmem(h,(R(6)+0x0000007cu),4));
AT(0x8002b6ecu);W(4,R(4)&R(8));
AT(0x8002b6f0u);W(2,R(2)&R(10));
AT(0x8002b6f4u);W(2,R(2)|R(4));
AT(0x8002b6f8u);writemem(h,(R(6)+0x0000007cu),R(2),4);T();
h->pc=0x8002b6fcu;return 1;
}
case 0x8002b9f4u:{
AT(0x8002b9f4u);L(31,readmem(h,(R(29)+0x0000006cu),4));
AT(0x8002b9f8u);L(30,readmem(h,(R(29)+0x00000068u),4));
AT(0x8002b9fcu);L(23,readmem(h,(R(29)+0x00000064u),4));
AT(0x8002ba00u);L(22,readmem(h,(R(29)+0x00000060u),4));
AT(0x8002ba04u);L(21,readmem(h,(R(29)+0x0000005cu),4));
AT(0x8002ba08u);L(20,readmem(h,(R(29)+0x00000058u),4));
AT(0x8002ba0cu);L(19,readmem(h,(R(29)+0x00000054u),4));
AT(0x8002ba10u);L(18,readmem(h,(R(29)+0x00000050u),4));
AT(0x8002ba14u);L(17,readmem(h,(R(29)+0x0000004cu),4));
AT(0x8002ba18u);L(16,readmem(h,(R(29)+0x00000048u),4));
AT(0x8002ba1cu);W(29,R(29)+0x00000070u);
AT(0x8002ba20u);{uint32_t dest=R(31);W(0,0x8002ba28u);
AT(0x8002ba24u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bac4u:{
AT(0x8002bac4u);{uint32_t dest=(R(2)==R(0))?0x8002bad4u:0x8002baccu;W(0,0x8002baccu);
AT(0x8002bac8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bb10u:{
AT(0x8002bb10u);W(2,R(4)<<16);
AT(0x8002bb14u);W(2,(int32_t)(R(2))>>16);
AT(0x8002bb18u);W(3,R(2)<<2);
AT(0x8002bb1cu);W(3,R(3)+R(2));
AT(0x8002bb20u);W(3,R(3)<<2);
AT(0x8002bb24u);W(2,0x80100000u);
AT(0x8002bb28u);W(2,R(2)+0x00001d90u);
AT(0x8002bb2cu);W(3,R(3)+R(2));
AT(0x8002bb30u);L(14,readmem(h,(R(3)+0x0000000eu),2));
AT(0x8002bb34u);L(5,readmem(h,(R(6)+0x00000008u),4));
AT(0x8002bb38u);W(0,R(0)<<0);
AT(0x8002bb3cu);md(h,R(14),R(5),1,0);
AT(0x8002bb40u);W(9,h->lo);
AT(0x8002bb44u);W(0,R(0)<<0);
AT(0x8002bb48u);W(0,R(0)<<0);
AT(0x8002bb4cu);md(h,R(8),R(5),1,0);
AT(0x8002bb50u);L(2,readmem(h,(R(6)+0x00000014u),2));
AT(0x8002bb54u);W(4,0x800a0000u);
AT(0x8002bb58u);L(4,readmem(h,(R(4)+0xffffe8c4u),2));
AT(0x8002bb5cu);L(13,readmem(h,(R(3)+0x00000010u),2));
AT(0x8002bb60u);W(3,0x800a0000u);
AT(0x8002bb64u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002bb68u);W(2,R(2)-R(4));
AT(0x8002bb6cu);writemem(h,(R(29)+0x00000000u),R(2),2);T();
AT(0x8002bb70u);W(8,h->lo);
AT(0x8002bb74u);writemem(h,(R(29)+0x00000008u),R(2),2);T();
AT(0x8002bb78u);L(2,readmem(h,(R(6)+0x00000016u),2));
AT(0x8002bb7cu);md(h,R(13),R(5),1,0);
AT(0x8002bb80u);W(2,R(2)-R(3));
AT(0x8002bb84u);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002bb88u);writemem(h,(R(29)+0x0000000cu),R(2),2);T();
AT(0x8002bb8cu);L(2,readmem(h,(R(6)+0x00000018u),2));
AT(0x8002bb90u);W(3,0x800a0000u);
AT(0x8002bb94u);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002bb98u);W(0,R(0)<<0);
AT(0x8002bb9cu);W(2,R(2)-R(3));
AT(0x8002bba0u);W(5,(int32_t)(R(9))>>16);
AT(0x8002bba4u);W(8,(int32_t)(R(8))>>16);
AT(0x8002bba8u);W(2,R(2)-R(8));
AT(0x8002bbacu);writemem(h,(R(29)+0x00000002u),R(2),2);T();
AT(0x8002bbb0u);W(24,h->lo);
AT(0x8002bbb4u);W(4,(int32_t)(R(24))>>15);
AT(0x8002bbb8u);W(2,R(2)-R(4));
AT(0x8002bbbcu);W(2,R(2)-R(8));
AT(0x8002bbc0u);writemem(h,(R(29)+0x0000000au),R(2),2);T();
AT(0x8002bbc4u);W(2,R(29)+0x00000008u);
AT(0x8002bbc8u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002bbccu);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002bbd0u);gte_write(h,2,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002bbd4u);gte_write(h,3,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002bbd8u);gte_write(h,4,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002bbdcu);gte_write(h,5,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002bbe0u);W(0,R(0)<<0);
AT(0x8002bbe4u);W(0,R(0)<<0);
AT(0x8002bbe8u);gte_cmd(h,0x00280030u);T();
AT(0x8002bbecu);W(2,R(29)+0x00000020u);
AT(0x8002bbf0u);L(12,gte_read(h,31,1));
AT(0x8002bbf4u);W(0,R(0)<<0);
AT(0x8002bbf8u);writemem(h,(R(2)+0x00000000u),R(12),4);T();
AT(0x8002bbfcu);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002bc00u);W(3,0x00040000u);
AT(0x8002bc04u);W(2,R(2)&R(3));
AT(0x8002bc08u);{uint32_t dest=(R(2)!=R(0))?0x8002bfb4u:0x8002bc10u;W(0,0x8002bc10u);
AT(0x8002bc0cu);W(2,R(29)+0x00000010u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bc78u:{
AT(0x8002bc78u);{uint32_t dest=(R(3)!=R(1))?0x8002bc84u:0x8002bc80u;W(0,0x8002bc80u);
AT(0x8002bc7cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bca4u:{
AT(0x8002bca4u);W(2,R(7)&0x00000100u);
AT(0x8002bca8u);{uint32_t dest=(R(2)==R(0))?0x8002bce0u:0x8002bcb0u;W(0,0x8002bcb0u);
AT(0x8002bcacu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bce0u:{
AT(0x8002bce0u);W(15,0x800a0000u);
AT(0x8002bce4u);W(15,R(15)+0xffffe84cu);
AT(0x8002bce8u);gte_write(h,6,0,readmem(h,(R(15)+0x00000000u),4));T();
AT(0x8002bcecu);L(2,readmem(h,(R(29)+0x00000024u),4));
AT(0x8002bcf0u);W(0,R(0)<<0);
AT(0x8002bcf4u);W(2,R(2)<<1);
AT(0x8002bcf8u);gte_write(h,8,0,R(2));T();
AT(0x8002bcfcu);W(0,R(0)<<0);
AT(0x8002bd00u);W(0,R(0)<<0);
AT(0x8002bd04u);gte_cmd(h,0x00780010u);T();
AT(0x8002bd08u);W(2,R(29)+0x00000028u);
AT(0x8002bd0cu);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002bd10u);L(2,readmem(h,(R(29)+0x00000028u),4));
AT(0x8002bd14u);W(0,R(0)<<0);
AT(0x8002bd18u);writemem(h,(R(8)+0x00000004u),R(2),4);T();
h->pc=0x8002bd1cu;return 1;
}
case 0x8002bd64u:{
AT(0x8002bd64u);W(2,R(11)&0x00000800u);
AT(0x8002bd68u);{uint32_t dest=(R(2)==R(0))?0x8002bd98u:0x8002bd70u;W(0,0x8002bd70u);
AT(0x8002bd6cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bdf0u:{
AT(0x8002bdf0u);W(0,R(0)<<0);
AT(0x8002bdf4u);writemem(h,(R(8)+0x00000016u),R(2),2);T();
AT(0x8002bdf8u);W(2,R(11)&0x00002000u);
AT(0x8002bdfcu);{uint32_t dest=(R(2)==R(0))?0x8002be64u:0x8002be04u;W(0,0x8002be04u);
AT(0x8002be00u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bfb4u:{
AT(0x8002bfb4u);W(29,R(29)+0x00000038u);
AT(0x8002bfb8u);{uint32_t dest=R(31);W(0,0x8002bfc0u);
AT(0x8002bfbcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c0c4u:{
AT(0x8002c0c4u);pc_store_sxy(h,(R(4)+0x00000000u),14);T();
AT(0x8002c0c8u);W(2,R(29)+0x0000004cu);
AT(0x8002c0ccu);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002c0d0u);W(2,R(29)+0x00000018u);
AT(0x8002c0d4u);gte_write(h,0,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002c0d8u);gte_write(h,1,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002c0dcu);W(0,R(0)<<0);
AT(0x8002c0e0u);W(0,R(0)<<0);
AT(0x8002c0e4u);gte_cmd(h,0x00180001u);T();
AT(0x8002c0e8u);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x8002c0ecu);L(2,readmem(h,(R(29)+0x00000018u),2));
AT(0x8002c0f0u);W(0,R(0)<<0);
AT(0x8002c0f4u);writemem(h,(R(29)+0x00000010u),R(2),2);T();
AT(0x8002c0f8u);L(3,readmem(h,(R(20)+0x00000000u),2));
AT(0x8002c0fcu);W(0,R(0)<<0);
AT(0x8002c100u);W(2,R(3)&0x00000200u);
AT(0x8002c104u);{uint32_t dest=(R(2)==R(0))?0x8002c11cu:0x8002c10cu;W(0,0x8002c10cu);
AT(0x8002c108u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c144u:{
AT(0x8002c144u);W(2,R(3)+0x00000010u);
h->pc=0x8002c148u;return 1;
}
case 0x8002c178u:{
AT(0x8002c178u);writemem(h,(R(29)+0x00000022u),R(2),1);T();
AT(0x8002c17cu);writemem(h,(R(29)+0x00000021u),R(2),1);T();
AT(0x8002c180u);writemem(h,(R(29)+0x00000020u),R(2),1);T();
AT(0x8002c184u);W(2,R(29)+0x00000020u);
AT(0x8002c188u);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002c18cu);L(13,readmem(h,(R(29)+0x0000004cu),4));
AT(0x8002c190u);W(0,R(0)<<0);
AT(0x8002c194u);gte_write(h,8,0,R(13));T();
AT(0x8002c198u);W(0,R(0)<<0);
AT(0x8002c19cu);W(0,R(0)<<0);
AT(0x8002c1a0u);gte_cmd(h,0x00780010u);T();
AT(0x8002c1a4u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
h->pc=0x8002c1a8u;return 1;
}
case 0x8002c204u:{
AT(0x8002c204u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x8002c208u;return 1;
}
case 0x8002c220u:{
AT(0x8002c220u);W(16,h->lo);
AT(0x8002c224u);{uint32_t dest=0x8004790cu;W(31,0x8002c22cu);
AT(0x8002c228u);W(4,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c36cu:{
AT(0x8002c36cu);{uint32_t dest=0x8004790cu;W(31,0x8002c374u);
AT(0x8002c370u);W(4,R(0)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c49cu:{
AT(0x8002c49cu);{uint32_t dest=(R(2)!=R(1))?0x8002c4a8u:0x8002c4a4u;W(0,0x8002c4a4u);
AT(0x8002c4a0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c644u:{
AT(0x8002c644u);W(29,R(29)+0xffffffe8u);
AT(0x8002c648u);W(6,R(4)+R(0));
AT(0x8002c64cu);W(2,R(5)+R(0));
AT(0x8002c650u);writemem(h,(R(29)+0x00000010u),R(31),4);T();
AT(0x8002c654u);L(4,(int16_t)readmem(h,(R(2)+0x00000002u),2));
AT(0x8002c658u);L(7,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x8002c65cu);{uint32_t dest=0x8002bae4u;W(31,0x8002c664u);
AT(0x8002c660u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c6a8u:{
AT(0x8002c6a8u);W(29,R(29)+0xffffffe0u);
AT(0x8002c6acu);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x8002c6b0u);W(16,R(4)+R(0));
AT(0x8002c6b4u);writemem(h,(R(29)+0x00000014u),R(17),4);T();
AT(0x8002c6b8u);W(17,R(5)+R(0));
AT(0x8002c6bcu);writemem(h,(R(29)+0x00000018u),R(31),4);T();
AT(0x8002c6c0u);L(3,(int16_t)readmem(h,(R(16)+0x00000014u),2));
AT(0x8002c6c4u);W(4,0x800a0000u);
AT(0x8002c6c8u);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c4u),2));
AT(0x8002c6ccu);L(2,(int16_t)readmem(h,(R(16)+0x00000016u),2));
AT(0x8002c6d0u);W(5,0x800a0000u);
AT(0x8002c6d4u);L(5,(int16_t)readmem(h,(R(5)+0xffffe8cau),2));
AT(0x8002c6d8u);W(4,R(3)-R(4));
AT(0x8002c6dcu);{uint32_t dest=0x8009d5b4u;W(31,0x8002c6e4u);
AT(0x8002c6e0u);W(5,R(2)-R(5));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c748u:{
AT(0x8002c748u);{uint32_t dest=0x8002bae4u;W(31,0x8002c750u);
AT(0x8002c74cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c7e0u:{
AT(0x8002c7e0u);L(22,readmem(h,(R(3)+0x0000000eu),2));
AT(0x8002c7e4u);L(2,readmem(h,(R(21)+0x00000008u),4));
AT(0x8002c7e8u);W(0,R(0)<<0);
AT(0x8002c7ecu);md(h,R(22),R(2),1,0);
AT(0x8002c7f0u);L(23,readmem(h,(R(3)+0x00000010u),2));
AT(0x8002c7f4u);W(4,0x800a0000u);
AT(0x8002c7f8u);L(4,readmem(h,(R(4)+0xffffe8c6u),2));
AT(0x8002c7fcu);writemem(h,(R(29)+0x00000064u),R(0),2);T();
AT(0x8002c800u);W(6,h->lo);
AT(0x8002c804u);writemem(h,(R(29)+0x0000005cu),R(0),2);T();
AT(0x8002c808u);writemem(h,(R(29)+0x00000054u),R(0),2);T();
AT(0x8002c80cu);md(h,R(23),R(2),1,0);
AT(0x8002c810u);writemem(h,(R(29)+0x0000004cu),R(0),2);T();
AT(0x8002c814u);W(2,(int32_t)(R(6))>>16);
AT(0x8002c818u);W(3,R(0)-R(2));
AT(0x8002c81cu);writemem(h,(R(29)+0x00000058u),R(3),2);T();
AT(0x8002c820u);writemem(h,(R(29)+0x00000048u),R(3),2);T();
AT(0x8002c824u);writemem(h,(R(29)+0x00000060u),R(2),2);T();
AT(0x8002c828u);writemem(h,(R(29)+0x00000050u),R(2),2);T();
AT(0x8002c82cu);L(2,readmem(h,(R(21)+0x00000018u),2));
AT(0x8002c830u);W(0,R(0)<<0);
AT(0x8002c834u);W(2,R(2)-R(4));
AT(0x8002c838u);W(5,h->lo);
AT(0x8002c83cu);W(3,(int32_t)(R(5))>>15);
AT(0x8002c840u);W(2,R(2)-R(3));
AT(0x8002c844u);writemem(h,(R(29)+0x00000052u),R(2),2);T();
AT(0x8002c848u);writemem(h,(R(29)+0x0000004au),R(2),2);T();
AT(0x8002c84cu);L(2,readmem(h,(R(21)+0x00000018u),2));
AT(0x8002c850u);W(0,R(0)<<0);
AT(0x8002c854u);W(2,R(2)-R(4));
AT(0x8002c858u);writemem(h,(R(29)+0x00000062u),R(2),2);T();
AT(0x8002c85cu);{uint32_t dest=0x8006e44cu;W(31,0x8002c864u);
AT(0x8002c860u);writemem(h,(R(29)+0x0000005au),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c8a4u:{
AT(0x8002c8a4u);{uint32_t dest=0x8006e72cu;W(31,0x8002c8acu);
AT(0x8002c8a8u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ca88u:{
AT(0x8002ca88u);W(7,0x800a0000u);
AT(0x8002ca8cu);L(7,readmem(h,(R(7)+0xffffe888u),4));
AT(0x8002ca90u);W(0,R(0)<<0);
AT(0x8002ca94u);W(2,R(7)+0x00000028u);
AT(0x8002ca98u);W(1,0x800a0000u);
AT(0x8002ca9cu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002caa0u);W(2,R(0)+0x00000009u);
AT(0x8002caa4u);writemem(h,(R(7)+0x00000003u),R(2),1);T();
AT(0x8002caa8u);W(2,R(0)+0x0000002cu);
AT(0x8002caacu);writemem(h,(R(7)+0x00000007u),R(2),1);T();
AT(0x8002cab0u);L(5,(int16_t)readmem(h,(R(30)+0x00000000u),2));
AT(0x8002cab4u);W(0,R(0)<<0);
AT(0x8002cab8u);W(2,R(5)&0x00000200u);
AT(0x8002cabcu);{uint32_t dest=(R(2)==R(0))?0x8002cad4u:0x8002cac4u;W(0,0x8002cac4u);
AT(0x8002cac0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cafcu:{
AT(0x8002cafcu);W(2,R(3)+0x00000010u);
h->pc=0x8002cb00u;return 1;
}
case 0x8002cb58u:{
AT(0x8002cb58u);writemem(h,(R(7)+0x00000007u),R(2),1);T();
AT(0x8002cb5cu);W(2,R(0)+0x00000800u);
AT(0x8002cb60u);{uint32_t dest=(R(3)!=R(2))?0x8002cb8cu:0x8002cb68u;W(0,0x8002cb68u);
AT(0x8002cb64u);W(2,R(19)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cbb8u:{
AT(0x8002cbb8u);W(2,R(19)<<2);
AT(0x8002cbbcu);W(2,R(2)+R(19));
AT(0x8002cbc0u);W(2,R(2)<<2);
AT(0x8002cbc4u);W(1,0x80100000u);
AT(0x8002cbc8u);W(1,R(1)+R(2));
AT(0x8002cbccu);L(2,readmem(h,(R(1)+0x00001d98u),2));
AT(0x8002cbd0u);W(0,R(0)<<0);
AT(0x8002cbd4u);W(2,R(2)&0x0000ff9fu);
AT(0x8002cbd8u);{uint32_t dest=0x8002cc00u;W(0,0x8002cbe0u);
AT(0x8002cbdcu);W(2,R(2)|0x00000040u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cd68u:{
AT(0x8002cd68u);W(29,R(29)+0xffffff48u);
AT(0x8002cd6cu);writemem(h,(R(29)+0x000000a0u),R(18),4);T();
AT(0x8002cd70u);W(18,R(4)+R(0));
AT(0x8002cd74u);W(2,0x800a0000u);
AT(0x8002cd78u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002cd7cu);W(3,0x800a0000u);
AT(0x8002cd80u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002cd84u);W(10,R(6)+R(0));
AT(0x8002cd88u);writemem(h,(R(29)+0x000000b0u),R(31),4);T();
AT(0x8002cd8cu);writemem(h,(R(29)+0x000000acu),R(21),4);T();
AT(0x8002cd90u);writemem(h,(R(29)+0x000000a8u),R(20),4);T();
AT(0x8002cd94u);writemem(h,(R(29)+0x000000a4u),R(19),4);T();
AT(0x8002cd98u);writemem(h,(R(29)+0x0000009cu),R(17),4);T();
AT(0x8002cd9cu);W(2,R(2)<R(3));
AT(0x8002cda0u);{uint32_t dest=(R(2)==R(0))?0x8002d42cu:0x8002cda8u;W(0,0x8002cda8u);
AT(0x8002cda4u);writemem(h,(R(29)+0x00000098u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cdf0u:{
AT(0x8002cdf0u);L(3,(int16_t)readmem(h,(R(18)+0x00000012u),2));
AT(0x8002cdf4u);W(0,R(0)<<0);
AT(0x8002cdf8u);W(2,R(3)<<1);
AT(0x8002cdfcu);W(2,R(2)+R(3));
AT(0x8002ce00u);W(2,R(2)<<2);
AT(0x8002ce04u);W(2,R(2)+R(3));
AT(0x8002ce08u);W(2,R(2)<<3);
AT(0x8002ce0cu);W(1,0x80150000u);
AT(0x8002ce10u);W(1,R(1)+R(2));
AT(0x8002ce14u);L(2,readmem(h,(R(1)+0x000075c0u),2));
AT(0x8002ce18u);{uint32_t dest=0x8002ce24u;W(0,0x8002ce20u);
AT(0x8002ce1cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cedcu:{
AT(0x8002cedcu);W(2,0x80100000u);
AT(0x8002cee0u);L(2,readmem(h,(R(2)+0x00001005u),1));
AT(0x8002cee4u);{uint32_t dest=0x8002cf18u;W(0,0x8002ceecu);
AT(0x8002cee8u);W(2,R(2)+0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cf18u:{
AT(0x8002cf18u);W(1,0x800a0000u);
AT(0x8002cf1cu);writemem(h,(R(1)+0xffffe84eu),R(2),1);T();
AT(0x8002cf20u);W(1,0x800a0000u);
AT(0x8002cf24u);writemem(h,(R(1)+0xffffe84du),R(2),1);T();
AT(0x8002cf28u);W(1,0x800a0000u);
AT(0x8002cf2cu);writemem(h,(R(1)+0xffffe84cu),R(2),1);T();
AT(0x8002cf30u);{uint32_t dest=0x8002cf88u;W(0,0x8002cf38u);
AT(0x8002cf34u);W(3,R(21)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cfccu:{
AT(0x8002cfccu);{uint32_t dest=0x8002cfecu;W(0,0x8002cfd4u);
AT(0x8002cfd0u);W(2,R(2)|0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cfecu:{
AT(0x8002cfecu);writemem(h,(R(29)+0x00000058u),R(2),2);T();
AT(0x8002cff0u);W(2,R(21)<<16);
AT(0x8002cff4u);W(2,(int32_t)(R(2))>>16);
AT(0x8002cff8u);W(3,R(2)<<2);
AT(0x8002cffcu);W(3,R(3)+R(2));
AT(0x8002d000u);W(3,R(3)<<2);
AT(0x8002d004u);W(2,0x80100000u);
AT(0x8002d008u);W(2,R(2)+0x00001d90u);
AT(0x8002d00cu);W(3,R(3)+R(2));
AT(0x8002d010u);L(2,(int16_t)readmem(h,(R(3)+0x00000010u),2));
AT(0x8002d014u);W(6,0x800a0000u);
AT(0x8002d018u);W(6,R(6)+0x00000448u);
AT(0x8002d01cu);md(h,R(2),R(10),1,0);
AT(0x8002d020u);W(8,R(6)+R(0));
AT(0x8002d024u);W(9,R(8)+R(0));
AT(0x8002d028u);W(8,R(8)+0x00000008u);
AT(0x8002d02cu);L(3,(int16_t)readmem(h,(R(3)+0x0000000eu),2));
AT(0x8002d030u);W(7,R(0)+0x00000001u);
AT(0x8002d034u);W(1,0x800a0000u);
AT(0x8002d038u);writemem(h,(R(1)+0x00000474u),R(0),2);T();
AT(0x8002d03cu);W(1,0x800a0000u);
AT(0x8002d040u);writemem(h,(R(1)+0x0000046cu),R(0),2);T();
AT(0x8002d044u);W(1,0x800a0000u);
AT(0x8002d048u);writemem(h,(R(1)+0x00000464u),R(0),2);T();
AT(0x8002d04cu);W(1,0x800a0000u);
AT(0x8002d050u);writemem(h,(R(1)+0x00000480u),R(0),2);T();
AT(0x8002d054u);W(1,0x800a0000u);
AT(0x8002d058u);writemem(h,(R(1)+0x00000468u),R(0),2);T();
AT(0x8002d05cu);W(1,0x800a0000u);
AT(0x8002d060u);writemem(h,(R(1)+0x00000450u),R(0),2);T();
AT(0x8002d064u);W(4,h->lo);
AT(0x8002d068u);W(20,R(2)+R(0));
AT(0x8002d06cu);W(2,0x800a0000u);
AT(0x8002d070u);L(2,readmem(h,(R(2)+0x0000046au),2));
AT(0x8002d074u);md(h,R(3),R(10),1,0);
AT(0x8002d078u);W(19,R(3)+R(0));
AT(0x8002d07cu);W(1,0x800a0000u);
AT(0x8002d080u);writemem(h,(R(1)+0x0000044au),R(2),2);T();
AT(0x8002d084u);W(2,(int32_t)(R(4))>>16);
AT(0x8002d088u);W(4,R(0)-R(2));
AT(0x8002d08cu);W(1,0x800a0000u);
AT(0x8002d090u);writemem(h,(R(1)+0x0000045cu),R(2),2);T();
AT(0x8002d094u);W(1,0x800a0000u);
AT(0x8002d098u);writemem(h,(R(1)+0x00000454u),R(2),2);T();
AT(0x8002d09cu);W(1,0x800a0000u);
AT(0x8002d0a0u);writemem(h,(R(1)+0x0000044cu),R(2),2);T();
AT(0x8002d0a4u);W(1,0x800a0000u);
AT(0x8002d0a8u);writemem(h,(R(1)+0x0000048cu),R(4),2);T();
AT(0x8002d0acu);W(1,0x800a0000u);
AT(0x8002d0b0u);writemem(h,(R(1)+0x00000484u),R(4),2);T();
AT(0x8002d0b4u);W(1,0x800a0000u);
AT(0x8002d0b8u);writemem(h,(R(1)+0x0000047cu),R(4),2);T();
AT(0x8002d0bcu);W(10,h->lo);
AT(0x8002d0c0u);W(3,(int32_t)(R(10))>>16);
AT(0x8002d0c4u);W(5,R(0)-R(3));
AT(0x8002d0c8u);W(1,0x800a0000u);
AT(0x8002d0ccu);writemem(h,(R(1)+0x00000478u),R(5),2);T();
AT(0x8002d0d0u);W(1,0x800a0000u);
AT(0x8002d0d4u);writemem(h,(R(1)+0x00000460u),R(5),2);T();
AT(0x8002d0d8u);writemem(h,(R(6)+0x00000000u),R(5),2);T();
AT(0x8002d0dcu);W(1,0x800a0000u);
AT(0x8002d0e0u);writemem(h,(R(1)+0x00000488u),R(3),2);T();
AT(0x8002d0e4u);W(1,0x800a0000u);
AT(0x8002d0e8u);writemem(h,(R(1)+0x00000470u),R(3),2);T();
AT(0x8002d0ecu);W(1,0x800a0000u);
AT(0x8002d0f0u);writemem(h,(R(1)+0x00000458u),R(3),2);T();
h->pc=0x8002d0f4u;return 1;
}
case 0x8002d140u:{
AT(0x8002d140u);W(4,R(16)+R(0));
AT(0x8002d144u);W(5,R(29)+0x00000028u);
AT(0x8002d148u);writemem(h,(R(29)+0x00000028u),R(0),4);T();
AT(0x8002d14cu);writemem(h,(R(29)+0x0000002cu),R(0),4);T();
AT(0x8002d150u);{uint32_t dest=0x8006e69cu;W(31,0x8002d158u);
AT(0x8002d154u);writemem(h,(R(29)+0x00000030u),R(0),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d1a4u:{
AT(0x8002d1a4u);gte_write(h,0,0,readmem(h,(R(3)+0x00000000u),4));T();
AT(0x8002d1a8u);gte_write(h,1,0,readmem(h,(R(3)+0x00000004u),4));T();
AT(0x8002d1acu);W(0,R(0)<<0);
AT(0x8002d1b0u);W(0,R(0)<<0);
AT(0x8002d1b4u);gte_cmd(h,0x00486012u);T();
AT(0x8002d1b8u);L(12,gte_read(h,9,0));
AT(0x8002d1bcu);L(13,gte_read(h,10,0));
AT(0x8002d1c0u);L(14,gte_read(h,11,0));
AT(0x8002d1c4u);writemem(h,(R(3)+0x00000000u),R(12),2);T();
AT(0x8002d1c8u);writemem(h,(R(3)+0x00000002u),R(13),2);T();
AT(0x8002d1ccu);writemem(h,(R(3)+0x00000004u),R(14),2);T();
AT(0x8002d1d0u);W(2,R(3)+0x00000008u);
AT(0x8002d1d4u);gte_write(h,0,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002d1d8u);gte_write(h,1,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002d1dcu);W(0,R(0)<<0);
AT(0x8002d1e0u);W(0,R(0)<<0);
AT(0x8002d1e4u);gte_cmd(h,0x00486012u);T();
AT(0x8002d1e8u);L(12,gte_read(h,9,0));
AT(0x8002d1ecu);L(13,gte_read(h,10,0));
AT(0x8002d1f0u);L(14,gte_read(h,11,0));
AT(0x8002d1f4u);writemem(h,(R(2)+0x00000000u),R(12),2);T();
AT(0x8002d1f8u);writemem(h,(R(2)+0x00000002u),R(13),2);T();
AT(0x8002d1fcu);writemem(h,(R(2)+0x00000004u),R(14),2);T();
AT(0x8002d200u);W(7,R(7)+0x00000002u);
AT(0x8002d204u);W(2,R(7)<0x00000009u);
AT(0x8002d208u);{uint32_t dest=(R(2)!=R(0))?0x8002d1a4u:0x8002d210u;W(0,0x8002d210u);
AT(0x8002d20cu);W(3,R(3)+0x00000010u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d2b0u:{
AT(0x8002d2b0u);W(2,R(21)<<16);
AT(0x8002d2b4u);W(2,(int32_t)(R(2))>>16);
AT(0x8002d2b8u);W(3,R(2)<<2);
AT(0x8002d2bcu);W(3,R(3)+R(2));
AT(0x8002d2c0u);W(3,R(3)<<2);
AT(0x8002d2c4u);W(2,0x80100000u);
AT(0x8002d2c8u);W(2,R(2)+0x00001d90u);
AT(0x8002d2ccu);W(16,R(3)+R(2));
AT(0x8002d2d0u);L(2,readmem(h,(R(16)+0x0000000au),2));
AT(0x8002d2d4u);W(3,R(19)<<16);
AT(0x8002d2d8u);writemem(h,(R(29)+0x0000005cu),R(2),2);T();
AT(0x8002d2dcu);L(2,readmem(h,(R(16)+0x0000000au),2));
AT(0x8002d2e0u);W(18,(int32_t)(R(3))>>17);
AT(0x8002d2e4u);W(2,R(2)+R(18));
AT(0x8002d2e8u);W(2,R(2)+0xffffffffu);
AT(0x8002d2ecu);writemem(h,(R(29)+0x0000005eu),R(2),2);T();
AT(0x8002d2f0u);L(2,readmem(h,(R(16)+0x0000000cu),2));
AT(0x8002d2f4u);W(3,R(20)<<16);
AT(0x8002d2f8u);writemem(h,(R(29)+0x00000060u),R(2),2);T();
AT(0x8002d2fcu);L(2,readmem(h,(R(16)+0x0000000cu),2));
AT(0x8002d300u);W(3,(int32_t)(R(3))>>17);
AT(0x8002d304u);W(2,R(2)+R(3));
AT(0x8002d308u);W(2,R(2)+0xffffffffu);
AT(0x8002d30cu);writemem(h,(R(29)+0x00000062u),R(2),2);T();
AT(0x8002d310u);W(2,R(17)&0x0000000bu);
AT(0x8002d314u);{uint32_t dest=(R(2)!=R(0))?0x8002d338u:0x8002d31cu;W(0,0x8002d31cu);
AT(0x8002d318u);W(4,R(29)+0x00000058u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d380u:{
AT(0x8002d380u);L(2,readmem(h,(R(29)+0x00000062u),2));
AT(0x8002d384u);W(0,R(0)<<0);
AT(0x8002d388u);writemem(h,(R(29)+0x00000060u),R(2),2);T();
AT(0x8002d38cu);L(2,readmem(h,(R(16)+0x0000000cu),2));
AT(0x8002d390u);W(0,R(0)<<0);
AT(0x8002d394u);W(2,R(2)+R(20));
AT(0x8002d398u);W(2,R(2)+0xffffffffu);
AT(0x8002d39cu);writemem(h,(R(29)+0x00000062u),R(2),2);T();
AT(0x8002d3a0u);W(2,R(17)&0x000001a0u);
AT(0x8002d3a4u);{uint32_t dest=(R(2)!=R(0))?0x8002d3c8u:0x8002d3acu;W(0,0x8002d3acu);
AT(0x8002d3a8u);W(4,R(29)+0x00000058u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d410u:{
AT(0x8002d410u);W(5,0x800a0000u);
AT(0x8002d414u);W(5,R(5)+0xffffe84cu);
AT(0x8002d418u);L(2,merge_load(h,(R(29)+0x0000001bu),R(2),2,1));
AT(0x8002d41cu);L(2,merge_load(h,(R(29)+0x00000018u),R(2),2,0));
AT(0x8002d420u);W(0,R(0)<<0);
AT(0x8002d424u);merge_store(h,(R(5)+0x00000003u),R(2),1);T();
AT(0x8002d428u);merge_store(h,(R(5)+0x00000000u),R(2),0);T();
h->pc=0x8002d42cu;return 1;
}
case 0x8002d4acu:{
AT(0x8002d4acu);W(2,R(0)+0x00000002u);
h->pc=0x8002d4b0u;return 1;
}
case 0x8002d504u:{
AT(0x8002d504u);{uint32_t dest=(R(9)==R(2))?0x8002d560u:0x8002d50cu;W(0,0x8002d50cu);
AT(0x8002d508u);W(6,R(0)+0x00000003u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d528u:{
AT(0x8002d528u);W(2,R(0)+0x00000002u);
AT(0x8002d52cu);{uint32_t dest=(R(9)==R(2))?0x8002d580u:0x8002d534u;W(0,0x8002d534u);
AT(0x8002d530u);W(6,R(0)+0x00000003u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d558u:{
AT(0x8002d558u);{uint32_t dest=0x8002d59cu;W(0,0x8002d560u);
AT(0x8002d55cu);writemem(h,(R(29)+0x00000018u),R(24),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d580u:{
AT(0x8002d580u);W(2,R(29)+0x00000018u);
h->pc=0x8002d584u;return 1;
}
case 0x8002d5acu:{
AT(0x8002d5acu);writemem(h,(R(2)+0x00000000u),R(16),2);T();
AT(0x8002d5b0u);writemem(h,(R(2)+0xfffffff8u),R(16),2);T();
AT(0x8002d5b4u);W(6,R(6)+0xfffffffeu);
AT(0x8002d5b8u);{uint32_t dest=((int32_t)(R(6))>=0)?0x8002d5acu:0x8002d5c0u;W(0,0x8002d5c0u);
AT(0x8002d5bcu);W(2,R(2)+0xfffffff0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d5d4u:{
AT(0x8002d5d4u);W(8,R(29)+0x00000040u);
AT(0x8002d5d8u);W(10,0x00040000u);
AT(0x8002d5dcu);W(4,R(11)+R(0));
AT(0x8002d5e0u);W(5,R(29)+R(0));
h->pc=0x8002d5e4u;return 1;
}
case 0x8002d688u:{
AT(0x8002d688u);W(3,R(6)<<3);
AT(0x8002d68cu);W(4,0x800a0000u);
AT(0x8002d690u);L(4,readmem(h,(R(4)+0xffffe888u),4));
AT(0x8002d694u);W(3,R(11)+R(3));
AT(0x8002d698u);W(2,R(4)+0x00000010u);
AT(0x8002d69cu);W(1,0x800a0000u);
AT(0x8002d6a0u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002d6a4u);writemem(h,(R(4)+0x00000003u),R(21),1);T();
AT(0x8002d6a8u);writemem(h,(R(4)+0x00000007u),R(12),1);T();
AT(0x8002d6acu);L(2,readmem(h,(R(3)+0x00000000u),2));
AT(0x8002d6b0u);L(5,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002d6b4u);writemem(h,(R(4)+0x00000008u),R(2),2);T();
AT(0x8002d6b8u);L(2,readmem(h,(R(3)+0x00000002u),2));
AT(0x8002d6bcu);W(6,R(6)+0x00000001u);
AT(0x8002d6c0u);writemem(h,(R(4)+0x0000000au),R(2),2);T();
AT(0x8002d6c4u);W(2,R(6)&0x00000003u);
AT(0x8002d6c8u);W(2,R(2)<<3);
AT(0x8002d6ccu);W(2,R(11)+R(2));
AT(0x8002d6d0u);L(3,readmem(h,(R(2)+0x00000000u),2));
AT(0x8002d6d4u);W(0,R(0)<<0);
AT(0x8002d6d8u);writemem(h,(R(4)+0x0000000cu),R(3),2);T();
AT(0x8002d6dcu);L(2,readmem(h,(R(2)+0x00000002u),2));
AT(0x8002d6e0u);writemem(h,(R(4)+0x00000004u),R(20),1);T();
AT(0x8002d6e4u);writemem(h,(R(4)+0x00000005u),R(19),1);T();
AT(0x8002d6e8u);writemem(h,(R(4)+0x00000006u),R(18),1);T();
AT(0x8002d6ecu);W(3,0x800a0000u);
AT(0x8002d6f0u);L(3,readmem(h,(R(3)+0xffffe78cu),4));
AT(0x8002d6f4u);writemem(h,(R(4)+0x0000000eu),R(2),2);T();
AT(0x8002d6f8u);L(2,readmem(h,(R(3)+0x00000080u),4));
AT(0x8002d6fcu);W(5,R(5)&R(10));
AT(0x8002d700u);W(2,R(2)&R(8));
AT(0x8002d704u);W(5,R(5)|R(2));
AT(0x8002d708u);writemem(h,(R(4)+0x00000000u),R(5),4);T();
AT(0x8002d70cu);L(2,readmem(h,(R(3)+0x00000080u),4));
AT(0x8002d710u);W(4,R(4)&R(8));
AT(0x8002d714u);W(2,R(2)&R(10));
AT(0x8002d718u);W(2,R(2)|R(4));
AT(0x8002d71cu);writemem(h,(R(3)+0x00000080u),R(2),4);T();
AT(0x8002d720u);W(2,(int32_t)(R(6))<4);
AT(0x8002d724u);{uint32_t dest=(R(2)!=R(0))?0x8002d688u:0x8002d72cu;W(0,0x8002d72cu);
AT(0x8002d728u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d78cu:{
AT(0x8002d78cu);L(2,readmem(h,(R(4)+0x00000014u),2));
AT(0x8002d790u);W(3,0x800a0000u);
AT(0x8002d794u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002d798u);L(5,(int16_t)readmem(h,(R(4)+0x00000056u),2));
AT(0x8002d79cu);W(2,R(2)-R(3));
AT(0x8002d7a0u);writemem(h,(R(29)+0x00000008u),R(2),2);T();
AT(0x8002d7a4u);writemem(h,(R(29)+0x00000000u),R(2),2);T();
AT(0x8002d7a8u);L(2,readmem(h,(R(4)+0x00000016u),2));
AT(0x8002d7acu);W(3,0x800a0000u);
AT(0x8002d7b0u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002d7b4u);W(0,R(0)<<0);
AT(0x8002d7b8u);W(2,R(2)-R(3));
AT(0x8002d7bcu);writemem(h,(R(29)+0x0000000cu),R(2),2);T();
AT(0x8002d7c0u);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002d7c4u);L(2,readmem(h,(R(4)+0x00000018u),2));
AT(0x8002d7c8u);W(3,0x800a0000u);
AT(0x8002d7ccu);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002d7d0u);W(0,R(0)<<0);
AT(0x8002d7d4u);W(2,R(2)-R(3));
AT(0x8002d7d8u);writemem(h,(R(29)+0x00000002u),R(2),2);T();
AT(0x8002d7dcu);L(2,readmem(h,(R(4)+0x00000018u),2));
AT(0x8002d7e0u);W(0,R(0)<<0);
AT(0x8002d7e4u);W(2,R(2)-R(5));
AT(0x8002d7e8u);W(2,R(2)-R(3));
AT(0x8002d7ecu);writemem(h,(R(29)+0x0000000au),R(2),2);T();
AT(0x8002d7f0u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002d7f4u);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002d7f8u);W(0,R(0)<<0);
AT(0x8002d7fcu);W(0,R(0)<<0);
AT(0x8002d800u);gte_cmd(h,0x00180001u);T();
AT(0x8002d804u);W(2,R(29)+0x00000010u);
AT(0x8002d808u);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x8002d80cu);W(2,R(29)+0x00000020u);
AT(0x8002d810u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002d814u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002d818u);W(0,R(0)<<0);
AT(0x8002d81cu);W(2,(int32_t)(R(2))<81);
AT(0x8002d820u);{uint32_t dest=(R(2)!=R(0))?0x8002daecu:0x8002d828u;W(0,0x8002d828u);
AT(0x8002d824u);W(2,R(29)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d880u:{
AT(0x8002d880u);W(1,R(0)+0xffffffffu);
AT(0x8002d884u);{uint32_t dest=(R(5)!=R(1))?0x8002d898u:0x8002d88cu;W(0,0x8002d88cu);
AT(0x8002d888u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d8a4u:{
AT(0x8002d8a4u);W(8,R(0)+0x00000003u);
h->pc=0x8002d8a8u;return 1;
}
case 0x8002db08u:{
AT(0x8002db08u);W(3,R(5)<<16);
AT(0x8002db0cu);W(3,(int32_t)(R(3))>>16);
AT(0x8002db10u);W(2,R(3)<<1);
AT(0x8002db14u);W(2,R(2)+R(3));
AT(0x8002db18u);W(2,R(2)<<1);
AT(0x8002db1cu);W(3,R(2)+R(6));
AT(0x8002db20u);W(2,R(4)<<16);
h->pc=0x8002db24u;return 1;
}
case 0x8002db78u:{
AT(0x8002db78u);W(4,R(0)+R(0));
AT(0x8002db7cu);W(3,R(5)<<16);
AT(0x8002db80u);W(3,(int32_t)(R(3))>>16);
AT(0x8002db84u);W(2,R(3)<<1);
AT(0x8002db88u);W(2,R(2)+R(3));
AT(0x8002db8cu);W(2,R(2)<<1);
AT(0x8002db90u);W(3,R(2)+R(7));
AT(0x8002db94u);W(2,R(4)<<16);
h->pc=0x8002db98u;return 1;
}
case 0x8002dc44u:{
AT(0x8002dc44u);W(29,R(29)+0xfffffed8u);
AT(0x8002dc48u);writemem(h,(R(29)+0x000000b0u),R(4),2);T();
AT(0x8002dc4cu);W(4,0x800a0000u);
AT(0x8002dc50u);L(4,readmem(h,(R(4)+0xffffd308u),4));
AT(0x8002dc54u);writemem(h,(R(29)+0x00000104u),R(17),4);T();
AT(0x8002dc58u);L(17,readmem(h,(R(29)+0x00000168u),4));
AT(0x8002dc5cu);writemem(h,(R(29)+0x00000120u),R(30),4);T();
AT(0x8002dc60u);L(30,readmem(h,(R(29)+0x00000138u),2));
AT(0x8002dc64u);L(8,readmem(h,(R(29)+0x0000013cu),2));
AT(0x8002dc68u);writemem(h,(R(29)+0x00000110u),R(20),4);T();
AT(0x8002dc6cu);L(20,readmem(h,(R(29)+0x0000014cu),1));
AT(0x8002dc70u);writemem(h,(R(29)+0x00000114u),R(21),4);T();
AT(0x8002dc74u);L(21,readmem(h,(R(29)+0x00000150u),1));
AT(0x8002dc78u);writemem(h,(R(29)+0x00000118u),R(22),4);T();
AT(0x8002dc7cu);L(22,readmem(h,(R(29)+0x00000154u),1));
AT(0x8002dc80u);L(2,readmem(h,(R(28)+0x00000080u),4));
AT(0x8002dc84u);writemem(h,(R(29)+0x000000c0u),R(8),2);T();
AT(0x8002dc88u);L(8,readmem(h,(R(29)+0x00000140u),1));
AT(0x8002dc8cu);W(0,R(0)<<0);
AT(0x8002dc90u);writemem(h,(R(29)+0x000000c8u),R(8),1);T();
AT(0x8002dc94u);L(8,readmem(h,(R(29)+0x00000144u),1));
AT(0x8002dc98u);W(0,R(0)<<0);
AT(0x8002dc9cu);writemem(h,(R(29)+0x000000d0u),R(8),1);T();
AT(0x8002dca0u);L(8,readmem(h,(R(29)+0x00000148u),1));
AT(0x8002dca4u);writemem(h,(R(29)+0x00000108u),R(18),4);T();
AT(0x8002dca8u);writemem(h,(R(29)+0x000000d8u),R(8),1);T();
AT(0x8002dcacu);L(8,readmem(h,(R(29)+0x00000158u),1));
AT(0x8002dcb0u);W(18,R(6)+R(0));
AT(0x8002dcb4u);writemem(h,(R(29)+0x0000010cu),R(19),4);T();
AT(0x8002dcb8u);writemem(h,(R(29)+0x000000e0u),R(8),1);T();
AT(0x8002dcbcu);L(8,readmem(h,(R(29)+0x0000015cu),1));
AT(0x8002dcc0u);W(19,R(7)+R(0));
AT(0x8002dcc4u);writemem(h,(R(29)+0x00000124u),R(31),4);T();
AT(0x8002dcc8u);writemem(h,(R(29)+0x0000011cu),R(23),4);T();
AT(0x8002dcccu);writemem(h,(R(29)+0x00000100u),R(16),4);T();
AT(0x8002dcd0u);writemem(h,(R(29)+0x000000e8u),R(8),1);T();
AT(0x8002dcd4u);L(8,readmem(h,(R(29)+0x00000160u),1));
AT(0x8002dcd8u);W(2,R(2)+0x00000081u);
AT(0x8002dcdcu);writemem(h,(R(28)+0x00000080u),R(2),4);T();
AT(0x8002dce0u);writemem(h,(R(29)+0x000000f0u),R(8),1);T();
AT(0x8002dce4u);{uint32_t dest=0x8006e89cu;W(31,0x8002dcecu);
AT(0x8002dce8u);writemem(h,(R(29)+0x000000b8u),R(5),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dd2cu:{
AT(0x8002dd2cu);{uint32_t dest=0x8006e72cu;W(31,0x8002dd34u);
AT(0x8002dd30u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ddd0u:{
AT(0x8002ddd0u);W(4,R(19)+R(0));
AT(0x8002ddd4u);W(30,R(29)+0x00000048u);
AT(0x8002ddd8u);{uint32_t dest=0x8006e69cu;W(31,0x8002dde0u);
AT(0x8002dddcu);W(5,R(30)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dec4u:{
AT(0x8002dec4u);W(4,R(23)+R(0));
AT(0x8002dec8u);W(16,R(29)+0x00000078u);
AT(0x8002deccu);L(2,readmem(h,(R(28)+0x00000080u),4));
AT(0x8002ded0u);W(5,R(16)+R(0));
AT(0x8002ded4u);writemem(h,(R(29)+0x00000048u),R(0),4);T();
AT(0x8002ded8u);writemem(h,(R(29)+0x0000004cu),R(0),4);T();
AT(0x8002dedcu);writemem(h,(R(29)+0x00000050u),R(0),4);T();
AT(0x8002dee0u);writemem(h,(R(29)+0x00000040u),R(0),2);T();
AT(0x8002dee4u);writemem(h,(R(29)+0x00000044u),R(0),2);T();
AT(0x8002dee8u);W(2,R(0)-R(2));
AT(0x8002deecu);W(2,R(2)&0x00000fffu);
AT(0x8002def0u);{uint32_t dest=0x8006e8acu;W(31,0x8002def8u);
AT(0x8002def4u);writemem(h,(R(29)+0x00000042u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002df68u:{
AT(0x8002df68u);W(2,R(2)-R(8));
AT(0x8002df6cu);W(2,R(2)<<3);
AT(0x8002df70u);W(2,R(2)-R(8));
AT(0x8002df74u);W(2,R(2)<<2);
AT(0x8002df78u);W(18,(int32_t)(R(2))>>8);
AT(0x8002df7cu);W(2,(int32_t)(R(2))>>13);
AT(0x8002df80u);W(1,0x800a0000u);
AT(0x8002df84u);writemem(h,(R(1)+0x00000528u),R(2),2);T();
AT(0x8002df88u);{uint32_t dest=0x8002dfa0u;W(0,0x8002df90u);
AT(0x8002df8cu);W(17,R(29)+0x00000058u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dfc8u:{
AT(0x8002dfc8u);W(2,R(2)+0x000003ffu);
h->pc=0x8002dfccu;return 1;
}
case 0x8002e078u:{
AT(0x8002e078u);L(31,readmem(h,(R(29)+0x00000124u),4));
AT(0x8002e07cu);L(30,readmem(h,(R(29)+0x00000120u),4));
AT(0x8002e080u);L(23,readmem(h,(R(29)+0x0000011cu),4));
AT(0x8002e084u);L(22,readmem(h,(R(29)+0x00000118u),4));
AT(0x8002e088u);L(21,readmem(h,(R(29)+0x00000114u),4));
AT(0x8002e08cu);L(20,readmem(h,(R(29)+0x00000110u),4));
AT(0x8002e090u);L(19,readmem(h,(R(29)+0x0000010cu),4));
AT(0x8002e094u);L(18,readmem(h,(R(29)+0x00000108u),4));
AT(0x8002e098u);L(17,readmem(h,(R(29)+0x00000104u),4));
AT(0x8002e09cu);L(16,readmem(h,(R(29)+0x00000100u),4));
AT(0x8002e0a0u);W(29,R(29)+0x00000128u);
AT(0x8002e0a4u);{uint32_t dest=R(31);W(0,0x8002e0acu);
AT(0x8002e0a8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e1c4u:{
AT(0x8002e1c4u);W(4,R(17)+R(0));
AT(0x8002e1c8u);{uint32_t dest=0x8006e69cu;W(31,0x8002e1d0u);
AT(0x8002e1ccu);W(5,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e218u:{
AT(0x8002e218u);W(3,R(3)+0x000003ffu);
AT(0x8002e21cu);W(2,(int32_t)(R(3))>>10);
h->pc=0x8002e220u;return 1;
}
case 0x8002e254u:{
AT(0x8002e254u);W(2,0x800a0000u);
AT(0x8002e258u);L(2,(int16_t)readmem(h,(R(2)+0xffffe748u),2));
AT(0x8002e25cu);W(0,R(0)<<0);
AT(0x8002e260u);W(3,R(2)+R(0));
AT(0x8002e264u);W(2,(int32_t)(R(2))<113);
AT(0x8002e268u);{uint32_t dest=(R(2)!=R(0))?0x8002e274u:0x8002e270u;W(0,0x8002e270u);
AT(0x8002e26cu);W(2,R(0)+0x00000080u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e2acu:{
AT(0x8002e2acu);W(5,0x800a0000u);
AT(0x8002e2b0u);W(5,R(5)+0x00000500u);
AT(0x8002e2b4u);L(2,readmem(h,(R(28)+0x00001524u),1));
AT(0x8002e2b8u);L(3,readmem(h,(R(28)+0x00001525u),1));
AT(0x8002e2bcu);W(2,R(2)<<5);
AT(0x8002e2c0u);writemem(h,(R(29)+0x00000020u),R(2),4);T();
AT(0x8002e2c4u);W(1,0x800a0000u);
AT(0x8002e2c8u);writemem(h,(R(1)+0x00000504u),R(2),2);T();
AT(0x8002e2ccu);W(1,0x800a0000u);
AT(0x8002e2d0u);writemem(h,(R(1)+0x00000502u),R(2),2);T();
AT(0x8002e2d4u);writemem(h,(R(5)+0x00000000u),R(2),2);T();
AT(0x8002e2d8u);L(4,readmem(h,(R(28)+0x00001526u),1));
AT(0x8002e2dcu);W(3,R(3)<<5);
AT(0x8002e2e0u);writemem(h,(R(29)+0x00000024u),R(3),4);T();
AT(0x8002e2e4u);W(1,0x800a0000u);
AT(0x8002e2e8u);writemem(h,(R(1)+0x0000050au),R(3),2);T();
AT(0x8002e2ecu);W(1,0x800a0000u);
AT(0x8002e2f0u);writemem(h,(R(1)+0x00000508u),R(3),2);T();
AT(0x8002e2f4u);W(1,0x800a0000u);
AT(0x8002e2f8u);writemem(h,(R(1)+0x00000506u),R(3),2);T();
AT(0x8002e2fcu);W(2,R(4)<<5);
AT(0x8002e300u);writemem(h,(R(29)+0x00000028u),R(2),4);T();
AT(0x8002e304u);W(4,R(4)<<5);
AT(0x8002e308u);W(4,(int32_t)(R(4))<1536);
AT(0x8002e30cu);W(1,0x800a0000u);
AT(0x8002e310u);writemem(h,(R(1)+0x00000510u),R(2),2);T();
AT(0x8002e314u);W(1,0x800a0000u);
AT(0x8002e318u);writemem(h,(R(1)+0x0000050eu),R(2),2);T();
AT(0x8002e31cu);W(1,0x800a0000u);
AT(0x8002e320u);writemem(h,(R(1)+0x0000050cu),R(2),2);T();
AT(0x8002e324u);{uint32_t dest=(R(4)==R(0))?0x8002e334u:0x8002e32cu;W(0,0x8002e32cu);
AT(0x8002e328u);W(2,R(0)+0x00000600u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e398u:{
AT(0x8002e398u);L(12,readmem(h,(R(16)+0x00000000u),4));
AT(0x8002e39cu);L(13,readmem(h,(R(16)+0x00000004u),4));
AT(0x8002e3a0u);gte_write(h,8,1,R(12));T();
AT(0x8002e3a4u);gte_write(h,9,1,R(13));T();
AT(0x8002e3a8u);L(12,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002e3acu);L(13,readmem(h,(R(16)+0x0000000cu),4));
AT(0x8002e3b0u);L(14,readmem(h,(R(16)+0x00000010u),4));
AT(0x8002e3b4u);gte_write(h,10,1,R(12));T();
AT(0x8002e3b8u);gte_write(h,11,1,R(13));T();
AT(0x8002e3bcu);gte_write(h,12,1,R(14));T();
AT(0x8002e3c0u);L(2,readmem(h,(R(18)+0x00000008u),4));
AT(0x8002e3c4u);W(0,R(0)<<0);
AT(0x8002e3c8u);W(2,(int32_t)(R(2))>>5);
AT(0x8002e3ccu);W(1,0x800a0000u);
AT(0x8002e3d0u);writemem(h,(R(1)+0x00000520u),R(2),2);T();
AT(0x8002e3d4u);L(2,readmem(h,(R(18)+0x00000008u),4));
AT(0x8002e3d8u);W(0,R(0)<<0);
AT(0x8002e3dcu);W(2,(int32_t)(R(2))>>5);
AT(0x8002e3e0u);W(1,0x800a0000u);
AT(0x8002e3e4u);writemem(h,(R(1)+0x00000530u),R(2),2);T();
AT(0x8002e3e8u);L(2,readmem(h,(R(18)+0x00000004u),4));
AT(0x8002e3ecu);W(3,0x01000000u);
AT(0x8002e3f0u);W(2,R(2)&R(3));
AT(0x8002e3f4u);{uint32_t dest=(R(2)!=R(0))?0x8002e438u:0x8002e3fcu;W(0,0x8002e3fcu);
AT(0x8002e3f8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e444u:{
AT(0x8002e444u);W(1,0x800a0000u);
AT(0x8002e448u);writemem(h,(R(1)+0x00000528u),R(2),2);T();
AT(0x8002e44cu);W(17,0x800a0000u);
AT(0x8002e450u);W(17,R(17)+0x000004a0u);
AT(0x8002e454u);W(5,0x800a0000u);
AT(0x8002e458u);W(5,R(5)+0x00000520u);
AT(0x8002e45cu);{uint32_t dest=0x8006e58cu;W(31,0x8002e464u);
AT(0x8002e460u);W(4,R(17)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e4a0u:{
AT(0x8002e4a0u);L(2,readmem(h,(R(28)+0x0000150cu),2));
AT(0x8002e4a4u);W(0,R(0)<<0);
AT(0x8002e4a8u);W(2,R(2)|0x00000080u);
AT(0x8002e4acu);writemem(h,(R(28)+0x0000150cu),R(2),2);T();
h->pc=0x8002e4b0u;return 1;
}
case 0x8002e514u:{
AT(0x8002e514u);L(5,(int16_t)readmem(h,(R(16)+0x0000001au),2));
AT(0x8002e518u);L(6,(int16_t)readmem(h,(R(16)+0x0000004cu),2));
AT(0x8002e51cu);W(4,0x80010000u);
AT(0x8002e520u);W(4,R(4)+0x00001cc0u);
AT(0x8002e524u);{uint32_t dest=0x80084d78u;W(31,0x8002e52cu);
AT(0x8002e528u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e56cu:{
AT(0x8002e56cu);L(31,readmem(h,(R(29)+0x00000018u),4));
AT(0x8002e570u);L(17,readmem(h,(R(29)+0x00000014u),4));
AT(0x8002e574u);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002e578u);W(29,R(29)+0x00000020u);
AT(0x8002e57cu);{uint32_t dest=R(31);W(0,0x8002e584u);
AT(0x8002e580u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e640u:{
AT(0x8002e640u);L(5,(int16_t)readmem(h,(R(29)+0x00000018u),2));
AT(0x8002e644u);L(6,(int16_t)readmem(h,(R(29)+0x0000001au),2));
AT(0x8002e648u);{uint32_t dest=0x80027c28u;W(31,0x8002e650u);
AT(0x8002e64cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e73cu:{
AT(0x8002e73cu);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002e740u);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002e744u);W(0,R(0)<<0);
AT(0x8002e748u);W(0,R(0)<<0);
AT(0x8002e74cu);gte_cmd(h,0x00180001u);T();
AT(0x8002e750u);W(2,R(29)+0x00000010u);
AT(0x8002e754u);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x8002e758u);W(3,0x800a0000u);
AT(0x8002e75cu);L(3,readmem(h,(R(3)+0xffffe888u),4));
AT(0x8002e760u);W(0,R(0)<<0);
AT(0x8002e764u);W(2,R(3)+0x00000010u);
AT(0x8002e768u);W(1,0x800a0000u);
AT(0x8002e76cu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002e770u);W(2,R(0)+0x00000003u);
AT(0x8002e774u);writemem(h,(R(3)+0x00000003u),R(2),1);T();
AT(0x8002e778u);W(2,R(0)+0x00000040u);
AT(0x8002e77cu);writemem(h,(R(3)+0x00000007u),R(2),1);T();
AT(0x8002e780u);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002e784u);L(5,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002e788u);writemem(h,(R(3)+0x00000008u),R(2),2);T();
AT(0x8002e78cu);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002e790u);W(0,R(0)<<0);
AT(0x8002e794u);writemem(h,(R(3)+0x0000000au),R(2),2);T();
AT(0x8002e798u);L(2,readmem(h,(R(29)+0x00000018u),2));
AT(0x8002e79cu);W(6,0x00ff0000u);
AT(0x8002e7a0u);writemem(h,(R(3)+0x0000000cu),R(2),2);T();
AT(0x8002e7a4u);L(2,readmem(h,(R(29)+0x0000001au),2));
AT(0x8002e7a8u);W(6,R(6)|0x0000ffffu);
AT(0x8002e7acu);writemem(h,(R(3)+0x00000004u),R(11),1);T();
AT(0x8002e7b0u);writemem(h,(R(3)+0x00000005u),R(7),1);T();
AT(0x8002e7b4u);writemem(h,(R(3)+0x00000006u),R(10),1);T();
AT(0x8002e7b8u);W(4,0x800a0000u);
AT(0x8002e7bcu);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002e7c0u);W(7,0xff000000u);
AT(0x8002e7c4u);writemem(h,(R(3)+0x0000000eu),R(2),2);T();
AT(0x8002e7c8u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002e7ccu);W(5,R(5)&R(7));
AT(0x8002e7d0u);W(2,R(2)&R(6));
AT(0x8002e7d4u);W(5,R(5)|R(2));
AT(0x8002e7d8u);writemem(h,(R(3)+0x00000000u),R(5),4);T();
AT(0x8002e7dcu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002e7e0u);W(3,R(3)&R(6));
AT(0x8002e7e4u);W(2,R(2)&R(7));
AT(0x8002e7e8u);W(2,R(2)|R(3));
AT(0x8002e7ecu);writemem(h,(R(4)+0x00000080u),R(2),4);T();
h->pc=0x8002e7f0u;return 1;
}
case 0x8002e828u:{
AT(0x8002e828u);L(2,readmem(h,(R(3)+0x00000014u),2));
AT(0x8002e82cu);W(4,0x800f0000u);
AT(0x8002e830u);L(4,readmem(h,(R(4)+0xffffe2e4u),2));
AT(0x8002e834u);writemem(h,(R(29)+0x00000020u),R(2),2);T();
AT(0x8002e838u);L(2,readmem(h,(R(3)+0x00000016u),2));
AT(0x8002e83cu);W(0,R(0)<<0);
AT(0x8002e840u);writemem(h,(R(29)+0x00000024u),R(2),2);T();
AT(0x8002e844u);L(5,readmem(h,(R(3)+0x00000018u),2));
AT(0x8002e848u);W(2,0x800f0000u);
AT(0x8002e84cu);L(2,readmem(h,(R(2)+0xffffe2e6u),2));
AT(0x8002e850u);W(3,0x800f0000u);
AT(0x8002e854u);L(3,readmem(h,(R(3)+0xffffe2e8u),2));
AT(0x8002e858u);W(7,R(0)+0x000000ffu);
AT(0x8002e85cu);writemem(h,(R(29)+0x00000018u),R(4),2);T();
AT(0x8002e860u);W(4,R(29)+0x00000018u);
AT(0x8002e864u);writemem(h,(R(29)+0x00000022u),R(5),2);T();
AT(0x8002e868u);W(5,R(29)+0x00000020u);
AT(0x8002e86cu);writemem(h,(R(29)+0x0000001cu),R(2),2);T();
AT(0x8002e870u);writemem(h,(R(29)+0x0000001au),R(3),2);T();
AT(0x8002e874u);{uint32_t dest=0x8002e664u;W(31,0x8002e87cu);
AT(0x8002e878u);writemem(h,(R(29)+0x00000010u),R(0),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e8fcu:{
AT(0x8002e8fcu);L(2,readmem(h,(R(18)+0x00000004u),4));
AT(0x8002e900u);W(0,R(0)<<0);
AT(0x8002e904u);{uint32_t dest=(R(2)==R(0))?0x8002e988u:0x8002e90cu;W(0,0x8002e90cu);
AT(0x8002e908u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e9c4u:{
AT(0x8002e9c4u);W(2,0x800a0000u);
AT(0x8002e9c8u);L(2,readmem(h,(R(2)+0xffffe8d0u),4));
AT(0x8002e9ccu);W(0,R(0)<<0);
AT(0x8002e9d0u);W(2,(int32_t)(R(2))<9);
AT(0x8002e9d4u);{uint32_t dest=(R(2)!=R(0))?0x8002e9e4u:0x8002e9dcu;W(0,0x8002e9dcu);
AT(0x8002e9d8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ea3cu:{
AT(0x8002ea3cu);L(2,(int16_t)readmem(h,(R(29)+0x00000020u),2));
AT(0x8002ea40u);W(0,R(0)<<0);
AT(0x8002ea44u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002ea5cu:0x8002ea4cu;W(0,0x8002ea4cu);
AT(0x8002ea48u);W(2,(int32_t)(R(2))<320);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ea68u:{
AT(0x8002ea68u);L(2,(int16_t)readmem(h,(R(29)+0x00000022u),2));
AT(0x8002ea6cu);W(0,R(0)<<0);
AT(0x8002ea70u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002ea88u:0x8002ea78u;W(0,0x8002ea78u);
AT(0x8002ea74u);W(2,(int32_t)(R(9))<(int32_t)(R(2)));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ea94u:{
AT(0x8002ea94u);{uint32_t dest=(R(2)==R(0))?0x8002ed50u:0x8002ea9cu;W(0,0x8002ea9cu);
AT(0x8002ea98u);W(2,(int32_t)(R(8))<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eab0u:{
AT(0x8002eab0u);L(4,(int16_t)readmem(h,(R(29)+0x00000020u),2));
AT(0x8002eab4u);W(0,R(0)<<0);
AT(0x8002eab8u);W(3,R(4)<<16);
AT(0x8002eabcu);{uint32_t dest=((int32_t)(R(3))>=0)?0x8002eac8u:0x8002eac4u;W(0,0x8002eac4u);
AT(0x8002eac0u);W(2,R(0)+0x0000013fu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eae0u:{
AT(0x8002eae0u);L(4,(int16_t)readmem(h,(R(29)+0x00000022u),2));
AT(0x8002eae4u);W(2,(int32_t)(R(2))>>4);
AT(0x8002eae8u);W(3,R(4)<<16);
AT(0x8002eaecu);{uint32_t dest=((int32_t)(R(3))>=0)?0x8002eaf8u:0x8002eaf4u;W(0,0x8002eaf4u);
AT(0x8002eaf0u);writemem(h,(R(29)+0x00000038u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eb10u:{
AT(0x8002eb10u);W(22,R(0)+R(0));
AT(0x8002eb14u);W(21,0x013f0000u);
AT(0x8002eb18u);W(20,R(0)+R(0));
AT(0x8002eb1cu);W(19,R(9)<<16);
AT(0x8002eb20u);W(4,R(0)+R(0));
AT(0x8002eb24u);W(2,(int32_t)(R(2))>>4);
AT(0x8002eb28u);{uint32_t dest=0x8004790cu;W(31,0x8002eb30u);
AT(0x8002eb2cu);writemem(h,(R(29)+0x00000048u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eb58u:{
AT(0x8002eb58u);W(9,0x800a0000u);
AT(0x8002eb5cu);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002eb60u);W(0,R(0)<<0);
AT(0x8002eb64u);W(2,R(9)+0x00000010u);
AT(0x8002eb68u);W(1,0x800a0000u);
AT(0x8002eb6cu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002eb70u);writemem(h,(R(9)+0x00000003u),R(14),1);T();
AT(0x8002eb74u);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002eb78u);W(6,(int32_t)(R(20))>>16);
AT(0x8002eb7cu);writemem(h,(R(9)+0x00000007u),R(13),1);T();
AT(0x8002eb80u);writemem(h,(R(9)+0x00000004u),R(16),1);T();
AT(0x8002eb84u);writemem(h,(R(9)+0x00000005u),R(17),1);T();
AT(0x8002eb88u);writemem(h,(R(9)+0x00000006u),R(0),1);T();
AT(0x8002eb8cu);W(4,0x800a0000u);
AT(0x8002eb90u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002eb94u);W(7,(int32_t)(R(19))>>16);
AT(0x8002eb98u);writemem(h,(R(9)+0x00000008u),R(8),2);T();
AT(0x8002eb9cu);writemem(h,(R(9)+0x0000000au),R(6),2);T();
AT(0x8002eba0u);writemem(h,(R(9)+0x0000000cu),R(8),2);T();
AT(0x8002eba4u);writemem(h,(R(9)+0x0000000eu),R(7),2);T();
AT(0x8002eba8u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002ebacu);W(3,R(3)&R(11));
AT(0x8002ebb0u);W(2,R(2)&R(10));
AT(0x8002ebb4u);W(3,R(3)|R(2));
AT(0x8002ebb8u);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002ebbcu);W(3,R(9)&R(10));
AT(0x8002ebc0u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002ebc4u);W(9,0x800a0000u);
AT(0x8002ebc8u);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002ebccu);W(2,R(2)&R(11));
AT(0x8002ebd0u);W(2,R(2)|R(3));
AT(0x8002ebd4u);writemem(h,(R(4)+0x0000007cu),R(2),4);T();
AT(0x8002ebd8u);W(2,R(9)+0x00000010u);
AT(0x8002ebdcu);W(1,0x800a0000u);
AT(0x8002ebe0u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002ebe4u);writemem(h,(R(9)+0x00000003u),R(14),1);T();
AT(0x8002ebe8u);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002ebecu);writemem(h,(R(9)+0x00000007u),R(13),1);T();
AT(0x8002ebf0u);writemem(h,(R(9)+0x00000004u),R(16),1);T();
AT(0x8002ebf4u);writemem(h,(R(9)+0x00000005u),R(17),1);T();
AT(0x8002ebf8u);writemem(h,(R(9)+0x00000006u),R(0),1);T();
AT(0x8002ebfcu);W(4,0x800a0000u);
AT(0x8002ec00u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002ec04u);W(5,(int32_t)(R(21))>>16);
AT(0x8002ec08u);writemem(h,(R(9)+0x00000008u),R(5),2);T();
AT(0x8002ec0cu);writemem(h,(R(9)+0x0000000au),R(6),2);T();
AT(0x8002ec10u);writemem(h,(R(9)+0x0000000cu),R(5),2);T();
AT(0x8002ec14u);writemem(h,(R(9)+0x0000000eu),R(7),2);T();
AT(0x8002ec18u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002ec1cu);W(3,R(3)&R(11));
AT(0x8002ec20u);W(2,R(2)&R(10));
AT(0x8002ec24u);W(3,R(3)|R(2));
AT(0x8002ec28u);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002ec2cu);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002ec30u);W(3,R(9)&R(10));
AT(0x8002ec34u);W(2,R(2)&R(11));
AT(0x8002ec38u);W(2,R(2)|R(3));
AT(0x8002ec3cu);writemem(h,(R(4)+0x0000007cu),R(2),4);T();
AT(0x8002ec40u);W(9,0x800a0000u);
AT(0x8002ec44u);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002ec48u);W(0,R(0)<<0);
AT(0x8002ec4cu);W(2,R(9)+0x00000010u);
AT(0x8002ec50u);W(1,0x800a0000u);
AT(0x8002ec54u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002ec58u);writemem(h,(R(9)+0x00000003u),R(14),1);T();
AT(0x8002ec5cu);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002ec60u);writemem(h,(R(9)+0x00000007u),R(13),1);T();
AT(0x8002ec64u);writemem(h,(R(9)+0x00000004u),R(16),1);T();
AT(0x8002ec68u);writemem(h,(R(9)+0x00000005u),R(17),1);T();
AT(0x8002ec6cu);writemem(h,(R(9)+0x00000006u),R(0),1);T();
AT(0x8002ec70u);W(4,0x800a0000u);
AT(0x8002ec74u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002ec78u);writemem(h,(R(9)+0x00000008u),R(8),2);T();
AT(0x8002ec7cu);writemem(h,(R(9)+0x0000000au),R(6),2);T();
AT(0x8002ec80u);writemem(h,(R(9)+0x0000000cu),R(5),2);T();
AT(0x8002ec84u);writemem(h,(R(9)+0x0000000eu),R(6),2);T();
AT(0x8002ec88u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002ec8cu);W(3,R(3)&R(11));
AT(0x8002ec90u);W(2,R(2)&R(10));
AT(0x8002ec94u);W(3,R(3)|R(2));
AT(0x8002ec98u);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002ec9cu);W(3,R(9)&R(10));
AT(0x8002eca0u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002eca4u);W(9,0x800a0000u);
AT(0x8002eca8u);L(9,readmem(h,(R(9)+0xffffe888u),4));
AT(0x8002ecacu);W(2,R(2)&R(11));
AT(0x8002ecb0u);W(2,R(2)|R(3));
AT(0x8002ecb4u);writemem(h,(R(4)+0x0000007cu),R(2),4);T();
AT(0x8002ecb8u);W(2,R(9)+0x00000010u);
AT(0x8002ecbcu);W(1,0x800a0000u);
AT(0x8002ecc0u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002ecc4u);writemem(h,(R(9)+0x00000003u),R(14),1);T();
AT(0x8002ecc8u);L(3,readmem(h,(R(9)+0x00000000u),4));
AT(0x8002ecccu);writemem(h,(R(9)+0x00000007u),R(13),1);T();
AT(0x8002ecd0u);writemem(h,(R(9)+0x00000004u),R(16),1);T();
AT(0x8002ecd4u);writemem(h,(R(9)+0x00000005u),R(17),1);T();
AT(0x8002ecd8u);writemem(h,(R(9)+0x00000006u),R(0),1);T();
AT(0x8002ecdcu);W(4,0x800a0000u);
AT(0x8002ece0u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002ece4u);writemem(h,(R(9)+0x00000008u),R(8),2);T();
AT(0x8002ece8u);writemem(h,(R(9)+0x0000000au),R(7),2);T();
AT(0x8002ececu);writemem(h,(R(9)+0x0000000cu),R(5),2);T();
AT(0x8002ecf0u);writemem(h,(R(9)+0x0000000eu),R(7),2);T();
AT(0x8002ecf4u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002ecf8u);W(3,R(3)&R(11));
AT(0x8002ecfcu);W(2,R(2)&R(10));
AT(0x8002ed00u);W(3,R(3)|R(2));
AT(0x8002ed04u);writemem(h,(R(9)+0x00000000u),R(3),4);T();
AT(0x8002ed08u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8002ed0cu);W(3,R(9)&R(10));
AT(0x8002ed10u);W(2,R(2)&R(11));
AT(0x8002ed14u);W(2,R(2)|R(3));
AT(0x8002ed18u);writemem(h,(R(4)+0x0000007cu),R(2),4);T();
h->pc=0x8002ed1cu;return 1;
}
case 0x8002ed70u:{
AT(0x8002ed70u);{uint32_t dest=(R(18)==R(0))?0x8002eda0u:0x8002ed78u;W(0,0x8002ed78u);
AT(0x8002ed74u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002eda0u:{
AT(0x8002eda0u);W(5,0x800a0000u);
AT(0x8002eda4u);L(5,readmem(h,(R(5)+0xffffe888u),4));
AT(0x8002eda8u);W(6,0x80100000u);
AT(0x8002edacu);W(6,R(6)+0x0000526eu);
AT(0x8002edb0u);W(2,R(5)+0x00000014u);
AT(0x8002edb4u);W(1,0x800a0000u);
AT(0x8002edb8u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002edbcu);W(2,R(0)+0x00000004u);
AT(0x8002edc0u);writemem(h,(R(5)+0x00000003u),R(2),1);T();
AT(0x8002edc4u);L(4,readmem(h,(R(5)+0x00000000u),4));
AT(0x8002edc8u);W(2,R(0)+0x00000066u);
AT(0x8002edccu);writemem(h,(R(5)+0x00000007u),R(2),1);T();
AT(0x8002edd0u);writemem(h,(R(5)+0x00000004u),R(16),1);T();
AT(0x8002edd4u);writemem(h,(R(5)+0x00000005u),R(17),1);T();
AT(0x8002edd8u);writemem(h,(R(5)+0x00000006u),R(0),1);T();
AT(0x8002eddcu);L(3,readmem(h,(R(6)+0x00000000u),2));
AT(0x8002ede0u);L(2,readmem(h,(R(29)+0x00000020u),2));
AT(0x8002ede4u);W(3,R(3)>>1);
AT(0x8002ede8u);W(2,R(2)-R(3));
AT(0x8002edecu);W(2,R(2)+0x00000001u);
AT(0x8002edf0u);writemem(h,(R(5)+0x00000008u),R(2),2);T();
AT(0x8002edf4u);W(2,0x80100000u);
AT(0x8002edf8u);L(2,readmem(h,(R(2)+0x00005270u),2));
AT(0x8002edfcu);L(3,readmem(h,(R(29)+0x00000022u),2));
AT(0x8002ee00u);W(2,R(2)>>1);
AT(0x8002ee04u);W(3,R(3)-R(2));
AT(0x8002ee08u);writemem(h,(R(5)+0x0000000au),R(3),2);T();
AT(0x8002ee0cu);L(2,readmem(h,(R(6)+0x00000000u),2));
AT(0x8002ee10u);W(18,0xff000000u);
AT(0x8002ee14u);writemem(h,(R(5)+0x00000010u),R(2),2);T();
AT(0x8002ee18u);W(2,0x80100000u);
AT(0x8002ee1cu);L(2,readmem(h,(R(2)+0x00005270u),2));
AT(0x8002ee20u);W(17,0x00ff0000u);
AT(0x8002ee24u);writemem(h,(R(5)+0x00000012u),R(2),2);T();
AT(0x8002ee28u);W(2,0x80100000u);
AT(0x8002ee2cu);L(2,readmem(h,(R(2)+0x0000526au),2));
AT(0x8002ee30u);W(17,R(17)|0x0000ffffu);
AT(0x8002ee34u);writemem(h,(R(5)+0x0000000cu),R(2),1);T();
AT(0x8002ee38u);W(2,0x80100000u);
AT(0x8002ee3cu);L(2,readmem(h,(R(2)+0x0000526cu),2));
AT(0x8002ee40u);W(4,R(4)&R(18));
AT(0x8002ee44u);writemem(h,(R(5)+0x0000000du),R(2),1);T();
AT(0x8002ee48u);W(2,0x80100000u);
AT(0x8002ee4cu);L(2,readmem(h,(R(2)+0x00005266u),2));
AT(0x8002ee50u);W(3,0x800a0000u);
AT(0x8002ee54u);L(3,readmem(h,(R(3)+0xffffe78cu),4));
AT(0x8002ee58u);W(6,R(0)+0x00000001u);
AT(0x8002ee5cu);writemem(h,(R(5)+0x0000000eu),R(2),2);T();
AT(0x8002ee60u);L(2,readmem(h,(R(3)+0x0000007cu),4));
AT(0x8002ee64u);W(16,0x800a0000u);
AT(0x8002ee68u);L(16,readmem(h,(R(16)+0xffffe888u),4));
AT(0x8002ee6cu);W(2,R(2)&R(17));
AT(0x8002ee70u);W(4,R(4)|R(2));
AT(0x8002ee74u);writemem(h,(R(5)+0x00000000u),R(4),4);T();
AT(0x8002ee78u);W(4,R(16)+R(0));
AT(0x8002ee7cu);L(2,readmem(h,(R(3)+0x0000007cu),4));
AT(0x8002ee80u);W(5,R(5)&R(17));
AT(0x8002ee84u);W(2,R(2)&R(18));
AT(0x8002ee88u);W(2,R(2)|R(5));
AT(0x8002ee8cu);writemem(h,(R(3)+0x0000007cu),R(2),4);T();
AT(0x8002ee90u);W(2,R(16)+0x0000000cu);
AT(0x8002ee94u);W(7,0x80100000u);
AT(0x8002ee98u);L(7,readmem(h,(R(7)+0x00005268u),2));
AT(0x8002ee9cu);W(5,R(0)+R(0));
AT(0x8002eea0u);W(1,0x800a0000u);
AT(0x8002eea4u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002eea8u);writemem(h,(R(29)+0x00000010u),R(0),4);T();
AT(0x8002eeacu);W(7,R(7)&0x0000ff9fu);
AT(0x8002eeb0u);{uint32_t dest=0x80070bdcu;W(31,0x8002eeb8u);
AT(0x8002eeb4u);W(7,R(7)|0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ef40u:{
AT(0x8002ef40u);L(3,readmem(h,(R(16)+0x00000004u),4));
AT(0x8002ef44u);W(1,0x800a0000u);
AT(0x8002ef48u);writemem(h,(R(1)+0xffffd5a0u),R(2),4);T();
AT(0x8002ef4cu);{uint32_t dest=((int32_t)(R(3))<0)?0x8002eff4u:0x8002ef54u;W(0,0x8002ef54u);
AT(0x8002ef50u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f044u:{
AT(0x8002f044u);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f048u);W(0,R(0)<<0);
AT(0x8002f04cu);L(2,(int16_t)readmem(h,(R(2)+0x00000002u),2));
AT(0x8002f050u);W(0,R(0)<<0);
AT(0x8002f054u);{uint32_t dest=(R(2)==R(0))?0x8002f70cu:0x8002f05cu;W(0,0x8002f05cu);
AT(0x8002f058u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f094u:{
AT(0x8002f094u);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f098u);W(0,R(0)<<0);
AT(0x8002f09cu);L(4,(int16_t)readmem(h,(R(2)+0x00000002u),2));
AT(0x8002f0a0u);L(7,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x8002f0a4u);{uint32_t dest=0x8002f394u;W(0,0x8002f0acu);
AT(0x8002f0a8u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f0f0u:{
AT(0x8002f0f0u);W(5,R(0)+0x00000040u);
AT(0x8002f0f4u);W(6,R(0)+0x000000ffu);
AT(0x8002f0f8u);{uint32_t dest=0x8002d760u;W(31,0x8002f100u);
AT(0x8002f0fcu);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f180u:{
AT(0x8002f180u);W(4,R(4)<<16);
AT(0x8002f184u);W(4,(int32_t)(R(4))>>16);
AT(0x8002f188u);W(5,R(0)+R(0));
AT(0x8002f18cu);L(7,(int16_t)readmem(h,(R(17)+0x00000012u),2));
h->pc=0x8002f190u;return 1;
}
case 0x8002f1f4u:{
AT(0x8002f1f4u);W(4,R(4)<<16);
AT(0x8002f1f8u);W(4,(int32_t)(R(4))>>16);
AT(0x8002f1fcu);L(7,readmem(h,(R(17)+0x00000000u),2));
AT(0x8002f200u);W(6,R(16)+R(0));
AT(0x8002f204u);W(7,R(7)^0x00002000u);
AT(0x8002f208u);W(7,R(7)<<16);
AT(0x8002f20cu);{uint32_t dest=0x8002f224u;W(0,0x8002f214u);
AT(0x8002f210u);W(7,(int32_t)(R(7))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f248u:{
AT(0x8002f248u);L(6,(int16_t)readmem(h,(R(5)+0x00000024u),2));
AT(0x8002f24cu);{uint32_t dest=0x8002f538u;W(0,0x8002f254u);
AT(0x8002f250u);W(5,R(5)+0x00000026u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f2c0u:{
AT(0x8002f2c0u);L(2,readmem(h,(R(28)+0x00001538u),4));
AT(0x8002f2c4u);{uint32_t dest=0x8002f70cu;W(0,0x8002f2ccu);
AT(0x8002f2c8u);writemem(h,(R(16)+0x00000008u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f304u:{
AT(0x8002f304u);L(3,(int16_t)readmem(h,(R(16)+0x00000014u),2));
AT(0x8002f308u);W(4,0x800a0000u);
AT(0x8002f30cu);L(4,(int16_t)readmem(h,(R(4)+0xffffe8c4u),2));
AT(0x8002f310u);L(2,(int16_t)readmem(h,(R(16)+0x00000016u),2));
AT(0x8002f314u);W(5,0x800a0000u);
AT(0x8002f318u);L(5,(int16_t)readmem(h,(R(5)+0xffffe8cau),2));
AT(0x8002f31cu);L(17,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f320u);W(4,R(3)-R(4));
AT(0x8002f324u);{uint32_t dest=0x8009d5b4u;W(31,0x8002f32cu);
AT(0x8002f328u);W(5,R(2)-R(5));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f388u:{
AT(0x8002f388u);W(4,R(4)<<16);
AT(0x8002f38cu);W(4,(int32_t)(R(4))>>16);
AT(0x8002f390u);L(7,(int16_t)readmem(h,(R(17)+0x00000000u),2));
h->pc=0x8002f394u;return 1;
}
case 0x8002f3c0u:{
AT(0x8002f3c0u);L(3,(int16_t)readmem(h,(R(16)+0x0000006au),2));
AT(0x8002f3c4u);W(0,R(0)<<0);
AT(0x8002f3c8u);{uint32_t dest=(R(3)==R(0))?0x8002f3f8u:0x8002f3d0u;W(0,0x8002f3d0u);
AT(0x8002f3ccu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f3f8u:{
AT(0x8002f3f8u);L(3,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f3fcu);W(0,R(0)<<0);
AT(0x8002f400u);L(2,readmem(h,(R(3)+0x00000000u),2));
AT(0x8002f404u);{uint32_t dest=0x8002f420u;W(0,0x8002f40cu);
AT(0x8002f408u);W(2,R(2)|0x00000400u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f438u:{
AT(0x8002f438u);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f43cu);W(0,R(0)<<0);
AT(0x8002f440u);L(2,readmem(h,(R(2)+0x00000000u),2));
AT(0x8002f444u);W(0,R(0)<<0);
AT(0x8002f448u);W(2,R(2)&0x00000080u);
AT(0x8002f44cu);{uint32_t dest=(R(2)==R(0))?0x8002f478u:0x8002f454u;W(0,0x8002f454u);
AT(0x8002f450u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f478u:{
AT(0x8002f478u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f47cu);{uint32_t dest=0x8002e0acu;W(31,0x8002f484u);
AT(0x8002f480u);W(6,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f4c0u:{
AT(0x8002f4c0u);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f4c4u);W(0,R(0)<<0);
AT(0x8002f4c8u);L(2,readmem(h,(R(2)+0x00000000u),2));
AT(0x8002f4ccu);W(0,R(0)<<0);
AT(0x8002f4d0u);W(2,R(2)&0x00000080u);
AT(0x8002f4d4u);{uint32_t dest=(R(2)==R(0))?0x8002f500u:0x8002f4dcu;W(0,0x8002f4dcu);
AT(0x8002f4d8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f514u:{
AT(0x8002f514u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f518u);W(0,R(0)<<0);
AT(0x8002f51cu);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x8002f520u);W(0,R(0)<<0);
AT(0x8002f524u);W(2,R(2)&0x00004000u);
AT(0x8002f528u);{uint32_t dest=(R(2)==R(0))?0x8002f70cu:0x8002f530u;W(0,0x8002f530u);
AT(0x8002f52cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f548u:{
AT(0x8002f548u);W(2,0x80150000u);
AT(0x8002f54cu);L(2,readmem(h,(R(2)+0x00006da0u),4));
AT(0x8002f550u);W(0,R(0)<<0);
AT(0x8002f554u);{uint32_t dest=(R(2)==R(0))?0x8002f580u:0x8002f55cu;W(0,0x8002f55cu);
AT(0x8002f558u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f594u:{
AT(0x8002f594u);{uint32_t dest=0x8006c9b0u;W(31,0x8002f59cu);
AT(0x8002f598u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f5e0u:{
AT(0x8002f5e0u);{uint32_t dest=0x8002f730u;W(0,0x8002f5e8u);
AT(0x8002f5e4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f60cu:{
AT(0x8002f60cu);{uint32_t dest=0x8002f70cu;W(0,0x8002f614u);
AT(0x8002f610u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f684u:{
AT(0x8002f684u);W(4,R(16)+R(0));
AT(0x8002f688u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f68cu);L(2,readmem(h,(R(16)+0x00000018u),2));
AT(0x8002f690u);L(6,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f694u);W(2,R(2)+0x0000000cu);
AT(0x8002f698u);{uint32_t dest=0x8002cd68u;W(31,0x8002f6a0u);
AT(0x8002f69cu);writemem(h,(R(16)+0x00000018u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f6d0u:{
AT(0x8002f6d0u);W(4,0x800a0000u);
AT(0x8002f6d4u);L(4,readmem(h,(R(4)+0xffffd5a0u),4));
AT(0x8002f6d8u);W(0,R(0)<<0);
AT(0x8002f6dcu);{uint32_t dest=(R(4)==R(0))?0x8002f6ecu:0x8002f6e4u;W(0,0x8002f6e4u);
AT(0x8002f6e0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f70cu:{
AT(0x8002f70cu);W(4,0x800a0000u);
AT(0x8002f710u);L(4,readmem(h,(R(4)+0xffffd5a0u),4));
AT(0x8002f714u);W(0,R(0)<<0);
AT(0x8002f718u);{uint32_t dest=(R(4)==R(0))?0x8002f728u:0x8002f720u;W(0,0x8002f720u);
AT(0x8002f71cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f748u:{
AT(0x8002f748u);W(29,R(29)+0xffffffd0u);
AT(0x8002f74cu);writemem(h,(R(29)+0x00000024u),R(19),4);T();
AT(0x8002f750u);W(19,R(5)+R(0));
AT(0x8002f754u);writemem(h,(R(29)+0x00000020u),R(18),4);T();
AT(0x8002f758u);W(18,R(6)+R(0));
AT(0x8002f75cu);writemem(h,(R(29)+0x0000001cu),R(17),4);T();
AT(0x8002f760u);W(17,R(0)+R(0));
AT(0x8002f764u);writemem(h,(R(29)+0x00000028u),R(31),4);T();
AT(0x8002f768u);{uint32_t dest=((int32_t)(R(19))<=0)?0x8002f7b4u:0x8002f770u;W(0,0x8002f770u);
AT(0x8002f76cu);writemem(h,(R(29)+0x00000018u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f798u:{
AT(0x8002f798u);L(4,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f79cu);W(16,R(16)+0x00000010u);
h->pc=0x8002f7a0u;return 1;
}
case 0x8002f7bcu:{
AT(0x8002f7bcu);{uint32_t dest=0x8002ef20u;W(31,0x8002f7c4u);
AT(0x8002f7c0u);W(4,R(18)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f83cu:{
AT(0x8002f83cu);W(4,R(29)+0x00000010u);
AT(0x8002f840u);W(18,0x80100000u);
AT(0x8002f844u);W(18,R(18)+0x00001838u);
AT(0x8002f848u);W(2,0x800a0000u);
AT(0x8002f84cu);L(2,readmem(h,(R(2)+0xffffe826u),2));
AT(0x8002f850u);W(5,R(18)+R(0));
AT(0x8002f854u);writemem(h,(R(29)+0x00000010u),R(0),2);T();
AT(0x8002f858u);writemem(h,(R(29)+0x00000014u),R(0),2);T();
AT(0x8002f85cu);W(2,R(0)-R(2));
AT(0x8002f860u);{uint32_t dest=0x8006e8acu;W(31,0x8002f868u);
AT(0x8002f864u);writemem(h,(R(29)+0x00000012u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f8ecu:{
AT(0x8002f8ecu);W(4,R(0)+R(0));
AT(0x8002f8f0u);W(5,R(0)+R(0));
AT(0x8002f8f4u);{uint32_t dest=0x8006e85cu;W(31,0x8002f8fcu);
AT(0x8002f8f8u);W(6,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fa1cu:{
AT(0x8002fa1cu);W(29,R(29)+0xfffffff0u);
AT(0x8002fa20u);writemem(h,(R(29)+0x00000000u),R(4),2);T();
AT(0x8002fa24u);writemem(h,(R(29)+0x00000004u),R(5),2);T();
AT(0x8002fa28u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002fa2cu);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002fa30u);W(0,R(0)<<0);
AT(0x8002fa34u);W(0,R(0)<<0);
AT(0x8002fa38u);gte_cmd(h,0x00486012u);T();
AT(0x8002fa3cu);W(2,R(29)+0x00000008u);
AT(0x8002fa40u);L(12,gte_read(h,9,0));
AT(0x8002fa44u);L(13,gte_read(h,10,0));
AT(0x8002fa48u);L(14,gte_read(h,11,0));
AT(0x8002fa4cu);writemem(h,(R(2)+0x00000000u),R(12),2);T();
AT(0x8002fa50u);writemem(h,(R(2)+0x00000002u),R(13),2);T();
AT(0x8002fa54u);writemem(h,(R(2)+0x00000004u),R(14),2);T();
AT(0x8002fa58u);L(2,(int16_t)readmem(h,(R(29)+0x00000008u),2));
AT(0x8002fa5cu);W(0,R(0)<<0);
AT(0x8002fa60u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fa6cu:0x8002fa68u;W(0,0x8002fa68u);
AT(0x8002fa64u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fa94u:{
AT(0x8002fa94u);W(3,0x800a0000u);
AT(0x8002fa98u);L(3,readmem(h,(R(3)+0xffffe888u),4));
AT(0x8002fa9cu);W(0,R(0)<<0);
AT(0x8002faa0u);W(2,R(3)+0x00000018u);
AT(0x8002faa4u);W(1,0x800a0000u);
AT(0x8002faa8u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002faacu);W(2,R(0)+0x00000005u);
AT(0x8002fab0u);writemem(h,(R(3)+0x00000003u),R(2),1);T();
AT(0x8002fab4u);W(2,R(0)+0x00000028u);
AT(0x8002fab8u);writemem(h,(R(3)+0x00000007u),R(2),1);T();
AT(0x8002fabcu);L(2,readmem(h,(R(29)+0x00000008u),2));
AT(0x8002fac0u);W(0,R(0)<<0);
AT(0x8002fac4u);W(2,R(2)+0x000000a0u);
AT(0x8002fac8u);writemem(h,(R(3)+0x00000008u),R(2),2);T();
AT(0x8002faccu);L(2,readmem(h,(R(29)+0x0000000cu),2));
AT(0x8002fad0u);W(0,R(0)<<0);
AT(0x8002fad4u);W(2,R(4)-R(2));
AT(0x8002fad8u);writemem(h,(R(3)+0x0000000au),R(2),2);T();
AT(0x8002fadcu);L(2,readmem(h,(R(29)+0x00000008u),2));
AT(0x8002fae0u);W(0,R(0)<<0);
AT(0x8002fae4u);W(2,R(2)+0x000000a2u);
AT(0x8002fae8u);writemem(h,(R(3)+0x0000000cu),R(2),2);T();
AT(0x8002faecu);L(2,readmem(h,(R(29)+0x0000000cu),2));
AT(0x8002faf0u);W(0,R(0)<<0);
AT(0x8002faf4u);W(4,R(4)-R(2));
AT(0x8002faf8u);writemem(h,(R(3)+0x0000000eu),R(4),2);T();
AT(0x8002fafcu);L(2,readmem(h,(R(29)+0x00000008u),2));
AT(0x8002fb00u);W(0,R(0)<<0);
AT(0x8002fb04u);W(2,R(2)+0x000000a0u);
AT(0x8002fb08u);writemem(h,(R(3)+0x00000010u),R(2),2);T();
AT(0x8002fb0cu);L(2,readmem(h,(R(29)+0x0000000cu),2));
AT(0x8002fb10u);W(4,R(0)+0x00000098u);
AT(0x8002fb14u);W(2,R(4)-R(2));
AT(0x8002fb18u);writemem(h,(R(3)+0x00000012u),R(2),2);T();
AT(0x8002fb1cu);L(2,readmem(h,(R(29)+0x00000008u),2));
AT(0x8002fb20u);W(7,0x00ff0000u);
AT(0x8002fb24u);W(2,R(2)+0x000000a2u);
AT(0x8002fb28u);writemem(h,(R(3)+0x00000014u),R(2),2);T();
AT(0x8002fb2cu);L(2,readmem(h,(R(29)+0x0000000cu),2));
AT(0x8002fb30u);L(5,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002fb34u);W(4,R(4)-R(2));
AT(0x8002fb38u);writemem(h,(R(3)+0x00000016u),R(4),2);T();
AT(0x8002fb3cu);L(2,readmem(h,(R(6)+0x00000000u),4));
AT(0x8002fb40u);W(7,R(7)|0x0000ffffu);
AT(0x8002fb44u);writemem(h,(R(3)+0x00000004u),R(2),4);T();
AT(0x8002fb48u);W(4,0x800a0000u);
AT(0x8002fb4cu);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002fb50u);W(6,0xff000000u);
AT(0x8002fb54u);L(2,readmem(h,(R(4)+0x00000074u),4));
AT(0x8002fb58u);W(5,R(5)&R(6));
AT(0x8002fb5cu);W(2,R(2)&R(7));
AT(0x8002fb60u);W(5,R(5)|R(2));
AT(0x8002fb64u);writemem(h,(R(3)+0x00000000u),R(5),4);T();
AT(0x8002fb68u);L(2,readmem(h,(R(4)+0x00000074u),4));
AT(0x8002fb6cu);W(3,R(3)&R(7));
AT(0x8002fb70u);W(2,R(2)&R(6));
AT(0x8002fb74u);W(2,R(2)|R(3));
AT(0x8002fb78u);writemem(h,(R(4)+0x00000074u),R(2),4);T();
h->pc=0x8002fb7cu;return 1;
}
case 0x8002fc58u:{
AT(0x8002fc58u);W(2,(int32_t)(R(2))<160);
AT(0x8002fc5cu);{uint32_t dest=(R(2)==R(0))?0x8002fc7cu:0x8002fc64u;W(0,0x8002fc64u);
AT(0x8002fc60u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fc90u:{
AT(0x8002fc90u);W(2,(int32_t)(R(2))<160);
AT(0x8002fc94u);{uint32_t dest=(R(2)==R(0))?0x8002fd70u:0x8002fc9cu;W(0,0x8002fc9cu);
AT(0x8002fc98u);W(2,(int32_t)(R(3))<150);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fd70u:{
AT(0x8002fd70u);W(29,R(29)+0x00000028u);
AT(0x8002fd74u);{uint32_t dest=R(31);W(0,0x8002fd7cu);
AT(0x8002fd78u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fdacu:{
AT(0x8002fdacu);L(2,(int16_t)readmem(h,(R(8)+0x00000000u),2));
AT(0x8002fdb0u);W(0,R(0)<<0);
AT(0x8002fdb4u);{uint32_t dest=((int32_t)(R(2))<0)?0x8002ffd4u:0x8002fdbcu;W(0,0x8002fdbcu);
AT(0x8002fdb8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fde0u:{
AT(0x8002fde0u);L(2,(int16_t)readmem(h,(R(7)+0x00000000u),2));
AT(0x8002fde4u);W(0,R(0)<<0);
AT(0x8002fde8u);W(2,(int32_t)(R(2))<320);
AT(0x8002fdecu);{uint32_t dest=(R(2)!=R(0))?0x8002fe08u:0x8002fdf4u;W(0,0x8002fdf4u);
AT(0x8002fdf0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe28u:{
AT(0x8002fe28u);L(2,(int16_t)readmem(h,(R(7)+0x00000002u),2));
AT(0x8002fe2cu);W(0,R(0)<<0);
AT(0x8002fe30u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fe94u:0x8002fe38u;W(0,0x8002fe38u);
AT(0x8002fe34u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe58u:{
AT(0x8002fe58u);L(2,(int16_t)readmem(h,(R(6)+0x00000002u),2));
AT(0x8002fe5cu);W(0,R(0)<<0);
AT(0x8002fe60u);W(2,(int32_t)(R(2))<240);
AT(0x8002fe64u);{uint32_t dest=(R(2)!=R(0))?0x8002fe94u:0x8002fe6cu;W(0,0x8002fe6cu);
AT(0x8002fe68u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ffd4u:{
AT(0x8002ffd4u);{uint32_t dest=R(31);W(0,0x8002ffdcu);
AT(0x8002ffd8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030028u:{
AT(0x80030028u);{uint32_t dest=(R(3)!=R(2))?0x80030210u:0x80030030u;W(0,0x80030030u);
AT(0x8003002cu);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003006cu:{
AT(0x8003006cu);W(6,R(0)+0x00000008u);
h->pc=0x80030070u;return 1;
}
case 0x800300acu:{
AT(0x800300acu);W(2,0x80100000u);
AT(0x800300b0u);L(2,readmem(h,(R(2)+0x00001007u),1));
AT(0x800300b4u);W(0,R(0)<<0);
AT(0x800300b8u);{uint32_t dest=(R(2)!=R(0))?0x80030210u:0x800300c0u;W(0,0x800300c0u);
AT(0x800300bcu);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800300e4u:{
AT(0x800300e4u);{uint32_t dest=0x800301a0u;W(0,0x800300ecu);
AT(0x800300e8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003011cu:{
AT(0x8003011cu);{uint32_t dest=0x8003c004u;W(31,0x80030124u);
AT(0x80030120u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030148u:{
AT(0x80030148u);W(2,0x80100000u);
AT(0x8003014cu);L(2,readmem(h,(R(2)+0x0000100au),1));
AT(0x80030150u);W(0,R(0)<<0);
AT(0x80030154u);{uint32_t dest=(R(2)!=R(0))?0x80030210u:0x8003015cu;W(0,0x8003015cu);
AT(0x80030158u);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003017cu:{
AT(0x8003017cu);W(2,R(2)+R(16));
AT(0x80030180u);W(2,R(2)<<2);
AT(0x80030184u);W(2,R(2)+R(16));
AT(0x80030188u);W(2,R(2)<<3);
AT(0x8003018cu);W(1,0x80150000u);
AT(0x80030190u);W(1,R(1)+R(2));
AT(0x80030194u);L(6,(int16_t)readmem(h,(R(1)+0x000075eau),2));
AT(0x80030198u);{uint32_t dest=0x80030210u;W(0,0x800301a0u);
AT(0x8003019cu);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800301b4u:{
AT(0x800301b4u);{uint32_t dest=0x8003c078u;W(31,0x800301bcu);
AT(0x800301b8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030204u:{
AT(0x80030204u);W(2,R(2)&0x0000007fu);
AT(0x80030208u);W(6,R(2)+0x00000008u);
h->pc=0x8003020cu;return 1;
}
case 0x8003026cu:{
AT(0x8003026cu);W(2,0x80150000u);
AT(0x80030270u);L(2,readmem(h,(R(2)+0x00006da4u),4));
AT(0x80030274u);W(0,R(0)<<0);
AT(0x80030278u);W(2,(int32_t)(R(2))<481);
AT(0x8003027cu);{uint32_t dest=(R(2)==R(0))?0x8003029cu:0x80030284u;W(0,0x80030284u);
AT(0x80030280u);W(15,R(0)+0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800302c8u:{
AT(0x800302c8u);W(22,0x1f800000u);
AT(0x800302ccu);W(22,R(22)+0x00000094u);
h->pc=0x800302d0u;return 1;
}
case 0x80030368u:{
AT(0x80030368u);{uint32_t dest=0x80030374u;W(0,0x80030370u);
AT(0x8003036cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800303acu:{
AT(0x800303acu);writemem(h,(R(28)+0x000016f4u),R(3),2);T();
AT(0x800303b0u);W(4,0x800a0000u);
AT(0x800303b4u);W(4,R(4)+0xffffd0dcu);
AT(0x800303b8u);{uint32_t dest=0x800303d8u;W(0,0x800303c0u);
AT(0x800303bcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030450u:{
AT(0x80030450u);W(1,0x800a0000u);
AT(0x80030454u);writemem(h,(R(1)+0xffffe84eu),R(2),1);T();
h->pc=0x80030458u;return 1;
}
case 0x800304a0u:{
AT(0x800304a0u);W(8,R(0)+0x00000080u);
AT(0x800304a4u);W(4,0x800a0000u);
AT(0x800304a8u);W(4,R(4)+0x000005c0u);
AT(0x800304acu);W(7,0x800a0000u);
AT(0x800304b0u);L(7,(int16_t)readmem(h,(R(7)+0xffffe8c4u),2));
AT(0x800304b4u);W(6,0x800a0000u);
AT(0x800304b8u);L(6,(int16_t)readmem(h,(R(6)+0xffffe8cau),2));
h->pc=0x800304bcu;return 1;
}
case 0x80030510u:{
AT(0x80030510u);{uint32_t dest=((int32_t)(R(17))<0)?0x800305b0u:0x80030518u;W(0,0x80030518u);
AT(0x80030514u);W(4,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003052cu:{
AT(0x8003052cu);W(15,0x800a0000u);
AT(0x80030530u);W(15,R(15)+0x000005c0u);
AT(0x80030534u);W(7,R(6)+R(15));
AT(0x80030538u);W(9,R(8)+0x00000001u);
AT(0x8003053cu);W(2,R(9)<<3);
AT(0x80030540u);W(2,R(2)+R(15));
AT(0x80030544u);L(3,readmem(h,(R(7)+0x00000004u),4));
AT(0x80030548u);L(2,readmem(h,(R(2)+0x00000004u),4));
AT(0x8003054cu);W(0,R(0)<<0);
AT(0x80030550u);W(2,(int32_t)(R(2))<(int32_t)(R(3)));
AT(0x80030554u);{uint32_t dest=(R(2)==R(0))?0x80030594u:0x8003055cu;W(0,0x8003055cu);
AT(0x80030558u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800305b0u:{
AT(0x800305b0u);W(4,0x800a0000u);
AT(0x800305b4u);W(4,R(4)+0x000005c0u);
AT(0x800305b8u);W(5,R(10)+R(0));
AT(0x800305bcu);{uint32_t dest=0x8002f748u;W(31,0x800305c4u);
AT(0x800305c0u);W(6,R(12)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030670u:{
AT(0x80030670u);W(15,0x80100000u);
AT(0x80030674u);W(15,R(15)+0x000014c8u);
AT(0x80030678u);L(12,readmem(h,(R(15)+0x00000000u),4));
AT(0x8003067cu);L(13,readmem(h,(R(15)+0x00000004u),4));
AT(0x80030680u);gte_write(h,0,1,R(12));T();
AT(0x80030684u);gte_write(h,1,1,R(13));T();
AT(0x80030688u);L(12,readmem(h,(R(15)+0x00000008u),4));
AT(0x8003068cu);L(13,readmem(h,(R(15)+0x0000000cu),4));
AT(0x80030690u);L(14,readmem(h,(R(15)+0x00000010u),4));
AT(0x80030694u);gte_write(h,2,1,R(12));T();
AT(0x80030698u);gte_write(h,3,1,R(13));T();
AT(0x8003069cu);gte_write(h,4,1,R(14));T();
AT(0x800306a0u);W(17,R(0)+R(0));
AT(0x800306a4u);W(8,0x1f800000u);
AT(0x800306a8u);W(8,R(8)+0x0000008cu);
AT(0x800306acu);W(7,0x1f800000u);
AT(0x800306b0u);W(7,R(7)+0x000000f4u);
AT(0x800306b4u);W(6,0x1f800000u);
AT(0x800306b8u);W(6,R(6)+0x00000000u);
AT(0x800306bcu);W(5,R(18)+R(0));
h->pc=0x800306c0u;return 1;
}
case 0x80030838u:{
AT(0x80030838u);writemem(h,(R(28)+0x0000154cu),R(3),4);T();
h->pc=0x8003083cu;return 1;
}
case 0x80030884u:{
AT(0x80030884u);L(2,readmem(h,(R(28)+0x00001550u),4));
AT(0x80030888u);W(0,R(0)<<0);
AT(0x8003088cu);{uint32_t dest=((int32_t)(R(2))<0)?0x800308a4u:0x80030894u;W(0,0x80030894u);
AT(0x80030890u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800308ccu:{
AT(0x800308ccu);W(4,0x1f800000u);
AT(0x800308d0u);W(4,R(4)+0x000000b4u);
AT(0x800308d4u);{uint32_t dest=0x8003213cu;W(31,0x800308dcu);
AT(0x800308d8u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003093cu:{
AT(0x8003093cu);L(2,readmem(h,(R(18)+0x00000000u),4));
AT(0x80030940u);L(3,readmem(h,(R(17)+0x00000000u),4));
AT(0x80030944u);W(2,R(2)<<2);
AT(0x80030948u);W(2,R(2)+R(21));
AT(0x8003094cu);W(3,R(3)<<2);
AT(0x80030950u);W(3,R(3)+R(21));
AT(0x80030954u);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x80030958u);L(3,readmem(h,(R(3)+0x00000000u),4));
AT(0x8003095cu);gte_write(h,12,0,R(2));T();
AT(0x80030960u);gte_write(h,14,0,R(15));T();
AT(0x80030964u);gte_write(h,13,0,R(3));T();
AT(0x80030968u);W(0,R(0)<<0);
AT(0x8003096cu);W(0,R(0)<<0);
AT(0x80030970u);gte_cmd(h,0x01400006u);T();
AT(0x80030974u);writemem(h,(R(23)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80030978u);L(2,readmem(h,(R(29)+0x00000040u),4));
AT(0x8003097cu);W(0,R(0)<<0);
AT(0x80030980u);{uint32_t dest=((int32_t)(R(2))>=0)?0x80030b70u:0x80030988u;W(0,0x80030988u);
AT(0x80030984u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030a2cu:{
AT(0x80030a2cu);L(2,readmem(h,(R(18)+0x00000000u),4));
AT(0x80030a30u);W(4,R(16)+R(0));
AT(0x80030a34u);W(2,R(2)<<3);
AT(0x80030a38u);W(2,R(2)+R(22));
AT(0x80030a3cu);L(3,merge_load(h,(R(2)+0x00000003u),R(3),3,1));
AT(0x80030a40u);L(3,merge_load(h,(R(2)+0x00000000u),R(3),3,0));
AT(0x80030a44u);L(5,merge_load(h,(R(2)+0x00000007u),R(5),5,1));
AT(0x80030a48u);L(5,merge_load(h,(R(2)+0x00000004u),R(5),5,0));
AT(0x80030a4cu);merge_store(h,(R(16)+0x00000013u),R(3),1);T();
AT(0x80030a50u);merge_store(h,(R(16)+0x00000010u),R(3),0);T();
AT(0x80030a54u);merge_store(h,(R(16)+0x00000017u),R(5),1);T();
AT(0x80030a58u);merge_store(h,(R(16)+0x00000014u),R(5),0);T();
AT(0x80030a5cu);L(2,readmem(h,(R(17)+0x00000000u),4));
AT(0x80030a60u);W(0,R(0)<<0);
AT(0x80030a64u);W(2,R(2)<<3);
AT(0x80030a68u);W(2,R(2)+R(22));
AT(0x80030a6cu);L(3,merge_load(h,(R(2)+0x00000003u),R(3),3,1));
AT(0x80030a70u);L(3,merge_load(h,(R(2)+0x00000000u),R(3),3,0));
AT(0x80030a74u);L(6,merge_load(h,(R(2)+0x00000007u),R(6),6,1));
AT(0x80030a78u);L(6,merge_load(h,(R(2)+0x00000004u),R(6),6,0));
AT(0x80030a7cu);merge_store(h,(R(16)+0x0000001bu),R(3),1);T();
AT(0x80030a80u);merge_store(h,(R(16)+0x00000018u),R(3),0);T();
AT(0x80030a84u);merge_store(h,(R(16)+0x0000001fu),R(6),1);T();
AT(0x80030a88u);merge_store(h,(R(16)+0x0000001cu),R(6),0);T();
AT(0x80030a8cu);{uint32_t dest=0x8003213cu;W(31,0x80030a94u);
AT(0x80030a90u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030bb0u:{
AT(0x80030bb0u);{uint32_t dest=0x80031ff0u;W(0,0x80030bb8u);
AT(0x80030bb4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030c10u:{
AT(0x80030c10u);writemem(h,(R(5)+0x00000000u),R(2),4);T();
AT(0x80030c14u);L(3,readmem(h,(R(28)+0x00001564u),4));
AT(0x80030c18u);W(0,R(0)<<0);
AT(0x80030c1cu);L(2,readmem(h,(R(3)+0x00000008u),2));
AT(0x80030c20u);W(1,0x1f800000u);
AT(0x80030c24u);writemem(h,(R(1)+0x00000110u),R(2),2);T();
AT(0x80030c28u);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x80030c2cu);W(1,0x1f800000u);
AT(0x80030c30u);writemem(h,(R(1)+0x00000112u),R(2),2);T();
AT(0x80030c34u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x80030c38u);W(1,0x1f800000u);
AT(0x80030c3cu);writemem(h,(R(1)+0x0000010cu),R(2),1);T();
AT(0x80030c40u);L(3,readmem(h,(R(3)+0x0000000cu),2));
AT(0x80030c44u);W(2,R(0)+0x0000003fu);
AT(0x80030c48u);W(1,0x1f800000u);
AT(0x80030c4cu);writemem(h,(R(1)+0x0000010eu),R(2),1);T();
AT(0x80030c50u);W(1,0x1f800000u);
AT(0x80030c54u);writemem(h,(R(1)+0x0000010fu),R(2),1);T();
AT(0x80030c58u);W(1,0x1f800000u);
AT(0x80030c5cu);writemem(h,(R(1)+0x0000010du),R(3),1);T();
AT(0x80030c60u);L(4,(int8_t)readmem(h,(R(18)+0x00000025u),1));
AT(0x80030c64u);W(5,0x800a0000u);
AT(0x80030c68u);W(5,R(5)+0xffffe5b8u);
AT(0x80030c6cu);{uint32_t dest=((int32_t)(R(4))>=0)?0x80030ca0u:0x80030c74u;W(0,0x80030c74u);
AT(0x80030c70u);W(3,R(4)<<1);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030d4cu:{
AT(0x80030d4cu);W(3,0x1f800000u);
AT(0x80030d50u);L(3,readmem(h,(R(3)+0x00000138u),4));
AT(0x80030d54u);W(0,R(0)<<0);
AT(0x80030d58u);W(2,R(2)+R(3));
AT(0x80030d5cu);W(1,0x1f800000u);
AT(0x80030d60u);writemem(h,(R(1)+0x00000040u),R(2),4);T();
h->pc=0x80030d64u;return 1;
}
case 0x80030d94u:{
AT(0x80030d94u);{uint32_t dest=(R(3)!=R(1))?0x80030da0u:0x80030d9cu;W(0,0x80030d9cu);
AT(0x80030d98u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030de0u:{
AT(0x80030de0u);W(3,0x1f800000u);
AT(0x80030de4u);L(3,readmem(h,(R(3)+0x00000044u),4));
AT(0x80030de8u);W(0,R(0)<<0);
AT(0x80030decu);md(h,R(3),R(5),1,1);
AT(0x80030df0u);{uint32_t dest=(R(5)!=R(0))?0x80030dfcu:0x80030df8u;W(0,0x80030df8u);
AT(0x80030df4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030e10u:{
AT(0x80030e10u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80030e14u;return 1;
}
case 0x80030ea0u:{
AT(0x80030ea0u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x80030ea4u;return 1;
}
case 0x80030ebcu:{
AT(0x80030ebcu);W(3,h->lo);
AT(0x80030ec0u);W(4,0x1f800000u);
AT(0x80030ec4u);L(4,readmem(h,(R(4)+0x0000001cu),4));
AT(0x80030ec8u);W(2,0x1f800000u);
AT(0x80030eccu);L(2,readmem(h,(R(2)+0x0000003cu),4));
AT(0x80030ed0u);W(0,R(0)<<0);
AT(0x80030ed4u);W(2,R(4)-R(2));
AT(0x80030ed8u);W(1,0x1f800000u);
AT(0x80030edcu);writemem(h,(R(1)+0x0000004cu),R(2),4);T();
AT(0x80030ee0u);W(1,0x1f800000u);
AT(0x80030ee4u);writemem(h,(R(1)+0x00000048u),R(3),4);T();
AT(0x80030ee8u);{uint32_t dest=((int32_t)(R(2))<=0)?0x80030efcu:0x80030ef0u;W(0,0x80030ef0u);
AT(0x80030eecu);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030f18u:{
AT(0x80030f18u);W(1,R(0)+0xffffffffu);
AT(0x80030f1cu);{uint32_t dest=(R(5)!=R(1))?0x80030f30u:0x80030f24u;W(0,0x80030f24u);
AT(0x80030f20u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030f4cu:{
AT(0x80030f4cu);W(16,0x1f800000u);
AT(0x80030f50u);W(16,R(16)+0x000000b4u);
AT(0x80030f54u);W(17,R(16)+0x00000004u);
h->pc=0x80030f58u;return 1;
}
case 0x8003105cu:{
AT(0x8003105cu);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x80031060u;return 1;
}
case 0x80031078u:{
AT(0x80031078u);W(3,h->lo);
AT(0x8003107cu);W(2,0x1f800000u);
AT(0x80031080u);L(2,readmem(h,(R(2)+0x00000024u),4));
AT(0x80031084u);W(0,R(0)<<0);
AT(0x80031088u);W(2,R(6)-R(2));
AT(0x8003108cu);W(1,0x1f800000u);
AT(0x80031090u);writemem(h,(R(1)+0x00000074u),R(2),4);T();
AT(0x80031094u);W(1,0x1f800000u);
AT(0x80031098u);writemem(h,(R(1)+0x00000070u),R(3),4);T();
AT(0x8003109cu);{uint32_t dest=((int32_t)(R(2))<=0)?0x800310b0u:0x800310a4u;W(0,0x800310a4u);
AT(0x800310a0u);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800310ccu:{
AT(0x800310ccu);W(1,R(0)+0xffffffffu);
AT(0x800310d0u);{uint32_t dest=(R(4)!=R(1))?0x800310e4u:0x800310d8u;W(0,0x800310d8u);
AT(0x800310d4u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031134u:{
AT(0x80031134u);W(3,0x1f800000u);
AT(0x80031138u);L(3,readmem(h,(R(3)+0x00000134u),4));
AT(0x8003113cu);W(0,R(0)<<0);
AT(0x80031140u);W(2,R(2)+R(3));
AT(0x80031144u);W(1,0x1f800000u);
AT(0x80031148u);writemem(h,(R(1)+0x00000078u),R(2),4);T();
h->pc=0x8003114cu;return 1;
}
case 0x8003117cu:{
AT(0x8003117cu);{uint32_t dest=(R(3)!=R(1))?0x80031188u:0x80031184u;W(0,0x80031184u);
AT(0x80031180u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800311c8u:{
AT(0x800311c8u);W(2,0x1f800000u);
AT(0x800311ccu);L(2,readmem(h,(R(2)+0x0000007cu),4));
AT(0x800311d0u);W(0,R(0)<<0);
AT(0x800311d4u);md(h,R(2),R(5),1,1);
AT(0x800311d8u);{uint32_t dest=(R(5)!=R(0))?0x800311e4u:0x800311e0u;W(0,0x800311e0u);
AT(0x800311dcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800311f8u:{
AT(0x800311f8u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x800311fcu;return 1;
}
case 0x8003138cu:{
AT(0x8003138cu);W(2,R(9)+R(0));
AT(0x80031390u);{uint32_t dest=((int32_t)(R(2))<=0)?0x800313b0u:0x80031398u;W(0,0x80031398u);
AT(0x80031394u);W(2,R(2)+0x000002d0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800313b0u:{
AT(0x800313b0u);W(1,0x1f800000u);
AT(0x800313b4u);L(2,merge_load(h,(R(1)+0x00000113u),R(2),2,1));
AT(0x800313b8u);W(1,0x1f800000u);
AT(0x800313bcu);L(2,merge_load(h,(R(1)+0x00000110u),R(2),2,0));
AT(0x800313c0u);W(1,0x800a0000u);
AT(0x800313c4u);merge_store(h,(R(1)+0xffffe973u),R(2),1);T();
AT(0x800313c8u);merge_store(h,(R(28)+0x0000191cu),R(2),0);T();
AT(0x800313ccu);W(4,R(22)+R(0));
AT(0x800313d0u);W(6,0x1f800000u);
AT(0x800313d4u);W(6,R(6)+0x0000010cu);
AT(0x800313d8u);{uint32_t dest=0x80032610u;W(31,0x800313e0u);
AT(0x800313dcu);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031418u:{
AT(0x80031418u);W(2,R(0)-R(2));
h->pc=0x8003141cu;return 1;
}
case 0x80031480u:{
AT(0x80031480u);W(2,0x1f800000u);
AT(0x80031484u);L(2,readmem(h,(R(2)+0x00000124u),4));
AT(0x80031488u);W(3,0x1f800000u);
AT(0x8003148cu);L(3,readmem(h,(R(3)+0x00000138u),4));
AT(0x80031490u);W(2,R(2)+0x00000001u);
AT(0x80031494u);W(1,0x1f800000u);
AT(0x80031498u);writemem(h,(R(1)+0x00000124u),R(2),4);T();
AT(0x8003149cu);W(2,R(2)<R(3));
AT(0x800314a0u);{uint32_t dest=(R(2)!=R(0))?0x80030f58u:0x800314a8u;W(0,0x800314a8u);
AT(0x800314a4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031508u:{
AT(0x80031508u);W(4,0x1f800000u);
AT(0x8003150cu);W(4,R(4)+0x000000f4u);
AT(0x80031510u);L(3,readmem(h,(R(19)+0x00000000u),4));
AT(0x80031514u);L(2,readmem(h,(R(20)+0x00000000u),4));
AT(0x80031518u);W(3,R(3)<<2);
AT(0x8003151cu);W(3,R(3)+R(4));
AT(0x80031520u);W(2,R(2)<<2);
AT(0x80031524u);W(2,R(2)+R(4));
AT(0x80031528u);W(4,R(29)+0x00000040u);
AT(0x8003152cu);L(3,readmem(h,(R(3)+0x00000000u),4));
AT(0x80031530u);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x80031534u);gte_write(h,12,0,R(3));T();
AT(0x80031538u);gte_write(h,14,0,R(15));T();
AT(0x8003153cu);gte_write(h,13,0,R(2));T();
AT(0x80031540u);W(0,R(0)<<0);
AT(0x80031544u);W(0,R(0)<<0);
AT(0x80031548u);gte_cmd(h,0x01400006u);T();
AT(0x8003154cu);writemem(h,(R(4)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80031550u);L(2,readmem(h,(R(29)+0x00000040u),4));
AT(0x80031554u);W(0,R(0)<<0);
AT(0x80031558u);{uint32_t dest=((int32_t)(R(2))>=0)?0x80031f48u:0x80031560u;W(0,0x80031560u);
AT(0x8003155cu);W(2,R(17)&0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031580u:{
AT(0x80031580u);W(1,0x1f800000u);
AT(0x80031584u);writemem(h,(R(1)+0x00000108u),R(2),4);T();
AT(0x80031588u);L(3,readmem(h,(R(20)+0x00000000u),4));
AT(0x8003158cu);L(2,readmem(h,(R(19)+0x00000000u),4));
AT(0x80031590u);W(3,R(3)<<3);
AT(0x80031594u);W(3,R(3)+R(21));
AT(0x80031598u);W(2,R(2)<<3);
AT(0x8003159cu);W(2,R(2)+R(21));
AT(0x800315a0u);L(3,readmem(h,(R(3)+0x00000000u),4));
AT(0x800315a4u);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x800315a8u);W(0,R(0)<<0);
AT(0x800315acu);W(2,R(3)-R(2));
AT(0x800315b0u);W(1,0x1f800000u);
AT(0x800315b4u);writemem(h,(R(1)+0x00000040u),R(2),4);T();
AT(0x800315b8u);{uint32_t dest=((int32_t)(R(2))<=0)?0x800315d8u:0x800315c0u;W(0,0x800315c0u);
AT(0x800315bcu);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800315fcu:{
AT(0x800315fcu);W(1,R(0)+0xffffffffu);
AT(0x80031600u);{uint32_t dest=(R(4)!=R(1))?0x80031614u:0x80031608u;W(0,0x80031608u);
AT(0x80031604u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031658u:{
AT(0x80031658u);W(2,R(2)+R(4));
AT(0x8003165cu);W(1,0x1f800000u);
AT(0x80031660u);writemem(h,(R(1)+0x00000044u),R(2),4);T();
h->pc=0x80031664u;return 1;
}
case 0x8003168cu:{
AT(0x8003168cu);{uint32_t dest=(R(2)!=R(1))?0x80031698u:0x80031694u;W(0,0x80031694u);
AT(0x80031690u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800316ecu:{
AT(0x800316ecu);W(2,0x80100000u);
AT(0x800316f0u);W(2,R(2)+0x00001038u);
AT(0x800316f4u);W(3,R(3)<<1);
AT(0x800316f8u);W(2,R(2)-R(3));
AT(0x800316fcu);L(3,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x80031700u);W(0,R(0)<<0);
AT(0x80031704u);W(2,R(3)<<2);
h->pc=0x80031708u;return 1;
}
case 0x8003179cu:{
AT(0x8003179cu);W(0,R(0)<<0);
AT(0x800317a0u);W(2,R(2)-R(3));
AT(0x800317a4u);writemem(h,(R(28)+0x0000155cu),R(2),4);T();
AT(0x800317a8u);L(2,readmem(h,(R(28)+0x0000155cu),4));
AT(0x800317acu);L(3,readmem(h,(R(28)+0x00001550u),4));
AT(0x800317b0u);W(5,0x800a0000u);
AT(0x800317b4u);L(5,readmem(h,(R(5)+0xffffe860u),4));
AT(0x800317b8u);W(3,R(3)-R(2));
AT(0x800317bcu);W(4,R(3)+0x00000100u);
AT(0x800317c0u);W(6,(int32_t)(R(2))>>8);
AT(0x800317c4u);W(2,R(2)&0x000000ffu);
AT(0x800317c8u);writemem(h,(R(28)+0x00001560u),R(2),4);T();
AT(0x800317ccu);W(2,0x800a0000u);
AT(0x800317d0u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x800317d4u);W(1,0x1f800000u);
AT(0x800317d8u);writemem(h,(R(1)+0x00000104u),R(6),4);T();
AT(0x800317dcu);writemem(h,(R(16)+0x0000000au),R(3),2);T();
AT(0x800317e0u);writemem(h,(R(16)+0x00000002u),R(3),2);T();
AT(0x800317e4u);writemem(h,(R(16)+0x0000001au),R(4),2);T();
AT(0x800317e8u);W(2,R(2)<R(5));
AT(0x800317ecu);{uint32_t dest=(R(2)==R(0))?0x80032018u:0x800317f4u;W(0,0x800317f4u);
AT(0x800317f0u);writemem(h,(R(16)+0x00000012u),R(4),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800318e0u:{
AT(0x800318e0u);{uint32_t dest=((int32_t)(R(4))>=0)?0x800318ecu:0x800318e8u;W(0,0x800318e8u);
AT(0x800318e4u);W(3,R(4)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003190cu:{
AT(0x8003190cu);W(2,0x1f800000u);
AT(0x80031910u);L(2,readmem(h,(R(2)+0x00000120u),4));
AT(0x80031914u);W(3,0x1f800000u);
AT(0x80031918u);L(3,readmem(h,(R(3)+0x00000108u),4));
AT(0x8003191cu);W(2,R(2)+0x00000001u);
AT(0x80031920u);W(1,0x1f800000u);
AT(0x80031924u);writemem(h,(R(1)+0x00000120u),R(2),4);T();
AT(0x80031928u);W(2,R(2)<R(3));
AT(0x8003192cu);{uint32_t dest=(R(2)!=R(0))?0x8003183cu:0x80031934u;W(0,0x80031934u);
AT(0x80031930u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800319acu:{
AT(0x800319acu);L(3,readmem(h,(R(28)+0x00001550u),2));
AT(0x800319b0u);W(1,0x1f800000u);
AT(0x800319b4u);writemem(h,(R(1)+0x0000011fu),R(2),1);T();
AT(0x800319b8u);W(2,R(2)&0x000000ffu);
AT(0x800319bcu);writemem(h,(R(16)+0x0000001au),R(3),2);T();
AT(0x800319c0u);{uint32_t dest=(R(2)!=R(0))?0x800319d4u:0x800319c8u;W(0,0x800319c8u);
AT(0x800319c4u);writemem(h,(R(16)+0x00000012u),R(3),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031ab0u:{
AT(0x80031ab0u);{uint32_t dest=((int32_t)(R(4))>=0)?0x80031abcu:0x80031ab8u;W(0,0x80031ab8u);
AT(0x80031ab4u);W(3,R(4)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031adcu:{
AT(0x80031adcu);W(2,0x1f800000u);
AT(0x80031ae0u);L(2,readmem(h,(R(2)+0x00000120u),4));
AT(0x80031ae4u);W(3,0x1f800000u);
AT(0x80031ae8u);L(3,readmem(h,(R(3)+0x00000108u),4));
AT(0x80031aecu);W(2,R(2)+0x00000001u);
AT(0x80031af0u);W(1,0x1f800000u);
AT(0x80031af4u);writemem(h,(R(1)+0x00000120u),R(2),4);T();
AT(0x80031af8u);W(2,R(2)<R(3));
AT(0x80031afcu);{uint32_t dest=(R(2)!=R(0))?0x80031a0cu:0x80031b04u;W(0,0x80031b04u);
AT(0x80031b00u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031b48u:{
AT(0x80031b48u);W(2,R(2)+R(3));
AT(0x80031b4cu);W(2,R(2)<<2);
AT(0x80031b50u);W(2,R(2)+R(23));
AT(0x80031b54u);writemem(h,(R(30)+0x00000000u),R(2),4);T();
AT(0x80031b58u);L(3,readmem(h,(R(28)+0x00001564u),4));
AT(0x80031b5cu);W(0,R(0)<<0);
AT(0x80031b60u);L(2,readmem(h,(R(3)+0x00000008u),2));
AT(0x80031b64u);W(0,R(0)<<0);
AT(0x80031b68u);writemem(h,(R(28)+0x0000191cu),R(2),2);T();
AT(0x80031b6cu);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x80031b70u);W(1,0x800a0000u);
AT(0x80031b74u);writemem(h,(R(1)+0xffffe972u),R(2),2);T();
AT(0x80031b78u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x80031b7cu);W(1,0x1f800000u);
AT(0x80031b80u);writemem(h,(R(1)+0x0000011cu),R(2),1);T();
AT(0x80031b84u);L(3,readmem(h,(R(3)+0x0000000cu),2));
AT(0x80031b88u);W(2,R(0)+0x0000003fu);
AT(0x80031b8cu);W(1,0x1f800000u);
AT(0x80031b90u);writemem(h,(R(1)+0x0000011eu),R(2),1);T();
AT(0x80031b94u);W(1,0x1f800000u);
AT(0x80031b98u);writemem(h,(R(1)+0x0000011fu),R(2),1);T();
AT(0x80031b9cu);W(2,R(17)<<3);
AT(0x80031ba0u);W(2,R(18)+R(2));
AT(0x80031ba4u);W(1,0x1f800000u);
AT(0x80031ba8u);writemem(h,(R(1)+0x0000011du),R(3),1);T();
AT(0x80031bacu);L(3,(int16_t)readmem(h,(R(2)+0x00000006u),2));
AT(0x80031bb0u);W(2,0x800a0000u);
AT(0x80031bb4u);L(2,(int16_t)readmem(h,(R(2)+0xffffe8c6u),2));
AT(0x80031bb8u);W(0,R(0)<<0);
AT(0x80031bbcu);W(3,R(3)-R(2));
AT(0x80031bc0u);L(2,readmem(h,(R(28)+0x00001554u),4));
AT(0x80031bc4u);W(4,R(3)+0xffffff00u);
AT(0x80031bc8u);writemem(h,(R(16)+0x0000000au),R(4),2);T();
AT(0x80031bccu);writemem(h,(R(16)+0x00000002u),R(4),2);T();
AT(0x80031bd0u);W(4,0x800a0000u);
AT(0x80031bd4u);L(4,readmem(h,(R(4)+0xffffe860u),4));
AT(0x80031bd8u);writemem(h,(R(28)+0x00001558u),R(3),4);T();
AT(0x80031bdcu);W(2,R(3)-R(2));
AT(0x80031be0u);W(5,(int32_t)(R(2))>>8);
AT(0x80031be4u);writemem(h,(R(28)+0x0000155cu),R(2),4);T();
AT(0x80031be8u);W(2,R(2)&0x000000ffu);
AT(0x80031becu);writemem(h,(R(28)+0x00001560u),R(2),4);T();
AT(0x80031bf0u);W(2,0x800a0000u);
AT(0x80031bf4u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x80031bf8u);W(1,0x1f800000u);
AT(0x80031bfcu);writemem(h,(R(1)+0x00000104u),R(5),4);T();
AT(0x80031c00u);writemem(h,(R(16)+0x0000001au),R(3),2);T();
AT(0x80031c04u);W(2,R(2)<R(4));
AT(0x80031c08u);{uint32_t dest=(R(2)==R(0))?0x80032018u:0x80031c10u;W(0,0x80031c10u);
AT(0x80031c0cu);writemem(h,(R(16)+0x00000012u),R(3),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031cfcu:{
AT(0x80031cfcu);{uint32_t dest=((int32_t)(R(4))>=0)?0x80031d08u:0x80031d04u;W(0,0x80031d04u);
AT(0x80031d00u);W(3,R(4)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031d28u:{
AT(0x80031d28u);W(2,0x1f800000u);
AT(0x80031d2cu);L(2,readmem(h,(R(2)+0x00000120u),4));
AT(0x80031d30u);W(3,0x1f800000u);
AT(0x80031d34u);L(3,readmem(h,(R(3)+0x00000108u),4));
AT(0x80031d38u);W(2,R(2)+0x00000001u);
AT(0x80031d3cu);W(1,0x1f800000u);
AT(0x80031d40u);writemem(h,(R(1)+0x00000120u),R(2),4);T();
AT(0x80031d44u);W(2,R(2)<R(3));
AT(0x80031d48u);{uint32_t dest=(R(2)!=R(0))?0x80031c58u:0x80031d50u;W(0,0x80031d50u);
AT(0x80031d4cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031dc8u:{
AT(0x80031dc8u);W(1,0x1f800000u);
AT(0x80031dccu);writemem(h,(R(1)+0x0000011fu),R(2),1);T();
AT(0x80031dd0u);L(3,readmem(h,(R(16)+0x0000001au),2));
AT(0x80031dd4u);W(4,0x1f800000u);
AT(0x80031dd8u);L(4,readmem(h,(R(4)+0x0000011du),1));
AT(0x80031ddcu);W(3,R(3)-R(5));
AT(0x80031de0u);W(4,R(4)+0x0000003fu);
AT(0x80031de4u);writemem(h,(R(16)+0x0000000au),R(3),2);T();
AT(0x80031de8u);writemem(h,(R(16)+0x00000002u),R(3),2);T();
AT(0x80031decu);W(3,R(4)-R(2));
AT(0x80031df0u);W(2,R(2)&0x000000ffu);
AT(0x80031df4u);W(1,0x1f800000u);
AT(0x80031df8u);writemem(h,(R(1)+0x0000011du),R(3),1);T();
AT(0x80031dfcu);{uint32_t dest=(R(2)!=R(0))?0x80031e18u:0x80031e04u;W(0,0x80031e04u);
AT(0x80031e00u);W(3,R(3)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031ef4u:{
AT(0x80031ef4u);{uint32_t dest=((int32_t)(R(4))>=0)?0x80031f00u:0x80031efcu;W(0,0x80031efcu);
AT(0x80031ef8u);W(3,R(4)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031f20u:{
AT(0x80031f20u);W(2,0x1f800000u);
AT(0x80031f24u);L(2,readmem(h,(R(2)+0x00000120u),4));
AT(0x80031f28u);W(3,0x1f800000u);
AT(0x80031f2cu);L(3,readmem(h,(R(3)+0x00000108u),4));
AT(0x80031f30u);W(2,R(2)+0x00000001u);
AT(0x80031f34u);W(1,0x1f800000u);
AT(0x80031f38u);writemem(h,(R(1)+0x00000120u),R(2),4);T();
AT(0x80031f3cu);W(2,R(2)<R(3));
AT(0x80031f40u);{uint32_t dest=(R(2)!=R(0))?0x80031e50u:0x80031f48u;W(0,0x80031f48u);
AT(0x80031f44u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031ff0u:{
AT(0x80031ff0u);L(15,readmem(h,(R(29)+0x00000058u),4));
AT(0x80031ff4u);W(0,R(0)<<0);
AT(0x80031ff8u);W(15,R(15)+0x00000001u);
AT(0x80031ffcu);writemem(h,(R(29)+0x00000058u),R(15),4);T();
AT(0x80032000u);L(15,readmem(h,(R(29)+0x00000050u),4));
AT(0x80032004u);W(0,R(0)<<0);
AT(0x80032008u);L(2,(int16_t)readmem(h,(R(15)+0x00000000u),2));
AT(0x8003200cu);L(4,readmem(h,(R(15)+0x00000000u),2));
AT(0x80032010u);{uint32_t dest=((int32_t)(R(2))>=0)?0x800302d0u:0x80032018u;W(0,0x80032018u);
AT(0x80032014u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003264cu:{
AT(0x8003264cu);L(2,(int16_t)readmem(h,(R(18)+0x0000000cu),2));
AT(0x80032650u);W(0,R(0)<<0);
AT(0x80032654u);W(2,(int32_t)(R(2))<160);
AT(0x80032658u);{uint32_t dest=(R(2)!=R(0))?0x80032688u:0x80032660u;W(0,0x80032660u);
AT(0x8003265cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003268cu:{
AT(0x8003268cu);{uint32_t dest=(R(3)!=R(0))?0x800326bcu:0x80032694u;W(0,0x80032694u);
AT(0x80032690u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800326fcu:{
AT(0x800326fcu);L(2,merge_load(h,(R(18)+0x00000003u),R(2),2,1));
AT(0x80032700u);L(2,merge_load(h,(R(18)+0x00000000u),R(2),2,0));
AT(0x80032704u);L(3,merge_load(h,(R(18)+0x00000007u),R(3),3,1));
AT(0x80032708u);L(3,merge_load(h,(R(18)+0x00000004u),R(3),3,0));
AT(0x8003270cu);merge_store(h,(R(29)+0x00000013u),R(2),1);T();
AT(0x80032710u);merge_store(h,(R(29)+0x00000010u),R(2),0);T();
AT(0x80032714u);merge_store(h,(R(29)+0x00000017u),R(3),1);T();
AT(0x80032718u);merge_store(h,(R(29)+0x00000014u),R(3),0);T();
AT(0x8003271cu);L(2,(int16_t)readmem(h,(R(18)+0x00000000u),2));
AT(0x80032720u);L(3,(int16_t)readmem(h,(R(18)+0x00000008u),2));
AT(0x80032724u);W(0,R(0)<<0);
AT(0x80032728u);W(2,R(2)+R(3));
AT(0x8003272cu);W(2,(int32_t)(R(2))>>1);
AT(0x80032730u);writemem(h,(R(29)+0x00000018u),R(2),2);T();
AT(0x80032734u);L(2,(int16_t)readmem(h,(R(18)+0x00000002u),2));
AT(0x80032738u);L(3,(int16_t)readmem(h,(R(18)+0x0000000au),2));
AT(0x8003273cu);W(0,R(0)<<0);
AT(0x80032740u);W(2,R(2)+R(3));
AT(0x80032744u);W(2,(int32_t)(R(2))>>1);
AT(0x80032748u);writemem(h,(R(29)+0x0000001au),R(2),2);T();
AT(0x8003274cu);L(2,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x80032750u);L(3,(int16_t)readmem(h,(R(18)+0x0000000cu),2));
AT(0x80032754u);W(0,R(0)<<0);
AT(0x80032758u);W(2,R(2)+R(3));
AT(0x8003275cu);W(2,(int32_t)(R(2))>>1);
AT(0x80032760u);writemem(h,(R(29)+0x0000001cu),R(2),2);T();
AT(0x80032764u);L(2,(int16_t)readmem(h,(R(18)+0x00000000u),2));
AT(0x80032768u);L(3,(int16_t)readmem(h,(R(18)+0x00000010u),2));
AT(0x8003276cu);W(0,R(0)<<0);
AT(0x80032770u);W(2,R(2)+R(3));
AT(0x80032774u);W(2,(int32_t)(R(2))>>1);
AT(0x80032778u);writemem(h,(R(29)+0x00000020u),R(2),2);T();
AT(0x8003277cu);L(2,(int16_t)readmem(h,(R(18)+0x00000002u),2));
AT(0x80032780u);L(3,(int16_t)readmem(h,(R(18)+0x00000012u),2));
AT(0x80032784u);W(0,R(0)<<0);
AT(0x80032788u);W(2,R(2)+R(3));
AT(0x8003278cu);W(2,(int32_t)(R(2))>>1);
AT(0x80032790u);writemem(h,(R(29)+0x00000022u),R(2),2);T();
AT(0x80032794u);L(2,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x80032798u);L(3,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x8003279cu);W(0,R(0)<<0);
AT(0x800327a0u);W(2,R(2)+R(3));
AT(0x800327a4u);W(2,(int32_t)(R(2))>>1);
AT(0x800327a8u);writemem(h,(R(29)+0x00000024u),R(2),2);T();
AT(0x800327acu);L(2,(int16_t)readmem(h,(R(18)+0x00000000u),2));
AT(0x800327b0u);L(3,(int16_t)readmem(h,(R(18)+0x00000008u),2));
AT(0x800327b4u);W(0,R(0)<<0);
AT(0x800327b8u);W(2,R(2)+R(3));
AT(0x800327bcu);L(3,(int16_t)readmem(h,(R(18)+0x00000010u),2));
AT(0x800327c0u);L(4,(int16_t)readmem(h,(R(18)+0x00000018u),2));
AT(0x800327c4u);W(2,R(2)+R(3));
AT(0x800327c8u);W(2,R(2)+R(4));
AT(0x800327ccu);W(2,(int32_t)(R(2))>>2);
AT(0x800327d0u);writemem(h,(R(29)+0x00000028u),R(2),2);T();
AT(0x800327d4u);L(2,(int16_t)readmem(h,(R(18)+0x00000002u),2));
AT(0x800327d8u);L(3,(int16_t)readmem(h,(R(18)+0x0000000au),2));
AT(0x800327dcu);W(19,R(19)+0x00000001u);
AT(0x800327e0u);W(2,R(2)+R(3));
AT(0x800327e4u);L(3,(int16_t)readmem(h,(R(18)+0x00000012u),2));
AT(0x800327e8u);L(4,(int16_t)readmem(h,(R(18)+0x0000001au),2));
AT(0x800327ecu);W(2,R(2)+R(3));
AT(0x800327f0u);W(2,R(2)+R(4));
AT(0x800327f4u);W(2,(int32_t)(R(2))>>2);
AT(0x800327f8u);writemem(h,(R(29)+0x0000002au),R(2),2);T();
AT(0x800327fcu);L(2,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x80032800u);L(3,(int16_t)readmem(h,(R(18)+0x0000000cu),2));
AT(0x80032804u);W(16,R(29)+0x00000010u);
AT(0x80032808u);W(2,R(2)+R(3));
AT(0x8003280cu);L(3,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x80032810u);L(4,(int16_t)readmem(h,(R(18)+0x0000001cu),2));
AT(0x80032814u);W(2,R(2)+R(3));
AT(0x80032818u);W(2,R(2)+R(4));
AT(0x8003281cu);W(2,(int32_t)(R(2))>>2);
AT(0x80032820u);writemem(h,(R(29)+0x0000002cu),R(2),2);T();
AT(0x80032824u);L(2,readmem(h,(R(6)+0x00000000u),1));
AT(0x80032828u);W(5,R(19)+R(0));
AT(0x8003282cu);writemem(h,(R(29)+0x00000030u),R(2),1);T();
AT(0x80032830u);L(2,readmem(h,(R(6)+0x00000001u),1));
AT(0x80032834u);W(17,R(29)+0x00000030u);
AT(0x80032838u);writemem(h,(R(29)+0x00000031u),R(2),1);T();
AT(0x8003283cu);L(2,readmem(h,(R(6)+0x00000002u),1));
AT(0x80032840u);W(4,R(16)+R(0));
AT(0x80032844u);W(2,R(2)>>1);
AT(0x80032848u);writemem(h,(R(29)+0x00000032u),R(2),1);T();
AT(0x8003284cu);L(2,readmem(h,(R(6)+0x00000003u),1));
AT(0x80032850u);W(6,R(17)+R(0));
AT(0x80032854u);W(2,R(2)>>1);
AT(0x80032858u);{uint32_t dest=0x80032610u;W(31,0x80032860u);
AT(0x8003285cu);writemem(h,(R(29)+0x00000033u),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032a98u:{
AT(0x80032a98u);{uint32_t dest=0x80032db4u;W(0,0x80032aa0u);
AT(0x80032a9cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032d78u:{
AT(0x80032d78u);W(4,R(4)|0x0000ffffu);
AT(0x80032d7cu);W(6,0xff000000u);
AT(0x80032d80u);W(5,0x800a0000u);
AT(0x80032d84u);L(5,readmem(h,(R(5)+0xffffe78cu),4));
AT(0x80032d88u);L(3,readmem(h,(R(7)+0x00000000u),4));
AT(0x80032d8cu);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x80032d90u);W(3,R(3)&R(6));
AT(0x80032d94u);W(2,R(2)&R(4));
AT(0x80032d98u);W(3,R(3)|R(2));
AT(0x80032d9cu);writemem(h,(R(7)+0x00000000u),R(3),4);T();
AT(0x80032da0u);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x80032da4u);W(4,R(7)&R(4));
AT(0x80032da8u);W(2,R(2)&R(6));
h->pc=0x80032dacu;return 1;
}
case 0x800336fcu:{
AT(0x800336fcu);W(18,R(18)+0xffffffffu);
AT(0x80033700u);W(16,R(16)+0x00000024u);
AT(0x80033704u);{uint32_t dest=(R(18)!=R(0))?0x8003355cu:0x8003370cu;W(0,0x8003370cu);
AT(0x80033708u);W(17,R(17)+0x00000024u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80034cccu:{
AT(0x80034cccu);W(20,R(20)+0xffffffffu);
h->pc=0x80034cd0u;return 1;
}
case 0x80035628u:{
AT(0x80035628u);L(2,readmem(h,(R(4)+0x00000000u),4));
AT(0x8003562cu);W(19,R(19)+0xfffffffeu);
AT(0x80035630u);W(2,R(2)&R(5));
AT(0x80035634u);writemem(h,(R(3)+0x00000000u),R(2),4);T();
AT(0x80035638u);L(2,readmem(h,(R(4)+0x0000007cu),4));
AT(0x8003563cu);W(4,R(4)+0x000000f8u);
AT(0x80035640u);W(2,R(2)&R(5));
AT(0x80035644u);writemem(h,(R(3)+0x0000007cu),R(2),4);T();
AT(0x80035648u);{uint32_t dest=(R(19)!=R(0))?0x80035628u:0x80035650u;W(0,0x80035650u);
AT(0x8003564cu);W(3,R(3)+0x000000f8u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80042d60u:{
AT(0x80042d60u);W(16,R(19)<<16);
AT(0x80042d64u);W(16,(int32_t)(R(16))>>16);
AT(0x80042d68u);W(2,R(21)<<1);
AT(0x80042d6cu);md(h,R(16),R(2),1,0);
AT(0x80042d70u);W(16,h->lo);
AT(0x80042d74u);W(4,R(20)+0xffffff40u);
AT(0x80042d78u);L(8,readmem(h,(R(29)+0x00000098u),2));
AT(0x80042d7cu);W(0,R(0)<<0);
AT(0x80042d80u);W(2,R(8)<<16);
AT(0x80042d84u);W(2,(int32_t)(R(2))>>16);
AT(0x80042d88u);md(h,R(23),R(2),1,0);
AT(0x80042d8cu);W(3,h->lo);
AT(0x80042d90u);W(17,R(30)+R(3));
AT(0x80042d94u);W(4,R(16)-R(4));
AT(0x80042d98u);W(5,R(17)+R(0));
AT(0x80042d9cu);W(6,R(0)+0x0000010du);
AT(0x80042da0u);{uint32_t dest=0x80047758u;W(31,0x80042da8u);
AT(0x80042da4u);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80044f54u:{
AT(0x80044f54u);L(2,readmem(h,(R(4)+0x00000000u),2));
AT(0x80044f58u);W(0,R(0)<<0);
AT(0x80044f5cu);{uint32_t dest=(R(2)!=R(0))?0x80044f38u:0x80044f64u;W(0,0x80044f64u);
AT(0x80044f60u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800451d0u:{
AT(0x800451d0u);W(9,R(0)+0x000000f0u);
h->pc=0x800451d4u;return 1;
}
case 0x80045208u:{
AT(0x80045208u);W(5,R(5)<<2);
AT(0x8004520cu);writemem(h,(R(16)+0x00000000u),R(3),1);T();
AT(0x80045210u);W(6,R(6)+0xffffffffu);
AT(0x80045214u);{uint32_t dest=(R(6)!=R(0))?0x800451e8u:0x8004521cu;W(0,0x8004521cu);
AT(0x80045218u);W(16,R(16)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8004524cu:{
AT(0x8004524cu);W(5,R(5)<<2);
AT(0x80045250u);writemem(h,(R(16)+0x00000000u),R(3),1);T();
AT(0x80045254u);W(6,R(6)+0xffffffffu);
AT(0x80045258u);{uint32_t dest=(R(6)!=R(0))?0x8004522cu:0x80045260u;W(0,0x80045260u);
AT(0x8004525cu);W(16,R(16)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8004531cu:{
AT(0x8004531cu);W(2,0x80100000u);
AT(0x80045320u);W(2,R(2)+0x00001d90u);
AT(0x80045324u);W(2,R(17)+R(2));
AT(0x80045328u);W(17,R(17)+0x00000014u);
AT(0x8004532cu);W(16,R(16)+0x00000001u);
AT(0x80045330u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x80045334u);L(4,readmem(h,(R(2)+0x0000000au),2));
AT(0x80045338u);L(5,readmem(h,(R(2)+0x0000000cu),2));
AT(0x8004533cu);W(2,R(0)+0x00000040u);
AT(0x80045340u);writemem(h,(R(29)+0x00000014u),R(2),2);T();
AT(0x80045344u);W(2,R(0)+0x00000010u);
AT(0x80045348u);writemem(h,(R(29)+0x00000016u),R(2),2);T();
AT(0x8004534cu);W(4,R(4)>>2);
AT(0x80045350u);W(2,R(3)&0x0000000fu);
AT(0x80045354u);W(2,R(2)<<6);
AT(0x80045358u);W(4,R(4)+R(2));
AT(0x8004535cu);W(3,R(3)&0x00000010u);
AT(0x80045360u);W(3,R(3)<<4);
AT(0x80045364u);W(5,R(5)+R(3));
AT(0x80045368u);writemem(h,(R(29)+0x00000010u),R(4),2);T();
AT(0x8004536cu);writemem(h,(R(29)+0x00000012u),R(5),2);T();
AT(0x80045370u);L(5,readmem(h,(R(18)+0x00000000u),4));
AT(0x80045374u);{uint32_t dest=0x8006ff94u;W(31,0x8004537cu);
AT(0x80045378u);W(4,R(29)+0x00000010u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80047758u:{
AT(0x80047758u);W(29,R(29)+0xffffffc8u);
AT(0x8004775cu);writemem(h,(R(29)+0x00000028u),R(20),4);T();
AT(0x80047760u);W(20,R(4)+R(0));
AT(0x80047764u);writemem(h,(R(29)+0x0000002cu),R(21),4);T();
AT(0x80047768u);W(21,R(5)+R(0));
AT(0x8004776cu);writemem(h,(R(29)+0x00000024u),R(19),4);T();
AT(0x80047770u);W(19,R(6)+R(0));
AT(0x80047774u);writemem(h,(R(29)+0x00000020u),R(18),4);T();
AT(0x80047778u);W(18,R(7)+R(0));
AT(0x8004777cu);W(5,R(0)+0x00000001u);
AT(0x80047780u);W(6,R(0)+0x00000001u);
AT(0x80047784u);W(7,R(0)+R(0));
AT(0x80047788u);writemem(h,(R(29)+0x00000018u),R(16),4);T();
AT(0x8004778cu);W(16,0x00ff0000u);
AT(0x80047790u);writemem(h,(R(29)+0x00000030u),R(22),4);T();
AT(0x80047794u);L(22,readmem(h,(R(28)+0x00001834u),4));
AT(0x80047798u);W(16,R(16)|0x0000ffffu);
AT(0x8004779cu);writemem(h,(R(29)+0x00000034u),R(31),4);T();
AT(0x800477a0u);writemem(h,(R(29)+0x0000001cu),R(17),4);T();
AT(0x800477a4u);writemem(h,(R(29)+0x00000010u),R(0),4);T();
AT(0x800477a8u);W(2,R(22)+0x0000000cu);
AT(0x800477acu);writemem(h,(R(28)+0x00001834u),R(2),4);T();
AT(0x800477b0u);{uint32_t dest=0x80070bdcu;W(31,0x800477b8u);
AT(0x800477b4u);W(4,R(22)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80049114u:{
AT(0x80049114u);L(2,readmem(h,(R(7)+0x00000000u),1));
AT(0x80049118u);W(7,R(7)+0x00000001u);
AT(0x8004911cu);W(5,R(5)+0x00000001u);
AT(0x80049120u);writemem(h,(R(8)+0x00000000u),R(2),1);T();
AT(0x80049124u);W(2,(int32_t)(R(5))<(int32_t)(R(3)));
AT(0x80049128u);{uint32_t dest=(R(2)!=R(0))?0x80049114u:0x80049130u;W(0,0x80049130u);
AT(0x8004912cu);W(8,R(8)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8005556cu:{
AT(0x8005556cu);W(2,R(2)<0x00000010u);
AT(0x80055570u);{uint32_t dest=(R(2)!=R(0))?0x8005580cu:0x80055578u;W(0,0x80055578u);
AT(0x80055574u);W(2,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80055e58u:{
AT(0x80055e58u);{uint32_t dest=0x80055e40u;W(0,0x80055e60u);
AT(0x80055e5cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8005a73cu:{
AT(0x8005a73cu);{uint32_t dest=(R(3)==R(30))?0x8005a758u:0x8005a744u;W(0,0x8005a744u);
AT(0x8005a740u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80062a18u:{
AT(0x80062a18u);{uint32_t dest=(R(16)==R(0))?0x80062c2cu:0x80062a20u;W(0,0x80062a20u);
AT(0x80062a1cu);W(5,R(21)&0x0000ffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063b54u:{
AT(0x80063b54u);L(2,(int16_t)readmem(h,(R(4)+0x00000000u),2));
AT(0x80063b58u);W(0,R(0)<<0);
AT(0x80063b5cu);{uint32_t dest=(R(2)==R(7))?0x80063b74u:0x80063b64u;W(0,0x80063b64u);
AT(0x80063b60u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063c40u:{
AT(0x80063c40u);L(2,(int16_t)readmem(h,(R(4)+0x00000000u),2));
AT(0x80063c44u);W(0,R(0)<<0);
AT(0x80063c48u);{uint32_t dest=(R(2)==R(7))?0x80063c60u:0x80063c50u;W(0,0x80063c50u);
AT(0x80063c4cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063ffcu:{
AT(0x80063ffcu);L(2,(int16_t)readmem(h,(R(3)+0x00000000u),2));
AT(0x80064000u);W(0,R(0)<<0);
AT(0x80064004u);{uint32_t dest=(R(2)==R(10))?0x8006401cu:0x8006400cu;W(0,0x8006400cu);
AT(0x80064008u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064040u:{
AT(0x80064040u);W(9,R(9)+0x00000002u);
AT(0x80064044u);L(2,(int16_t)readmem(h,(R(9)+0x00000000u),2));
AT(0x80064048u);W(0,R(0)<<0);
AT(0x8006404cu);{uint32_t dest=((int32_t)(R(2))>=0)?0x80063fecu:0x80064054u;W(0,0x80064054u);
AT(0x80064050u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064414u:{
AT(0x80064414u);{uint32_t dest=0x80064428u;W(0,0x8006441cu);
AT(0x80064418u);W(10,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064430u:{
AT(0x80064430u);{uint32_t dest=0x80064444u;W(0,0x80064438u);
AT(0x80064434u);W(9,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006444cu:{
AT(0x8006444cu);{uint32_t dest=(R(9)==R(0))?0x8006445cu:0x80064454u;W(0,0x80064454u);
AT(0x80064450u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800659bcu:{
AT(0x800659bcu);W(2,0x800a0000u);
AT(0x800659c0u);L(2,readmem(h,(R(2)+0xffffe8dcu),4));
AT(0x800659c4u);W(0,R(0)<<0);
AT(0x800659c8u);W(2,R(2)&0x0000000fu);
AT(0x800659ccu);{uint32_t dest=(R(2)!=R(0))?0x80065a30u:0x800659d4u;W(0,0x800659d4u);
AT(0x800659d0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065a08u:{
AT(0x80065a08u);{uint32_t dest=0x80034fa0u;W(31,0x80065a10u);
AT(0x80065a0cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065a38u:{
AT(0x80065a38u);W(22,0x80100000u);
AT(0x80065a3cu);W(22,R(22)+0x000010c8u);
AT(0x80065a40u);W(23,0x80150000u);
AT(0x80065a44u);W(23,R(23)+0x00001348u);
AT(0x80065a48u);W(5,R(0)+0x00000400u);
AT(0x80065a4cu);W(4,0x800a0000u);
AT(0x80065a50u);L(4,(int16_t)readmem(h,(R(4)+0xffffe826u),2));
AT(0x80065a54u);L(7,readmem(h,(R(28)+0x000002b4u),4));
AT(0x80065a58u);W(30,0x800f0000u);
AT(0x80065a5cu);L(30,(int16_t)readmem(h,(R(30)+0xffffe2e2u),2));
AT(0x80065a60u);W(2,R(4)+0x00000800u);
AT(0x80065a64u);W(10,R(2)&0x00000fffu);
AT(0x80065a68u);W(2,R(10)<<2);
AT(0x80065a6cu);W(3,R(5)-R(10));
AT(0x80065a70u);W(3,R(3)&0x00000fffu);
AT(0x80065a74u);W(1,0x80090000u);
AT(0x80065a78u);W(1,R(1)+R(2));
AT(0x80065a7cu);L(2,readmem(h,(R(1)+0xfffff91cu),4));
AT(0x80065a80u);W(3,R(3)<<2);
AT(0x80065a84u);md(h,R(2),R(7),1,0);
AT(0x80065a88u);W(2,R(4)+0xfffffbf6u);
AT(0x80065a8cu);W(10,R(2)&0x00000fffu);
AT(0x80065a90u);W(9,R(10)<<2);
AT(0x80065a94u);W(6,R(5)-R(10));
AT(0x80065a98u);W(4,R(4)+0x0000040au);
AT(0x80065a9cu);W(10,R(4)&0x00000fffu);
AT(0x80065aa0u);W(1,0x80090000u);
AT(0x80065aa4u);W(1,R(1)+R(3));
AT(0x80065aa8u);L(2,readmem(h,(R(1)+0xfffff91cu),4));
AT(0x80065aacu);W(3,0x800a0000u);
AT(0x80065ab0u);W(3,R(3)+0x00006888u);
AT(0x80065ab4u);W(6,R(6)&0x00000fffu);
AT(0x80065ab8u);W(6,R(6)<<2);
AT(0x80065abcu);W(5,R(5)-R(10));
AT(0x80065ac0u);W(5,R(5)&0x00000fffu);
AT(0x80065ac4u);W(1,0x80090000u);
AT(0x80065ac8u);W(1,R(1)+R(9));
AT(0x80065accu);L(4,readmem(h,(R(1)+0xfffff91cu),4));
AT(0x80065ad0u);W(8,h->lo);
AT(0x80065ad4u);W(5,R(5)<<2);
AT(0x80065ad8u);W(4,R(4)<<8);
AT(0x80065adcu);md(h,R(2),R(7),1,0);
AT(0x80065ae0u);W(2,R(21)<<1);
AT(0x80065ae4u);W(1,0x800a0000u);
AT(0x80065ae8u);W(1,R(1)+R(2));
AT(0x80065aecu);L(2,readmem(h,(R(1)+0x00006088u),2));
AT(0x80065af0u);W(4,(int32_t)(R(4))>>16);
AT(0x80065af4u);W(2,R(2)<<1);
AT(0x80065af8u);W(19,R(2)+R(3));
AT(0x80065afcu);W(2,0x800a0000u);
AT(0x80065b00u);L(2,(int16_t)readmem(h,(R(2)+0xffffe8c4u),2));
AT(0x80065b04u);W(7,(int32_t)(R(8))>>16);
AT(0x80065b08u);W(7,R(7)+R(2));
AT(0x80065b0cu);W(3,R(7)&0x0000ffffu);
AT(0x80065b10u);W(4,R(4)+R(7));
AT(0x80065b14u);W(4,R(4)&0x0000ffffu);
AT(0x80065b18u);W(2,0x800a0000u);
AT(0x80065b1cu);L(2,(int16_t)readmem(h,(R(2)+0xffffe8cau),2));
AT(0x80065b20u);W(12,h->lo);
AT(0x80065b24u);W(8,(int32_t)(R(12))>>16);
AT(0x80065b28u);W(8,R(8)+R(2));
AT(0x80065b2cu);W(2,R(8)<<16);
AT(0x80065b30u);W(18,R(3)|R(2));
AT(0x80065b34u);W(3,R(10)<<2);
AT(0x80065b38u);W(1,0x80090000u);
AT(0x80065b3cu);W(1,R(1)+R(6));
AT(0x80065b40u);L(2,readmem(h,(R(1)+0xfffff91cu),4));
AT(0x80065b44u);W(1,0x80090000u);
AT(0x80065b48u);W(1,R(1)+R(3));
AT(0x80065b4cu);L(3,readmem(h,(R(1)+0xfffff91cu),4));
AT(0x80065b50u);W(2,R(2)<<8);
AT(0x80065b54u);W(2,(int32_t)(R(2))>>16);
AT(0x80065b58u);W(2,R(2)+R(8));
AT(0x80065b5cu);W(2,R(2)<<16);
AT(0x80065b60u);W(21,R(4)|R(2));
AT(0x80065b64u);W(3,R(3)<<8);
AT(0x80065b68u);W(3,(int32_t)(R(3))>>16);
AT(0x80065b6cu);W(3,R(3)+R(7));
AT(0x80065b70u);W(1,0x80090000u);
AT(0x80065b74u);W(1,R(1)+R(5));
AT(0x80065b78u);L(2,readmem(h,(R(1)+0xfffff91cu),4));
AT(0x80065b7cu);W(3,R(3)&0x0000ffffu);
AT(0x80065b80u);W(2,R(2)<<8);
AT(0x80065b84u);W(2,(int32_t)(R(2))>>16);
AT(0x80065b88u);W(2,R(2)+R(8));
AT(0x80065b8cu);W(2,R(2)<<16);
AT(0x80065b90u);W(20,R(3)|R(2));
AT(0x80065b94u);L(2,(int16_t)readmem(h,(R(19)+0x00000000u),2));
AT(0x80065b98u);L(11,readmem(h,(R(19)+0x00000000u),2));
AT(0x80065b9cu);{uint32_t dest=((int32_t)(R(2))<0)?0x80065fc0u:0x80065ba4u;W(0,0x80065ba4u);
AT(0x80065ba0u);W(2,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065bf4u:{
AT(0x80065bf4u);{uint32_t dest=0x800350a8u;W(31,0x80065bfcu);
AT(0x80065bf8u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065c84u:{
AT(0x80065c84u);L(2,(int16_t)readmem(h,(R(16)+0x00000014u),2));
AT(0x80065c88u);L(3,readmem(h,(R(16)+0x00000010u),2));
AT(0x80065c8cu);W(2,R(2)<<16);
AT(0x80065c90u);W(3,R(3)|R(2));
AT(0x80065c94u);gte_write(h,12,0,R(20));T();
AT(0x80065c98u);gte_write(h,14,0,R(3));T();
AT(0x80065c9cu);gte_write(h,13,0,R(18));T();
AT(0x80065ca0u);W(0,R(0)<<0);
AT(0x80065ca4u);W(0,R(0)<<0);
AT(0x80065ca8u);gte_cmd(h,0x01400006u);T();
AT(0x80065cacu);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065cb0u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065cb4u);W(0,R(0)<<0);
AT(0x80065cb8u);{uint32_t dest=((int32_t)(R(2))<0)?0x80065cfcu:0x80065cc0u;W(0,0x80065cc0u);
AT(0x80065cbcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065d74u:{
AT(0x80065d74u);L(2,(int16_t)readmem(h,(R(6)+0x00000014u),2));
AT(0x80065d78u);L(3,readmem(h,(R(6)+0x00000010u),2));
AT(0x80065d7cu);W(2,R(2)<<16);
AT(0x80065d80u);W(3,R(3)|R(2));
AT(0x80065d84u);gte_write(h,12,0,R(18));T();
AT(0x80065d88u);gte_write(h,14,0,R(3));T();
AT(0x80065d8cu);gte_write(h,13,0,R(21));T();
AT(0x80065d90u);W(0,R(0)<<0);
AT(0x80065d94u);W(0,R(0)<<0);
AT(0x80065d98u);gte_cmd(h,0x01400006u);T();
AT(0x80065d9cu);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065da0u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065da4u);W(0,R(0)<<0);
AT(0x80065da8u);{uint32_t dest=((int32_t)(R(2))<0)?0x80065decu:0x80065db0u;W(0,0x80065db0u);
AT(0x80065dacu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065e98u:{
AT(0x80065e98u);L(2,(int16_t)readmem(h,(R(6)+0x00000010u),2));
AT(0x80065e9cu);W(0,R(0)<<0);
AT(0x80065ea0u);W(9,R(9)+R(2));
AT(0x80065ea4u);writemem(h,(R(29)+0x00000010u),R(9),4);T();
AT(0x80065ea8u);L(2,(int16_t)readmem(h,(R(6)+0x00000014u),2));
AT(0x80065eacu);W(0,R(0)<<0);
AT(0x80065eb0u);W(4,R(4)+R(2));
AT(0x80065eb4u);writemem(h,(R(29)+0x00000018u),R(4),4);T();
AT(0x80065eb8u);L(2,(int16_t)readmem(h,(R(6)+0x00000010u),2));
AT(0x80065ebcu);W(0,R(0)<<0);
AT(0x80065ec0u);W(2,R(2)-R(11));
AT(0x80065ec4u);md(h,R(2),R(2),1,0);
AT(0x80065ec8u);L(2,(int16_t)readmem(h,(R(6)+0x00000014u),2));
AT(0x80065eccu);W(7,h->lo);
AT(0x80065ed0u);W(5,R(2)-R(10));
AT(0x80065ed4u);W(0,R(0)<<0);
AT(0x80065ed8u);md(h,R(5),R(5),1,0);
AT(0x80065edcu);W(2,h->lo);
AT(0x80065ee0u);W(3,R(7)+R(2));
AT(0x80065ee4u);W(2,(int32_t)(R(3))<(int32_t)(R(8)));
AT(0x80065ee8u);{uint32_t dest=(R(2)==R(0))?0x80065ef4u:0x80065ef0u;W(0,0x80065ef0u);
AT(0x80065eecu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065f50u:{
AT(0x80065f50u);W(3,(int32_t)(R(9))>>2);
AT(0x80065f54u);W(2,R(3)-R(11));
AT(0x80065f58u);md(h,R(2),R(2),1,0);
AT(0x80065f5cu);W(6,h->lo);
AT(0x80065f60u);W(2,(int32_t)(R(4))>>2);
AT(0x80065f64u);W(5,R(2)-R(10));
AT(0x80065f68u);md(h,R(5),R(5),1,0);
AT(0x80065f6cu);writemem(h,(R(29)+0x00000010u),R(3),4);T();
AT(0x80065f70u);writemem(h,(R(29)+0x00000018u),R(2),4);T();
AT(0x80065f74u);W(7,h->lo);
AT(0x80065f78u);W(3,R(6)+R(7));
AT(0x80065f7cu);W(2,(int32_t)(R(3))<(int32_t)(R(8)));
AT(0x80065f80u);{uint32_t dest=(R(2)==R(0))?0x80065f8cu:0x80065f88u;W(0,0x80065f88u);
AT(0x80065f84u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065fc0u:{
AT(0x80065fc0u);writemem(h,(R(22)+0x00000000u),R(2),2);T();
AT(0x80065fc4u);W(2,0x800a0000u);
AT(0x80065fc8u);if((pc_options & PC_FPS)){L(2,1);}else{L(2,readmem(h,(R(2)+0xffffe774u),4));}
AT(0x80065fccu);W(0,R(0)<<0);
AT(0x80065fd0u);{uint32_t dest=(R(2)==R(0))?0x80066074u:0x80065fd8u;W(0,0x80065fd8u);
AT(0x80065fd4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006600cu:{
AT(0x8006600cu);W(3,(int32_t)(R(3))>>16);
AT(0x80066010u);W(2,R(3)<<1);
AT(0x80066014u);W(2,R(2)+R(3));
AT(0x80066018u);W(2,R(2)<<2);
AT(0x8006601cu);W(2,R(2)+R(3));
AT(0x80066020u);W(2,R(2)<<3);
AT(0x80066024u);W(16,R(2)+R(17));
AT(0x80066028u);L(2,readmem(h,(R(16)+0x00000040u),4));
AT(0x8006602cu);W(3,0x00400000u);
AT(0x80066030u);W(2,R(2)&R(3));
AT(0x80066034u);{uint32_t dest=(R(2)==R(0))?0x80066060u:0x8006603cu;W(0,0x8006603cu);
AT(0x80066038u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80066074u:{
AT(0x80066074u);W(4,0x80100000u);
AT(0x80066078u);W(4,R(4)+0x000010c8u);
AT(0x8006607cu);{uint32_t dest=0x8003372cu;W(31,0x80066084u);
AT(0x80066080u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006c1f4u:{
AT(0x8006c1f4u);W(2,(int32_t)(R(3))<(int32_t)(R(16)));
AT(0x8006c1f8u);{uint32_t dest=(R(2)==R(0))?0x8006c1f4u:0x8006c200u;W(0,0x8006c200u);
AT(0x8006c1fcu);W(16,R(16)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006ca50u:{
AT(0x8006ca50u);W(10,R(0)+0x000000b0u);
AT(0x8006ca54u);{uint32_t dest=R(10);W(0,0x8006ca5cu);
AT(0x8006ca58u);W(9,R(0)+0x00000051u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006d68cu:{
AT(0x8006d68cu);L(2,readmem(h,(R(29)+0x00000010u),4));
AT(0x8006d690u);W(0,R(0)<<0);
AT(0x8006d694u);W(2,R(2)+0xffffffffu);
AT(0x8006d698u);writemem(h,(R(29)+0x00000010u),R(2),4);T();
AT(0x8006d69cu);L(2,readmem(h,(R(29)+0x00000010u),4));
AT(0x8006d6a0u);W(0,R(0)<<0);
AT(0x8006d6a4u);{uint32_t dest=(R(2)!=R(3))?0x8006d6d8u:0x8006d6acu;W(0,0x8006d6acu);
AT(0x8006d6a8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006dee0u:{
AT(0x8006dee0u);L(2,readmem(h,(R(16)+0x00000000u),4));
AT(0x8006dee4u);W(0,R(0)<<0);
AT(0x8006dee8u);{uint32_t dest=(R(2)==R(0))?0x8006def8u:0x8006def0u;W(0,0x8006def0u);
AT(0x8006deecu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006fd6cu:{
AT(0x8006fd6cu);{uint32_t dest=0x8006fe50u;W(0,0x8006fd74u);
AT(0x8006fd70u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006ffe0u:{
AT(0x8006ffe0u);L(31,readmem(h,(R(29)+0x00000018u),4));
AT(0x8006ffe4u);L(17,readmem(h,(R(29)+0x00000014u),4));
AT(0x8006ffe8u);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x8006ffecu);W(29,R(29)+0x00000020u);
AT(0x8006fff0u);{uint32_t dest=R(31);W(0,0x8006fff8u);
AT(0x8006fff4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800710dcu:{
AT(0x800710dcu);W(2,0x800a0000u);
AT(0x800710e0u);L(2,readmem(h,(R(2)+0xffffc170u),1));
AT(0x800710e4u);W(0,R(0)<<0);
AT(0x800710e8u);W(2,R(2)+0xffffffffu);
AT(0x800710ecu);W(2,R(2)<0x00000002u);
AT(0x800710f0u);{uint32_t dest=(R(2)==R(0))?0x80071114u:0x800710f8u;W(0,0x800710f8u);
AT(0x800710f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071128u:{
AT(0x80071128u);W(2,R(2)|0x00000400u);
h->pc=0x8007112cu;return 1;
}
case 0x80071388u:{
AT(0x80071388u);W(29,R(29)+0x00000010u);
AT(0x8007138cu);{uint32_t dest=R(31);W(0,0x80071394u);
AT(0x80071390u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071804u:{
AT(0x80071804u);L(5,(int16_t)readmem(h,(R(17)+0x00000006u),2));
AT(0x80071808u);writemem(h,(R(17)+0x00000004u),R(3),2);T();
AT(0x8007180cu);{uint32_t dest=((int32_t)(R(5))<0)?0x80071838u:0x80071814u;W(0,0x80071814u);
AT(0x80071810u);W(3,R(5)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800718d4u:{
AT(0x800718d4u);W(3,0x800a0000u);
AT(0x800718d8u);L(3,readmem(h,(R(3)+0xffffc244u),4));
AT(0x800718dcu);W(2,0x04000000u);
AT(0x800718e0u);writemem(h,(R(3)+0x00000000u),R(2),4);T();
AT(0x800718e4u);W(3,0x800a0000u);
AT(0x800718e8u);L(3,readmem(h,(R(3)+0xffffc240u),4));
AT(0x800718ecu);W(2,0x01000000u);
AT(0x800718f0u);writemem(h,(R(3)+0x00000000u),R(2),4);T();
AT(0x800718f4u);W(2,0x800a0000u);
AT(0x800718f8u);L(2,readmem(h,(R(2)+0xffffc240u),4));
AT(0x800718fcu);{uint32_t dest=(R(21)==R(0))?0x80071908u:0x80071904u;W(0,0x80071904u);
AT(0x80071900u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800719b0u:{
AT(0x800719b0u);W(2,R(0)+R(0));
h->pc=0x800719b4u;return 1;
}
case 0x80071dd8u:{
AT(0x80071dd8u);W(2,0x800a0000u);
AT(0x80071ddcu);L(2,readmem(h,(R(2)+0xffffc274u),4));
AT(0x80071de0u);W(3,0x800a0000u);
AT(0x80071de4u);L(3,readmem(h,(R(3)+0xffffc278u),4));
AT(0x80071de8u);W(2,R(2)+0x00000001u);
AT(0x80071decu);W(2,R(2)&0x0000003fu);
AT(0x80071df0u);{uint32_t dest=(R(2)==R(3))?0x80071dc0u:0x80071df8u;W(0,0x80071df8u);
AT(0x80071df4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071e40u:{
AT(0x80071e40u);W(2,0x800a0000u);
AT(0x80071e44u);L(2,readmem(h,(R(2)+0xffffc250u),4));
AT(0x80071e48u);W(0,R(0)<<0);
AT(0x80071e4cu);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x80071e50u);W(3,0x01000000u);
AT(0x80071e54u);W(2,R(2)&R(3));
AT(0x80071e58u);{uint32_t dest=(R(2)!=R(0))?0x80071ed4u:0x80071e60u;W(0,0x80071e60u);
AT(0x80071e5cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071e94u:{
AT(0x80071e94u);W(4,R(16)+R(0));
AT(0x80071e98u);{uint32_t dest=R(19);W(31,0x80071ea0u);
AT(0x80071e9cu);W(5,R(18)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800725fcu:{
AT(0x800725fcu);W(29,R(29)+0xffffffe8u);
AT(0x80072600u);writemem(h,(R(29)+0x00000010u),R(31),4);T();
AT(0x80072604u);{uint32_t dest=0x8006d51cu;W(31,0x8007260cu);
AT(0x80072608u);W(4,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d82cu:{
AT(0x8007d82cu);W(5,R(5)+0x00000010u);
AT(0x8007d830u);W(16,R(16)+0x00000001u);
AT(0x8007d834u);W(2,(int32_t)(R(16))<(int32_t)(R(7)));
AT(0x8007d838u);{uint32_t dest=(R(2)!=R(0))?0x8007d804u:0x8007d840u;W(0,0x8007d840u);
AT(0x8007d83cu);W(4,R(4)+0x00000034u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d8ccu:{
AT(0x8007d8ccu);W(1,0x800f0000u);
AT(0x8007d8d0u);W(1,R(1)+R(17));
AT(0x8007d8d4u);writemem(h,(R(1)+0xffffafa3u),R(0),1);T();
h->pc=0x8007d8d8u;return 1;
}
case 0x8007d990u:{
AT(0x8007d990u);W(16,R(16)+0x00000001u);
AT(0x8007d994u);W(2,(int32_t)(R(16))<24);
AT(0x8007d998u);{uint32_t dest=(R(2)!=R(0))?0x8007d938u:0x8007d9a0u;W(0,0x8007d9a0u);
AT(0x8007d99cu);W(17,R(17)+0x00000034u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007da5cu:{
AT(0x8007da5cu);L(2,readmem(h,(R(5)+0x00000000u),1));
AT(0x8007da60u);W(0,R(0)<<0);
AT(0x8007da64u);W(2,R(2)&0x00000010u);
AT(0x8007da68u);{uint32_t dest=(R(2)==R(0))?0x8007da90u:0x8007da70u;W(0,0x8007da70u);
AT(0x8007da6cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800823acu:{
AT(0x800823acu);writemem(h,(R(3)+0x00000000u),R(0),1);T();
AT(0x800823b0u);W(3,R(3)+0x00000001u);
AT(0x800823b4u);W(2,(int32_t)(R(3))<(int32_t)(R(4)));
AT(0x800823b8u);{uint32_t dest=(R(2)!=R(0))?0x800823acu:0x800823c0u;W(0,0x800823c0u);
AT(0x800823bcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082b54u:{
AT(0x80082b54u);{uint32_t dest=0x8006d51cu;W(31,0x80082b5cu);
AT(0x80082b58u);W(4,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082c14u:{
AT(0x80082c14u);{uint32_t dest=(R(2)!=R(0))?0x80082d7cu:0x80082c1cu;W(0,0x80082c1cu);
AT(0x80082c18u);W(2,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082d24u:{
AT(0x80082d24u);L(2,readmem(h,(R(19)+0xffffffffu),1));
AT(0x80082d28u);W(0,R(0)<<0);
AT(0x80082d2cu);W(6,R(2)&0x000000ffu);
AT(0x80082d30u);{uint32_t dest=(R(6)==R(0))?0x80082d74u:0x80082d38u;W(0,0x80082d38u);
AT(0x80082d34u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082fccu:{
AT(0x80082fccu);W(3,0x800e0000u);
AT(0x80082fd0u);L(3,readmem(h,(R(3)+0xffff8160u),4));
AT(0x80082fd4u);W(0,R(0)<<0);
AT(0x80082fd8u);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80082fdcu);{uint32_t dest=(R(3)!=R(0))?0x8008300cu:0x80082fe4u;W(0,0x80082fe4u);
AT(0x80082fe0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8008308cu:{
AT(0x8008308cu);{uint32_t dest=0x8006d864u;W(31,0x80083094u);
AT(0x80083090u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084becu:{
AT(0x80084becu);L(3,readmem(h,(R(17)+0x00000000u),4));
AT(0x80084bf0u);W(0,R(0)<<0);
AT(0x80084bf4u);W(3,R(3)+0x000004b0u);
AT(0x80084bf8u);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80084bfcu);{uint32_t dest=(R(3)!=R(0))?0x80084c4cu:0x80084c04u;W(0,0x80084c04u);
AT(0x80084c00u);W(16,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084c48u:{
AT(0x80084c48u);L(16,readmem(h,(R(17)+0xfffffff8u),4));
h->pc=0x80084c4cu;return 1;
}
default:return 0;}}
