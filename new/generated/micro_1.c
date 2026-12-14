#include "micro_ops.h"
#include <limits.h>
#undef AT
#define AT(a) do { h->at=(a); if(h->stopped || h->steps>=h->limit) { if(!h->stopped) stop(h,"instruction budget",h->at); return 1; } } while(0)
int micro_group_1(H*h){switch(h->pc){
case 0x8001cd5cu:{
AT(0x8001cd5cu);L(3,readmem(h,(R(16)+0x00000000u),1));
AT(0x8001cd60u);W(0,R(0)<<0);
AT(0x8001cd64u);W(3,R(3)&0x00000010u);
AT(0x8001cd68u);{uint32_t dest=(R(3)==R(0))?0x8001cd78u:0x8001cd70u;W(0,0x8001cd70u);
AT(0x8001cd6cu);W(4,R(2)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fb20u:{
AT(0x8001fb20u);W(10,0x800a0000u);
AT(0x8001fb24u);W(10,R(10)+0xfffffa98u);
AT(0x8001fb28u);W(24,R(10)+R(0));
h->pc=0x8001fb2cu;return 1;
}
case 0x8001fba4u:{
AT(0x8001fba4u);{uint32_t dest=(R(6)==R(0))?0x8001fbb0u:0x8001fbacu;W(0,0x8001fbacu);
AT(0x8001fba8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fbc0u:{
AT(0x8001fbc0u);{uint32_t dest=(R(5)==R(0))?0x8001fbccu:0x8001fbc8u;W(0,0x8001fbc8u);
AT(0x8001fbc4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8001fbdcu:{
AT(0x8001fbdcu);{uint32_t dest=(R(6)==R(5))?0x8001fd6cu:0x8001fbe4u;W(0,0x8001fbe4u);
AT(0x8001fbe0u);W(2,R(9)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80020404u:{
AT(0x80020404u);W(29,R(29)+0x00000010u);
AT(0x80020408u);{uint32_t dest=R(31);W(0,0x80020410u);
AT(0x8002040cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002a690u:{
AT(0x8002a690u);W(2,R(3)<<5);
AT(0x8002a694u);W(2,R(30)+R(2));
AT(0x8002a698u);W(3,R(3)<<2);
AT(0x8002a69cu);W(9,R(2)-R(3));
AT(0x8002a6a0u);W(19,R(19)+0x00000001u);
AT(0x8002a6a4u);W(2,R(0)+0x00000001u);
AT(0x8002a6a8u);W(2,R(2)<<(R(22)&31));
AT(0x8002a6acu);L(4,readmem(h,(R(9)+0x0000001bu),1));
AT(0x8002a6b0u);L(7,readmem(h,(R(9)+0x00000000u),1));
AT(0x8002a6b4u);L(6,readmem(h,(R(9)+0x00000001u),1));
AT(0x8002a6b8u);L(25,readmem(h,(R(9)+0x00000002u),1));
AT(0x8002a6bcu);L(10,readmem(h,(R(9)+0x00000013u),1));
AT(0x8002a6c0u);L(17,readmem(h,(R(9)+0x00000003u),1));
AT(0x8002a6c4u);W(4,~(R(0)|R(4)));
AT(0x8002a6c8u);W(4,R(4)&R(2));
AT(0x8002a6ccu);W(5,R(7)<<2);
AT(0x8002a6d0u);W(5,R(5)+R(11));
AT(0x8002a6d4u);W(3,R(6)<<2);
AT(0x8002a6d8u);W(3,R(3)+R(11));
AT(0x8002a6dcu);W(2,R(25)<<2);
AT(0x8002a6e0u);W(2,R(2)+R(11));
AT(0x8002a6e4u);L(5,readmem(h,(R(5)+0x00000000u),4));
AT(0x8002a6e8u);L(3,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002a6ecu);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x8002a6f0u);gte_write(h,12,0,R(5));T();
AT(0x8002a6f4u);gte_write(h,14,0,R(2));T();
AT(0x8002a6f8u);gte_write(h,13,0,R(3));T();
AT(0x8002a6fcu);W(0,R(0)<<0);
AT(0x8002a700u);W(0,R(0)<<0);
AT(0x8002a704u);gte_cmd(h,0x01400006u);T();
AT(0x8002a708u);W(2,R(29)+0x00000010u);
AT(0x8002a70cu);writemem(h,(R(2)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x8002a710u);W(4,R(4)<<16);
AT(0x8002a714u);{uint32_t dest=(R(4)!=R(0))?0x8002a72cu:0x8002a71cu;W(0,0x8002a71cu);
AT(0x8002a718u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002aed4u:{
AT(0x8002aed4u);W(4,0x800a0000u);
AT(0x8002aed8u);L(4,readmem(h,(R(4)+0xffffe888u),4));
AT(0x8002aedcu);W(7,R(7)&0x000000ffu);
AT(0x8002aee0u);W(2,R(4)+0x00000028u);
AT(0x8002aee4u);W(1,0x800a0000u);
AT(0x8002aee8u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002aeecu);W(2,R(0)+0x00000009u);
AT(0x8002aef0u);writemem(h,(R(4)+0x00000003u),R(2),1);T();
AT(0x8002aef4u);W(2,R(7)<<1);
AT(0x8002aef8u);W(2,R(2)+R(7));
AT(0x8002aefcu);W(2,R(2)<<2);
AT(0x8002af00u);W(2,R(2)+R(24));
AT(0x8002af04u);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002af08u);W(0,R(0)<<0);
AT(0x8002af0cu);writemem(h,(R(29)+0x00000000u),R(3),2);T();
AT(0x8002af10u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002af14u);W(0,R(0)<<0);
AT(0x8002af18u);writemem(h,(R(29)+0x00000002u),R(3),2);T();
AT(0x8002af1cu);L(2,readmem(h,(R(2)+0x0000000au),2));
AT(0x8002af20u);W(0,R(0)<<0);
AT(0x8002af24u);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002af28u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002af2cu);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002af30u);W(2,R(9)+0x0000000cu);
AT(0x8002af34u);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002af38u);W(0,R(0)<<0);
AT(0x8002af3cu);W(0,R(0)<<0);
AT(0x8002af40u);gte_cmd(h,0x00e80413u);T();
AT(0x8002af44u);W(6,R(6)&0x000000ffu);
AT(0x8002af48u);W(5,0x800a0000u);
AT(0x8002af4cu);L(5,readmem(h,(R(5)+0xffffe78cu),4));
AT(0x8002af50u);L(3,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002af54u);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x8002af58u);W(3,R(3)&R(16));
AT(0x8002af5cu);W(2,R(2)&R(15));
AT(0x8002af60u);W(3,R(3)|R(2));
AT(0x8002af64u);writemem(h,(R(4)+0x00000000u),R(3),4);T();
AT(0x8002af68u);L(2,readmem(h,(R(5)+0x00000080u),4));
AT(0x8002af6cu);W(3,R(4)&R(15));
AT(0x8002af70u);W(2,R(2)&R(16));
AT(0x8002af74u);W(2,R(2)|R(3));
AT(0x8002af78u);writemem(h,(R(5)+0x00000080u),R(2),4);T();
AT(0x8002af7cu);W(2,R(6)<<1);
AT(0x8002af80u);W(2,R(2)+R(6));
AT(0x8002af84u);W(2,R(2)<<2);
AT(0x8002af88u);W(2,R(2)+R(24));
AT(0x8002af8cu);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002af90u);W(0,R(0)<<0);
AT(0x8002af94u);writemem(h,(R(29)+0x00000000u),R(3),2);T();
AT(0x8002af98u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002af9cu);W(0,R(0)<<0);
AT(0x8002afa0u);writemem(h,(R(29)+0x00000002u),R(3),2);T();
AT(0x8002afa4u);L(2,readmem(h,(R(2)+0x0000000au),2));
AT(0x8002afa8u);W(0,R(0)<<0);
AT(0x8002afacu);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002afb0u);L(2,readmem(h,(R(9)+0x00000004u),2));
AT(0x8002afb4u);W(0,R(0)<<0);
AT(0x8002afb8u);writemem(h,(R(4)+0x0000000cu),R(2),2);T();
AT(0x8002afbcu);L(2,readmem(h,(R(9)+0x00000006u),2));
AT(0x8002afc0u);W(0,R(0)<<0);
AT(0x8002afc4u);writemem(h,(R(4)+0x00000018u),R(2),2);T();
AT(0x8002afc8u);L(2,readmem(h,(R(9)+0x00000008u),2));
AT(0x8002afccu);W(0,R(0)<<0);
AT(0x8002afd0u);writemem(h,(R(4)+0x00000024u),R(2),2);T();
AT(0x8002afd4u);W(2,R(4)+0x00000004u);
AT(0x8002afd8u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002afdcu);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002afe0u);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002afe4u);W(2,R(9)+0x00000010u);
AT(0x8002afe8u);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002afecu);W(0,R(0)<<0);
AT(0x8002aff0u);W(0,R(0)<<0);
AT(0x8002aff4u);gte_cmd(h,0x00e80413u);T();
AT(0x8002aff8u);W(2,R(0)+0x00000036u);
AT(0x8002affcu);W(5,R(25)&0x000000ffu);
AT(0x8002b000u);writemem(h,(R(4)+0x00000007u),R(2),1);T();
AT(0x8002b004u);W(2,R(5)<<1);
AT(0x8002b008u);W(2,R(2)+R(5));
AT(0x8002b00cu);W(2,R(2)<<2);
AT(0x8002b010u);W(2,R(2)+R(24));
AT(0x8002b014u);L(3,readmem(h,(R(2)+0x00000006u),2));
AT(0x8002b018u);W(0,R(0)<<0);
AT(0x8002b01cu);writemem(h,(R(29)+0x00000000u),R(3),2);T();
AT(0x8002b020u);L(3,readmem(h,(R(2)+0x00000008u),2));
AT(0x8002b024u);W(0,R(0)<<0);
AT(0x8002b028u);writemem(h,(R(29)+0x00000002u),R(3),2);T();
AT(0x8002b02cu);L(2,readmem(h,(R(2)+0x0000000au),2));
AT(0x8002b030u);W(0,R(0)<<0);
AT(0x8002b034u);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002b038u);W(2,R(4)+0x00000010u);
AT(0x8002b03cu);writemem(h,(R(4)+0x0000000eu),R(21),2);T();
AT(0x8002b040u);writemem(h,(R(4)+0x0000001au),R(20),2);T();
AT(0x8002b044u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002b048u);gte_write(h,0,0,readmem(h,(R(29)+0x00000000u),4));T();
AT(0x8002b04cu);gte_write(h,1,0,readmem(h,(R(29)+0x00000004u),4));T();
AT(0x8002b050u);W(2,R(9)+0x00000014u);
AT(0x8002b054u);gte_write(h,6,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002b058u);W(0,R(0)<<0);
AT(0x8002b05cu);W(0,R(0)<<0);
AT(0x8002b060u);gte_cmd(h,0x00e80413u);T();
AT(0x8002b064u);W(7,R(7)<<2);
AT(0x8002b068u);W(7,R(7)+R(11));
AT(0x8002b06cu);W(6,R(6)<<2);
AT(0x8002b070u);W(6,R(6)+R(11));
AT(0x8002b074u);L(2,readmem(h,(R(7)+0x00000000u),4));
AT(0x8002b078u);W(5,R(5)<<2);
AT(0x8002b07cu);writemem(h,(R(4)+0x00000008u),R(2),4);T();
AT(0x8002b080u);L(2,readmem(h,(R(6)+0x00000000u),4));
AT(0x8002b084u);W(5,R(5)+R(11));
AT(0x8002b088u);writemem(h,(R(4)+0x00000014u),R(2),4);T();
AT(0x8002b08cu);L(2,readmem(h,(R(5)+0x00000000u),4));
AT(0x8002b090u);W(0,R(0)<<0);
AT(0x8002b094u);writemem(h,(R(4)+0x00000020u),R(2),4);T();
AT(0x8002b098u);W(4,R(4)+0x0000001cu);
AT(0x8002b09cu);writemem(h,(R(4)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x8002b0a0u);{uint32_t dest=0x8002b2e8u;W(0,0x8002b0a8u);
AT(0x8002b0a4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b370u:{
AT(0x8002b370u);L(19,(int16_t)readmem(h,(R(5)+0x00000006u),2));
AT(0x8002b374u);L(3,(int16_t)readmem(h,(R(5)+0x00000008u),2));
AT(0x8002b378u);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x8002b37cu);W(3,R(3)<<8);
AT(0x8002b380u);writemem(h,(R(29)+0x00000030u),R(3),4);T();
AT(0x8002b384u);L(23,(int16_t)readmem(h,(R(5)+0x00000002u),2));
AT(0x8002b388u);W(0,R(0)<<0);
AT(0x8002b38cu);writemem(h,(R(29)+0x00000028u),R(23),4);T();
AT(0x8002b390u);L(22,(int16_t)readmem(h,(R(5)+0x00000004u),2));
AT(0x8002b394u);L(23,(int16_t)readmem(h,(R(5)+0x0000000au),2));
AT(0x8002b398u);W(2,R(2)&0x00002000u);
AT(0x8002b39cu);{uint32_t dest=(R(2)==R(0))?0x8002b3c4u:0x8002b3a4u;W(0,0x8002b3a4u);
AT(0x8002b3a0u);writemem(h,(R(29)+0x00000038u),R(23),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b448u:{
AT(0x8002b448u);pc_store_sxy(h,(R(4)+0x00000000u),14);T();
AT(0x8002b44cu);W(2,R(29)+0x00000024u);
AT(0x8002b450u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002b454u);L(3,readmem(h,(R(29)+0x00000024u),4));
AT(0x8002b458u);W(0,R(0)<<0);
AT(0x8002b45cu);{uint32_t dest=((int32_t)(R(3))<=0)?0x8002b9f4u:0x8002b464u;W(0,0x8002b464u);
AT(0x8002b460u);W(2,R(19)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b488u:{
AT(0x8002b488u);{uint32_t dest=(R(2)!=R(1))?0x8002b494u:0x8002b490u;W(0,0x8002b490u);
AT(0x8002b48cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b4d4u:{
AT(0x8002b4d4u);W(8,0x00ff0000u);
AT(0x8002b4d8u);W(8,R(8)|0x0000ffffu);
AT(0x8002b4dcu);W(13,R(20)+R(0));
AT(0x8002b4e0u);W(2,0x80090000u);
AT(0x8002b4e4u);W(2,R(2)+0x00006c3cu);
AT(0x8002b4e8u);W(9,R(22)<<2);
AT(0x8002b4ecu);W(2,R(9)+R(2));
AT(0x8002b4f0u);W(24,R(2)+R(0));
AT(0x8002b4f4u);W(2,0x80090000u);
AT(0x8002b4f8u);W(2,R(2)+0x00006c64u);
AT(0x8002b4fcu);W(20,R(9)+R(2));
AT(0x8002b500u);W(10,0xff000000u);
AT(0x8002b504u);L(3,readmem(h,(R(16)+0x00000000u),4));
AT(0x8002b508u);W(5,0x800a0000u);
AT(0x8002b50cu);L(5,readmem(h,(R(5)+0xffffe78cu),4));
AT(0x8002b510u);W(4,0x800a0000u);
AT(0x8002b514u);L(4,readmem(h,(R(4)+0xffffe888u),4));
AT(0x8002b518u);L(2,readmem(h,(R(5)+0x0000007cu),4));
AT(0x8002b51cu);W(3,R(3)&R(10));
AT(0x8002b520u);W(2,R(2)&R(8));
AT(0x8002b524u);W(3,R(3)|R(2));
AT(0x8002b528u);writemem(h,(R(16)+0x00000000u),R(3),4);T();
AT(0x8002b52cu);L(2,readmem(h,(R(5)+0x0000007cu),4));
AT(0x8002b530u);W(3,R(4)+0x00000028u);
AT(0x8002b534u);W(1,0x800a0000u);
AT(0x8002b538u);writemem(h,(R(1)+0xffffe888u),R(3),4);T();
AT(0x8002b53cu);W(3,R(16)&R(8));
AT(0x8002b540u);W(2,R(2)&R(10));
AT(0x8002b544u);W(2,R(2)|R(3));
AT(0x8002b548u);writemem(h,(R(5)+0x0000007cu),R(2),4);T();
AT(0x8002b54cu);W(2,R(0)+0x00000009u);
AT(0x8002b550u);W(3,(int32_t)(R(19))>>1);
AT(0x8002b554u);W(6,R(18)-R(3));
AT(0x8002b558u);writemem(h,(R(4)+0x00000003u),R(2),1);T();
AT(0x8002b55cu);W(2,R(19)<<8);
AT(0x8002b560u);W(2,(int32_t)(R(2))>>9);
AT(0x8002b564u);W(5,R(17)-R(2));
AT(0x8002b568u);W(3,R(18)+R(3));
AT(0x8002b56cu);L(7,readmem(h,(R(24)+0x00000000u),4));
AT(0x8002b570u);W(2,R(17)+R(2));
AT(0x8002b574u);writemem(h,(R(4)+0x00000008u),R(6),2);T();
AT(0x8002b578u);writemem(h,(R(4)+0x00000018u),R(6),2);T();
AT(0x8002b57cu);W(6,0x80100000u);
AT(0x8002b580u);W(6,R(6)+0x000031aeu);
AT(0x8002b584u);writemem(h,(R(4)+0x0000000au),R(5),2);T();
AT(0x8002b588u);writemem(h,(R(4)+0x00000010u),R(3),2);T();
AT(0x8002b58cu);writemem(h,(R(4)+0x00000012u),R(5),2);T();
AT(0x8002b590u);writemem(h,(R(4)+0x0000001au),R(2),2);T();
AT(0x8002b594u);writemem(h,(R(4)+0x00000020u),R(3),2);T();
AT(0x8002b598u);writemem(h,(R(4)+0x00000022u),R(2),2);T();
AT(0x8002b59cu);writemem(h,(R(4)+0x00000004u),R(7),4);T();
AT(0x8002b5a0u);L(2,readmem(h,(R(6)+0x00000000u),2));
AT(0x8002b5a4u);W(21,R(0)+R(0));
AT(0x8002b5a8u);writemem(h,(R(29)+0x00000040u),R(17),2);T();
AT(0x8002b5acu);writemem(h,(R(4)+0x0000000cu),R(2),1);T();
AT(0x8002b5b0u);W(2,0x80100000u);
AT(0x8002b5b4u);L(2,readmem(h,(R(2)+0x000031b0u),2));
AT(0x8002b5b8u);W(25,0x80090000u);
AT(0x8002b5bcu);W(25,R(25)+0xfffff91cu);
AT(0x8002b5c0u);writemem(h,(R(4)+0x0000000du),R(2),1);T();
AT(0x8002b5c4u);L(2,readmem(h,(R(6)+0x00000000u),1));
AT(0x8002b5c8u);W(3,0x80100000u);
AT(0x8002b5ccu);L(3,readmem(h,(R(3)+0x000031b2u),1));
AT(0x8002b5d0u);W(30,R(18)+R(0));
AT(0x8002b5d4u);W(2,R(2)+R(3));
AT(0x8002b5d8u);W(2,R(2)+0xffffffffu);
AT(0x8002b5dcu);writemem(h,(R(4)+0x00000014u),R(2),1);T();
AT(0x8002b5e0u);W(2,0x80100000u);
AT(0x8002b5e4u);L(2,readmem(h,(R(2)+0x000031b0u),2));
AT(0x8002b5e8u);W(12,0x00ff0000u);
AT(0x8002b5ecu);writemem(h,(R(4)+0x00000015u),R(2),1);T();
AT(0x8002b5f0u);L(2,readmem(h,(R(6)+0x00000000u),2));
AT(0x8002b5f4u);W(12,R(12)|0x0000ffffu);
AT(0x8002b5f8u);writemem(h,(R(4)+0x0000001cu),R(2),1);T();
AT(0x8002b5fcu);W(2,0x80100000u);
AT(0x8002b600u);L(2,readmem(h,(R(2)+0x000031b0u),1));
AT(0x8002b604u);W(3,0x80100000u);
AT(0x8002b608u);L(3,readmem(h,(R(3)+0x000031b4u),1));
AT(0x8002b60cu);W(5,0x80090000u);
AT(0x8002b610u);W(5,R(5)+0x00006c50u);
AT(0x8002b614u);W(2,R(2)+R(3));
AT(0x8002b618u);W(2,R(2)+0xffffffffu);
AT(0x8002b61cu);writemem(h,(R(4)+0x0000001du),R(2),1);T();
AT(0x8002b620u);L(2,readmem(h,(R(6)+0x00000000u),1));
AT(0x8002b624u);W(3,0x80100000u);
AT(0x8002b628u);L(3,readmem(h,(R(3)+0x000031b2u),1));
AT(0x8002b62cu);W(22,R(9)+R(5));
AT(0x8002b630u);W(2,R(2)+R(3));
AT(0x8002b634u);W(2,R(2)+0xffffffffu);
AT(0x8002b638u);writemem(h,(R(4)+0x00000024u),R(2),1);T();
AT(0x8002b63cu);W(3,0x80100000u);
AT(0x8002b640u);L(3,readmem(h,(R(3)+0x000031b0u),1));
AT(0x8002b644u);W(5,0x80100000u);
AT(0x8002b648u);L(5,readmem(h,(R(5)+0x000031b4u),1));
AT(0x8002b64cu);W(2,R(0)+0x0000002eu);
AT(0x8002b650u);writemem(h,(R(4)+0x00000007u),R(2),1);T();
AT(0x8002b654u);L(23,readmem(h,(R(29)+0x00000030u),4));
AT(0x8002b658u);W(15,0xff000000u);
AT(0x8002b65cu);md(h,R(23),R(19),1,0);
AT(0x8002b660u);W(3,R(3)+R(5));
AT(0x8002b664u);W(3,R(3)+0xffffffffu);
AT(0x8002b668u);writemem(h,(R(4)+0x00000025u),R(3),1);T();
AT(0x8002b66cu);W(2,0x80100000u);
AT(0x8002b670u);L(2,readmem(h,(R(2)+0x000031acu),2));
AT(0x8002b674u);L(3,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002b678u);W(6,0x800a0000u);
AT(0x8002b67cu);L(6,readmem(h,(R(6)+0xffffe78cu),4));
AT(0x8002b680u);W(2,R(2)&0x0000ff9fu);
AT(0x8002b684u);W(2,R(2)|0x00000020u);
AT(0x8002b688u);writemem(h,(R(4)+0x00000016u),R(2),2);T();
AT(0x8002b68cu);W(2,R(0)+0x00001000u);
AT(0x8002b690u);W(3,R(3)&R(10));
AT(0x8002b694u);W(7,h->lo);
AT(0x8002b698u);L(23,readmem(h,(R(29)+0x00000028u),4));
AT(0x8002b69cu);W(5,0x80100000u);
AT(0x8002b6a0u);L(5,readmem(h,(R(5)+0x000031aau),2));
AT(0x8002b6a4u);md(h,R(2),R(23),1,1);
AT(0x8002b6a8u);{uint32_t dest=(R(23)!=R(0))?0x8002b6b4u:0x8002b6b0u;W(0,0x8002b6b0u);
AT(0x8002b6acu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002b6c8u:{
AT(0x8002b6c8u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x8002b6ccu;return 1;
}
case 0x8002b9b4u:{
AT(0x8002b9b4u);W(4,0x00ff0000u);
AT(0x8002b9b8u);W(4,R(4)|0x0000ffffu);
AT(0x8002b9bcu);W(6,0xff000000u);
AT(0x8002b9c0u);W(5,0x800a0000u);
AT(0x8002b9c4u);L(5,readmem(h,(R(5)+0xffffe78cu),4));
AT(0x8002b9c8u);L(3,readmem(h,(R(16)+0x00000000u),4));
AT(0x8002b9ccu);L(2,readmem(h,(R(5)+0x0000007cu),4));
AT(0x8002b9d0u);W(3,R(3)&R(6));
AT(0x8002b9d4u);W(2,R(2)&R(4));
AT(0x8002b9d8u);W(3,R(3)|R(2));
AT(0x8002b9dcu);writemem(h,(R(16)+0x00000000u),R(3),4);T();
AT(0x8002b9e0u);L(2,readmem(h,(R(5)+0x0000007cu),4));
AT(0x8002b9e4u);W(4,R(16)&R(4));
AT(0x8002b9e8u);W(2,R(2)&R(6));
AT(0x8002b9ecu);W(2,R(2)|R(4));
AT(0x8002b9f0u);writemem(h,(R(5)+0x0000007cu),R(2),4);T();
h->pc=0x8002b9f4u;return 1;
}
case 0x8002baa0u:{
AT(0x8002baa0u);W(2,R(2)+R(4));
AT(0x8002baa4u);W(2,R(2)<<6);
AT(0x8002baa8u);W(4,(int32_t)(R(2))>>10);
AT(0x8002baacu);W(2,R(7)<<16);
AT(0x8002bab0u);W(2,(int32_t)(R(2))>>16);
AT(0x8002bab4u);W(3,R(4)+R(2));
AT(0x8002bab8u);W(2,R(4)<0x00000140u);
AT(0x8002babcu);{uint32_t dest=(R(2)!=R(0))?0x8002baccu:0x8002bac4u;W(0,0x8002bac4u);
AT(0x8002bac0u);W(2,R(3)<0x00000140u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bae4u:{
AT(0x8002bae4u);W(29,R(29)+0xffffffc8u);
AT(0x8002bae8u);W(8,R(5)+R(0));
AT(0x8002baecu);W(10,R(4)+R(0));
AT(0x8002baf0u);W(2,0x800a0000u);
AT(0x8002baf4u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002baf8u);W(3,0x800a0000u);
AT(0x8002bafcu);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002bb00u);W(0,R(0)<<0);
AT(0x8002bb04u);W(2,R(2)<R(3));
AT(0x8002bb08u);{uint32_t dest=(R(2)==R(0))?0x8002bfb4u:0x8002bb10u;W(0,0x8002bb10u);
AT(0x8002bb0cu);W(11,R(7)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bc6cu:{
AT(0x8002bc6cu);W(1,R(0)+0xffffffffu);
AT(0x8002bc70u);{uint32_t dest=(R(4)!=R(1))?0x8002bc84u:0x8002bc78u;W(0,0x8002bc78u);
AT(0x8002bc74u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bc94u:{
AT(0x8002bc94u);W(2,0x80100000u);
AT(0x8002bc98u);L(2,readmem(h,(R(2)+0x00001005u),1));
AT(0x8002bc9cu);{uint32_t dest=0x8002bcd0u;W(0,0x8002bca4u);
AT(0x8002bca0u);W(2,R(2)+0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bcd0u:{
AT(0x8002bcd0u);writemem(h,(R(8)+0x00000004u),R(2),1);T();
AT(0x8002bcd4u);writemem(h,(R(8)+0x00000005u),R(2),1);T();
AT(0x8002bcd8u);{uint32_t dest=0x8002bd1cu;W(0,0x8002bce0u);
AT(0x8002bcdcu);writemem(h,(R(8)+0x00000006u),R(2),1);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bd38u:{
AT(0x8002bd38u);W(2,(int32_t)(R(2))>>16);
AT(0x8002bd3cu);W(3,R(2)<<2);
AT(0x8002bd40u);W(3,R(3)+R(2));
AT(0x8002bd44u);W(3,R(3)<<2);
AT(0x8002bd48u);W(1,0x80100000u);
AT(0x8002bd4cu);W(1,R(1)+R(3));
AT(0x8002bd50u);L(2,readmem(h,(R(1)+0x00001d98u),2));
AT(0x8002bd54u);W(0,R(0)<<0);
AT(0x8002bd58u);W(2,R(2)&0x0000ff9fu);
AT(0x8002bd5cu);{uint32_t dest=0x8002bdf0u;W(0,0x8002bd64u);
AT(0x8002bd60u);W(2,R(2)|0x00000020u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002bdc8u:{
AT(0x8002bdc8u);W(2,R(0)+0x0000002cu);
AT(0x8002bdccu);W(3,R(10)<<16);
AT(0x8002bdd0u);W(3,(int32_t)(R(3))>>16);
AT(0x8002bdd4u);writemem(h,(R(8)+0x00000007u),R(2),1);T();
AT(0x8002bdd8u);W(2,R(3)<<2);
AT(0x8002bddcu);W(2,R(2)+R(3));
AT(0x8002bde0u);W(2,R(2)<<2);
AT(0x8002bde4u);W(1,0x80100000u);
AT(0x8002bde8u);W(1,R(1)+R(2));
AT(0x8002bdecu);L(2,readmem(h,(R(1)+0x00001d98u),2));
h->pc=0x8002bdf0u;return 1;
}
case 0x8002bec4u:{
AT(0x8002bec4u);writemem(h,(R(8)+0x00000020u),R(2),2);T();
AT(0x8002bec8u);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002beccu);W(0,R(0)<<0);
AT(0x8002bed0u);writemem(h,(R(8)+0x00000022u),R(2),2);T();
AT(0x8002bed4u);W(2,R(10)<<16);
AT(0x8002bed8u);W(2,(int32_t)(R(2))>>16);
AT(0x8002bedcu);W(3,R(2)<<2);
AT(0x8002bee0u);W(3,R(3)+R(2));
AT(0x8002bee4u);W(3,R(3)<<2);
AT(0x8002bee8u);W(2,0x80100000u);
AT(0x8002beecu);W(2,R(2)+0x00001d90u);
AT(0x8002bef0u);W(3,R(3)+R(2));
AT(0x8002bef4u);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x8002bef8u);W(0,R(0)<<0);
AT(0x8002befcu);writemem(h,(R(8)+0x0000000eu),R(2),2);T();
AT(0x8002bf00u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x8002bf04u);W(0,R(0)<<0);
AT(0x8002bf08u);writemem(h,(R(8)+0x0000000cu),R(2),1);T();
AT(0x8002bf0cu);L(2,readmem(h,(R(3)+0x0000000cu),2));
AT(0x8002bf10u);W(0,R(0)<<0);
AT(0x8002bf14u);writemem(h,(R(8)+0x0000000du),R(2),1);T();
AT(0x8002bf18u);L(2,readmem(h,(R(3)+0x0000000au),1));
AT(0x8002bf1cu);W(0,R(0)<<0);
AT(0x8002bf20u);W(2,R(2)+R(14));
AT(0x8002bf24u);W(2,R(2)+0xffffffffu);
AT(0x8002bf28u);writemem(h,(R(8)+0x00000014u),R(2),1);T();
AT(0x8002bf2cu);L(2,readmem(h,(R(3)+0x0000000cu),2));
AT(0x8002bf30u);W(0,R(0)<<0);
AT(0x8002bf34u);writemem(h,(R(8)+0x00000015u),R(2),1);T();
AT(0x8002bf38u);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x8002bf3cu);W(0,R(0)<<0);
AT(0x8002bf40u);writemem(h,(R(8)+0x0000001cu),R(2),1);T();
AT(0x8002bf44u);L(2,readmem(h,(R(3)+0x0000000cu),1));
AT(0x8002bf48u);W(5,0x00ff0000u);
AT(0x8002bf4cu);W(2,R(2)+R(13));
AT(0x8002bf50u);W(2,R(2)+0xffffffffu);
AT(0x8002bf54u);writemem(h,(R(8)+0x0000001du),R(2),1);T();
AT(0x8002bf58u);L(2,readmem(h,(R(3)+0x0000000au),1));
AT(0x8002bf5cu);W(5,R(5)|0x0000ffffu);
AT(0x8002bf60u);W(2,R(2)+R(14));
AT(0x8002bf64u);W(2,R(2)+0xffffffffu);
AT(0x8002bf68u);writemem(h,(R(8)+0x00000024u),R(2),1);T();
AT(0x8002bf6cu);L(2,readmem(h,(R(3)+0x0000000cu),1));
AT(0x8002bf70u);W(6,0xff000000u);
AT(0x8002bf74u);W(2,R(2)+R(13));
AT(0x8002bf78u);W(2,R(2)+0xffffffffu);
AT(0x8002bf7cu);writemem(h,(R(8)+0x00000025u),R(2),1);T();
AT(0x8002bf80u);W(4,0x800a0000u);
AT(0x8002bf84u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002bf88u);L(3,readmem(h,(R(8)+0x00000000u),4));
AT(0x8002bf8cu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002bf90u);W(3,R(3)&R(6));
AT(0x8002bf94u);W(2,R(2)&R(5));
AT(0x8002bf98u);W(3,R(3)|R(2));
AT(0x8002bf9cu);writemem(h,(R(8)+0x00000000u),R(3),4);T();
AT(0x8002bfa0u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002bfa4u);W(5,R(8)&R(5));
AT(0x8002bfa8u);W(2,R(2)&R(6));
AT(0x8002bfacu);W(2,R(2)|R(5));
AT(0x8002bfb0u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
h->pc=0x8002bfb4u;return 1;
}
case 0x8002c004u:{
AT(0x8002c004u);L(18,readmem(h,(R(17)+0x00000008u),4));
AT(0x8002c008u);L(19,(int16_t)readmem(h,(R(20)+0x00000008u),2));
AT(0x8002c00cu);W(0,R(0)<<0);
AT(0x8002c010u);md(h,R(19),R(18),1,0);
AT(0x8002c014u);L(2,readmem(h,(R(17)+0x00000014u),2));
AT(0x8002c018u);W(3,0x800a0000u);
AT(0x8002c01cu);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002c020u);L(4,(int16_t)readmem(h,(R(20)+0x00000004u),2));
AT(0x8002c024u);W(2,R(2)-R(3));
AT(0x8002c028u);writemem(h,(R(29)+0x00000010u),R(2),2);T();
AT(0x8002c02cu);writemem(h,(R(29)+0x00000018u),R(2),2);T();
AT(0x8002c030u);L(2,readmem(h,(R(17)+0x00000016u),2));
AT(0x8002c034u);W(3,0x800a0000u);
AT(0x8002c038u);L(3,readmem(h,(R(3)+0xffffe8cau),2));
AT(0x8002c03cu);W(0,R(0)<<0);
AT(0x8002c040u);W(2,R(2)-R(3));
AT(0x8002c044u);W(5,h->lo);
AT(0x8002c048u);writemem(h,(R(29)+0x00000014u),R(2),2);T();
AT(0x8002c04cu);writemem(h,(R(29)+0x0000001cu),R(2),2);T();
AT(0x8002c050u);md(h,R(18),R(4),1,0);
AT(0x8002c054u);L(2,readmem(h,(R(17)+0x00000018u),2));
AT(0x8002c058u);W(3,0x800a0000u);
AT(0x8002c05cu);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002c060u);W(0,R(0)<<0);
AT(0x8002c064u);W(2,R(2)-R(3));
AT(0x8002c068u);W(19,(int32_t)(R(5))>>16);
AT(0x8002c06cu);W(2,R(2)-R(19));
AT(0x8002c070u);writemem(h,(R(29)+0x00000012u),R(2),2);T();
AT(0x8002c074u);L(2,readmem(h,(R(17)+0x00000018u),2));
AT(0x8002c078u);W(4,R(29)+0x00000010u);
AT(0x8002c07cu);W(2,R(2)-R(3));
AT(0x8002c080u);writemem(h,(R(29)+0x0000001au),R(2),2);T();
AT(0x8002c084u);W(6,h->lo);
AT(0x8002c088u);W(18,(int32_t)(R(6))>>8);
AT(0x8002c08cu);gte_write(h,0,0,readmem(h,(R(4)+0x00000000u),4));T();
AT(0x8002c090u);gte_write(h,1,0,readmem(h,(R(4)+0x00000004u),4));T();
AT(0x8002c094u);W(0,R(0)<<0);
AT(0x8002c098u);W(0,R(0)<<0);
AT(0x8002c09cu);gte_cmd(h,0x00180001u);T();
AT(0x8002c0a0u);W(2,R(29)+0x00000048u);
AT(0x8002c0a4u);L(12,gte_read(h,31,1));
AT(0x8002c0a8u);W(0,R(0)<<0);
AT(0x8002c0acu);writemem(h,(R(2)+0x00000000u),R(12),4);T();
AT(0x8002c0b0u);L(2,readmem(h,(R(29)+0x00000048u),4));
AT(0x8002c0b4u);W(3,0x00040000u);
AT(0x8002c0b8u);W(2,R(2)&R(3));
AT(0x8002c0bcu);{uint32_t dest=(R(2)!=R(0))?0x8002c620u:0x8002c0c4u;W(0,0x8002c0c4u);
AT(0x8002c0c0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c128u:{
AT(0x8002c128u);W(2,0x800a0000u);
AT(0x8002c12cu);L(2,(int16_t)readmem(h,(R(2)+0xffffe748u),2));
AT(0x8002c130u);W(0,R(0)<<0);
AT(0x8002c134u);W(3,R(2)+R(0));
AT(0x8002c138u);W(2,(int32_t)(R(2))<113);
AT(0x8002c13cu);{uint32_t dest=(R(2)!=R(0))?0x8002c148u:0x8002c144u;W(0,0x8002c144u);
AT(0x8002c140u);W(2,R(0)+0x00000080u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c174u:{
AT(0x8002c174u);W(2,R(3)+0x00000010u);
h->pc=0x8002c178u;return 1;
}
case 0x8002c1d8u:{
AT(0x8002c1d8u);W(3,0x800a0000u);
AT(0x8002c1dcu);L(3,readmem(h,(R(3)+0xffffd308u),4));
AT(0x8002c1e0u);W(0,R(0)<<0);
AT(0x8002c1e4u);md(h,R(16),R(3),1,0);
AT(0x8002c1e8u);L(2,readmem(h,(R(29)+0x0000004cu),4));
AT(0x8002c1ecu);W(5,h->lo);
AT(0x8002c1f0u);W(2,R(2)+R(3));
AT(0x8002c1f4u);W(0,R(0)<<0);
AT(0x8002c1f8u);md(h,R(5),R(2),1,1);
AT(0x8002c1fcu);{uint32_t dest=(R(2)!=R(0))?0x8002c208u:0x8002c204u;W(0,0x8002c204u);
AT(0x8002c200u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c21cu:{
AT(0x8002c21cu);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x8002c220u;return 1;
}
case 0x8002c280u:{
AT(0x8002c280u);W(4,0x800a0000u);
AT(0x8002c284u);L(4,readmem(h,(R(4)+0xffffe888u),4));
AT(0x8002c288u);W(0,R(0)<<0);
AT(0x8002c28cu);W(2,R(4)+0x00000014u);
AT(0x8002c290u);W(1,0x800a0000u);
AT(0x8002c294u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002c298u);writemem(h,(R(4)+0x00000003u),R(12),1);T();
AT(0x8002c29cu);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002c2a0u);W(0,R(0)<<0);
AT(0x8002c2a4u);writemem(h,(R(4)+0x00000008u),R(2),2);T();
AT(0x8002c2a8u);L(2,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002c2acu);W(0,R(0)<<0);
AT(0x8002c2b0u);writemem(h,(R(4)+0x0000000au),R(2),2);T();
AT(0x8002c2b4u);W(2,R(7)<<2);
AT(0x8002c2b8u);W(2,R(2)+R(11));
AT(0x8002c2bcu);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x8002c2c0u);W(0,R(0)<<0);
AT(0x8002c2c4u);md(h,R(2),R(16),1,0);
AT(0x8002c2c8u);W(9,R(9)+0xffffffffu);
AT(0x8002c2ccu);L(2,readmem(h,(R(29)+0x00000010u),2));
AT(0x8002c2d0u);W(13,h->lo);
AT(0x8002c2d4u);W(3,(int32_t)(R(13))>>16);
AT(0x8002c2d8u);W(2,R(2)+R(3));
AT(0x8002c2dcu);writemem(h,(R(4)+0x00000010u),R(2),2);T();
AT(0x8002c2e0u);W(2,R(0)+0x00000400u);
AT(0x8002c2e4u);W(2,R(2)-R(7));
AT(0x8002c2e8u);W(2,R(2)&0x00000fffu);
AT(0x8002c2ecu);W(2,R(2)<<2);
AT(0x8002c2f0u);W(2,R(2)+R(11));
AT(0x8002c2f4u);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x8002c2f8u);L(6,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002c2fcu);md(h,R(2),R(16),1,0);
AT(0x8002c300u);W(3,R(7)+0x00000400u);
AT(0x8002c304u);L(5,readmem(h,(R(29)+0x00000012u),2));
AT(0x8002c308u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002c30cu);W(7,R(3)&0x00000fffu);
AT(0x8002c310u);writemem(h,(R(4)+0x0000000cu),R(0),1);T();
AT(0x8002c314u);writemem(h,(R(4)+0x0000000du),R(0),1);T();
AT(0x8002c318u);writemem(h,(R(4)+0x0000000eu),R(0),1);T();
AT(0x8002c31cu);writemem(h,(R(4)+0x00000004u),R(2),4);T();
AT(0x8002c320u);W(2,R(0)+0x00000052u);
AT(0x8002c324u);writemem(h,(R(4)+0x00000007u),R(2),1);T();
AT(0x8002c328u);W(3,0x800a0000u);
AT(0x8002c32cu);L(3,readmem(h,(R(3)+0xffffe78cu),4));
AT(0x8002c330u);W(13,h->lo);
AT(0x8002c334u);W(2,(int32_t)(R(13))>>16);
AT(0x8002c338u);W(5,R(5)+R(2));
AT(0x8002c33cu);writemem(h,(R(4)+0x00000012u),R(5),2);T();
AT(0x8002c340u);L(2,readmem(h,(R(3)+0x00000080u),4));
AT(0x8002c344u);W(6,R(6)&R(10));
AT(0x8002c348u);W(2,R(2)&R(8));
AT(0x8002c34cu);W(6,R(6)|R(2));
AT(0x8002c350u);writemem(h,(R(4)+0x00000000u),R(6),4);T();
AT(0x8002c354u);L(2,readmem(h,(R(3)+0x00000080u),4));
AT(0x8002c358u);W(4,R(4)&R(8));
AT(0x8002c35cu);W(2,R(2)&R(10));
AT(0x8002c360u);W(2,R(2)|R(4));
AT(0x8002c364u);{uint32_t dest=(R(9)!=R(0))?0x8002c280u:0x8002c36cu;W(0,0x8002c36cu);
AT(0x8002c368u);writemem(h,(R(3)+0x00000080u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c490u:{
AT(0x8002c490u);W(1,R(0)+0xffffffffu);
AT(0x8002c494u);{uint32_t dest=(R(6)!=R(1))?0x8002c4a8u:0x8002c49cu;W(0,0x8002c49cu);
AT(0x8002c498u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c620u:{
AT(0x8002c620u);L(31,readmem(h,(R(29)+0x00000074u),4));
AT(0x8002c624u);L(20,readmem(h,(R(29)+0x00000070u),4));
AT(0x8002c628u);L(19,readmem(h,(R(29)+0x0000006cu),4));
AT(0x8002c62cu);L(18,readmem(h,(R(29)+0x00000068u),4));
AT(0x8002c630u);L(17,readmem(h,(R(29)+0x00000064u),4));
AT(0x8002c634u);L(16,readmem(h,(R(29)+0x00000060u),4));
AT(0x8002c638u);W(29,R(29)+0x00000078u);
AT(0x8002c63cu);{uint32_t dest=R(31);W(0,0x8002c644u);
AT(0x8002c640u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c698u:{
AT(0x8002c698u);L(31,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002c69cu);W(29,R(29)+0x00000018u);
AT(0x8002c6a0u);{uint32_t dest=R(31);W(0,0x8002c6a8u);
AT(0x8002c6a4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c738u:{
AT(0x8002c738u);W(4,R(4)<<16);
AT(0x8002c73cu);W(4,(int32_t)(R(4))>>16);
AT(0x8002c740u);L(7,(int16_t)readmem(h,(R(17)+0x00000000u),2));
AT(0x8002c744u);W(6,R(16)+R(0));
h->pc=0x8002c748u;return 1;
}
case 0x8002c7b4u:{
AT(0x8002c7b4u);L(19,(int16_t)readmem(h,(R(30)+0x00000002u),2));
AT(0x8002c7b8u);W(3,0x80100000u);
AT(0x8002c7bcu);W(3,R(3)+0x00001d90u);
AT(0x8002c7c0u);W(2,R(19)<<2);
AT(0x8002c7c4u);W(2,R(2)+R(19));
AT(0x8002c7c8u);W(2,R(2)<<2);
AT(0x8002c7ccu);W(3,R(2)+R(3));
AT(0x8002c7d0u);L(2,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002c7d4u);W(0,R(0)<<0);
AT(0x8002c7d8u);{uint32_t dest=(R(2)==R(0))?0x8002cd34u:0x8002c7e0u;W(0,0x8002c7e0u);
AT(0x8002c7dcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002c89cu:{
AT(0x8002c89cu);{uint32_t dest=0x8006e6ccu;W(31,0x8002c8a4u);
AT(0x8002c8a0u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ca3cu:{
AT(0x8002ca3cu);pc_store_sxy(h,(R(20)+0x00000000u),12);T();
AT(0x8002ca40u);pc_store_sxy(h,(R(18)+0x00000000u),13);T();
AT(0x8002ca44u);pc_store_sxy(h,(R(16)+0x00000000u),14);T();
AT(0x8002ca48u);W(2,R(29)+0x00000074u);
AT(0x8002ca4cu);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002ca50u);gte_write(h,0,0,readmem(h,(R(17)+0x00000000u),4));T();
AT(0x8002ca54u);gte_write(h,1,0,readmem(h,(R(17)+0x00000004u),4));T();
AT(0x8002ca58u);W(0,R(0)<<0);
AT(0x8002ca5cu);W(0,R(0)<<0);
AT(0x8002ca60u);gte_cmd(h,0x00180001u);T();
AT(0x8002ca64u);pc_store_sxy(h,(R(17)+0x00000000u),14);T();
AT(0x8002ca68u);L(12,gte_read(h,31,1));
AT(0x8002ca6cu);W(0,R(0)<<0);
AT(0x8002ca70u);writemem(h,(R(3)+0x00000000u),R(12),4);T();
AT(0x8002ca74u);L(2,readmem(h,(R(29)+0x00000070u),4));
AT(0x8002ca78u);W(0,R(0)<<0);
AT(0x8002ca7cu);W(2,R(2)&R(4));
AT(0x8002ca80u);{uint32_t dest=(R(2)!=R(0))?0x8002cd34u:0x8002ca88u;W(0,0x8002ca88u);
AT(0x8002ca84u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cae0u:{
AT(0x8002cae0u);W(2,0x800a0000u);
AT(0x8002cae4u);L(2,(int16_t)readmem(h,(R(2)+0xffffe748u),2));
AT(0x8002cae8u);W(0,R(0)<<0);
AT(0x8002caecu);W(3,R(2)+R(0));
AT(0x8002caf0u);W(2,(int32_t)(R(2))<113);
AT(0x8002caf4u);{uint32_t dest=(R(2)!=R(0))?0x8002cb00u:0x8002cafcu;W(0,0x8002cafcu);
AT(0x8002caf8u);W(2,R(0)+0x00000080u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cb4cu:{
AT(0x8002cb4cu);W(3,R(5)&0x00001800u);
AT(0x8002cb50u);{uint32_t dest=(R(3)==R(0))?0x8002cbe0u:0x8002cb58u;W(0,0x8002cb58u);
AT(0x8002cb54u);W(2,R(0)+0x0000002eu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cb98u:{
AT(0x8002cb98u);W(2,R(19)<<2);
AT(0x8002cb9cu);W(2,R(2)+R(19));
AT(0x8002cba0u);W(2,R(2)<<2);
AT(0x8002cba4u);W(1,0x80100000u);
AT(0x8002cba8u);W(1,R(1)+R(2));
AT(0x8002cbacu);L(2,readmem(h,(R(1)+0x00001d98u),2));
AT(0x8002cbb0u);{uint32_t dest=0x8002cc00u;W(0,0x8002cbb8u);
AT(0x8002cbb4u);W(2,R(2)&0x0000ff9fu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cd34u:{
AT(0x8002cd34u);L(31,readmem(h,(R(29)+0x000000a4u),4));
AT(0x8002cd38u);L(30,readmem(h,(R(29)+0x000000a0u),4));
AT(0x8002cd3cu);L(23,readmem(h,(R(29)+0x0000009cu),4));
AT(0x8002cd40u);L(22,readmem(h,(R(29)+0x00000098u),4));
AT(0x8002cd44u);L(21,readmem(h,(R(29)+0x00000094u),4));
AT(0x8002cd48u);L(20,readmem(h,(R(29)+0x00000090u),4));
AT(0x8002cd4cu);L(19,readmem(h,(R(29)+0x0000008cu),4));
AT(0x8002cd50u);L(18,readmem(h,(R(29)+0x00000088u),4));
AT(0x8002cd54u);L(17,readmem(h,(R(29)+0x00000084u),4));
AT(0x8002cd58u);L(16,readmem(h,(R(29)+0x00000080u),4));
AT(0x8002cd5cu);W(29,R(29)+0x000000a8u);
AT(0x8002cd60u);{uint32_t dest=R(31);W(0,0x8002cd68u);
AT(0x8002cd64u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cde8u:{
AT(0x8002cde8u);{uint32_t dest=(R(2)==R(0))?0x8002ce20u:0x8002cdf0u;W(0,0x8002cdf0u);
AT(0x8002cdecu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ceb0u:{
AT(0x8002ceb0u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002ceb4u);W(5,0x800a0000u);
AT(0x8002ceb8u);W(5,R(5)+0xffffe84cu);
AT(0x8002cebcu);L(2,merge_load(h,(R(5)+0x00000003u),R(2),2,1));
AT(0x8002cec0u);L(2,merge_load(h,(R(5)+0x00000000u),R(2),2,0));
AT(0x8002cec4u);W(0,R(0)<<0);
AT(0x8002cec8u);merge_store(h,(R(29)+0x0000001bu),R(2),1);T();
AT(0x8002ceccu);merge_store(h,(R(29)+0x00000018u),R(2),0);T();
AT(0x8002ced0u);W(2,R(6)&0x00000200u);
AT(0x8002ced4u);{uint32_t dest=(R(2)==R(0))?0x8002ceecu:0x8002cedcu;W(0,0x8002cedcu);
AT(0x8002ced8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cf14u:{
AT(0x8002cf14u);W(2,R(3)+0x00000010u);
h->pc=0x8002cf18u;return 1;
}
case 0x8002cfc0u:{
AT(0x8002cfc0u);W(2,R(0)+0x00000800u);
AT(0x8002cfc4u);{uint32_t dest=(R(4)!=R(2))?0x8002cfd4u:0x8002cfccu;W(0,0x8002cfccu);
AT(0x8002cfc8u);W(2,R(3)&0x0000ff9fu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002cfe8u:{
AT(0x8002cfe8u);W(2,R(3)&0x0000ff9fu);
h->pc=0x8002cfecu;return 1;
}
case 0x8002d120u:{
AT(0x8002d120u);W(4,R(29)+0x00000020u);
AT(0x8002d124u);W(16,R(29)+0x00000038u);
AT(0x8002d128u);writemem(h,(R(29)+0x00000020u),R(0),2);T();
AT(0x8002d12cu);L(2,readmem(h,(R(18)+0x0000001eu),2));
AT(0x8002d130u);W(5,R(16)+R(0));
AT(0x8002d134u);writemem(h,(R(29)+0x00000024u),R(0),2);T();
AT(0x8002d138u);{uint32_t dest=0x8006e8acu;W(31,0x8002d140u);
AT(0x8002d13cu);writemem(h,(R(29)+0x00000022u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d168u:{
AT(0x8002d168u);W(3,0x800a0000u);
AT(0x8002d16cu);W(3,R(3)+0x00000448u);
AT(0x8002d170u);gte_write(h,0,0,readmem(h,(R(3)+0x00000000u),4));T();
AT(0x8002d174u);gte_write(h,1,0,readmem(h,(R(3)+0x00000004u),4));T();
AT(0x8002d178u);W(0,R(0)<<0);
AT(0x8002d17cu);W(0,R(0)<<0);
AT(0x8002d180u);gte_cmd(h,0x00486012u);T();
AT(0x8002d184u);L(12,gte_read(h,9,0));
AT(0x8002d188u);L(13,gte_read(h,10,0));
AT(0x8002d18cu);L(14,gte_read(h,11,0));
AT(0x8002d190u);writemem(h,(R(3)+0x00000000u),R(12),2);T();
AT(0x8002d194u);writemem(h,(R(3)+0x00000002u),R(13),2);T();
AT(0x8002d198u);writemem(h,(R(3)+0x00000004u),R(14),2);T();
AT(0x8002d19cu);W(3,R(3)+0x00000008u);
AT(0x8002d1a0u);W(7,R(0)+0x00000001u);
h->pc=0x8002d1a4u;return 1;
}
case 0x8002d250u:{
AT(0x8002d250u);L(2,readmem(h,(R(6)+0x00000000u),2));
AT(0x8002d254u);L(3,readmem(h,(R(6)+0x00000004u),2));
AT(0x8002d258u);W(2,R(2)+R(5));
AT(0x8002d25cu);W(3,R(3)+R(4));
AT(0x8002d260u);writemem(h,(R(6)+0x00000000u),R(2),2);T();
AT(0x8002d264u);writemem(h,(R(6)+0x00000004u),R(3),2);T();
AT(0x8002d268u);gte_write(h,0,0,readmem(h,(R(6)+0x00000000u),4));T();
AT(0x8002d26cu);gte_write(h,1,0,readmem(h,(R(6)+0x00000004u),4));T();
AT(0x8002d270u);W(0,R(0)<<0);
AT(0x8002d274u);W(0,R(0)<<0);
AT(0x8002d278u);gte_cmd(h,0x00180001u);T();
AT(0x8002d27cu);pc_store_sxy(h,(R(6)+0x00000000u),14);T();
AT(0x8002d280u);L(12,gte_read(h,31,1));
AT(0x8002d284u);W(0,R(0)<<0);
AT(0x8002d288u);writemem(h,(R(8)+0x00000000u),R(12),4);T();
AT(0x8002d28cu);W(3,R(9)-R(7));
AT(0x8002d290u);L(2,readmem(h,(R(29)+0x00000070u),4));
AT(0x8002d294u);W(7,R(7)+0x00000001u);
AT(0x8002d298u);W(2,R(2)&R(10));
AT(0x8002d29cu);W(2,(int32_t)(R(2))>>(R(3)&31));
AT(0x8002d2a0u);W(17,R(17)|R(2));
AT(0x8002d2a4u);W(2,R(7)<0x00000009u);
AT(0x8002d2a8u);{uint32_t dest=(R(2)!=R(0))?0x8002d250u:0x8002d2b0u;W(0,0x8002d2b0u);
AT(0x8002d2acu);W(6,R(6)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d364u:{
AT(0x8002d364u);W(5,0x800a0000u);
AT(0x8002d368u);W(5,R(5)+0x00000450u);
AT(0x8002d36cu);W(2,R(5)+0x00000020u);
AT(0x8002d370u);writemem(h,(R(29)+0x00000010u),R(2),4);T();
AT(0x8002d374u);W(6,R(5)+0x00000008u);
AT(0x8002d378u);{uint32_t dest=0x8002fd7cu;W(31,0x8002d380u);
AT(0x8002d37cu);W(7,R(5)+0x00000018u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d3f4u:{
AT(0x8002d3f4u);W(5,0x800a0000u);
AT(0x8002d3f8u);W(5,R(5)+0x00000460u);
AT(0x8002d3fcu);W(2,R(5)+0x00000020u);
AT(0x8002d400u);writemem(h,(R(29)+0x00000010u),R(2),4);T();
AT(0x8002d404u);W(6,R(5)+0x00000008u);
AT(0x8002d408u);{uint32_t dest=0x8002fd7cu;W(31,0x8002d410u);
AT(0x8002d40cu);W(7,R(5)+0x00000018u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d494u:{
AT(0x8002d494u);L(2,(int16_t)readmem(h,(R(4)+0x0000001cu),2));
AT(0x8002d498u);L(3,(int16_t)readmem(h,(R(4)+0x00000014u),2));
AT(0x8002d49cu);L(6,(int16_t)readmem(h,(R(4)+0x00000018u),2));
AT(0x8002d4a0u);L(5,(int16_t)readmem(h,(R(4)+0x00000016u),2));
AT(0x8002d4a4u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002d4b0u:0x8002d4acu;W(0,0x8002d4acu);
AT(0x8002d4a8u);W(9,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d4f4u:{
AT(0x8002d4f4u);W(2,R(6)-R(2));
AT(0x8002d4f8u);writemem(h,(R(29)+0x0000000au),R(2),2);T();
AT(0x8002d4fcu);writemem(h,(R(29)+0x00000002u),R(2),2);T();
AT(0x8002d500u);W(2,R(0)+0x00000001u);
h->pc=0x8002d504u;return 1;
}
case 0x8002d520u:{
AT(0x8002d520u);{uint32_t dest=0x8002d5d4u;W(0,0x8002d528u);
AT(0x8002d524u);W(6,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d544u:{
AT(0x8002d544u);writemem(h,(R(2)+0x00000004u),R(7),2);T();
AT(0x8002d548u);writemem(h,(R(2)+0xfffffffcu),R(7),2);T();
AT(0x8002d54cu);W(6,R(6)+0xfffffffeu);
AT(0x8002d550u);{uint32_t dest=((int32_t)(R(6))>=0)?0x8002d544u:0x8002d558u;W(0,0x8002d558u);
AT(0x8002d554u);W(2,R(2)+0xfffffff0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d578u:{
AT(0x8002d578u);{uint32_t dest=0x8002d5c4u;W(0,0x8002d580u);
AT(0x8002d57cu);writemem(h,(R(29)+0x0000001cu),R(14),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d59cu:{
AT(0x8002d59cu);writemem(h,(R(29)+0x00000000u),R(24),2);T();
AT(0x8002d5a0u);writemem(h,(R(29)+0x00000010u),R(15),2);T();
AT(0x8002d5a4u);{uint32_t dest=0x8002d5d0u;W(0,0x8002d5acu);
AT(0x8002d5a8u);writemem(h,(R(29)+0x00000008u),R(15),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d5d0u:{
AT(0x8002d5d0u);W(6,R(0)+R(0));
h->pc=0x8002d5d4u;return 1;
}
case 0x8002d674u:{
AT(0x8002d674u);W(6,R(0)+R(0));
AT(0x8002d678u);W(12,R(0)+0x00000040u);
AT(0x8002d67cu);W(8,0x00ff0000u);
AT(0x8002d680u);W(8,R(8)|0x0000ffffu);
AT(0x8002d684u);W(10,0xff000000u);
h->pc=0x8002d688u;return 1;
}
case 0x8002d760u:{
AT(0x8002d760u);W(29,R(29)+0xffffffd8u);
AT(0x8002d764u);W(12,R(5)+R(0));
AT(0x8002d768u);W(13,R(6)+R(0));
AT(0x8002d76cu);W(2,0x800a0000u);
AT(0x8002d770u);L(2,readmem(h,(R(2)+0xffffe888u),4));
AT(0x8002d774u);W(3,0x800a0000u);
AT(0x8002d778u);L(3,readmem(h,(R(3)+0xffffe860u),4));
AT(0x8002d77cu);W(0,R(0)<<0);
AT(0x8002d780u);W(2,R(2)<R(3));
AT(0x8002d784u);{uint32_t dest=(R(2)==R(0))?0x8002daecu:0x8002d78cu;W(0,0x8002d78cu);
AT(0x8002d788u);W(11,R(7)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002d87cu:{
AT(0x8002d87cu);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x8002d880u;return 1;
}
case 0x8002d898u:{
AT(0x8002d898u);W(10,h->lo);
AT(0x8002d89cu);{uint32_t dest=0x8002d8a8u;W(0,0x8002d8a4u);
AT(0x8002d8a0u);W(8,R(0)+0x00000003u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002daf8u:{
AT(0x8002daf8u);W(5,R(0)+R(0));
AT(0x8002dafcu);W(6,0x800a0000u);
AT(0x8002db00u);W(6,R(6)+0x00000520u);
AT(0x8002db04u);W(4,R(0)+R(0));
h->pc=0x8002db08u;return 1;
}
case 0x8002db68u:{
AT(0x8002db68u);W(5,R(0)+R(0));
AT(0x8002db6cu);W(7,0x800a0000u);
AT(0x8002db70u);W(7,R(7)+0x00000500u);
AT(0x8002db74u);W(6,R(0)+0x00000001u);
h->pc=0x8002db78u;return 1;
}
case 0x8002dbdcu:{
AT(0x8002dbdcu);W(2,R(0)+0x00001770u);
AT(0x8002dbe0u);W(1,0x800a0000u);
AT(0x8002dbe4u);writemem(h,(R(1)+0x000004c0u),R(3),2);T();
AT(0x8002dbe8u);W(1,0x800a0000u);
AT(0x8002dbecu);writemem(h,(R(1)+0x000004c4u),R(3),2);T();
AT(0x8002dbf0u);W(3,R(0)+0x00000001u);
AT(0x8002dbf4u);W(1,0x800a0000u);
AT(0x8002dbf8u);writemem(h,(R(1)+0x000004c2u),R(2),2);T();
AT(0x8002dbfcu);W(2,R(0)+0xfffffaecu);
AT(0x8002dc00u);W(1,0x800a0000u);
AT(0x8002dc04u);writemem(h,(R(1)+0x000004c8u),R(2),2);T();
AT(0x8002dc08u);W(2,R(0)+0x000003e8u);
AT(0x8002dc0cu);W(1,0x800a0000u);
AT(0x8002dc10u);writemem(h,(R(1)+0x000004ccu),R(2),2);T();
AT(0x8002dc14u);W(2,R(0)+0x00000064u);
AT(0x8002dc18u);W(1,0x800a0000u);
AT(0x8002dc1cu);writemem(h,(R(1)+0x000004ceu),R(2),2);T();
AT(0x8002dc20u);W(2,R(0)+0xfffffc18u);
AT(0x8002dc24u);W(1,0x800a0000u);
AT(0x8002dc28u);writemem(h,(R(1)+0x000004c6u),R(3),2);T();
AT(0x8002dc2cu);W(1,0x800a0000u);
AT(0x8002dc30u);writemem(h,(R(1)+0x000004cau),R(3),2);T();
AT(0x8002dc34u);W(1,0x800a0000u);
AT(0x8002dc38u);writemem(h,(R(1)+0x000004d0u),R(2),2);T();
AT(0x8002dc3cu);{uint32_t dest=R(31);W(0,0x8002dc44u);
AT(0x8002dc40u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dd24u:{
AT(0x8002dd24u);{uint32_t dest=0x8006e6ccu;W(31,0x8002dd2cu);
AT(0x8002dd28u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dd5cu:{
AT(0x8002dd5cu);W(2,R(29)+0x00000038u);
AT(0x8002dd60u);writemem(h,(R(29)+0x00000038u),R(18),2);T();
AT(0x8002dd64u);writemem(h,(R(29)+0x0000003au),R(19),2);T();
AT(0x8002dd68u);writemem(h,(R(29)+0x0000003cu),R(30),2);T();
AT(0x8002dd6cu);gte_write(h,0,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002dd70u);gte_write(h,1,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002dd74u);W(0,R(0)<<0);
AT(0x8002dd78u);W(0,R(0)<<0);
AT(0x8002dd7cu);gte_cmd(h,0x00180001u);T();
AT(0x8002dd80u);W(2,R(29)+0x000000a8u);
AT(0x8002dd84u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002dd88u);W(23,R(29)+0x00000040u);
AT(0x8002dd8cu);W(4,R(23)+R(0));
AT(0x8002dd90u);W(19,R(29)+0x00000058u);
AT(0x8002dd94u);L(8,readmem(h,(R(29)+0x000000c0u),2));
AT(0x8002dd98u);L(2,readmem(h,(R(29)+0x000000a8u),4));
AT(0x8002dd9cu);L(3,(int16_t)readmem(h,(R(29)+0x00000038u),2));
AT(0x8002dda0u);L(6,(int16_t)readmem(h,(R(29)+0x0000003au),2));
AT(0x8002dda4u);L(7,(int16_t)readmem(h,(R(29)+0x0000003cu),2));
AT(0x8002dda8u);W(5,R(19)+R(0));
AT(0x8002ddacu);writemem(h,(R(29)+0x00000040u),R(0),2);T();
AT(0x8002ddb0u);writemem(h,(R(29)+0x00000044u),R(0),2);T();
AT(0x8002ddb4u);W(2,R(2)<<1);
AT(0x8002ddb8u);writemem(h,(R(29)+0x00000042u),R(8),2);T();
AT(0x8002ddbcu);writemem(h,(R(29)+0x000000a8u),R(2),4);T();
AT(0x8002ddc0u);writemem(h,(R(29)+0x00000048u),R(3),4);T();
AT(0x8002ddc4u);writemem(h,(R(29)+0x0000004cu),R(6),4);T();
AT(0x8002ddc8u);{uint32_t dest=0x8006e8acu;W(31,0x8002ddd0u);
AT(0x8002ddccu);writemem(h,(R(29)+0x00000050u),R(7),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002de88u:{
AT(0x8002de88u);W(17,R(17)>>1);
AT(0x8002de8cu);W(16,R(16)>>1);
AT(0x8002de90u);W(12,R(18)<<4);
AT(0x8002de94u);W(13,R(17)<<4);
AT(0x8002de98u);W(14,R(16)<<4);
AT(0x8002de9cu);gte_write(h,13,1,R(12));T();
AT(0x8002dea0u);gte_write(h,14,1,R(13));T();
AT(0x8002dea4u);gte_write(h,15,1,R(14));T();
AT(0x8002dea8u);W(4,0x800a0000u);
AT(0x8002deacu);W(4,R(4)+0x000004c0u);
AT(0x8002deb0u);W(5,R(19)+R(0));
AT(0x8002deb4u);W(17,0x800a0000u);
AT(0x8002deb8u);W(17,R(17)+0x000004e0u);
AT(0x8002debcu);{uint32_t dest=0x8006e33cu;W(31,0x8002dec4u);
AT(0x8002dec0u);W(6,R(17)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002df10u:{
AT(0x8002df10u);L(12,readmem(h,(R(17)+0x00000000u),4));
AT(0x8002df14u);L(13,readmem(h,(R(17)+0x00000004u),4));
AT(0x8002df18u);gte_write(h,8,1,R(12));T();
AT(0x8002df1cu);gte_write(h,9,1,R(13));T();
AT(0x8002df20u);L(12,readmem(h,(R(17)+0x00000008u),4));
AT(0x8002df24u);L(13,readmem(h,(R(17)+0x0000000cu),4));
AT(0x8002df28u);L(14,readmem(h,(R(17)+0x00000010u),4));
AT(0x8002df2cu);gte_write(h,10,1,R(12));T();
AT(0x8002df30u);gte_write(h,11,1,R(13));T();
AT(0x8002df34u);gte_write(h,12,1,R(14));T();
AT(0x8002df38u);L(8,readmem(h,(R(29)+0x00000164u),4));
AT(0x8002df3cu);W(0,R(0)<<0);
AT(0x8002df40u);W(2,(int32_t)(R(8))>>4);
AT(0x8002df44u);W(1,0x800a0000u);
AT(0x8002df48u);writemem(h,(R(1)+0x00000520u),R(2),2);T();
AT(0x8002df4cu);W(2,0x800a0000u);
AT(0x8002df50u);L(2,(int16_t)readmem(h,(R(2)+0xffffe74au),2));
AT(0x8002df54u);W(3,(int32_t)(R(8))>>5);
AT(0x8002df58u);W(1,0x800a0000u);
AT(0x8002df5cu);writemem(h,(R(1)+0x00000530u),R(3),2);T();
AT(0x8002df60u);{uint32_t dest=(R(2)!=R(0))?0x8002df90u:0x8002df68u;W(0,0x8002df68u);
AT(0x8002df64u);W(2,R(8)<<3);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002dfb0u:{
AT(0x8002dfb0u);L(8,readmem(h,(R(29)+0x000000c0u),2));
AT(0x8002dfb4u);W(0,R(0)<<0);
AT(0x8002dfb8u);W(2,R(8)<<16);
AT(0x8002dfbcu);W(2,(int32_t)(R(2))>>16);
AT(0x8002dfc0u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002dfccu:0x8002dfc8u;W(0,0x8002dfc8u);
AT(0x8002dfc4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e044u:{
AT(0x8002e044u);W(3,0x800a0000u);
AT(0x8002e048u);L(3,readmem(h,(R(3)+0xffffe78cu),4));
AT(0x8002e04cu);W(2,R(0)+0x00000001u);
AT(0x8002e050u);W(1,0x800a0000u);
AT(0x8002e054u);writemem(h,(R(1)+0x00000504u),R(2),2);T();
AT(0x8002e058u);W(1,0x800a0000u);
AT(0x8002e05cu);writemem(h,(R(1)+0x0000050au),R(2),2);T();
AT(0x8002e060u);W(1,0x800a0000u);
AT(0x8002e064u);writemem(h,(R(1)+0x00000510u),R(2),2);T();
AT(0x8002e068u);L(4,readmem(h,(R(3)+0x00000098u),4));
AT(0x8002e06cu);L(5,readmem(h,(R(3)+0x0000009cu),4));
AT(0x8002e070u);{uint32_t dest=0x8006e87cu;W(31,0x8002e078u);
AT(0x8002e074u);W(4,(int32_t)(R(4))>>1);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e16cu:{
AT(0x8002e16cu);W(4,0x800a0000u);
AT(0x8002e170u);W(4,R(4)+0xffffe56cu);
AT(0x8002e174u);W(17,0x800a0000u);
AT(0x8002e178u);W(17,R(17)+0x000004a0u);
AT(0x8002e17cu);L(2,(int16_t)readmem(h,(R(28)+0x00001510u),2));
AT(0x8002e180u);L(3,(int16_t)readmem(h,(R(28)+0x00001512u),2));
AT(0x8002e184u);L(6,(int16_t)readmem(h,(R(28)+0x00001514u),2));
AT(0x8002e188u);W(16,0x800a0000u);
AT(0x8002e18cu);W(16,R(16)+0x00000490u);
AT(0x8002e190u);writemem(h,(R(28)+0x00001518u),R(0),2);T();
AT(0x8002e194u);writemem(h,(R(16)+0x00000000u),R(2),4);T();
AT(0x8002e198u);W(1,0x800a0000u);
AT(0x8002e19cu);writemem(h,(R(1)+0x00000494u),R(3),4);T();
AT(0x8002e1a0u);W(1,0x800a0000u);
AT(0x8002e1a4u);writemem(h,(R(1)+0x00000498u),R(6),4);T();
AT(0x8002e1a8u);L(3,readmem(h,(R(18)+0x0000001eu),2));
AT(0x8002e1acu);W(2,R(7)<<1);
AT(0x8002e1b0u);writemem(h,(R(28)+0x00001520u),R(2),4);T();
AT(0x8002e1b4u);writemem(h,(R(28)+0x0000151cu),R(0),2);T();
AT(0x8002e1b8u);writemem(h,(R(28)+0x0000151au),R(3),2);T();
AT(0x8002e1bcu);{uint32_t dest=0x8006eb3cu;W(31,0x8002e1c4u);
AT(0x8002e1c0u);W(5,R(17)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e1fcu:{
AT(0x8002e1fcu);L(3,readmem(h,(R(18)+0x0000001eu),2));
AT(0x8002e200u);W(0,R(0)<<0);
AT(0x8002e204u);W(3,R(3)-R(2));
AT(0x8002e208u);W(3,R(3)&0x00000fffu);
AT(0x8002e20cu);writemem(h,(R(28)+0x00001504u),R(3),2);T();
AT(0x8002e210u);{uint32_t dest=((int32_t)(R(3))>=0)?0x8002e220u:0x8002e218u;W(0,0x8002e218u);
AT(0x8002e214u);W(2,(int32_t)(R(3))>>10);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e248u:{
AT(0x8002e248u);W(2,R(3)&0x00000100u);
AT(0x8002e24cu);{uint32_t dest=(R(2)==R(0))?0x8002e288u:0x8002e254u;W(0,0x8002e254u);
AT(0x8002e250u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e288u:{
AT(0x8002e288u);W(2,0x800a0000u);
AT(0x8002e28cu);L(2,readmem(h,(R(2)+0xffffe84cu),1));
AT(0x8002e290u);W(3,0x800a0000u);
AT(0x8002e294u);L(3,readmem(h,(R(3)+0xffffe84du),1));
AT(0x8002e298u);W(4,0x800a0000u);
AT(0x8002e29cu);L(4,readmem(h,(R(4)+0xffffe84eu),1));
AT(0x8002e2a0u);writemem(h,(R(28)+0x00001524u),R(2),1);T();
AT(0x8002e2a4u);writemem(h,(R(28)+0x00001525u),R(3),1);T();
AT(0x8002e2a8u);writemem(h,(R(28)+0x00001526u),R(4),1);T();
h->pc=0x8002e2acu;return 1;
}
case 0x8002e33cu:{
AT(0x8002e33cu);W(4,0x800a0000u);
AT(0x8002e340u);L(4,readmem(h,(R(4)+0xffffe84cu),1));
AT(0x8002e344u);W(3,0x800a0000u);
AT(0x8002e348u);L(3,readmem(h,(R(3)+0xffffe84du),1));
AT(0x8002e34cu);W(2,0x800a0000u);
AT(0x8002e350u);L(2,readmem(h,(R(2)+0xffffe84eu),1));
AT(0x8002e354u);W(4,R(4)>>1);
AT(0x8002e358u);W(3,R(3)>>1);
AT(0x8002e35cu);W(2,R(2)>>1);
AT(0x8002e360u);W(12,R(4)<<4);
AT(0x8002e364u);W(13,R(3)<<4);
AT(0x8002e368u);W(14,R(2)<<4);
AT(0x8002e36cu);gte_write(h,13,1,R(12));T();
AT(0x8002e370u);gte_write(h,14,1,R(13));T();
AT(0x8002e374u);gte_write(h,15,1,R(14));T();
AT(0x8002e378u);W(4,0x800a0000u);
AT(0x8002e37cu);W(4,R(4)+0x000004c0u);
AT(0x8002e380u);W(5,0x800a0000u);
AT(0x8002e384u);W(5,R(5)+0x000004a0u);
AT(0x8002e388u);W(16,0x800a0000u);
AT(0x8002e38cu);W(16,R(16)+0x000004e0u);
AT(0x8002e390u);{uint32_t dest=0x8006e33cu;W(31,0x8002e398u);
AT(0x8002e394u);W(6,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e438u:{
AT(0x8002e438u);L(16,readmem(h,(R(18)+0x00000008u),4));
AT(0x8002e43cu);W(0,R(0)<<0);
AT(0x8002e440u);W(2,(int32_t)(R(16))>>5);
h->pc=0x8002e444u;return 1;
}
case 0x8002e48cu:{
AT(0x8002e48cu);L(2,readmem(h,(R(19)+0x00000000u),2));
AT(0x8002e490u);W(0,R(0)<<0);
AT(0x8002e494u);W(2,R(2)&0x00000400u);
AT(0x8002e498u);{uint32_t dest=(R(2)==R(0))?0x8002e4b0u:0x8002e4a0u;W(0,0x8002e4a0u);
AT(0x8002e49cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e4f8u:{
AT(0x8002e4f8u);W(29,R(29)+0xffffffe0u);
AT(0x8002e4fcu);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x8002e500u);W(16,R(4)+R(0));
AT(0x8002e504u);writemem(h,(R(29)+0x00000014u),R(17),4);T();
AT(0x8002e508u);writemem(h,(R(29)+0x00000018u),R(31),4);T();
AT(0x8002e50cu);{uint32_t dest=0x8006c990u;W(31,0x8002e514u);
AT(0x8002e510u);W(17,R(5)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e564u:{
AT(0x8002e564u);{uint32_t dest=0x8006c9a0u;W(31,0x8002e56cu);
AT(0x8002e568u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e630u:{
AT(0x8002e630u);W(5,0x800a0000u);
AT(0x8002e634u);W(5,R(5)+0xffffd0d8u);
AT(0x8002e638u);{uint32_t dest=0x80084d88u;W(31,0x8002e640u);
AT(0x8002e63cu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e690u:{
AT(0x8002e690u);L(2,readmem(h,(R(8)+0x00000000u),2));
AT(0x8002e694u);W(5,0x800a0000u);
AT(0x8002e698u);L(5,readmem(h,(R(5)+0xffffe8c4u),2));
AT(0x8002e69cu);W(4,0x800a0000u);
AT(0x8002e6a0u);L(4,readmem(h,(R(4)+0xffffe8cau),2));
AT(0x8002e6a4u);W(2,R(2)-R(5));
AT(0x8002e6a8u);writemem(h,(R(29)+0x00000000u),R(2),2);T();
AT(0x8002e6acu);L(2,readmem(h,(R(8)+0x00000004u),2));
AT(0x8002e6b0u);W(3,0x800a0000u);
AT(0x8002e6b4u);L(3,readmem(h,(R(3)+0xffffe8c6u),2));
AT(0x8002e6b8u);W(2,R(2)-R(4));
AT(0x8002e6bcu);writemem(h,(R(29)+0x00000004u),R(2),2);T();
AT(0x8002e6c0u);L(2,readmem(h,(R(8)+0x00000002u),2));
AT(0x8002e6c4u);W(0,R(0)<<0);
AT(0x8002e6c8u);W(2,R(2)-R(3));
AT(0x8002e6ccu);writemem(h,(R(29)+0x00000002u),R(2),2);T();
AT(0x8002e6d0u);L(2,readmem(h,(R(9)+0x00000000u),2));
AT(0x8002e6d4u);W(0,R(0)<<0);
AT(0x8002e6d8u);W(2,R(2)-R(5));
AT(0x8002e6dcu);writemem(h,(R(29)+0x00000008u),R(2),2);T();
AT(0x8002e6e0u);L(2,readmem(h,(R(9)+0x00000004u),2));
AT(0x8002e6e4u);W(0,R(0)<<0);
AT(0x8002e6e8u);W(2,R(2)-R(4));
AT(0x8002e6ecu);writemem(h,(R(29)+0x0000000cu),R(2),2);T();
AT(0x8002e6f0u);L(2,readmem(h,(R(9)+0x00000002u),2));
AT(0x8002e6f4u);W(0,R(0)<<0);
AT(0x8002e6f8u);W(2,R(2)-R(3));
AT(0x8002e6fcu);writemem(h,(R(29)+0x0000000au),R(2),2);T();
AT(0x8002e700u);W(2,R(29)+0x00000008u);
AT(0x8002e704u);gte_write(h,0,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002e708u);gte_write(h,1,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002e70cu);W(0,R(0)<<0);
AT(0x8002e710u);W(0,R(0)<<0);
AT(0x8002e714u);gte_cmd(h,0x00180001u);T();
AT(0x8002e718u);W(2,R(29)+0x00000018u);
AT(0x8002e71cu);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x8002e720u);W(2,R(29)+0x00000020u);
AT(0x8002e724u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002e728u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002e72cu);W(0,R(0)<<0);
AT(0x8002e730u);W(2,(int32_t)(R(2))<81);
AT(0x8002e734u);{uint32_t dest=(R(2)!=R(0))?0x8002e7f0u:0x8002e73cu;W(0,0x8002e73cu);
AT(0x8002e738u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e818u:{
AT(0x8002e818u);L(2,(int16_t)readmem(h,(R(3)+0x0000001au),2));
AT(0x8002e81cu);W(0,R(0)<<0);
AT(0x8002e820u);{uint32_t dest=(R(2)==R(0))?0x8002e87cu:0x8002e828u;W(0,0x8002e828u);
AT(0x8002e824u);W(6,R(0)+0x000000ffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e8f4u:{
AT(0x8002e8f4u);{uint32_t dest=(R(18)==R(0))?0x8002e988u:0x8002e8fcu;W(0,0x8002e8fcu);
AT(0x8002e8f8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002e988u:{
AT(0x8002e988u);L(2,readmem(h,(R(28)+0x00001528u),4));
AT(0x8002e98cu);W(3,0x800a0000u);
AT(0x8002e990u);L(3,readmem(h,(R(3)+0xffffe8c4u),2));
AT(0x8002e994u);W(4,0x800a0000u);
AT(0x8002e998u);L(4,readmem(h,(R(4)+0xffffe8cau),2));
AT(0x8002e99cu);W(5,0x800a0000u);
AT(0x8002e9a0u);L(5,readmem(h,(R(5)+0xffffe8c6u),2));
AT(0x8002e9a4u);W(2,R(2)-R(3));
AT(0x8002e9a8u);writemem(h,(R(29)+0x00000018u),R(2),2);T();
AT(0x8002e9acu);L(2,readmem(h,(R(28)+0x0000152cu),4));
AT(0x8002e9b0u);L(3,readmem(h,(R(28)+0x00001530u),4));
AT(0x8002e9b4u);W(2,R(2)-R(4));
AT(0x8002e9b8u);W(3,R(3)-R(5));
AT(0x8002e9bcu);writemem(h,(R(29)+0x0000001cu),R(2),2);T();
AT(0x8002e9c0u);writemem(h,(R(29)+0x0000001au),R(3),2);T();
h->pc=0x8002e9c4u;return 1;
}
case 0x8002e9f8u:{
AT(0x8002e9f8u);W(1,0x800a0000u);
AT(0x8002e9fcu);writemem(h,(R(1)+0xffffe8d0u),R(2),4);T();
AT(0x8002ea00u);W(2,R(29)+0x00000018u);
AT(0x8002ea04u);gte_write(h,0,0,readmem(h,(R(2)+0x00000000u),4));T();
AT(0x8002ea08u);gte_write(h,1,0,readmem(h,(R(2)+0x00000004u),4));T();
AT(0x8002ea0cu);W(0,R(0)<<0);
AT(0x8002ea10u);W(0,R(0)<<0);
AT(0x8002ea14u);gte_cmd(h,0x00180001u);T();
AT(0x8002ea18u);W(2,R(29)+0x00000020u);
AT(0x8002ea1cu);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x8002ea20u);W(2,R(29)+0x00000028u);
AT(0x8002ea24u);writemem(h,(R(2)+0x00000000u),gte_read(h,19,0),4);T();
AT(0x8002ea28u);L(2,readmem(h,(R(29)+0x00000028u),4));
AT(0x8002ea2cu);W(0,R(0)<<0);
AT(0x8002ea30u);W(2,(int32_t)(R(2))<81);
AT(0x8002ea34u);{uint32_t dest=(R(2)!=R(0))?0x8002eeecu:0x8002ea3cu;W(0,0x8002ea3cu);
AT(0x8002ea38u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ea64u:{
AT(0x8002ea64u);writemem(h,(R(29)+0x00000020u),R(2),2);T();
h->pc=0x8002ea68u;return 1;
}
case 0x8002ea90u:{
AT(0x8002ea90u);writemem(h,(R(29)+0x00000022u),R(9),2);T();
h->pc=0x8002ea94u;return 1;
}
case 0x8002eaacu:{
AT(0x8002eaacu);W(23,R(0)+0x0000000fu);
h->pc=0x8002eab0u;return 1;
}
case 0x8002eadcu:{
AT(0x8002eadcu);W(2,R(2)+0x0000000fu);
h->pc=0x8002eae0u;return 1;
}
case 0x8002eb0cu:{
AT(0x8002eb0cu);W(2,R(2)+0x0000000fu);
h->pc=0x8002eb10u;return 1;
}
case 0x8002eb4cu:{
AT(0x8002eb4cu);W(2,(int32_t)(R(12))<(int32_t)(R(30)));
AT(0x8002eb50u);{uint32_t dest=(R(2)!=R(0))?0x8002ed1cu:0x8002eb58u;W(0,0x8002eb58u);
AT(0x8002eb54u);W(8,(int32_t)(R(22))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ed58u:{
AT(0x8002ed58u);W(2,0x800a0000u);
AT(0x8002ed5cu);L(2,readmem(h,(R(2)+0xffffe8d0u),4));
AT(0x8002ed60u);W(0,R(0)<<0);
AT(0x8002ed64u);W(2,(int32_t)(R(2))<3);
AT(0x8002ed68u);{uint32_t dest=(R(2)==R(0))?0x8002eeecu:0x8002ed70u;W(0,0x8002ed70u);
AT(0x8002ed6cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002ed98u:{
AT(0x8002ed98u);W(17,R(17)+0x00000040u);
AT(0x8002ed9cu);W(16,R(16)+0x0000000cu);
h->pc=0x8002eda0u;return 1;
}
case 0x8002ef20u:{
AT(0x8002ef20u);W(29,R(29)+0xffffffd0u);
AT(0x8002ef24u);writemem(h,(R(29)+0x00000020u),R(16),4);T();
AT(0x8002ef28u);W(16,R(4)+R(0));
AT(0x8002ef2cu);W(4,0x1f800000u);
AT(0x8002ef30u);W(4,R(4)|0x00000400u);
AT(0x8002ef34u);writemem(h,(R(29)+0x00000028u),R(31),4);T();
AT(0x8002ef38u);{uint32_t dest=0x8006c9b0u;W(31,0x8002ef40u);
AT(0x8002ef3cu);writemem(h,(R(29)+0x00000024u),R(17),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f02cu:{
AT(0x8002f02cu);W(1,0x80010000u);
AT(0x8002f030u);W(1,R(1)+R(2));
AT(0x8002f034u);L(2,readmem(h,(R(1)+0x00001d20u),4));
AT(0x8002f038u);W(0,R(0)<<0);
AT(0x8002f03cu);{uint32_t dest=R(2);W(0,0x8002f044u);
AT(0x8002f040u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f078u:{
AT(0x8002f078u);L(5,(int16_t)readmem(h,(R(16)+0x0000001au),2));
AT(0x8002f07cu);W(4,0x80010000u);
AT(0x8002f080u);W(4,R(4)+0x00001d00u);
AT(0x8002f084u);W(1,0x800a0000u);
AT(0x8002f088u);writemem(h,(R(1)+0xffffd5a0u),R(0),4);T();
AT(0x8002f08cu);{uint32_t dest=0x8002f704u;W(0,0x8002f094u);
AT(0x8002f090u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f0dcu:{
AT(0x8002f0dcu);L(2,readmem(h,(R(16)+0x00000004u),4));
AT(0x8002f0e0u);W(0,R(0)<<0);
AT(0x8002f0e4u);W(2,R(2)&0x00000040u);
AT(0x8002f0e8u);{uint32_t dest=(R(2)==R(0))?0x8002f100u:0x8002f0f0u;W(0,0x8002f0f0u);
AT(0x8002f0ecu);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f15cu:{
AT(0x8002f15cu);W(4,R(4)<<16);
AT(0x8002f160u);W(4,(int32_t)(R(4))>>16);
AT(0x8002f164u);W(5,R(0)+R(0));
AT(0x8002f168u);L(7,readmem(h,(R(17)+0x00000012u),2));
AT(0x8002f16cu);W(0,R(0)<<0);
AT(0x8002f170u);W(7,R(7)^0x00002000u);
AT(0x8002f174u);W(7,R(7)<<16);
AT(0x8002f178u);{uint32_t dest=0x8002f190u;W(0,0x8002f180u);
AT(0x8002f17cu);W(7,(int32_t)(R(7))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f1c0u:{
AT(0x8002f1c0u);L(3,readmem(h,(R(16)+0x0000001eu),2));
AT(0x8002f1c4u);W(0,R(0)<<0);
AT(0x8002f1c8u);W(3,R(3)-R(2));
AT(0x8002f1ccu);W(3,R(3)&0x00000fffu);
AT(0x8002f1d0u);W(3,R(3)+0x00000040u);
AT(0x8002f1d4u);W(3,R(3)&0x00000fffu);
AT(0x8002f1d8u);W(3,R(3)>>9);
AT(0x8002f1dcu);W(2,R(3)<<1);
AT(0x8002f1e0u);W(2,R(2)+R(17));
AT(0x8002f1e4u);W(3,(int32_t)(R(3))<5);
AT(0x8002f1e8u);L(4,readmem(h,(R(2)+0x00000002u),2));
AT(0x8002f1ecu);{uint32_t dest=(R(3)!=R(0))?0x8002f214u:0x8002f1f4u;W(0,0x8002f1f4u);
AT(0x8002f1f0u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f22cu:{
AT(0x8002f22cu);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f230u);W(0,R(0)<<0);
AT(0x8002f234u);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x8002f238u);W(0,R(0)<<0);
AT(0x8002f23cu);W(2,R(2)&0x00004000u);
AT(0x8002f240u);{uint32_t dest=(R(2)==R(0))?0x8002f70cu:0x8002f248u;W(0,0x8002f248u);
AT(0x8002f244u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f278u:{
AT(0x8002f278u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f27cu);L(2,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f280u);L(3,(int16_t)readmem(h,(R(5)+0x0000000eu),2));
AT(0x8002f284u);W(0,R(0)<<0);
AT(0x8002f288u);md(h,R(2),R(3),1,0);
AT(0x8002f28cu);L(6,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f290u);W(8,h->lo);
AT(0x8002f294u);W(3,(int32_t)(R(8))>>8);
AT(0x8002f298u);writemem(h,(R(16)+0x00000008u),R(3),4);T();
AT(0x8002f29cu);L(2,(int16_t)readmem(h,(R(5)+0x0000000eu),2));
AT(0x8002f2a0u);W(0,R(0)<<0);
AT(0x8002f2a4u);md(h,R(3),R(2),1,0);
AT(0x8002f2a8u);W(4,R(16)+R(0));
AT(0x8002f2acu);writemem(h,(R(28)+0x00001538u),R(6),4);T();
AT(0x8002f2b0u);W(5,R(5)+0x00000010u);
AT(0x8002f2b4u);W(8,h->lo);
AT(0x8002f2b8u);{uint32_t dest=0x8002cd68u;W(31,0x8002f2c0u);
AT(0x8002f2bcu);W(6,(int32_t)(R(8))>>8);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f2f4u:{
AT(0x8002f2f4u);W(5,R(0)+0x00000040u);
AT(0x8002f2f8u);W(6,R(0)+0x000000ffu);
AT(0x8002f2fcu);{uint32_t dest=0x8002d760u;W(31,0x8002f304u);
AT(0x8002f300u);W(7,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f380u:{
AT(0x8002f380u);{uint32_t dest=0x8002f70cu;W(0,0x8002f388u);
AT(0x8002f384u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f3a4u:{
AT(0x8002f3a4u);L(2,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f3a8u);W(0,R(0)<<0);
AT(0x8002f3acu);L(2,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x8002f3b0u);W(0,R(0)<<0);
AT(0x8002f3b4u);W(2,R(2)&0x00008000u);
AT(0x8002f3b8u);{uint32_t dest=(R(2)==R(0))?0x8002f424u:0x8002f3c0u;W(0,0x8002f3c0u);
AT(0x8002f3bcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f3f0u:{
AT(0x8002f3f0u);{uint32_t dest=(R(2)==R(0))?0x8002f40cu:0x8002f3f8u;W(0,0x8002f3f8u);
AT(0x8002f3f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f424u:{
AT(0x8002f424u);W(2,0x80150000u);
AT(0x8002f428u);L(2,readmem(h,(R(2)+0x00006da0u),4));
AT(0x8002f42cu);W(0,R(0)<<0);
AT(0x8002f430u);{uint32_t dest=(R(2)==R(0))?0x8002f478u:0x8002f438u;W(0,0x8002f438u);
AT(0x8002f434u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f474u:{
AT(0x8002f474u);W(4,R(16)+R(0));
h->pc=0x8002f478u;return 1;
}
case 0x8002f4acu:{
AT(0x8002f4acu);W(2,0x80150000u);
AT(0x8002f4b0u);L(2,readmem(h,(R(2)+0x00006da0u),4));
AT(0x8002f4b4u);W(0,R(0)<<0);
AT(0x8002f4b8u);{uint32_t dest=(R(2)==R(0))?0x8002f500u:0x8002f4c0u;W(0,0x8002f4c0u);
AT(0x8002f4bcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f500u:{
AT(0x8002f500u);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f504u);W(0,R(0)<<0);
AT(0x8002f508u);L(6,(int16_t)readmem(h,(R(5)+0x00000006u),2));
AT(0x8002f50cu);{uint32_t dest=0x8002e0acu;W(31,0x8002f514u);
AT(0x8002f510u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f540u:{
AT(0x8002f540u);{uint32_t dest=0x8002f70cu;W(0,0x8002f548u);
AT(0x8002f544u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f580u:{
AT(0x8002f580u);W(4,0x800a0000u);
AT(0x8002f584u);L(4,readmem(h,(R(4)+0xffffd5a0u),4));
AT(0x8002f588u);W(0,R(0)<<0);
AT(0x8002f58cu);{uint32_t dest=(R(4)==R(0))?0x8002f59cu:0x8002f594u;W(0,0x8002f594u);
AT(0x8002f590u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f5d0u:{
AT(0x8002f5d0u);L(6,(int16_t)readmem(h,(R(5)+0x00000006u),2));
AT(0x8002f5d4u);W(5,R(5)+0x00000008u);
AT(0x8002f5d8u);{uint32_t dest=0x8002cd68u;W(31,0x8002f5e0u);
AT(0x8002f5dcu);W(6,R(6)<<8);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f5fcu:{
AT(0x8002f5fcu);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f600u);L(6,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f604u);{uint32_t dest=0x8002cd68u;W(31,0x8002f60cu);
AT(0x8002f608u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f658u:{
AT(0x8002f658u);W(4,R(16)+R(0));
AT(0x8002f65cu);L(5,readmem(h,(R(28)+0x00001534u),4));
AT(0x8002f660u);L(2,readmem(h,(R(16)+0x00000018u),2));
AT(0x8002f664u);W(3,0x800a0000u);
AT(0x8002f668u);L(3,readmem(h,(R(3)+0xffffe7f4u),2));
AT(0x8002f66cu);L(6,readmem(h,(R(16)+0x00000008u),4));
AT(0x8002f670u);W(2,R(2)+R(3));
AT(0x8002f674u);W(2,R(2)+0xffffff00u);
AT(0x8002f678u);W(3,R(3)+R(2));
AT(0x8002f67cu);{uint32_t dest=0x8002cd68u;W(31,0x8002f684u);
AT(0x8002f680u);writemem(h,(R(16)+0x00000018u),R(3),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f6c8u:{
AT(0x8002f6c8u);{uint32_t dest=0x8002f70cu;W(0,0x8002f6d0u);
AT(0x8002f6ccu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f704u:{
AT(0x8002f704u);{uint32_t dest=0x800285b4u;W(31,0x8002f70cu);
AT(0x8002f708u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f730u:{
AT(0x8002f730u);L(31,readmem(h,(R(29)+0x00000028u),4));
AT(0x8002f734u);L(17,readmem(h,(R(29)+0x00000024u),4));
AT(0x8002f738u);L(16,readmem(h,(R(29)+0x00000020u),4));
AT(0x8002f73cu);W(29,R(29)+0x00000030u);
AT(0x8002f740u);{uint32_t dest=R(31);W(0,0x8002f748u);
AT(0x8002f744u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f78cu:{
AT(0x8002f78cu);L(4,readmem(h,(R(16)+0x00000000u),4));
AT(0x8002f790u);{uint32_t dest=0x8002ef20u;W(31,0x8002f798u);
AT(0x8002f794u);W(17,R(17)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f7b4u:{
AT(0x8002f7b4u);{uint32_t dest=(R(18)==R(0))?0x8002f7d4u:0x8002f7bcu;W(0,0x8002f7bcu);
AT(0x8002f7b8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f7f4u:{
AT(0x8002f7f4u);W(29,R(29)+0xffffffc8u);
AT(0x8002f7f8u);W(4,R(29)+0x00000010u);
AT(0x8002f7fcu);writemem(h,(R(29)+0x0000002cu),R(17),4);T();
AT(0x8002f800u);W(17,0x80100000u);
AT(0x8002f804u);W(17,R(17)+0x000014c8u);
AT(0x8002f808u);W(3,0x800a0000u);
AT(0x8002f80cu);L(3,readmem(h,(R(3)+0xffffe7b8u),4));
AT(0x8002f810u);W(2,0x800a0000u);
AT(0x8002f814u);L(2,readmem(h,(R(2)+0xffffe826u),2));
AT(0x8002f818u);W(5,R(17)+R(0));
AT(0x8002f81cu);writemem(h,(R(29)+0x00000034u),R(31),4);T();
AT(0x8002f820u);writemem(h,(R(29)+0x00000030u),R(18),4);T();
AT(0x8002f824u);writemem(h,(R(29)+0x00000028u),R(16),4);T();
AT(0x8002f828u);writemem(h,(R(29)+0x00000014u),R(0),2);T();
AT(0x8002f82cu);W(2,R(0)-R(2));
AT(0x8002f830u);writemem(h,(R(29)+0x00000010u),R(3),2);T();
AT(0x8002f834u);{uint32_t dest=0x8006e8acu;W(31,0x8002f83cu);
AT(0x8002f838u);writemem(h,(R(29)+0x00000012u),R(2),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f890u:{
AT(0x8002f890u);L(12,readmem(h,(R(17)+0x00000000u),4));
AT(0x8002f894u);L(13,readmem(h,(R(17)+0x00000004u),4));
AT(0x8002f898u);gte_write(h,0,1,R(12));T();
AT(0x8002f89cu);gte_write(h,1,1,R(13));T();
AT(0x8002f8a0u);L(12,readmem(h,(R(17)+0x00000008u),4));
AT(0x8002f8a4u);L(13,readmem(h,(R(17)+0x0000000cu),4));
AT(0x8002f8a8u);L(14,readmem(h,(R(17)+0x00000010u),4));
AT(0x8002f8acu);gte_write(h,2,1,R(12));T();
AT(0x8002f8b0u);gte_write(h,3,1,R(13));T();
AT(0x8002f8b4u);gte_write(h,4,1,R(14));T();
AT(0x8002f8b8u);L(12,readmem(h,(R(17)+0x00000014u),4));
AT(0x8002f8bcu);L(13,readmem(h,(R(17)+0x00000018u),4));
AT(0x8002f8c0u);gte_write(h,5,1,R(12));T();
AT(0x8002f8c4u);L(14,readmem(h,(R(17)+0x0000001cu),4));
AT(0x8002f8c8u);gte_write(h,6,1,R(13));T();
AT(0x8002f8ccu);gte_write(h,7,1,R(14));T();
AT(0x8002f8d0u);W(5,0x800a0000u);
AT(0x8002f8d4u);L(5,readmem(h,(R(5)+0xffffd308u),4));
AT(0x8002f8d8u);W(0,R(0)<<0);
AT(0x8002f8dcu);writemem(h,(R(28)+0x00001540u),R(5),4);T();
AT(0x8002f8e0u);gte_write(h,26,1,R(5));T();
AT(0x8002f8e4u);{uint32_t dest=0x8006e248u;W(31,0x8002f8ecu);
AT(0x8002f8e8u);W(4,R(0)+0x000003e8u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002f994u:{
AT(0x8002f994u);W(3,0x800a0000u);
AT(0x8002f998u);L(3,readmem(h,(R(3)+0xffffe888u),4));
AT(0x8002f99cu);L(10,readmem(h,(R(29)+0x00000010u),1));
AT(0x8002f9a0u);W(2,R(3)+0x00000010u);
AT(0x8002f9a4u);W(1,0x800a0000u);
AT(0x8002f9a8u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002f9acu);W(2,R(0)+0x00000003u);
AT(0x8002f9b0u);writemem(h,(R(3)+0x00000003u),R(2),1);T();
AT(0x8002f9b4u);L(8,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002f9b8u);W(2,R(0)+0x00000040u);
AT(0x8002f9bcu);writemem(h,(R(3)+0x00000007u),R(2),1);T();
AT(0x8002f9c0u);L(2,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002f9c4u);W(9,0x00ff0000u);
AT(0x8002f9c8u);writemem(h,(R(3)+0x00000008u),R(2),4);T();
AT(0x8002f9ccu);L(2,readmem(h,(R(5)+0x00000000u),4));
AT(0x8002f9d0u);W(9,R(9)|0x0000ffffu);
AT(0x8002f9d4u);writemem(h,(R(3)+0x00000004u),R(6),1);T();
AT(0x8002f9d8u);writemem(h,(R(3)+0x00000005u),R(7),1);T();
AT(0x8002f9dcu);writemem(h,(R(3)+0x00000006u),R(10),1);T();
AT(0x8002f9e0u);writemem(h,(R(3)+0x0000000cu),R(2),4);T();
AT(0x8002f9e4u);W(4,0x800a0000u);
AT(0x8002f9e8u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002f9ecu);W(5,0xff000000u);
AT(0x8002f9f0u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002f9f4u);W(8,R(8)&R(5));
AT(0x8002f9f8u);W(2,R(2)&R(9));
AT(0x8002f9fcu);W(8,R(8)|R(2));
AT(0x8002fa00u);writemem(h,(R(3)+0x00000000u),R(8),4);T();
AT(0x8002fa04u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002fa08u);W(3,R(3)&R(9));
AT(0x8002fa0cu);W(2,R(2)&R(5));
AT(0x8002fa10u);W(2,R(2)|R(3));
AT(0x8002fa14u);{uint32_t dest=R(31);W(0,0x8002fa1cu);
AT(0x8002fa18u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fa78u:{
AT(0x8002fa78u);L(2,readmem(h,(R(29)+0x0000000cu),2));
AT(0x8002fa7cu);W(0,R(0)<<0);
AT(0x8002fa80u);W(2,R(2)+0x00000059u);
AT(0x8002fa84u);W(2,R(2)&0x0000ffffu);
AT(0x8002fa88u);W(2,R(2)<0x000000efu);
AT(0x8002fa8cu);{uint32_t dest=(R(2)==R(0))?0x8002fb7cu:0x8002fa94u;W(0,0x8002fa94u);
AT(0x8002fa90u);W(4,R(0)+0x00000096u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fc54u:{
AT(0x8002fc54u);W(2,R(0)-R(2));
h->pc=0x8002fc58u;return 1;
}
case 0x8002fc8cu:{
AT(0x8002fc8cu);W(2,R(0)-R(2));
h->pc=0x8002fc90u;return 1;
}
case 0x8002fcb8u:{
AT(0x8002fcb8u);W(4,0x800a0000u);
AT(0x8002fcbcu);L(4,readmem(h,(R(4)+0xffffe888u),4));
AT(0x8002fcc0u);W(8,0x00ff0000u);
AT(0x8002fcc4u);W(2,R(4)+0x00000010u);
AT(0x8002fcc8u);W(1,0x800a0000u);
AT(0x8002fcccu);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002fcd0u);W(2,R(0)+0x00000003u);
AT(0x8002fcd4u);writemem(h,(R(4)+0x00000003u),R(2),1);T();
AT(0x8002fcd8u);W(2,R(0)+0x00000040u);
AT(0x8002fcdcu);writemem(h,(R(4)+0x00000007u),R(2),1);T();
AT(0x8002fce0u);L(2,readmem(h,(R(29)+0x00000000u),4));
AT(0x8002fce4u);W(3,R(0)+0x00000096u);
AT(0x8002fce8u);W(2,R(2)+0x000000a0u);
AT(0x8002fcecu);writemem(h,(R(4)+0x00000008u),R(2),2);T();
AT(0x8002fcf0u);L(2,readmem(h,(R(29)+0x00000008u),4));
AT(0x8002fcf4u);W(8,R(8)|0x0000ffffu);
AT(0x8002fcf8u);W(2,R(3)-R(2));
AT(0x8002fcfcu);writemem(h,(R(4)+0x0000000au),R(2),2);T();
AT(0x8002fd00u);L(2,readmem(h,(R(29)+0x00000010u),4));
AT(0x8002fd04u);L(5,readmem(h,(R(4)+0x00000000u),4));
AT(0x8002fd08u);W(2,R(2)+0x000000a0u);
AT(0x8002fd0cu);writemem(h,(R(4)+0x0000000cu),R(2),2);T();
AT(0x8002fd10u);L(2,readmem(h,(R(29)+0x00000018u),4));
AT(0x8002fd14u);W(7,0xff000000u);
AT(0x8002fd18u);writemem(h,(R(4)+0x00000004u),R(9),1);T();
AT(0x8002fd1cu);writemem(h,(R(4)+0x00000005u),R(10),1);T();
AT(0x8002fd20u);writemem(h,(R(4)+0x00000006u),R(11),1);T();
AT(0x8002fd24u);W(6,0x800a0000u);
AT(0x8002fd28u);L(6,readmem(h,(R(6)+0xffffe78cu),4));
AT(0x8002fd2cu);W(3,R(3)-R(2));
AT(0x8002fd30u);writemem(h,(R(4)+0x0000000eu),R(3),2);T();
AT(0x8002fd34u);L(2,readmem(h,(R(6)+0x00000074u),4));
AT(0x8002fd38u);W(5,R(5)&R(7));
AT(0x8002fd3cu);W(2,R(2)&R(8));
AT(0x8002fd40u);W(5,R(5)|R(2));
AT(0x8002fd44u);writemem(h,(R(4)+0x00000000u),R(5),4);T();
AT(0x8002fd48u);W(4,R(4)&R(8));
AT(0x8002fd4cu);W(2,0x800a0000u);
AT(0x8002fd50u);L(2,readmem(h,(R(2)+0xffffe75cu),4));
AT(0x8002fd54u);L(3,readmem(h,(R(6)+0x00000074u),4));
AT(0x8002fd58u);W(2,R(2)+0x00000001u);
AT(0x8002fd5cu);W(3,R(3)&R(7));
AT(0x8002fd60u);W(3,R(3)|R(4));
AT(0x8002fd64u);W(1,0x800a0000u);
AT(0x8002fd68u);writemem(h,(R(1)+0xffffe75cu),R(2),4);T();
AT(0x8002fd6cu);writemem(h,(R(6)+0x00000074u),R(3),4);T();
h->pc=0x8002fd70u;return 1;
}
case 0x8002fd9cu:{
AT(0x8002fd9cu);L(2,(int16_t)readmem(h,(R(7)+0x00000000u),2));
AT(0x8002fda0u);W(0,R(0)<<0);
AT(0x8002fda4u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fe08u:0x8002fdacu;W(0,0x8002fdacu);
AT(0x8002fda8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fdccu:{
AT(0x8002fdccu);L(2,(int16_t)readmem(h,(R(6)+0x00000000u),2));
AT(0x8002fdd0u);W(0,R(0)<<0);
AT(0x8002fdd4u);W(2,(int32_t)(R(2))<320);
AT(0x8002fdd8u);{uint32_t dest=(R(2)!=R(0))?0x8002fe08u:0x8002fde0u;W(0,0x8002fde0u);
AT(0x8002fddcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe18u:{
AT(0x8002fe18u);L(2,(int16_t)readmem(h,(R(6)+0x00000002u),2));
AT(0x8002fe1cu);W(0,R(0)<<0);
AT(0x8002fe20u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8002fe94u:0x8002fe28u;W(0,0x8002fe28u);
AT(0x8002fe24u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe50u:{
AT(0x8002fe50u);{uint32_t dest=(R(2)!=R(0))?0x8002fe94u:0x8002fe58u;W(0,0x8002fe58u);
AT(0x8002fe54u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8002fe94u:{
AT(0x8002fe94u);W(3,0x800a0000u);
AT(0x8002fe98u);L(3,readmem(h,(R(3)+0xffffe888u),4));
AT(0x8002fe9cu);W(0,R(0)<<0);
AT(0x8002fea0u);W(2,R(3)+0x00000028u);
AT(0x8002fea4u);W(1,0x800a0000u);
AT(0x8002fea8u);writemem(h,(R(1)+0xffffe888u),R(2),4);T();
AT(0x8002feacu);W(2,R(0)+0x00000009u);
AT(0x8002feb0u);writemem(h,(R(3)+0x00000003u),R(2),1);T();
AT(0x8002feb4u);W(2,R(0)+0x0000002eu);
AT(0x8002feb8u);writemem(h,(R(3)+0x00000007u),R(2),1);T();
AT(0x8002febcu);L(2,readmem(h,(R(5)+0x00000000u),2));
AT(0x8002fec0u);W(0,R(0)<<0);
AT(0x8002fec4u);writemem(h,(R(3)+0x00000008u),R(2),2);T();
AT(0x8002fec8u);L(2,readmem(h,(R(5)+0x00000002u),2));
AT(0x8002feccu);W(0,R(0)<<0);
AT(0x8002fed0u);writemem(h,(R(3)+0x0000000au),R(2),2);T();
AT(0x8002fed4u);L(2,readmem(h,(R(6)+0x00000000u),2));
AT(0x8002fed8u);W(0,R(0)<<0);
AT(0x8002fedcu);writemem(h,(R(3)+0x00000010u),R(2),2);T();
AT(0x8002fee0u);L(2,readmem(h,(R(6)+0x00000002u),2));
AT(0x8002fee4u);W(0,R(0)<<0);
AT(0x8002fee8u);writemem(h,(R(3)+0x00000012u),R(2),2);T();
AT(0x8002feecu);L(2,readmem(h,(R(7)+0x00000000u),2));
AT(0x8002fef0u);W(0,R(0)<<0);
AT(0x8002fef4u);writemem(h,(R(3)+0x00000018u),R(2),2);T();
AT(0x8002fef8u);L(2,readmem(h,(R(7)+0x00000002u),2));
AT(0x8002fefcu);W(0,R(0)<<0);
AT(0x8002ff00u);writemem(h,(R(3)+0x0000001au),R(2),2);T();
AT(0x8002ff04u);L(2,readmem(h,(R(8)+0x00000000u),2));
AT(0x8002ff08u);W(0,R(0)<<0);
AT(0x8002ff0cu);writemem(h,(R(3)+0x00000020u),R(2),2);T();
AT(0x8002ff10u);L(2,readmem(h,(R(8)+0x00000002u),2));
AT(0x8002ff14u);W(0,R(0)<<0);
AT(0x8002ff18u);writemem(h,(R(3)+0x00000022u),R(2),2);T();
AT(0x8002ff1cu);L(2,readmem(h,(R(28)+0x000017f8u),1));
AT(0x8002ff20u);W(0,R(0)<<0);
AT(0x8002ff24u);writemem(h,(R(3)+0x00000004u),R(2),1);T();
AT(0x8002ff28u);W(2,0x800a0000u);
AT(0x8002ff2cu);L(2,readmem(h,(R(2)+0xffffe84du),1));
AT(0x8002ff30u);W(0,R(0)<<0);
AT(0x8002ff34u);writemem(h,(R(3)+0x00000005u),R(2),1);T();
AT(0x8002ff38u);W(2,0x800a0000u);
AT(0x8002ff3cu);L(2,readmem(h,(R(2)+0xffffe84eu),1));
AT(0x8002ff40u);W(6,0x00ff0000u);
AT(0x8002ff44u);writemem(h,(R(3)+0x00000006u),R(2),1);T();
AT(0x8002ff48u);L(2,readmem(h,(R(4)+0x00000000u),2));
AT(0x8002ff4cu);W(4,R(4)+0x00000002u);
AT(0x8002ff50u);writemem(h,(R(3)+0x00000016u),R(2),2);T();
AT(0x8002ff54u);L(2,readmem(h,(R(4)+0x00000000u),2));
AT(0x8002ff58u);W(4,R(4)+0x00000002u);
AT(0x8002ff5cu);writemem(h,(R(3)+0x0000000eu),R(2),2);T();
AT(0x8002ff60u);L(2,readmem(h,(R(4)+0x00000000u),1));
AT(0x8002ff64u);W(4,R(4)+0x00000002u);
AT(0x8002ff68u);writemem(h,(R(3)+0x0000001cu),R(2),1);T();
AT(0x8002ff6cu);writemem(h,(R(3)+0x0000000cu),R(2),1);T();
AT(0x8002ff70u);L(2,readmem(h,(R(4)+0x00000000u),1));
AT(0x8002ff74u);W(4,R(4)+0x00000002u);
AT(0x8002ff78u);writemem(h,(R(3)+0x00000024u),R(2),1);T();
AT(0x8002ff7cu);writemem(h,(R(3)+0x00000014u),R(2),1);T();
AT(0x8002ff80u);L(2,readmem(h,(R(4)+0x00000000u),1));
AT(0x8002ff84u);W(6,R(6)|0x0000ffffu);
AT(0x8002ff88u);writemem(h,(R(3)+0x00000015u),R(2),1);T();
AT(0x8002ff8cu);writemem(h,(R(3)+0x0000000du),R(2),1);T();
AT(0x8002ff90u);L(2,readmem(h,(R(4)+0x00000002u),1));
AT(0x8002ff94u);W(7,0xff000000u);
AT(0x8002ff98u);writemem(h,(R(3)+0x00000025u),R(2),1);T();
AT(0x8002ff9cu);writemem(h,(R(3)+0x0000001du),R(2),1);T();
AT(0x8002ffa0u);W(4,0x800a0000u);
AT(0x8002ffa4u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x8002ffa8u);L(5,readmem(h,(R(3)+0x00000000u),4));
AT(0x8002ffacu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002ffb0u);W(5,R(5)&R(7));
AT(0x8002ffb4u);W(2,R(2)&R(6));
AT(0x8002ffb8u);W(5,R(5)|R(2));
AT(0x8002ffbcu);writemem(h,(R(3)+0x00000000u),R(5),4);T();
AT(0x8002ffc0u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8002ffc4u);W(3,R(3)&R(6));
AT(0x8002ffc8u);W(2,R(2)&R(7));
AT(0x8002ffccu);W(2,R(2)|R(3));
AT(0x8002ffd0u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
h->pc=0x8002ffd4u;return 1;
}
case 0x80030024u:{
AT(0x80030024u);W(6,R(5)+R(0));
h->pc=0x80030028u;return 1;
}
case 0x80030064u:{
AT(0x80030064u);{uint32_t dest=((int32_t)(R(6))>=0)?0x80030070u:0x8003006cu;W(0,0x8003006cu);
AT(0x80030068u);W(2,R(0)+0x000000ffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030094u:{
AT(0x80030094u);W(1,0x80010000u);
AT(0x80030098u);W(1,R(1)+R(2));
AT(0x8003009cu);L(2,readmem(h,(R(1)+0x00001d58u),4));
AT(0x800300a0u);W(0,R(0)<<0);
AT(0x800300a4u);{uint32_t dest=R(2);W(0,0x800300acu);
AT(0x800300a8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800300d0u:{
AT(0x800300d0u);W(2,0x80100000u);
AT(0x800300d4u);L(2,readmem(h,(R(2)+0x00001008u),1));
AT(0x800300d8u);W(0,R(0)<<0);
AT(0x800300dcu);{uint32_t dest=(R(2)==R(0))?0x80030210u:0x800300e4u;W(0,0x800300e4u);
AT(0x800300e0u);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030108u:{
AT(0x80030108u);W(2,0x80100000u);
AT(0x8003010cu);L(2,readmem(h,(R(2)+0x0000100au),1));
AT(0x80030110u);W(0,R(0)<<0);
AT(0x80030114u);{uint32_t dest=(R(2)!=R(0))?0x80030210u:0x8003011cu;W(0,0x8003011cu);
AT(0x80030118u);W(2,R(6)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030140u:{
AT(0x80030140u);{uint32_t dest=0x800301a0u;W(0,0x80030148u);
AT(0x80030144u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030178u:{
AT(0x80030178u);W(2,R(16)<<1);
h->pc=0x8003017cu;return 1;
}
case 0x800301acu:{
AT(0x800301acu);{uint32_t dest=0x8003020cu;W(0,0x800301b4u);
AT(0x800301b0u);W(6,(int32_t)(R(2))>>16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800301fcu:{
AT(0x800301fcu);{uint32_t dest=0x80032dd4u;W(31,0x80030204u);
AT(0x80030200u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030224u:{
AT(0x80030224u);W(2,0x80150000u);
AT(0x80030228u);L(2,readmem(h,(R(2)+0x00006d9cu),4));
AT(0x8003022cu);W(29,R(29)+0xffffff58u);
AT(0x80030230u);writemem(h,(R(29)+0x000000a4u),R(31),4);T();
AT(0x80030234u);writemem(h,(R(29)+0x000000a0u),R(30),4);T();
AT(0x80030238u);writemem(h,(R(29)+0x0000009cu),R(23),4);T();
AT(0x8003023cu);writemem(h,(R(29)+0x00000098u),R(22),4);T();
AT(0x80030240u);writemem(h,(R(29)+0x00000094u),R(21),4);T();
AT(0x80030244u);writemem(h,(R(29)+0x00000090u),R(20),4);T();
AT(0x80030248u);writemem(h,(R(29)+0x0000008cu),R(19),4);T();
AT(0x8003024cu);writemem(h,(R(29)+0x00000088u),R(18),4);T();
AT(0x80030250u);writemem(h,(R(29)+0x00000084u),R(17),4);T();
AT(0x80030254u);writemem(h,(R(29)+0x00000080u),R(16),4);T();
AT(0x80030258u);writemem(h,(R(29)+0x00000048u),R(0),4);T();
AT(0x8003025cu);writemem(h,(R(28)+0x00001728u),R(0),4);T();
AT(0x80030260u);writemem(h,(R(28)+0x0000181cu),R(0),4);T();
AT(0x80030264u);{uint32_t dest=(R(2)==R(0))?0x800302a0u:0x8003026cu;W(0,0x8003026cu);
AT(0x80030268u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800302a0u:{
AT(0x800302a0u);W(15,0x80150000u);
AT(0x800302a4u);W(15,R(15)+0x00001348u);
AT(0x800302a8u);writemem(h,(R(29)+0x00000058u),R(15),4);T();
AT(0x800302acu);W(15,0x80100000u);
AT(0x800302b0u);W(15,R(15)+0x000010c8u);
AT(0x800302b4u);writemem(h,(R(29)+0x00000050u),R(15),4);T();
AT(0x800302b8u);L(2,(int16_t)readmem(h,(R(15)+0x00000000u),2));
AT(0x800302bcu);L(4,readmem(h,(R(15)+0x00000000u),2));
AT(0x800302c0u);{uint32_t dest=((int32_t)(R(2))<0)?0x80032018u:0x800302c8u;W(0,0x800302c8u);
AT(0x800302c4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030360u:{
AT(0x80030360u);{uint32_t dest=0x8002ffdcu;W(31,0x80030368u);
AT(0x80030364u);W(5,R(18)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003038cu:{
AT(0x8003038cu);W(2,R(3)+0xffffffffu);
AT(0x80030390u);L(3,readmem(h,(R(18)+0x0000002eu),1));
AT(0x80030394u);writemem(h,(R(18)+0x0000002fu),R(2),1);T();
AT(0x80030398u);L(2,(int16_t)readmem(h,(R(28)+0x000016f4u),2));
AT(0x8003039cu);W(0,R(0)<<0);
AT(0x800303a0u);W(2,(int32_t)(R(2))<(int32_t)(R(3)));
AT(0x800303a4u);{uint32_t dest=(R(2)==R(0))?0x800303d8u:0x800303acu;W(0,0x800303acu);
AT(0x800303a8u);W(4,R(18)+0x0000003cu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800303d8u:{
AT(0x800303d8u);L(3,readmem(h,(R(28)+0x000016f4u),2));
AT(0x800303dcu);L(15,readmem(h,(R(29)+0x00000048u),4));
AT(0x800303e0u);W(0,R(0)<<0);
AT(0x800303e4u);W(3,R(3)+R(15));
AT(0x800303e8u);writemem(h,(R(28)+0x000016f4u),R(3),2);T();
AT(0x800303ecu);W(3,R(3)<<16);
AT(0x800303f0u);L(2,readmem(h,(R(4)+0x00000000u),1));
AT(0x800303f4u);W(3,(int32_t)(R(3))>>16);
AT(0x800303f8u);md(h,R(3),R(2),1,0);
AT(0x800303fcu);W(15,h->lo);
AT(0x80030400u);W(2,(int32_t)(R(15))>>8);
AT(0x80030404u);writemem(h,(R(28)+0x000017f8u),R(2),1);T();
AT(0x80030408u);L(2,readmem(h,(R(4)+0x00000001u),1));
AT(0x8003040cu);W(0,R(0)<<0);
AT(0x80030410u);md(h,R(3),R(2),1,0);
AT(0x80030414u);W(15,h->lo);
AT(0x80030418u);W(2,(int32_t)(R(15))>>8);
AT(0x8003041cu);W(1,0x800a0000u);
AT(0x80030420u);writemem(h,(R(1)+0xffffe84du),R(2),1);T();
AT(0x80030424u);L(2,readmem(h,(R(4)+0x00000002u),1));
AT(0x80030428u);W(0,R(0)<<0);
AT(0x8003042cu);md(h,R(3),R(2),1,0);
AT(0x80030430u);W(15,h->lo);
AT(0x80030434u);W(2,(int32_t)(R(15))>>8);
AT(0x80030438u);W(1,0x800a0000u);
AT(0x8003043cu);writemem(h,(R(1)+0xffffe84eu),R(2),1);T();
AT(0x80030440u);W(2,R(2)&0x000000ffu);
AT(0x80030444u);W(2,R(2)<0x00000018u);
AT(0x80030448u);{uint32_t dest=(R(2)==R(0))?0x80030458u:0x80030450u;W(0,0x80030450u);
AT(0x8003044cu);W(2,R(0)+0x00000010u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030490u:{
AT(0x80030490u);L(3,readmem(h,(R(18)+0x00000064u),4));
AT(0x80030494u);W(0,R(0)<<0);
AT(0x80030498u);{uint32_t dest=(R(3)==R(0))?0x8003050cu:0x800304a0u;W(0,0x800304a0u);
AT(0x8003049cu);W(10,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003050cu:{
AT(0x8003050cu);W(17,R(10)+0xffffffffu);
h->pc=0x80030510u;return 1;
}
case 0x80030528u:{
AT(0x80030528u);W(6,R(8)<<3);
h->pc=0x8003052cu;return 1;
}
case 0x800305a4u:{
AT(0x800305a4u);W(17,R(4)+R(0));
AT(0x800305a8u);{uint32_t dest=((int32_t)(R(17))>=0)?0x80030520u:0x800305b0u;W(0,0x800305b0u);
AT(0x800305acu);W(4,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030654u:{
AT(0x80030654u);writemem(h,(R(5)+0x00000002u),R(3),2);T();
AT(0x80030658u);writemem(h,(R(6)+0x00000002u),R(4),2);T();
AT(0x8003065cu);W(6,R(6)+0x00000008u);
AT(0x80030660u);W(17,R(17)+0x00000001u);
AT(0x80030664u);W(2,(int32_t)(R(17))<4);
AT(0x80030668u);{uint32_t dest=(R(2)!=R(0))?0x80030654u:0x80030670u;W(0,0x80030670u);
AT(0x8003066cu);W(5,R(5)+0x00000008u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030820u:{
AT(0x80030820u);L(3,(int16_t)readmem(h,(R(5)+0x00000004u),2));
AT(0x80030824u);L(2,readmem(h,(R(28)+0x0000154cu),4));
AT(0x80030828u);W(0,R(0)<<0);
AT(0x8003082cu);W(2,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80030830u);{uint32_t dest=(R(2)==R(0))?0x8003083cu:0x80030838u;W(0,0x80030838u);
AT(0x80030834u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003086cu:{
AT(0x8003086cu);L(15,readmem(h,(R(29)+0x00000058u),4));
AT(0x80030870u);W(0,R(0)<<0);
AT(0x80030874u);L(2,(int8_t)readmem(h,(R(15)+0x00000000u),1));
AT(0x80030878u);W(0,R(0)<<0);
AT(0x8003087cu);{uint32_t dest=(R(2)==R(0))?0x80030bb8u:0x80030884u;W(0,0x80030884u);
AT(0x80030880u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800308b4u:{
AT(0x800308b4u);L(3,(int8_t)readmem(h,(R(18)+0x00000025u),1));
AT(0x800308b8u);W(2,0x1f800000u);
AT(0x800308bcu);L(2,readmem(h,(R(2)+0x00000140u),4));
AT(0x800308c0u);W(0,R(0)<<0);
AT(0x800308c4u);{uint32_t dest=(R(3)==R(2))?0x800308dcu:0x800308ccu;W(0,0x800308ccu);
AT(0x800308c8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030924u:{
AT(0x80030924u);W(2,0x1f800000u);
AT(0x80030928u);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x8003092cu);W(0,R(0)<<0);
AT(0x80030930u);W(2,R(2)&0x00000011u);
AT(0x80030934u);{uint32_t dest=(R(2)==R(0))?0x80030b70u:0x8003093cu;W(0,0x8003093cu);
AT(0x80030938u);W(15,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030a10u:{
AT(0x80030a10u);L(3,readmem(h,(R(19)+0x00000002u),2));
AT(0x80030a14u);W(2,0x800a0000u);
AT(0x80030a18u);L(2,readmem(h,(R(2)+0xffffe8c6u),2));
AT(0x80030a1cu);W(0,R(0)<<0);
AT(0x80030a20u);W(3,R(3)-R(2));
AT(0x80030a24u);writemem(h,(R(16)+0x0000000au),R(3),2);T();
AT(0x80030a28u);writemem(h,(R(16)+0x00000002u),R(3),2);T();
h->pc=0x80030a2cu;return 1;
}
case 0x80030b70u:{
AT(0x80030b70u);W(19,R(19)+0x00000008u);
AT(0x80030b74u);W(17,R(17)+0x00000004u);
AT(0x80030b78u);W(2,0x1f800000u);
AT(0x80030b7cu);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x80030b80u);W(3,0x1f800000u);
AT(0x80030b84u);L(3,readmem(h,(R(3)+0x00000130u),4));
AT(0x80030b88u);W(2,R(2)>>1);
AT(0x80030b8cu);W(3,R(3)>>1);
AT(0x80030b90u);W(1,0x1f800000u);
AT(0x80030b94u);writemem(h,(R(1)+0x0000012cu),R(2),4);T();
AT(0x80030b98u);W(2,R(30)+0x00000010u);
AT(0x80030b9cu);W(2,(int32_t)(R(17))<(int32_t)(R(2)));
AT(0x80030ba0u);W(1,0x1f800000u);
AT(0x80030ba4u);writemem(h,(R(1)+0x00000130u),R(3),4);T();
AT(0x80030ba8u);{uint32_t dest=(R(2)!=R(0))?0x80030924u:0x80030bb0u;W(0,0x80030bb0u);
AT(0x80030bacu);W(18,R(18)+0x00000004u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030bf8u:{
AT(0x80030bf8u);W(3,0x80100000u);
AT(0x80030bfcu);W(3,R(3)+0x00001d90u);
AT(0x80030c00u);W(2,R(4)<<2);
AT(0x80030c04u);W(2,R(2)+R(4));
AT(0x80030c08u);W(2,R(2)<<2);
AT(0x80030c0cu);W(2,R(2)+R(3));
h->pc=0x80030c10u;return 1;
}
case 0x80030cb8u:{
AT(0x80030cb8u);writemem(h,(R(5)+0x00000000u),R(2),4);T();
AT(0x80030cbcu);L(3,readmem(h,(R(28)+0x00001564u),4));
AT(0x80030cc0u);W(0,R(0)<<0);
AT(0x80030cc4u);L(2,readmem(h,(R(3)+0x00000008u),2));
AT(0x80030cc8u);W(1,0x1f800000u);
AT(0x80030cccu);writemem(h,(R(1)+0x00000118u),R(2),2);T();
AT(0x80030cd0u);L(2,readmem(h,(R(3)+0x00000006u),2));
AT(0x80030cd4u);W(1,0x1f800000u);
AT(0x80030cd8u);writemem(h,(R(1)+0x0000011au),R(2),2);T();
AT(0x80030cdcu);L(2,readmem(h,(R(3)+0x0000000au),2));
AT(0x80030ce0u);W(1,0x1f800000u);
AT(0x80030ce4u);writemem(h,(R(1)+0x00000114u),R(2),1);T();
AT(0x80030ce8u);L(5,readmem(h,(R(3)+0x0000000cu),2));
AT(0x80030cecu);W(2,0x1f800000u);
AT(0x80030cf0u);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x80030cf4u);W(3,0x1f800000u);
AT(0x80030cf8u);L(3,readmem(h,(R(3)+0x00000004u),4));
AT(0x80030cfcu);W(1,0x1f800000u);
AT(0x80030d00u);writemem(h,(R(1)+0x00000028u),R(2),4);T();
AT(0x80030d04u);W(1,0x1f800000u);
AT(0x80030d08u);writemem(h,(R(1)+0x0000002cu),R(3),4);T();
AT(0x80030d0cu);W(4,0x1f800000u);
AT(0x80030d10u);L(4,readmem(h,(R(4)+0x00000010u),4));
AT(0x80030d14u);W(3,0x1f800000u);
AT(0x80030d18u);L(3,readmem(h,(R(3)+0x00000028u),4));
AT(0x80030d1cu);W(2,R(0)+0x0000003fu);
AT(0x80030d20u);W(1,0x1f800000u);
AT(0x80030d24u);writemem(h,(R(1)+0x00000116u),R(2),1);T();
AT(0x80030d28u);W(1,0x1f800000u);
AT(0x80030d2cu);writemem(h,(R(1)+0x00000117u),R(2),1);T();
AT(0x80030d30u);W(2,R(4)-R(3));
AT(0x80030d34u);W(1,0x1f800000u);
AT(0x80030d38u);writemem(h,(R(1)+0x00000115u),R(5),1);T();
AT(0x80030d3cu);W(1,0x1f800000u);
AT(0x80030d40u);writemem(h,(R(1)+0x00000040u),R(2),4);T();
AT(0x80030d44u);{uint32_t dest=((int32_t)(R(2))<=0)?0x80030d64u:0x80030d4cu;W(0,0x80030d4cu);
AT(0x80030d48u);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030d88u:{
AT(0x80030d88u);W(1,R(0)+0xffffffffu);
AT(0x80030d8cu);{uint32_t dest=(R(5)!=R(1))?0x80030da0u:0x80030d94u;W(0,0x80030d94u);
AT(0x80030d90u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030dd4u:{
AT(0x80030dd4u);W(2,R(2)+R(5));
AT(0x80030dd8u);W(1,0x1f800000u);
AT(0x80030ddcu);writemem(h,(R(1)+0x00000044u),R(2),4);T();
h->pc=0x80030de0u;return 1;
}
case 0x80030e08u:{
AT(0x80030e08u);{uint32_t dest=(R(3)!=R(1))?0x80030e14u:0x80030e10u;W(0,0x80030e10u);
AT(0x80030e0cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030e80u:{
AT(0x80030e80u);W(3,0x1f800000u);
AT(0x80030e84u);L(3,readmem(h,(R(3)+0x00000048u),4));
AT(0x80030e88u);W(5,0x1f800000u);
AT(0x80030e8cu);L(5,readmem(h,(R(5)+0x00000138u),4));
AT(0x80030e90u);W(0,R(0)<<0);
AT(0x80030e94u);md(h,R(3),R(5),1,1);
AT(0x80030e98u);{uint32_t dest=(R(5)!=R(0))?0x80030ea4u:0x80030ea0u;W(0,0x80030ea0u);
AT(0x80030e9cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80030eb8u:{
AT(0x80030eb8u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80030ebcu;return 1;
}
case 0x80030f14u:{
AT(0x80030f14u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x80030f18u;return 1;
}
case 0x80030f30u:{
AT(0x80030f30u);W(2,h->lo);
AT(0x80030f34u);W(1,0x1f800000u);
AT(0x80030f38u);writemem(h,(R(1)+0x00000124u),R(0),4);T();
AT(0x80030f3cu);W(1,0x1f800000u);
AT(0x80030f40u);writemem(h,(R(1)+0x0000004cu),R(2),4);T();
AT(0x80030f44u);{uint32_t dest=(R(5)==R(0))?0x800314a8u:0x80030f4cu;W(0,0x80030f4cu);
AT(0x80030f48u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003103cu:{
AT(0x8003103cu);W(3,0x1f800000u);
AT(0x80031040u);L(3,readmem(h,(R(3)+0x00000070u),4));
AT(0x80031044u);W(4,0x1f800000u);
AT(0x80031048u);L(4,readmem(h,(R(4)+0x00000134u),4));
AT(0x8003104cu);W(0,R(0)<<0);
AT(0x80031050u);md(h,R(3),R(4),1,1);
AT(0x80031054u);{uint32_t dest=(R(4)!=R(0))?0x80031060u:0x8003105cu;W(0,0x8003105cu);
AT(0x80031058u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031074u:{
AT(0x80031074u);stop(h,"unsupported trap",0x0006000du);return 1;
h->pc=0x80031078u;return 1;
}
case 0x800310c8u:{
AT(0x800310c8u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x800310ccu;return 1;
}
case 0x800310e4u:{
AT(0x800310e4u);W(2,h->lo);
AT(0x800310e8u);W(4,0x1f800000u);
AT(0x800310ecu);L(4,readmem(h,(R(4)+0x00000038u),4));
AT(0x800310f0u);W(3,0x1f800000u);
AT(0x800310f4u);L(3,readmem(h,(R(3)+0x00000028u),4));
AT(0x800310f8u);W(5,0x1f800000u);
AT(0x800310fcu);L(5,readmem(h,(R(5)+0x00000020u),4));
AT(0x80031100u);W(6,0x1f800000u);
AT(0x80031104u);L(6,readmem(h,(R(6)+0x00000024u),4));
AT(0x80031108u);W(1,0x1f800000u);
AT(0x8003110cu);writemem(h,(R(1)+0x00000058u),R(5),4);T();
AT(0x80031110u);W(1,0x1f800000u);
AT(0x80031114u);writemem(h,(R(1)+0x0000005cu),R(6),4);T();
AT(0x80031118u);W(4,R(4)-R(3));
AT(0x8003111cu);W(1,0x1f800000u);
AT(0x80031120u);writemem(h,(R(1)+0x00000078u),R(4),4);T();
AT(0x80031124u);W(1,0x1f800000u);
AT(0x80031128u);writemem(h,(R(1)+0x00000074u),R(2),4);T();
AT(0x8003112cu);{uint32_t dest=((int32_t)(R(4))<=0)?0x8003114cu:0x80031134u;W(0,0x80031134u);
AT(0x80031130u);W(2,R(4)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031170u:{
AT(0x80031170u);W(1,R(0)+0xffffffffu);
AT(0x80031174u);{uint32_t dest=(R(5)!=R(1))?0x80031188u:0x8003117cu;W(0,0x8003117cu);
AT(0x80031178u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800311bcu:{
AT(0x800311bcu);W(2,R(2)+R(5));
AT(0x800311c0u);W(1,0x1f800000u);
AT(0x800311c4u);writemem(h,(R(1)+0x0000007cu),R(2),4);T();
h->pc=0x800311c8u;return 1;
}
case 0x800311f0u:{
AT(0x800311f0u);{uint32_t dest=(R(2)!=R(1))?0x800311fcu:0x800311f8u;W(0,0x800311f8u);
AT(0x800311f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003125cu:{
AT(0x8003125cu);W(2,0x1f800000u);
AT(0x80031260u);L(2,readmem(h,(R(2)+0x00000058u),4));
AT(0x80031264u);W(3,0x1f800000u);
AT(0x80031268u);L(3,readmem(h,(R(3)+0x0000005cu),4));
AT(0x8003126cu);W(1,0x1f800000u);
AT(0x80031270u);writemem(h,(R(1)+0x00000050u),R(2),4);T();
AT(0x80031274u);W(1,0x1f800000u);
AT(0x80031278u);writemem(h,(R(1)+0x00000054u),R(3),4);T();
AT(0x8003127cu);W(3,0x1f800000u);
AT(0x80031280u);L(3,readmem(h,(R(3)+0x00000068u),4));
AT(0x80031284u);W(4,0x1f800000u);
AT(0x80031288u);L(4,readmem(h,(R(4)+0x0000006cu),4));
AT(0x8003128cu);W(1,0x1f800000u);
AT(0x80031290u);writemem(h,(R(1)+0x00000060u),R(3),4);T();
AT(0x80031294u);W(1,0x1f800000u);
AT(0x80031298u);writemem(h,(R(1)+0x00000064u),R(4),4);T();
AT(0x8003129cu);W(5,0x1f800000u);
AT(0x800312a0u);L(5,readmem(h,(R(5)+0x00000058u),4));
AT(0x800312a4u);W(2,0x1f800000u);
AT(0x800312a8u);L(2,readmem(h,(R(2)+0x00000070u),4));
AT(0x800312acu);W(4,0x1f800000u);
AT(0x800312b0u);L(4,readmem(h,(R(4)+0x0000005cu),4));
AT(0x800312b4u);W(3,0x1f800000u);
AT(0x800312b8u);L(3,readmem(h,(R(3)+0x00000068u),4));
AT(0x800312bcu);W(5,R(5)+R(2));
AT(0x800312c0u);W(2,0x1f800000u);
AT(0x800312c4u);L(2,readmem(h,(R(2)+0x00000074u),4));
AT(0x800312c8u);W(10,0x1f800000u);
AT(0x800312ccu);L(10,(int16_t)readmem(h,(R(10)+0x00000052u),2));
AT(0x800312d0u);W(4,R(4)+R(2));
AT(0x800312d4u);W(2,0x1f800000u);
AT(0x800312d8u);L(2,readmem(h,(R(2)+0x00000078u),4));
AT(0x800312dcu);W(7,R(5)>>16);
AT(0x800312e0u);W(1,0x1f800000u);
AT(0x800312e4u);writemem(h,(R(1)+0x00000058u),R(5),4);T();
AT(0x800312e8u);W(3,R(3)+R(2));
AT(0x800312ecu);W(8,R(3)>>16);
AT(0x800312f0u);W(1,0x1f800000u);
AT(0x800312f4u);writemem(h,(R(1)+0x00000068u),R(3),4);T();
AT(0x800312f8u);W(3,0x1f800000u);
AT(0x800312fcu);L(3,readmem(h,(R(3)+0x0000006cu),4));
AT(0x80031300u);W(2,0x1f800000u);
AT(0x80031304u);L(2,readmem(h,(R(2)+0x0000007cu),4));
AT(0x80031308u);W(6,R(4)>>16);
AT(0x8003130cu);W(1,0x1f800000u);
AT(0x80031310u);writemem(h,(R(1)+0x0000005cu),R(4),4);T();
AT(0x80031314u);W(3,R(3)+R(2));
AT(0x80031318u);W(2,R(10)+R(0));
AT(0x8003131cu);W(1,0x1f800000u);
AT(0x80031320u);writemem(h,(R(1)+0x0000006cu),R(3),4);T();
AT(0x80031324u);writemem(h,(R(22)+0x00000000u),R(2),2);T();
AT(0x80031328u);writemem(h,(R(16)+0x00000000u),R(2),2);T();
AT(0x8003132cu);W(9,0x1f800000u);
AT(0x80031330u);L(9,(int16_t)readmem(h,(R(9)+0x00000056u),2));
AT(0x80031334u);W(4,0x1f800000u);
AT(0x80031338u);L(4,readmem(h,(R(4)+0x00000062u),2));
AT(0x8003133cu);W(5,0x1f800000u);
AT(0x80031340u);L(5,readmem(h,(R(5)+0x00000066u),2));
AT(0x80031344u);W(2,R(9)+R(0));
AT(0x80031348u);writemem(h,(R(22)+0x00000004u),R(2),2);T();
AT(0x8003134cu);writemem(h,(R(16)+0x00000004u),R(2),2);T();
AT(0x80031350u);writemem(h,(R(22)+0x00000008u),R(7),2);T();
AT(0x80031354u);writemem(h,(R(16)+0x00000008u),R(7),2);T();
AT(0x80031358u);writemem(h,(R(22)+0x0000000cu),R(6),2);T();
AT(0x8003135cu);writemem(h,(R(16)+0x0000000cu),R(6),2);T();
AT(0x80031360u);writemem(h,(R(22)+0x00000010u),R(4),2);T();
AT(0x80031364u);writemem(h,(R(16)+0x00000010u),R(4),2);T();
AT(0x80031368u);writemem(h,(R(22)+0x00000014u),R(5),2);T();
AT(0x8003136cu);writemem(h,(R(16)+0x00000014u),R(5),2);T();
AT(0x80031370u);writemem(h,(R(22)+0x00000018u),R(8),2);T();
AT(0x80031374u);writemem(h,(R(16)+0x00000018u),R(8),2);T();
AT(0x80031378u);L(2,readmem(h,(R(28)+0x00001550u),4));
AT(0x8003137cu);W(3,R(3)>>16);
AT(0x80031380u);writemem(h,(R(22)+0x0000001cu),R(3),2);T();
AT(0x80031384u);{uint32_t dest=((int32_t)(R(2))<0)?0x800313e0u:0x8003138cu;W(0,0x8003138cu);
AT(0x80031388u);writemem(h,(R(16)+0x0000001cu),R(3),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800313a4u:{
AT(0x800313a4u);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x800313a8u);{uint32_t dest=(R(3)==R(0))?0x800313e0u:0x800313b0u;W(0,0x800313b0u);
AT(0x800313acu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031408u:{
AT(0x80031408u);L(2,(int16_t)readmem(h,(R(17)+0xfffffffcu),2));
AT(0x8003140cu);W(0,R(0)<<0);
AT(0x80031410u);{uint32_t dest=((int32_t)(R(2))>=0)?0x8003141cu:0x80031418u;W(0,0x80031418u);
AT(0x80031414u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031458u:{
AT(0x80031458u);W(2,0x1f800000u);
AT(0x8003145cu);L(2,readmem(h,(R(2)+0x00000120u),4));
AT(0x80031460u);W(3,0x1f800000u);
AT(0x80031464u);L(3,readmem(h,(R(3)+0x00000134u),4));
AT(0x80031468u);W(2,R(2)+0x00000001u);
AT(0x8003146cu);W(1,0x1f800000u);
AT(0x80031470u);writemem(h,(R(1)+0x00000120u),R(2),4);T();
AT(0x80031474u);W(2,R(2)<R(3));
AT(0x80031478u);{uint32_t dest=(R(2)!=R(0))?0x8003125cu:0x80031480u;W(0,0x80031480u);
AT(0x8003147cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800314f0u:{
AT(0x800314f0u);W(2,0x1f800000u);
AT(0x800314f4u);L(2,readmem(h,(R(2)+0x0000012cu),4));
AT(0x800314f8u);W(0,R(0)<<0);
AT(0x800314fcu);W(2,R(2)&0x00000011u);
AT(0x80031500u);{uint32_t dest=(R(2)==R(0))?0x80031f48u:0x80031508u;W(0,0x80031508u);
AT(0x80031504u);W(15,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031578u:{
AT(0x80031578u);W(2,0x1f800000u);
AT(0x8003157cu);L(2,readmem(h,(R(2)+0x00000134u),4));
h->pc=0x80031580u;return 1;
}
case 0x800315f8u:{
AT(0x800315f8u);stop(h,"unsupported trap",0x0007000du);return 1;
h->pc=0x800315fcu;return 1;
}
case 0x80031614u:{
AT(0x80031614u);W(2,h->lo);
AT(0x80031618u);W(1,0x1f800000u);
AT(0x8003161cu);writemem(h,(R(1)+0x00000040u),R(2),4);T();
AT(0x80031620u);L(3,readmem(h,(R(20)+0x00000000u),4));
AT(0x80031624u);L(2,readmem(h,(R(19)+0x00000000u),4));
AT(0x80031628u);W(3,R(3)<<3);
AT(0x8003162cu);W(3,R(3)+R(21));
AT(0x80031630u);W(2,R(2)<<3);
AT(0x80031634u);W(2,R(2)+R(21));
AT(0x80031638u);L(3,readmem(h,(R(3)+0x00000004u),4));
AT(0x8003163cu);L(2,readmem(h,(R(2)+0x00000004u),4));
AT(0x80031640u);W(0,R(0)<<0);
AT(0x80031644u);W(2,R(3)-R(2));
AT(0x80031648u);W(1,0x1f800000u);
AT(0x8003164cu);writemem(h,(R(1)+0x00000044u),R(2),4);T();
AT(0x80031650u);{uint32_t dest=((int32_t)(R(2))<=0)?0x80031664u:0x80031658u;W(0,0x80031658u);
AT(0x80031654u);W(2,R(2)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031680u:{
AT(0x80031680u);W(1,R(0)+0xffffffffu);
AT(0x80031684u);{uint32_t dest=(R(4)!=R(1))?0x80031698u:0x8003168cu;W(0,0x8003168cu);
AT(0x80031688u);W(1,0x80000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800316dcu:{
AT(0x800316dcu);L(3,(int8_t)readmem(h,(R(2)+0x00000026u),1));
AT(0x800316e0u);W(0,R(0)<<0);
AT(0x800316e4u);{uint32_t dest=((int32_t)(R(3))>=0)?0x80031708u:0x800316ecu;W(0,0x800316ecu);
AT(0x800316e8u);W(2,R(3)<<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031794u:{
AT(0x80031794u);L(2,readmem(h,(R(28)+0x00001550u),4));
AT(0x80031798u);L(3,readmem(h,(R(28)+0x00001554u),4));
h->pc=0x8003179cu;return 1;
}
case 0x8003183cu:{
AT(0x8003183cu);W(3,0x1f800000u);
AT(0x80031840u);L(3,readmem(h,(R(3)+0x00000028u),4));
AT(0x80031844u);W(5,0x1f800000u);
AT(0x80031848u);L(5,readmem(h,(R(5)+0x0000002cu),4));
AT(0x8003184cu);W(1,0x1f800000u);
AT(0x80031850u);writemem(h,(R(1)+0x00000020u),R(3),4);T();
AT(0x80031854u);W(1,0x1f800000u);
AT(0x80031858u);writemem(h,(R(1)+0x00000024u),R(5),4);T();
AT(0x8003185cu);W(4,0x1f800000u);
AT(0x80031860u);L(4,readmem(h,(R(4)+0x00000028u),4));
AT(0x80031864u);W(2,0x1f800000u);
AT(0x80031868u);L(2,readmem(h,(R(2)+0x00000040u),4));
AT(0x8003186cu);W(3,0x1f800000u);
AT(0x80031870u);L(3,readmem(h,(R(3)+0x00000044u),4));
AT(0x80031874u);W(4,R(4)+R(2));
AT(0x80031878u);W(2,0x1f800000u);
AT(0x8003187cu);L(2,readmem(h,(R(2)+0x0000002cu),4));
AT(0x80031880u);W(5,R(4)>>16);
AT(0x80031884u);W(1,0x1f800000u);
AT(0x80031888u);writemem(h,(R(1)+0x00000028u),R(4),4);T();
AT(0x8003188cu);W(4,0x1f800000u);
AT(0x80031890u);L(4,(int16_t)readmem(h,(R(4)+0x00000022u),2));
AT(0x80031894u);W(2,R(2)+R(3));
AT(0x80031898u);W(3,0x1f800000u);
AT(0x8003189cu);L(3,(int16_t)readmem(h,(R(3)+0x00000026u),2));
AT(0x800318a0u);W(6,R(2)>>16);
AT(0x800318a4u);W(1,0x1f800000u);
AT(0x800318a8u);writemem(h,(R(1)+0x0000002cu),R(2),4);T();
AT(0x800318acu);W(2,R(4)+R(0));
AT(0x800318b0u);writemem(h,(R(16)+0x00000000u),R(2),2);T();
AT(0x800318b4u);writemem(h,(R(16)+0x00000010u),R(2),2);T();
AT(0x800318b8u);writemem(h,(R(16)+0x00000008u),R(5),2);T();
AT(0x800318bcu);writemem(h,(R(16)+0x00000018u),R(5),2);T();
AT(0x800318c0u);writemem(h,(R(16)+0x0000000cu),R(6),2);T();
AT(0x800318c4u);writemem(h,(R(16)+0x0000001cu),R(6),2);T();
AT(0x800318c8u);W(2,R(3)+R(0));
AT(0x800318ccu);writemem(h,(R(16)+0x00000004u),R(2),2);T();
AT(0x800318d0u);writemem(h,(R(16)+0x00000014u),R(2),2);T();
AT(0x800318d4u);W(2,R(3)+R(0));
AT(0x800318d8u);{uint32_t dest=((int32_t)(R(2))<=0)?0x800318f8u:0x800318e0u;W(0,0x800318e0u);
AT(0x800318dcu);W(2,R(2)+0x000002d0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800318f8u:{
AT(0x800318f8u);W(4,R(16)+R(0));
AT(0x800318fcu);W(6,0x1f800000u);
AT(0x80031900u);W(6,R(6)+0x0000011cu);
AT(0x80031904u);{uint32_t dest=0x80032610u;W(31,0x8003190cu);
AT(0x80031908u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003199cu:{
AT(0x8003199cu);L(2,readmem(h,(R(28)+0x00001560u),4));
AT(0x800319a0u);W(0,R(0)<<0);
AT(0x800319a4u);{uint32_t dest=(R(2)==R(0))?0x80031b04u:0x800319acu;W(0,0x800319acu);
AT(0x800319a8u);W(2,(int32_t)(R(2))>>2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031a0cu:{
AT(0x80031a0cu);W(3,0x1f800000u);
AT(0x80031a10u);L(3,readmem(h,(R(3)+0x00000028u),4));
AT(0x80031a14u);W(5,0x1f800000u);
AT(0x80031a18u);L(5,readmem(h,(R(5)+0x0000002cu),4));
AT(0x80031a1cu);W(1,0x1f800000u);
AT(0x80031a20u);writemem(h,(R(1)+0x00000020u),R(3),4);T();
AT(0x80031a24u);W(1,0x1f800000u);
AT(0x80031a28u);writemem(h,(R(1)+0x00000024u),R(5),4);T();
AT(0x80031a2cu);W(4,0x1f800000u);
AT(0x80031a30u);L(4,readmem(h,(R(4)+0x00000028u),4));
AT(0x80031a34u);W(2,0x1f800000u);
AT(0x80031a38u);L(2,readmem(h,(R(2)+0x00000040u),4));
AT(0x80031a3cu);W(3,0x1f800000u);
AT(0x80031a40u);L(3,readmem(h,(R(3)+0x00000044u),4));
AT(0x80031a44u);W(4,R(4)+R(2));
AT(0x80031a48u);W(2,0x1f800000u);
AT(0x80031a4cu);L(2,readmem(h,(R(2)+0x0000002cu),4));
AT(0x80031a50u);W(5,R(4)>>16);
AT(0x80031a54u);W(1,0x1f800000u);
AT(0x80031a58u);writemem(h,(R(1)+0x00000028u),R(4),4);T();
AT(0x80031a5cu);W(4,0x1f800000u);
AT(0x80031a60u);L(4,(int16_t)readmem(h,(R(4)+0x00000022u),2));
AT(0x80031a64u);W(2,R(2)+R(3));
AT(0x80031a68u);W(3,0x1f800000u);
AT(0x80031a6cu);L(3,(int16_t)readmem(h,(R(3)+0x00000026u),2));
AT(0x80031a70u);W(6,R(2)>>16);
AT(0x80031a74u);W(1,0x1f800000u);
AT(0x80031a78u);writemem(h,(R(1)+0x0000002cu),R(2),4);T();
AT(0x80031a7cu);W(2,R(4)+R(0));
AT(0x80031a80u);writemem(h,(R(16)+0x00000000u),R(2),2);T();
AT(0x80031a84u);writemem(h,(R(16)+0x00000010u),R(2),2);T();
AT(0x80031a88u);writemem(h,(R(16)+0x00000008u),R(5),2);T();
AT(0x80031a8cu);writemem(h,(R(16)+0x00000018u),R(5),2);T();
AT(0x80031a90u);writemem(h,(R(16)+0x0000000cu),R(6),2);T();
AT(0x80031a94u);writemem(h,(R(16)+0x0000001cu),R(6),2);T();
AT(0x80031a98u);W(2,R(3)+R(0));
AT(0x80031a9cu);writemem(h,(R(16)+0x00000004u),R(2),2);T();
AT(0x80031aa0u);writemem(h,(R(16)+0x00000014u),R(2),2);T();
AT(0x80031aa4u);W(2,R(3)+R(0));
AT(0x80031aa8u);{uint32_t dest=((int32_t)(R(2))<=0)?0x80031ac8u:0x80031ab0u;W(0,0x80031ab0u);
AT(0x80031aacu);W(2,R(2)+0x000002d0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031ac8u:{
AT(0x80031ac8u);W(4,R(16)+R(0));
AT(0x80031accu);W(6,0x1f800000u);
AT(0x80031ad0u);W(6,R(6)+0x0000011cu);
AT(0x80031ad4u);{uint32_t dest=0x80032610u;W(31,0x80031adcu);
AT(0x80031ad8u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031b2cu:{
AT(0x80031b2cu);W(2,0x80100000u);
AT(0x80031b30u);W(2,R(2)+0x00001038u);
AT(0x80031b34u);W(3,R(3)<<1);
AT(0x80031b38u);W(2,R(2)-R(3));
AT(0x80031b3cu);L(3,(int16_t)readmem(h,(R(2)+0x00000000u),2));
AT(0x80031b40u);W(0,R(0)<<0);
AT(0x80031b44u);W(2,R(3)<<2);
h->pc=0x80031b48u;return 1;
}
case 0x80031c58u:{
AT(0x80031c58u);W(3,0x1f800000u);
AT(0x80031c5cu);L(3,readmem(h,(R(3)+0x00000028u),4));
AT(0x80031c60u);W(5,0x1f800000u);
AT(0x80031c64u);L(5,readmem(h,(R(5)+0x0000002cu),4));
AT(0x80031c68u);W(1,0x1f800000u);
AT(0x80031c6cu);writemem(h,(R(1)+0x00000020u),R(3),4);T();
AT(0x80031c70u);W(1,0x1f800000u);
AT(0x80031c74u);writemem(h,(R(1)+0x00000024u),R(5),4);T();
AT(0x80031c78u);W(4,0x1f800000u);
AT(0x80031c7cu);L(4,readmem(h,(R(4)+0x00000028u),4));
AT(0x80031c80u);W(2,0x1f800000u);
AT(0x80031c84u);L(2,readmem(h,(R(2)+0x00000040u),4));
AT(0x80031c88u);W(3,0x1f800000u);
AT(0x80031c8cu);L(3,readmem(h,(R(3)+0x00000044u),4));
AT(0x80031c90u);W(4,R(4)+R(2));
AT(0x80031c94u);W(2,0x1f800000u);
AT(0x80031c98u);L(2,readmem(h,(R(2)+0x0000002cu),4));
AT(0x80031c9cu);W(5,R(4)>>16);
AT(0x80031ca0u);W(1,0x1f800000u);
AT(0x80031ca4u);writemem(h,(R(1)+0x00000028u),R(4),4);T();
AT(0x80031ca8u);W(4,0x1f800000u);
AT(0x80031cacu);L(4,(int16_t)readmem(h,(R(4)+0x00000022u),2));
AT(0x80031cb0u);W(2,R(2)+R(3));
AT(0x80031cb4u);W(3,0x1f800000u);
AT(0x80031cb8u);L(3,(int16_t)readmem(h,(R(3)+0x00000026u),2));
AT(0x80031cbcu);W(6,R(2)>>16);
AT(0x80031cc0u);W(1,0x1f800000u);
AT(0x80031cc4u);writemem(h,(R(1)+0x0000002cu),R(2),4);T();
AT(0x80031cc8u);W(2,R(4)+R(0));
AT(0x80031cccu);writemem(h,(R(16)+0x00000000u),R(2),2);T();
AT(0x80031cd0u);writemem(h,(R(16)+0x00000010u),R(2),2);T();
AT(0x80031cd4u);writemem(h,(R(16)+0x00000008u),R(5),2);T();
AT(0x80031cd8u);writemem(h,(R(16)+0x00000018u),R(5),2);T();
AT(0x80031cdcu);writemem(h,(R(16)+0x0000000cu),R(6),2);T();
AT(0x80031ce0u);writemem(h,(R(16)+0x0000001cu),R(6),2);T();
AT(0x80031ce4u);W(2,R(3)+R(0));
AT(0x80031ce8u);writemem(h,(R(16)+0x00000004u),R(2),2);T();
AT(0x80031cecu);writemem(h,(R(16)+0x00000014u),R(2),2);T();
AT(0x80031cf0u);W(2,R(3)+R(0));
AT(0x80031cf4u);{uint32_t dest=((int32_t)(R(2))<=0)?0x80031d14u:0x80031cfcu;W(0,0x80031cfcu);
AT(0x80031cf8u);W(2,R(2)+0x000002d0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031d14u:{
AT(0x80031d14u);W(4,R(16)+R(0));
AT(0x80031d18u);W(6,0x1f800000u);
AT(0x80031d1cu);W(6,R(6)+0x0000011cu);
AT(0x80031d20u);{uint32_t dest=0x80032610u;W(31,0x80031d28u);
AT(0x80031d24u);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031db8u:{
AT(0x80031db8u);L(5,readmem(h,(R(28)+0x00001560u),4));
AT(0x80031dbcu);W(0,R(0)<<0);
AT(0x80031dc0u);{uint32_t dest=(R(5)==R(0))?0x80031f48u:0x80031dc8u;W(0,0x80031dc8u);
AT(0x80031dc4u);W(2,(int32_t)(R(5))>>2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031e50u:{
AT(0x80031e50u);W(3,0x1f800000u);
AT(0x80031e54u);L(3,readmem(h,(R(3)+0x00000028u),4));
AT(0x80031e58u);W(5,0x1f800000u);
AT(0x80031e5cu);L(5,readmem(h,(R(5)+0x0000002cu),4));
AT(0x80031e60u);W(1,0x1f800000u);
AT(0x80031e64u);writemem(h,(R(1)+0x00000020u),R(3),4);T();
AT(0x80031e68u);W(1,0x1f800000u);
AT(0x80031e6cu);writemem(h,(R(1)+0x00000024u),R(5),4);T();
AT(0x80031e70u);W(4,0x1f800000u);
AT(0x80031e74u);L(4,readmem(h,(R(4)+0x00000028u),4));
AT(0x80031e78u);W(2,0x1f800000u);
AT(0x80031e7cu);L(2,readmem(h,(R(2)+0x00000040u),4));
AT(0x80031e80u);W(3,0x1f800000u);
AT(0x80031e84u);L(3,readmem(h,(R(3)+0x00000044u),4));
AT(0x80031e88u);W(4,R(4)+R(2));
AT(0x80031e8cu);W(2,0x1f800000u);
AT(0x80031e90u);L(2,readmem(h,(R(2)+0x0000002cu),4));
AT(0x80031e94u);W(5,R(4)>>16);
AT(0x80031e98u);W(1,0x1f800000u);
AT(0x80031e9cu);writemem(h,(R(1)+0x00000028u),R(4),4);T();
AT(0x80031ea0u);W(4,0x1f800000u);
AT(0x80031ea4u);L(4,(int16_t)readmem(h,(R(4)+0x00000022u),2));
AT(0x80031ea8u);W(2,R(2)+R(3));
AT(0x80031eacu);W(3,0x1f800000u);
AT(0x80031eb0u);L(3,(int16_t)readmem(h,(R(3)+0x00000026u),2));
AT(0x80031eb4u);W(6,R(2)>>16);
AT(0x80031eb8u);W(1,0x1f800000u);
AT(0x80031ebcu);writemem(h,(R(1)+0x0000002cu),R(2),4);T();
AT(0x80031ec0u);W(2,R(4)+R(0));
AT(0x80031ec4u);writemem(h,(R(16)+0x00000000u),R(2),2);T();
AT(0x80031ec8u);writemem(h,(R(16)+0x00000010u),R(2),2);T();
AT(0x80031eccu);writemem(h,(R(16)+0x00000008u),R(5),2);T();
AT(0x80031ed0u);writemem(h,(R(16)+0x00000018u),R(5),2);T();
AT(0x80031ed4u);writemem(h,(R(16)+0x0000000cu),R(6),2);T();
AT(0x80031ed8u);writemem(h,(R(16)+0x0000001cu),R(6),2);T();
AT(0x80031edcu);W(2,R(3)+R(0));
AT(0x80031ee0u);writemem(h,(R(16)+0x00000004u),R(2),2);T();
AT(0x80031ee4u);writemem(h,(R(16)+0x00000014u),R(2),2);T();
AT(0x80031ee8u);W(2,R(3)+R(0));
AT(0x80031eecu);{uint32_t dest=((int32_t)(R(2))<=0)?0x80031f0cu:0x80031ef4u;W(0,0x80031ef4u);
AT(0x80031ef0u);W(2,R(2)+0x000002d0u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031f0cu:{
AT(0x80031f0cu);W(4,R(16)+R(0));
AT(0x80031f10u);W(6,0x1f800000u);
AT(0x80031f14u);W(6,R(6)+0x0000011cu);
AT(0x80031f18u);{uint32_t dest=0x80032610u;W(31,0x80031f20u);
AT(0x80031f1cu);W(5,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80031fb0u:{
AT(0x80031fb0u);W(5,0x00ff0000u);
AT(0x80031fb4u);W(5,R(5)|0x0000ffffu);
AT(0x80031fb8u);W(6,0xff000000u);
AT(0x80031fbcu);W(4,0x800a0000u);
AT(0x80031fc0u);L(4,readmem(h,(R(4)+0xffffe78cu),4));
AT(0x80031fc4u);L(3,readmem(h,(R(16)+0x00000000u),4));
AT(0x80031fc8u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x80031fccu);W(3,R(3)&R(6));
AT(0x80031fd0u);W(2,R(2)&R(5));
AT(0x80031fd4u);W(3,R(3)|R(2));
AT(0x80031fd8u);writemem(h,(R(16)+0x00000000u),R(3),4);T();
AT(0x80031fdcu);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x80031fe0u);W(16,R(16)&R(5));
AT(0x80031fe4u);W(2,R(2)&R(6));
AT(0x80031fe8u);W(2,R(2)|R(16));
AT(0x80031fecu);writemem(h,(R(4)+0x00000080u),R(2),4);T();
h->pc=0x80031ff0u;return 1;
}
case 0x80032638u:{
AT(0x80032638u);L(2,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x8003263cu);W(0,R(0)<<0);
AT(0x80032640u);W(2,(int32_t)(R(2))<160);
AT(0x80032644u);{uint32_t dest=(R(2)!=R(0))?0x80032688u:0x8003264cu;W(0,0x8003264cu);
AT(0x80032648u);W(3,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032688u:{
AT(0x80032688u);W(3,R(0)+0x00000001u);
h->pc=0x8003268cu;return 1;
}
case 0x800326bcu:{
AT(0x800326bcu);L(2,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x800326c0u);W(0,R(0)<<0);
AT(0x800326c4u);{uint32_t dest=((int32_t)(R(2))>=0)?0x800326fcu:0x800326ccu;W(0,0x800326ccu);
AT(0x800326c8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800329dcu:{
AT(0x800329dcu);L(2,merge_load(h,(R(29)+0x00000013u),R(2),2,1));
AT(0x800329e0u);L(2,merge_load(h,(R(29)+0x00000010u),R(2),2,0));
AT(0x800329e4u);L(3,merge_load(h,(R(29)+0x00000017u),R(3),3,1));
AT(0x800329e8u);L(3,merge_load(h,(R(29)+0x00000014u),R(3),3,0));
AT(0x800329ecu);merge_store(h,(R(29)+0x0000001bu),R(2),1);T();
AT(0x800329f0u);merge_store(h,(R(29)+0x00000018u),R(2),0);T();
AT(0x800329f4u);merge_store(h,(R(29)+0x0000001fu),R(3),1);T();
AT(0x800329f8u);merge_store(h,(R(29)+0x0000001cu),R(3),0);T();
AT(0x800329fcu);L(2,merge_load(h,(R(29)+0x00000023u),R(2),2,1));
AT(0x80032a00u);L(2,merge_load(h,(R(29)+0x00000020u),R(2),2,0));
AT(0x80032a04u);L(3,merge_load(h,(R(29)+0x00000027u),R(3),3,1));
AT(0x80032a08u);L(3,merge_load(h,(R(29)+0x00000024u),R(3),3,0));
AT(0x80032a0cu);merge_store(h,(R(29)+0x0000002bu),R(2),1);T();
AT(0x80032a10u);merge_store(h,(R(29)+0x00000028u),R(2),0);T();
AT(0x80032a14u);merge_store(h,(R(29)+0x0000002fu),R(3),1);T();
AT(0x80032a18u);merge_store(h,(R(29)+0x0000002cu),R(3),0);T();
AT(0x80032a1cu);L(2,merge_load(h,(R(18)+0x00000013u),R(2),2,1));
AT(0x80032a20u);L(2,merge_load(h,(R(18)+0x00000010u),R(2),2,0));
AT(0x80032a24u);L(3,merge_load(h,(R(18)+0x00000017u),R(3),3,1));
AT(0x80032a28u);L(3,merge_load(h,(R(18)+0x00000014u),R(3),3,0));
AT(0x80032a2cu);merge_store(h,(R(29)+0x00000023u),R(2),1);T();
AT(0x80032a30u);merge_store(h,(R(29)+0x00000020u),R(2),0);T();
AT(0x80032a34u);merge_store(h,(R(29)+0x00000027u),R(3),1);T();
AT(0x80032a38u);merge_store(h,(R(29)+0x00000024u),R(3),0);T();
AT(0x80032a3cu);W(4,R(16)+R(0));
AT(0x80032a40u);W(5,R(19)+R(0));
AT(0x80032a44u);L(2,(int16_t)readmem(h,(R(18)+0x00000000u),2));
AT(0x80032a48u);L(3,(int16_t)readmem(h,(R(18)+0x00000010u),2));
AT(0x80032a4cu);W(6,R(17)+R(0));
AT(0x80032a50u);W(2,R(2)+R(3));
AT(0x80032a54u);W(2,(int32_t)(R(2))>>1);
AT(0x80032a58u);writemem(h,(R(29)+0x00000010u),R(2),2);T();
AT(0x80032a5cu);L(2,(int16_t)readmem(h,(R(18)+0x00000002u),2));
AT(0x80032a60u);L(3,(int16_t)readmem(h,(R(18)+0x00000012u),2));
AT(0x80032a64u);L(7,readmem(h,(R(29)+0x00000032u),1));
AT(0x80032a68u);W(2,R(2)+R(3));
AT(0x80032a6cu);W(2,(int32_t)(R(2))>>1);
AT(0x80032a70u);writemem(h,(R(29)+0x00000012u),R(2),2);T();
AT(0x80032a74u);L(3,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x80032a78u);L(2,readmem(h,(R(29)+0x00000030u),1));
AT(0x80032a7cu);L(8,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x80032a80u);W(2,R(2)-R(7));
AT(0x80032a84u);W(3,R(3)+R(8));
AT(0x80032a88u);W(3,(int32_t)(R(3))>>1);
AT(0x80032a8cu);writemem(h,(R(29)+0x00000030u),R(2),1);T();
AT(0x80032a90u);{uint32_t dest=0x80032610u;W(31,0x80032a98u);
AT(0x80032a94u);writemem(h,(R(29)+0x00000014u),R(3),2);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80032bdcu:{
AT(0x80032bdcu);W(9,0x800a0000u);
AT(0x80032be0u);W(9,R(9)+0xffffe84cu);
AT(0x80032be4u);gte_write(h,6,0,readmem(h,(R(9)+0x00000000u),4));T();
AT(0x80032be8u);L(2,(int16_t)readmem(h,(R(18)+0x00000004u),2));
AT(0x80032becu);W(0,R(0)<<0);
AT(0x80032bf0u);W(2,R(2)<<1);
AT(0x80032bf4u);gte_write(h,8,0,R(2));T();
AT(0x80032bf8u);W(0,R(0)<<0);
AT(0x80032bfcu);W(0,R(0)<<0);
AT(0x80032c00u);gte_cmd(h,0x00780010u);T();
AT(0x80032c04u);W(2,0x800a0000u);
AT(0x80032c08u);L(2,readmem(h,(R(2)+0xffffe972u),2));
AT(0x80032c0cu);W(0,R(0)<<0);
AT(0x80032c10u);writemem(h,(R(7)+0x0000000eu),R(2),2);T();
AT(0x80032c14u);L(2,readmem(h,(R(28)+0x0000191cu),2));
AT(0x80032c18u);W(0,R(0)<<0);
AT(0x80032c1cu);writemem(h,(R(7)+0x0000001au),R(2),2);T();
AT(0x80032c20u);W(2,R(7)+0x00000004u);
AT(0x80032c24u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x80032c28u);L(2,(int16_t)readmem(h,(R(18)+0x0000000cu),2));
AT(0x80032c2cu);W(0,R(0)<<0);
AT(0x80032c30u);W(2,R(2)<<1);
AT(0x80032c34u);gte_write(h,8,0,R(2));T();
AT(0x80032c38u);W(0,R(0)<<0);
AT(0x80032c3cu);W(0,R(0)<<0);
AT(0x80032c40u);gte_cmd(h,0x00780010u);T();
AT(0x80032c44u);L(2,readmem(h,(R(6)+0x00000000u),1));
AT(0x80032c48u);W(0,R(0)<<0);
AT(0x80032c4cu);writemem(h,(R(7)+0x0000000cu),R(2),1);T();
AT(0x80032c50u);L(2,readmem(h,(R(6)+0x00000001u),1));
AT(0x80032c54u);W(0,R(0)<<0);
AT(0x80032c58u);writemem(h,(R(7)+0x0000000du),R(2),1);T();
AT(0x80032c5cu);W(2,R(7)+0x00000010u);
AT(0x80032c60u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x80032c64u);L(2,(int16_t)readmem(h,(R(18)+0x00000014u),2));
AT(0x80032c68u);W(0,R(0)<<0);
AT(0x80032c6cu);W(2,R(2)<<1);
AT(0x80032c70u);gte_write(h,8,0,R(2));T();
AT(0x80032c74u);W(0,R(0)<<0);
AT(0x80032c78u);W(0,R(0)<<0);
AT(0x80032c7cu);gte_cmd(h,0x00780010u);T();
AT(0x80032c80u);L(2,readmem(h,(R(6)+0x00000000u),1));
AT(0x80032c84u);L(3,readmem(h,(R(6)+0x00000002u),1));
AT(0x80032c88u);W(0,R(0)<<0);
AT(0x80032c8cu);W(2,R(2)+R(3));
AT(0x80032c90u);writemem(h,(R(7)+0x00000018u),R(2),1);T();
AT(0x80032c94u);L(2,readmem(h,(R(6)+0x00000001u),1));
AT(0x80032c98u);W(0,R(0)<<0);
AT(0x80032c9cu);writemem(h,(R(7)+0x00000019u),R(2),1);T();
AT(0x80032ca0u);W(2,R(7)+0x0000001cu);
AT(0x80032ca4u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x80032ca8u);L(2,(int16_t)readmem(h,(R(18)+0x0000001cu),2));
AT(0x80032cacu);W(4,R(18)+0x00000018u);
AT(0x80032cb0u);W(2,R(2)<<1);
AT(0x80032cb4u);gte_write(h,8,0,R(2));T();
AT(0x80032cb8u);W(0,R(0)<<0);
AT(0x80032cbcu);W(0,R(0)<<0);
AT(0x80032cc0u);gte_cmd(h,0x00780010u);T();
AT(0x80032cc4u);L(2,readmem(h,(R(6)+0x00000000u),1));
AT(0x80032cc8u);W(0,R(0)<<0);
AT(0x80032cccu);writemem(h,(R(7)+0x00000024u),R(2),1);T();
AT(0x80032cd0u);L(2,readmem(h,(R(6)+0x00000001u),1));
AT(0x80032cd4u);L(3,readmem(h,(R(6)+0x00000003u),1));
AT(0x80032cd8u);W(0,R(0)<<0);
AT(0x80032cdcu);W(2,R(2)+R(3));
AT(0x80032ce0u);writemem(h,(R(7)+0x00000025u),R(2),1);T();
AT(0x80032ce4u);W(2,R(7)+0x00000028u);
AT(0x80032ce8u);writemem(h,(R(2)+0x00000000u),gte_read(h,22,0),4);T();
AT(0x80032cecu);W(2,R(0)+0x0000003eu);
AT(0x80032cf0u);writemem(h,(R(7)+0x00000007u),R(2),1);T();
AT(0x80032cf4u);gte_write(h,0,0,readmem(h,(R(4)+0x00000000u),4));T();
AT(0x80032cf8u);gte_write(h,1,0,readmem(h,(R(4)+0x00000004u),4));T();
AT(0x80032cfcu);W(0,R(0)<<0);
AT(0x80032d00u);W(0,R(0)<<0);
AT(0x80032d04u);gte_cmd(h,0x00180001u);T();
AT(0x80032d08u);L(2,readmem(h,(R(6)+0x00000000u),1));
AT(0x80032d0cu);L(3,readmem(h,(R(6)+0x00000002u),1));
AT(0x80032d10u);W(0,R(0)<<0);
AT(0x80032d14u);W(2,R(2)+R(3));
AT(0x80032d18u);writemem(h,(R(7)+0x00000030u),R(2),1);T();
AT(0x80032d1cu);L(2,readmem(h,(R(6)+0x00000001u),1));
AT(0x80032d20u);L(3,readmem(h,(R(6)+0x00000003u),1));
AT(0x80032d24u);W(0,R(0)<<0);
AT(0x80032d28u);W(2,R(2)+R(3));
AT(0x80032d2cu);writemem(h,(R(7)+0x00000031u),R(2),1);T();
AT(0x80032d30u);L(12,gte_read(h,31,1));
AT(0x80032d34u);W(0,R(0)<<0);
AT(0x80032d38u);writemem(h,(R(5)+0x00000000u),R(12),4);T();
AT(0x80032d3cu);W(2,R(7)+0x0000002cu);
AT(0x80032d40u);pc_store_sxy(h,(R(2)+0x00000000u),14);T();
AT(0x80032d44u);L(2,readmem(h,(R(29)+0x00000038u),4));
AT(0x80032d48u);W(0,R(0)<<0);
AT(0x80032d4cu);W(2,R(2)&R(8));
AT(0x80032d50u);{uint32_t dest=(R(2)==R(0))?0x80032d78u:0x80032d58u;W(0,0x80032d58u);
AT(0x80032d54u);W(4,0x00ff0000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003355cu:{
AT(0x8003355cu);L(2,readmem(h,(R(16)+0xfffffff4u),1));
AT(0x80033560u);W(0,R(0)<<0);
AT(0x80033564u);{uint32_t dest=(R(2)==R(0))?0x800336fcu:0x8003356cu;W(0,0x8003356cu);
AT(0x80033568u);W(2,R(2)<<4);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800348acu:{
AT(0x800348acu);L(2,readmem(h,(R(16)+0xffffffc4u),4));
AT(0x800348b0u);W(0,R(0)<<0);
AT(0x800348b4u);{uint32_t dest=(R(2)==R(0))?0x80034cccu:0x800348bcu;W(0,0x800348bcu);
AT(0x800348b8u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80034d0cu:{
AT(0x80034d0cu);W(20,R(20)+0x00000001u);
AT(0x80034d10u);W(2,(int32_t)(R(20))<234);
AT(0x80034d14u);{uint32_t dest=(R(2)!=R(0))?0x80034cecu:0x80034d1cu;W(0,0x80034d1cu);
AT(0x80034d18u);W(19,R(19)+0x0000007cu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8003b5dcu:{
AT(0x8003b5dcu);W(18,R(2)+R(0));
AT(0x8003b5e0u);W(17,R(17)+0x0000000cu);
AT(0x8003b5e4u);W(2,R(2)<<16);
AT(0x8003b5e8u);{uint32_t dest=(R(2)!=R(0))?0x8003b5a8u:0x8003b5f0u;W(0,0x8003b5f0u);
AT(0x8003b5ecu);W(16,R(16)+0x0000000cu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80044f38u:{
AT(0x80044f38u);writemem(h,(R(3)+0x00000000u),R(2),2);T();
AT(0x80044f3cu);W(4,R(4)+0x00000002u);
AT(0x80044f40u);W(3,R(3)+0x00000002u);
AT(0x80044f44u);W(2,R(5)+R(0));
AT(0x80044f48u);W(2,(int32_t)(R(2))<15);
AT(0x80044f4cu);{uint32_t dest=(R(2)==R(0))?0x80044f64u:0x80044f54u;W(0,0x80044f54u);
AT(0x80044f50u);W(5,R(5)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800451a8u:{
AT(0x800451a8u);W(7,R(2)+R(0));
AT(0x800451acu);W(2,R(0)+0xffffffffu);
AT(0x800451b0u);{uint32_t dest=(R(7)!=R(2))?0x800451d0u:0x800451b8u;W(0,0x800451b8u);
AT(0x800451b4u);W(8,R(0)+0x0000000fu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80045204u:{
AT(0x80045204u);W(3,R(4)|R(10));
h->pc=0x80045208u;return 1;
}
case 0x80045248u:{
AT(0x80045248u);W(3,R(4)|R(10));
h->pc=0x8004524cu;return 1;
}
case 0x800452a0u:{
AT(0x800452a0u);writemem(h,(R(16)+0x00000000u),R(0),1);T();
AT(0x800452a4u);writemem(h,(R(16)+0x00000001u),R(0),1);T();
AT(0x800452a8u);W(8,R(8)+0xfffffffeu);
AT(0x800452acu);{uint32_t dest=((int32_t)(R(8))>=0)?0x800452a0u:0x800452b4u;W(0,0x800452b4u);
AT(0x800452b0u);W(16,R(16)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8004770cu:{
AT(0x8004770cu);L(4,readmem(h,(R(28)+0x00001738u),4));
AT(0x80047710u);L(3,readmem(h,(R(16)+0x00000000u),4));
AT(0x80047714u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x80047718u);W(3,R(3)&R(18));
AT(0x8004771cu);W(2,R(2)&R(17));
AT(0x80047720u);W(3,R(3)|R(2));
AT(0x80047724u);writemem(h,(R(16)+0x00000000u),R(3),4);T();
AT(0x80047728u);L(2,readmem(h,(R(4)+0x00000080u),4));
AT(0x8004772cu);W(16,R(16)&R(17));
AT(0x80047730u);W(2,R(2)&R(18));
AT(0x80047734u);W(2,R(2)|R(16));
AT(0x80047738u);writemem(h,(R(4)+0x00000080u),R(2),4);T();
AT(0x8004773cu);L(31,readmem(h,(R(29)+0x00000024u),4));
AT(0x80047740u);L(18,readmem(h,(R(29)+0x00000020u),4));
AT(0x80047744u);L(17,readmem(h,(R(29)+0x0000001cu),4));
AT(0x80047748u);L(16,readmem(h,(R(29)+0x00000018u),4));
AT(0x8004774cu);W(29,R(29)+0x00000028u);
AT(0x80047750u);{uint32_t dest=R(31);W(0,0x80047758u);
AT(0x80047754u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80048a68u:{
AT(0x80048a68u);L(2,readmem(h,(R(28)+0x00001750u),4));
AT(0x80048a6cu);W(0,R(0)<<0);
AT(0x80048a70u);{uint32_t dest=(R(2)==R(0))?0x80048a68u:0x80048a78u;W(0,0x80048a78u);
AT(0x80048a74u);W(2,R(0)+0xfffffff8u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80055528u:{
AT(0x80055528u);W(29,R(29)+0xffffffe8u);
AT(0x8005552cu);W(3,0x800f0000u);
AT(0x80055530u);W(3,R(3)+0xffffd114u);
AT(0x80055534u);writemem(h,(R(29)+0x00000014u),R(31),4);T();
AT(0x80055538u);writemem(h,(R(29)+0x00000010u),R(16),4);T();
AT(0x8005553cu);L(2,readmem(h,(R(3)+0x00000000u),4));
AT(0x80055540u);W(4,0x800a0000u);
AT(0x80055544u);W(4,R(4)+0x00005e0cu);
AT(0x80055548u);W(2,R(2)+0x00000001u);
AT(0x8005554cu);writemem(h,(R(3)+0x00000000u),R(2),4);T();
AT(0x80055550u);L(2,readmem(h,(R(3)+0x00000000u),4));
AT(0x80055554u);L(2,readmem(h,(R(4)+0x00000000u),4));
AT(0x80055558u);W(3,0x800a0000u);
AT(0x8005555cu);L(3,readmem(h,(R(3)+0xffffe804u),4));
AT(0x80055560u);W(2,R(2)+0x00000001u);
AT(0x80055564u);{uint32_t dest=(R(3)!=R(0))?0x80055808u:0x8005556cu;W(0,0x8005556cu);
AT(0x80055568u);writemem(h,(R(4)+0x00000000u),R(2),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80055e48u:{
AT(0x80055e48u);W(16,R(16)+0x00000001u);
AT(0x80055e4cu);W(2,(int32_t)(R(16))<(int32_t)(R(17)));
AT(0x80055e50u);{uint32_t dest=(R(2)==R(0))?0x80055ef0u:0x80055e58u;W(0,0x80055e58u);
AT(0x80055e54u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80055ea8u:{
AT(0x80055ea8u);{uint32_t dest=0x80055e90u;W(0,0x80055eb0u);
AT(0x80055eacu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800625b4u:{
AT(0x800625b4u);{uint32_t dest=(R(18)==R(2))?0x800626e4u:0x800625bcu;W(0,0x800625bcu);
AT(0x800625b8u);W(2,(int32_t)(R(18))<2);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063b4cu:{
AT(0x80063b4cu);L(7,(int16_t)readmem(h,(R(5)+0x00000000u),2));
AT(0x80063b50u);W(4,R(12)+R(0));
h->pc=0x80063b54u;return 1;
}
case 0x80063b90u:{
AT(0x80063b90u);W(5,R(5)+0x00000002u);
AT(0x80063b94u);L(2,(int16_t)readmem(h,(R(5)+0x00000000u),2));
AT(0x80063b98u);W(0,R(0)<<0);
AT(0x80063b9cu);{uint32_t dest=((int32_t)(R(2))>=0)?0x80063b44u:0x80063ba4u;W(0,0x80063ba4u);
AT(0x80063ba0u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80063ff4u:{
AT(0x80063ff4u);L(10,(int16_t)readmem(h,(R(9)+0x00000000u),2));
AT(0x80063ff8u);W(3,R(24)+R(0));
h->pc=0x80063ffcu;return 1;
}
case 0x80064024u:{
AT(0x80064024u);L(2,readmem(h,(R(9)+0x00000000u),2));
AT(0x80064028u);W(12,R(12)+0x00000001u);
AT(0x8006402cu);writemem(h,(R(11)+0x00000000u),R(2),2);T();
AT(0x80064030u);{uint32_t dest=(R(12)!=R(25))?0x80064040u:0x80064038u;W(0,0x80064038u);
AT(0x80064034u);W(11,R(11)+0x00000002u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064358u:{
AT(0x80064358u);W(29,R(29)+0xfffffff8u);
AT(0x8006435cu);W(11,R(4)+R(0));
AT(0x80064360u);W(12,R(5)+R(0));
AT(0x80064364u);W(13,R(6)+R(0));
AT(0x80064368u);W(14,R(7)+R(0));
AT(0x8006436cu);L(2,(int16_t)readmem(h,(R(13)+0x00000004u),2));
AT(0x80064370u);L(6,(int16_t)readmem(h,(R(14)+0x00000004u),2));
AT(0x80064374u);L(4,(int16_t)readmem(h,(R(11)+0x00000004u),2));
AT(0x80064378u);L(5,readmem(h,(R(13)+0x00000000u),2));
AT(0x8006437cu);L(3,readmem(h,(R(14)+0x00000000u),2));
AT(0x80064380u);W(2,R(2)<<16);
AT(0x80064384u);W(6,R(6)<<16);
AT(0x80064388u);W(4,R(4)<<16);
AT(0x8006438cu);W(5,R(5)|R(2));
AT(0x80064390u);L(2,readmem(h,(R(11)+0x00000000u),2));
AT(0x80064394u);W(3,R(3)|R(6));
AT(0x80064398u);W(2,R(2)|R(4));
AT(0x8006439cu);gte_write(h,12,0,R(5));T();
AT(0x800643a0u);gte_write(h,14,0,R(2));T();
AT(0x800643a4u);gte_write(h,13,0,R(3));T();
AT(0x800643a8u);W(0,R(0)<<0);
AT(0x800643acu);W(0,R(0)<<0);
AT(0x800643b0u);gte_cmd(h,0x01400006u);T();
AT(0x800643b4u);writemem(h,(R(29)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x800643b8u);L(10,readmem(h,(R(29)+0x00000000u),4));
AT(0x800643bcu);L(2,(int16_t)readmem(h,(R(13)+0x00000004u),2));
AT(0x800643c0u);L(6,(int16_t)readmem(h,(R(14)+0x00000004u),2));
AT(0x800643c4u);L(4,(int16_t)readmem(h,(R(12)+0x00000004u),2));
AT(0x800643c8u);L(5,readmem(h,(R(13)+0x00000000u),2));
AT(0x800643ccu);L(3,readmem(h,(R(14)+0x00000000u),2));
AT(0x800643d0u);W(2,R(2)<<16);
AT(0x800643d4u);W(6,R(6)<<16);
AT(0x800643d8u);W(4,R(4)<<16);
AT(0x800643dcu);W(5,R(5)|R(2));
AT(0x800643e0u);L(2,readmem(h,(R(12)+0x00000000u),2));
AT(0x800643e4u);W(3,R(3)|R(6));
AT(0x800643e8u);W(2,R(2)|R(4));
AT(0x800643ecu);gte_write(h,12,0,R(5));T();
AT(0x800643f0u);gte_write(h,14,0,R(2));T();
AT(0x800643f4u);gte_write(h,13,0,R(3));T();
AT(0x800643f8u);W(0,R(0)<<0);
AT(0x800643fcu);W(0,R(0)<<0);
AT(0x80064400u);gte_cmd(h,0x01400006u);T();
AT(0x80064404u);writemem(h,(R(29)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80064408u);L(9,readmem(h,(R(29)+0x00000000u),4));
AT(0x8006440cu);{uint32_t dest=((int32_t)(R(10))>=0)?0x8006441cu:0x80064414u;W(0,0x80064414u);
AT(0x80064410u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064428u:{
AT(0x80064428u);{uint32_t dest=((int32_t)(R(9))>=0)?0x80064438u:0x80064430u;W(0,0x80064430u);
AT(0x8006442cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80064444u:{
AT(0x80064444u);{uint32_t dest=(R(10)==R(0))?0x8006445cu:0x8006444cu;W(0,0x8006444cu);
AT(0x80064448u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065980u:{
AT(0x80065980u);W(2,0x800a0000u);
AT(0x80065984u);if((pc_options & PC_FPS)){L(2,1);}else{L(2,readmem(h,(R(2)+0xffffe774u),4));}
AT(0x80065988u);W(29,R(29)+0xffffff68u);
AT(0x8006598cu);writemem(h,(R(29)+0x00000084u),R(21),4);T();
AT(0x80065990u);W(21,R(4)+R(0));
AT(0x80065994u);writemem(h,(R(29)+0x00000094u),R(31),4);T();
AT(0x80065998u);writemem(h,(R(29)+0x00000090u),R(30),4);T();
AT(0x8006599cu);writemem(h,(R(29)+0x0000008cu),R(23),4);T();
AT(0x800659a0u);writemem(h,(R(29)+0x00000088u),R(22),4);T();
AT(0x800659a4u);writemem(h,(R(29)+0x00000080u),R(20),4);T();
AT(0x800659a8u);writemem(h,(R(29)+0x0000007cu),R(19),4);T();
AT(0x800659acu);writemem(h,(R(29)+0x00000078u),R(18),4);T();
AT(0x800659b0u);writemem(h,(R(29)+0x00000074u),R(17),4);T();
AT(0x800659b4u);{uint32_t dest=(R(2)==R(0))?0x80065a30u:0x800659bcu;W(0,0x800659bcu);
AT(0x800659b8u);writemem(h,(R(29)+0x00000070u),R(16),4);T();
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800659f4u:{
AT(0x800659f4u);L(2,readmem(h,(R(17)+0x00000000u),4));
AT(0x800659f8u);W(0,R(0)<<0);
AT(0x800659fcu);W(2,R(2)&R(20));
AT(0x80065a00u);{uint32_t dest=(R(2)==R(0))?0x80065a20u:0x80065a08u;W(0,0x80065a08u);
AT(0x80065a04u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065a30u:{
AT(0x80065a30u);{uint32_t dest=0x8002f7f4u;W(31,0x80065a38u);
AT(0x80065a34u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065be0u:{
AT(0x80065be0u);L(2,readmem(h,(R(16)+0x00000040u),4));
AT(0x80065be4u);W(3,0x00400000u);
AT(0x80065be8u);W(2,R(2)&R(3));
AT(0x80065becu);{uint32_t dest=(R(2)!=R(0))?0x80065bfcu:0x80065bf4u;W(0,0x80065bf4u);
AT(0x80065bf0u);W(4,R(16)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065c48u:{
AT(0x80065c48u);L(2,(int16_t)readmem(h,(R(16)+0x0000000cu),2));
AT(0x80065c4cu);L(3,readmem(h,(R(16)+0x00000008u),2));
AT(0x80065c50u);W(2,R(2)<<16);
AT(0x80065c54u);W(3,R(3)|R(2));
AT(0x80065c58u);gte_write(h,12,0,R(20));T();
AT(0x80065c5cu);gte_write(h,14,0,R(3));T();
AT(0x80065c60u);gte_write(h,13,0,R(18));T();
AT(0x80065c64u);W(0,R(0)<<0);
AT(0x80065c68u);W(0,R(0)<<0);
AT(0x80065c6cu);gte_cmd(h,0x01400006u);T();
AT(0x80065c70u);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065c74u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065c78u);W(0,R(0)<<0);
AT(0x80065c7cu);{uint32_t dest=((int32_t)(R(2))<0)?0x80065cfcu:0x80065c84u;W(0,0x80065c84u);
AT(0x80065c80u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065d38u:{
AT(0x80065d38u);L(2,(int16_t)readmem(h,(R(6)+0x0000000cu),2));
AT(0x80065d3cu);L(3,readmem(h,(R(6)+0x00000008u),2));
AT(0x80065d40u);W(2,R(2)<<16);
AT(0x80065d44u);W(3,R(3)|R(2));
AT(0x80065d48u);gte_write(h,12,0,R(18));T();
AT(0x80065d4cu);gte_write(h,14,0,R(3));T();
AT(0x80065d50u);gte_write(h,13,0,R(21));T();
AT(0x80065d54u);W(0,R(0)<<0);
AT(0x80065d58u);W(0,R(0)<<0);
AT(0x80065d5cu);gte_cmd(h,0x01400006u);T();
AT(0x80065d60u);writemem(h,(R(17)+0x00000000u),gte_read(h,24,0),4);T();
AT(0x80065d64u);L(2,readmem(h,(R(29)+0x00000020u),4));
AT(0x80065d68u);W(0,R(0)<<0);
AT(0x80065d6cu);{uint32_t dest=((int32_t)(R(2))<0)?0x80065decu:0x80065d74u;W(0,0x80065d74u);
AT(0x80065d70u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80065e94u:{
AT(0x80065e94u);W(8,R(3)+R(0));
h->pc=0x80065e98u;return 1;
}
case 0x80065f4cu:{
AT(0x80065f4cu);W(8,R(3)+R(0));
h->pc=0x80065f50u;return 1;
}
case 0x80065facu:{
AT(0x80065facu);W(19,R(19)+0x00000002u);
AT(0x80065fb0u);L(2,(int16_t)readmem(h,(R(19)+0x00000000u),2));
AT(0x80065fb4u);L(11,readmem(h,(R(19)+0x00000000u),2));
AT(0x80065fb8u);{uint32_t dest=((int32_t)(R(2))>=0)?0x80065ba8u:0x80065fc0u;W(0,0x80065fc0u);
AT(0x80065fbcu);W(2,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80066004u:{
AT(0x80066004u);W(17,0x80150000u);
AT(0x80066008u);W(17,R(17)+0x000075a0u);
h->pc=0x8006600cu;return 1;
}
case 0x80066060u:{
AT(0x80066060u);W(19,R(19)+0x00000002u);
AT(0x80066064u);L(2,(int16_t)readmem(h,(R(19)+0x00000000u),2));
AT(0x80066068u);L(3,readmem(h,(R(19)+0x00000000u),2));
AT(0x8006606cu);{uint32_t dest=((int32_t)(R(2))>=0)?0x8006600cu:0x80066074u;W(0,0x80066074u);
AT(0x80066070u);W(3,R(3)<<16);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80069c80u:{
AT(0x80069c80u);W(18,R(18)+0xffffffffu);
AT(0x80069c84u);W(16,R(16)+0x00000024u);
AT(0x80069c88u);{uint32_t dest=(R(18)!=R(0))?0x80069944u:0x80069c90u;W(0,0x80069c90u);
AT(0x80069c8cu);W(17,R(17)+0x00000024u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006c498u:{
AT(0x8006c498u);W(2,(int32_t)(R(3))<(int32_t)(R(16)));
AT(0x8006c49cu);{uint32_t dest=(R(2)==R(0))?0x8006c498u:0x8006c4a4u;W(0,0x8006c4a4u);
AT(0x8006c4a0u);W(16,R(16)+0x00000001u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006d64cu:{
AT(0x8006d64cu);L(31,readmem(h,(R(29)+0x00000018u),4));
AT(0x8006d650u);L(17,readmem(h,(R(29)+0x00000014u),4));
AT(0x8006d654u);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x8006d658u);W(29,R(29)+0x00000020u);
AT(0x8006d65cu);{uint32_t dest=R(31);W(0,0x8006d664u);
AT(0x8006d660u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006d88cu:{
AT(0x8006d88cu);W(3,0x80090000u);
AT(0x8006d890u);L(3,readmem(h,(R(3)+0x00007da0u),4));
AT(0x8006d894u);W(0,R(0)<<0);
AT(0x8006d898u);L(2,readmem(h,(R(3)+0x00000000u),2));
AT(0x8006d89cu);writemem(h,(R(3)+0x00000000u),R(4),2);T();
AT(0x8006d8a0u);{uint32_t dest=R(31);W(0,0x8006d8a8u);
AT(0x8006d8a4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006fd60u:{
AT(0x8006fd60u);W(2,R(0)+0x00000002u);
AT(0x8006fd64u);{uint32_t dest=(R(3)==R(2))?0x8006fe0cu:0x8006fd6cu;W(0,0x8006fd6cu);
AT(0x8006fd68u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8006ffbcu:{
AT(0x8006ffbcu);W(5,R(16)+R(0));
AT(0x8006ffc0u);W(2,0x800a0000u);
AT(0x8006ffc4u);L(2,readmem(h,(R(2)+0xffffc168u),4));
AT(0x8006ffc8u);W(6,R(0)+0x00000008u);
AT(0x8006ffccu);L(4,readmem(h,(R(2)+0x00000020u),4));
AT(0x8006ffd0u);L(2,readmem(h,(R(2)+0x00000008u),4));
AT(0x8006ffd4u);W(0,R(0)<<0);
AT(0x8006ffd8u);{uint32_t dest=R(2);W(31,0x8006ffe0u);
AT(0x8006ffdcu);W(7,R(17)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80070c18u:{
AT(0x80070c18u);writemem(h,(R(16)+0x00000008u),R(2),4);T();
AT(0x80070c1cu);L(31,readmem(h,(R(29)+0x00000018u),4));
AT(0x80070c20u);L(17,readmem(h,(R(29)+0x00000014u),4));
AT(0x80070c24u);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x80070c28u);W(29,R(29)+0x00000020u);
AT(0x80070c2cu);{uint32_t dest=R(31);W(0,0x80070c34u);
AT(0x80070c30u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071120u:{
AT(0x80071120u);{uint32_t dest=(R(4)==R(0))?0x8007112cu:0x80071128u;W(0,0x80071128u);
AT(0x80071124u);W(2,R(6)&0x000009ffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071318u:{
AT(0x80071318u);{uint32_t dest=0x80071388u;W(0,0x80071320u);
AT(0x8007131cu);W(2,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x800717dcu:{
AT(0x800717dcu);W(2,0x800a0000u);
AT(0x800717e0u);L(2,(int16_t)readmem(h,(R(2)+0xffffc174u),2));
AT(0x800717e4u);W(0,R(0)<<0);
AT(0x800717e8u);W(4,R(2)+R(0));
AT(0x800717ecu);W(2,(int32_t)(R(2))<(int32_t)(R(5)));
AT(0x800717f0u);{uint32_t dest=(R(2)==R(0))?0x80071804u:0x800717f8u;W(0,0x800717f8u);
AT(0x800717f4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071874u:{
AT(0x80071874u);W(3,R(16)+R(0));
AT(0x80071878u);W(2,R(3)<<4);
AT(0x8007187cu);W(16,R(4)-R(2));
AT(0x80071880u);W(2,0x800a0000u);
AT(0x80071884u);L(2,readmem(h,(R(2)+0xffffc244u),4));
AT(0x80071888u);W(20,R(3)+R(0));
AT(0x8007188cu);L(2,readmem(h,(R(2)+0x00000000u),4));
AT(0x80071890u);W(3,0x04000000u);
AT(0x80071894u);W(2,R(2)&R(3));
AT(0x80071898u);{uint32_t dest=(R(2)!=R(0))?0x800718d4u:0x800718a0u;W(0,0x800718a0u);
AT(0x8007189cu);W(4,0xa0000000u);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007196cu:{
AT(0x8007196cu);W(2,0x800a0000u);
AT(0x80071970u);L(2,readmem(h,(R(2)+0xffffc244u),4));
AT(0x80071974u);W(3,R(3)|0x00000002u);
AT(0x80071978u);writemem(h,(R(2)+0x00000000u),R(3),4);T();
AT(0x8007197cu);W(2,0x800a0000u);
AT(0x80071980u);L(2,readmem(h,(R(2)+0xffffc248u),4));
AT(0x80071984u);W(4,0x01000000u);
AT(0x80071988u);writemem(h,(R(2)+0x00000000u),R(18),4);T();
AT(0x8007198cu);W(2,R(20)<<16);
AT(0x80071990u);W(3,0x800a0000u);
AT(0x80071994u);L(3,readmem(h,(R(3)+0xffffc24cu),4));
AT(0x80071998u);W(2,R(2)|0x00000010u);
AT(0x8007199cu);writemem(h,(R(3)+0x00000000u),R(2),4);T();
AT(0x800719a0u);W(2,0x800a0000u);
AT(0x800719a4u);L(2,readmem(h,(R(2)+0xffffc250u),4));
AT(0x800719a8u);W(4,R(4)|0x00000201u);
AT(0x800719acu);writemem(h,(R(2)+0x00000000u),R(4),4);T();
h->pc=0x800719b0u;return 1;
}
case 0x80071db8u:{
AT(0x80071db8u);{uint32_t dest=0x80071dd8u;W(0,0x80071dc0u);
AT(0x80071dbcu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071e24u:{
AT(0x80071e24u);W(3,0x800a0000u);
AT(0x80071e28u);L(3,readmem(h,(R(3)+0xffffc274u),4));
AT(0x80071e2cu);W(2,0x800a0000u);
AT(0x80071e30u);L(2,readmem(h,(R(2)+0xffffc278u),4));
AT(0x80071e34u);W(0,R(0)<<0);
AT(0x80071e38u);{uint32_t dest=(R(3)!=R(2))?0x80071ed4u:0x80071e40u;W(0,0x80071e40u);
AT(0x80071e3cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80071e80u:{
AT(0x80071e80u);L(2,readmem(h,(R(3)+0x00000000u),4));
AT(0x80071e84u);W(0,R(0)<<0);
AT(0x80071e88u);W(2,R(2)&R(4));
AT(0x80071e8cu);{uint32_t dest=(R(2)==R(0))?0x80071e80u:0x80071e94u;W(0,0x80071e94u);
AT(0x80071e90u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007204cu:{
AT(0x8007204cu);L(31,readmem(h,(R(29)+0x00000020u),4));
AT(0x80072050u);L(19,readmem(h,(R(29)+0x0000001cu),4));
AT(0x80072054u);L(18,readmem(h,(R(29)+0x00000018u),4));
AT(0x80072058u);L(17,readmem(h,(R(29)+0x00000014u),4));
AT(0x8007205cu);L(16,readmem(h,(R(29)+0x00000010u),4));
AT(0x80072060u);W(29,R(29)+0x00000028u);
AT(0x80072064u);{uint32_t dest=R(31);W(0,0x8007206cu);
AT(0x80072068u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d81cu:{
AT(0x8007d81cu);L(2,readmem(h,(R(6)+0x00000000u),4));
AT(0x8007d820u);W(0,R(0)<<0);
AT(0x8007d824u);W(2,R(2)|R(3));
AT(0x8007d828u);writemem(h,(R(6)+0x00000000u),R(2),4);T();
h->pc=0x8007d82cu;return 1;
}
case 0x8007d8a8u:{
AT(0x8007d8a8u);W(1,0x800f0000u);
AT(0x8007d8acu);W(1,R(1)+R(17));
AT(0x8007d8b0u);L(2,readmem(h,(R(1)+0xffffafa3u),1));
AT(0x8007d8b4u);W(0,R(0)<<0);
AT(0x8007d8b8u);{uint32_t dest=(R(2)!=R(19))?0x8007d8ccu:0x8007d8c0u;W(0,0x8007d8c0u);
AT(0x8007d8bcu);W(4,R(0)+R(0));
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007d964u:{
AT(0x8007d964u);W(1,0x800f0000u);
AT(0x8007d968u);W(1,R(1)+R(17));
AT(0x8007d96cu);L(2,(int16_t)readmem(h,(R(1)+0xffffafb0u),2));
AT(0x8007d970u);W(0,R(0)<<0);
AT(0x8007d974u);{uint32_t dest=(R(2)==R(0))?0x8007d990u:0x8007d97cu;W(0,0x8007d97cu);
AT(0x8007d978u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x8007da2cu:{
AT(0x8007da2cu);L(2,readmem(h,(R(5)+0x00000000u),1));
AT(0x8007da30u);W(0,R(0)<<0);
AT(0x8007da34u);W(2,R(2)&0x00000008u);
AT(0x8007da38u);{uint32_t dest=(R(2)==R(0))?0x8007da5cu:0x8007da40u;W(0,0x8007da40u);
AT(0x8007da3cu);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80081cc8u:{
AT(0x80081cc8u);L(31,readmem(h,(R(29)+0x00000010u),4));
AT(0x80081cccu);W(29,R(29)+0x00000018u);
AT(0x80081cd0u);{uint32_t dest=R(31);W(0,0x80081cd8u);
AT(0x80081cd4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082b18u:{
AT(0x80082b18u);W(21,0x800a0000u);
AT(0x80082b1cu);W(21,R(21)+0xffffcd94u);
AT(0x80082b20u);W(18,0x800a0000u);
AT(0x80082b24u);W(18,R(18)+0xffffcfccu);
AT(0x80082b28u);W(22,R(18)+0x00000001u);
AT(0x80082b2cu);W(19,R(18)+0x00000002u);
AT(0x80082b30u);W(2,R(2)+0x000003c0u);
AT(0x80082b34u);W(1,0x800e0000u);
AT(0x80082b38u);writemem(h,(R(1)+0xffff8160u),R(2),4);T();
AT(0x80082b3cu);W(2,0x80010000u);
AT(0x80082b40u);W(2,R(2)+0x00006224u);
AT(0x80082b44u);W(1,0x800e0000u);
AT(0x80082b48u);writemem(h,(R(1)+0xffff8164u),R(0),4);T();
AT(0x80082b4cu);W(1,0x800e0000u);
AT(0x80082b50u);writemem(h,(R(1)+0xffff8168u),R(2),4);T();
h->pc=0x80082b54u;return 1;
}
case 0x80082c10u:{
AT(0x80082c10u);W(2,R(0)+R(0));
h->pc=0x80082c14u;return 1;
}
case 0x80082cd4u:{
AT(0x80082cd4u);L(2,readmem(h,(R(19)+0x00000000u),1));
AT(0x80082cd8u);W(0,R(0)<<0);
AT(0x80082cdcu);W(6,R(2)&0x000000ffu);
AT(0x80082ce0u);{uint32_t dest=(R(6)==R(0))?0x80082d24u:0x80082ce8u;W(0,0x80082ce8u);
AT(0x80082ce4u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80082fc4u:{
AT(0x80082fc4u);{uint32_t dest=0x8006d51cu;W(31,0x80082fccu);
AT(0x80082fc8u);W(4,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80083084u:{
AT(0x80083084u);{uint32_t dest=(R(2)!=R(0))?0x800831a0u:0x8008308cu;W(0,0x8008308cu);
AT(0x80083088u);W(2,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084be4u:{
AT(0x80084be4u);{uint32_t dest=0x8006d51cu;W(31,0x80084becu);
AT(0x80084be8u);W(4,R(0)+0xffffffffu);
if(!h->stopped) h->pc=dest;return 1;}
}
case 0x80084c1cu:{
AT(0x80084c1cu);L(3,readmem(h,(R(17)+0xfffffffcu),4));
AT(0x80084c20u);W(0,R(0)<<0);
AT(0x80084c24u);W(3,R(3)+0x0000003cu);
AT(0x80084c28u);W(3,(int32_t)(R(3))<(int32_t)(R(2)));
AT(0x80084c2cu);{uint32_t dest=(R(3)==R(0))?0x80084c48u:0x80084c34u;W(0,0x80084c34u);
AT(0x80084c30u);W(0,R(0)<<0);
if(!h->stopped) h->pc=dest;return 1;}
}
default:return 0;}}
