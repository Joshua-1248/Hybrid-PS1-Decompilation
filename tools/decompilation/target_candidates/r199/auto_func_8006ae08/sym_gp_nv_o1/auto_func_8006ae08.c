/* Japanese 5.877, fixed-address PS1 C89 candidate helpers. Not a portable PC API. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
#define B(a) (*(u8 *)(a))
#define SB(a) (*(s8 *)(a))
#define H(a) (*(u16 *)(a))
#define SH(a) (*(s16 *)(a))
#define W(a) (*(u32 *)(a))
#define I(a) (*(s32 *)(a))
#define GP(o) (0x8009d054U+(o))
#define PTR(a) ((u8 *)(a))
#define MASK24 0xffffffU

extern u8 data_800157f0[];
extern u8 data_8009e824[];
extern u8 data_8009e8ce[];
extern u8 data_80156d94[];
extern u8 data_80156d98[];
extern u8 data_8009e82c[];
extern u8 data_8009e740[];
extern u8 data_8009e96c[];
extern u8 data_8009e880[];
extern u8 data_8009e764[];
extern u8 data_8009d5a8[];
extern u8 data_8009d5ac[];
extern u8 data_8009d5b0[];
extern u8 data_80156d8c[];
extern u8 data_80156d90[];
extern u8 data_80156da8[];
extern u8 data_80156da4[];
extern u8 data_80156db0[];
extern u8 data_80156db8[];
extern u8 data_800ee318[];
extern u8 data_800ee31a[];
extern u8 data_80156dbc[];
extern u8 data_80156dc4[];
extern u8 data_800db638[];
extern u8 data_8008973c[];
extern u8 data_800897ec[];
extern u32 gp_w_1670 __asm__("5744($gp)");
extern int libapi_printf();
/* 52-byte persistent state record; offsets are provisional names. */
void auto_func_8006ae08(u8 *out){
    int i;u8 *obj;int k;
    libapi_printf(((u32)data_800157f0),SH(((u32)data_8009e824)),SH(((u32)data_8009e8ce)),I(((u32)data_80156d94)),I(((u32)data_80156d98)),W(out+32));
    W(out+16)=(W(out+16)&~0x100U)|((W(((u32)data_8009e82c))&1)<<8);
    W(out+16)=(W(out+16)&~0x200U)|((W(((u32)data_8009e740))&1)<<9);
    B(out+22)=W(((u32)data_8009e96c));
    W(out+16)=(W(out+16)&~0x800U)|((W(((u32)data_8009e880))&1)<<11);
    B(out+20)=H(((u32)data_8009e764));W(out+4)=W(((u32)data_8009d5a8));W(out+8)=W(((u32)data_8009d5ac));W(out+12)=W(((u32)data_8009d5b0));W(out)=gp_w_1670;B(out+21)=H(((u32)data_8009e8ce));
    W(out+16)=(W(out+16)&~0x400U)|((W(((u32)data_80156d8c))&1)<<10);
    B(out+23)=W(((u32)data_80156d90))!=0;B(out+24)=W(((u32)data_80156da8))!=0;B(out+25)=W(((u32)data_80156da4))!=0;B(out+26)=W(((u32)data_80156db0))!=0;B(out+27)=W(((u32)data_80156db8))!=0;
    B(out+28)=(SH(((u32)data_800ee318))+3)>>2;B(out+29)=(SH(((u32)data_800ee31a))+3)>>2;B(out+30)=W(((u32)data_80156dbc));B(out+31)=W(((u32)data_80156dc4));B(out+19)=H(((u32)data_8009e824));
    for(i=0;i<8;i++)H(out+36+2*i)=H(((u32)data_800db638)+2*i);
    for(i=4,obj=PTR(((u32)data_8008973c));i<24;i++,obj+=44)if(H(obj+18)&&SB(obj+11)>0){k=SB(obj+16);H(out+36+2*k)+=SB(obj+9);}
    W(out+32)=0;for(i=8,obj=PTR(((u32)data_800897ec));i<32;i++,obj+=44)if(H(obj+18))W(out+32)|=1U<<(i-8);
}
