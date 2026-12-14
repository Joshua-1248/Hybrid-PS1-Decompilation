/* Japanese 5.877, fixed-address PS1 C89 candidate helpers. Not a portable PC API. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
#define B(a) (*(volatile u8 *)(a))
#define SB(a) (*(volatile s8 *)(a))
#define H(a) (*(volatile u16 *)(a))
#define SH(a) (*(volatile s16 *)(a))
#define W(a) (*(volatile u32 *)(a))
#define I(a) (*(volatile s32 *)(a))
#define GP(o) (0x8009d054U+(o))
#define PTR(a) ((u8 *)(a))
#define MASK24 0xffffffU

extern volatile u32 gp_w_1670 __asm__("5744($gp)");
extern int libapi_printf();
/* 52-byte persistent state record; offsets are provisional names. */
void auto_func_8006ae08(u8 *out){
    int i;u8 *obj;int k;
    libapi_printf(0x800157f0,SH(0x8009e824),SH(0x8009e8ce),I(0x80156d94),I(0x80156d98),W(out+32));
    W(out+16)=(W(out+16)&~0x100U)|((W(0x8009e82c)&1)<<8);
    W(out+16)=(W(out+16)&~0x200U)|((W(0x8009e740)&1)<<9);
    B(out+22)=W(0x8009e96c);
    W(out+16)=(W(out+16)&~0x800U)|((W(0x8009e880)&1)<<11);
    B(out+20)=H(0x8009e764);W(out+4)=W(0x8009d5a8);W(out+8)=W(0x8009d5ac);W(out+12)=W(0x8009d5b0);W(out)=gp_w_1670;B(out+21)=H(0x8009e8ce);
    W(out+16)=(W(out+16)&~0x400U)|((W(0x80156d8c)&1)<<10);
    B(out+23)=W(0x80156d90)!=0;B(out+24)=W(0x80156da8)!=0;B(out+25)=W(0x80156da4)!=0;B(out+26)=W(0x80156db0)!=0;B(out+27)=W(0x80156db8)!=0;
    B(out+28)=(SH(0x800ee318)+3)>>2;B(out+29)=(SH(0x800ee31a)+3)>>2;B(out+30)=W(0x80156dbc);B(out+31)=W(0x80156dc4);B(out+19)=H(0x8009e824);
    for(i=0;i<8;i++)H(out+36+2*i)=H(0x800db638+2*i);
    for(i=4,obj=PTR(0x8008973c);i<24;i++,obj+=44)if(H(obj+18)&&SB(obj+11)>0){k=SB(obj+16);H(out+36+2*k)+=SB(obj+9);}
    W(out+32)=0;for(i=8,obj=PTR(0x800897ec);i<32;i++,obj+=44)if(H(obj+18))W(out+32)|=1U<<(i-8);
}
