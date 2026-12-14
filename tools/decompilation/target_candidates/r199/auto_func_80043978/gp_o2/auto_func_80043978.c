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

extern volatile u32 gp_w_a8 __asm__("168($gp)");
extern volatile u32 gp_w_ac __asm__("172($gp)");
extern int libapi_printf(),libapi_strcmp(),auto_func_80069e04(),xbuild_8001dbb0();
int auto_func_80043978(const s16 *codes){
    char text[21];int i;
    for(i=0;i<20;i++)text[i]=B(0x80096c0c+codes[i]);text[i]=0;
    libapi_printf(0x800127c8,text);
    if(!libapi_strcmp(text,gp_w_a8))I(0x8009e880)=1;
    else if(!libapi_strcmp(text,gp_w_ac))I(0x8009e96c)=31;
    else if(!libapi_strcmp(text,W(0x8008aa24)))W(0x8009e96c)|=0x11;
    else if(!libapi_strcmp(text,W(0x8008aa28)))W(0x8009e96c)|=0x12;
    else if(!libapi_strcmp(text,W(0x8008aa2c)))W(0x8009e96c)|=0x16;
    else if(!libapi_strcmp(text,W(0x8008aa30)))W(0x8009e96c)|=0x18;
    else if(!libapi_strcmp(text,0x800127d4)){I(0x8009e8c0)=1;I(0x800ed0ec)=1;}
    else if(!libapi_strcmp(text,0x800127ec)){I(0x8009e8c0)=1;I(0x800ed110)=1;}
    else if(!libapi_strcmp(text,0x80012804))I(0x800ed0e4)=1;
    else if(!libapi_strcmp(text,0x8001281c)){I(0x8009e81c)=1;W(0x8009e7e0)^=1;W(0x800ed110)^=1;}
    else if(!libapi_strcmp(text,0x80012834)){I(0x8009e7e0)=1;I(0x8009e7ec)=1;}
    else if(!libapi_strcmp(text,0x8001284c))I(0x8009e830)=1;
    else if(!libapi_strcmp(text,0x80012864))I(0x8009e778)=1;
    else if(!libapi_strcmp(text,0x8001287c)){
        I(0x8009e830)=1;I(0x8009e7ec)=1;I(0x8009e7e0)=1;I(0x8009e880)=1;I(0x8009e740)=1;I(0x8009e8c0)=1;I(0x8009e82c)=1;I(0x8009e96c)=31;I(0x8009e834)=1;I(0x800ed0ec)=1;I(0x800ed0e4)=1;I(0x800ed110)=1;
    }else return 0;
    auto_func_80069e04(4,0,1);xbuild_8001dbb0();return 1;
}
