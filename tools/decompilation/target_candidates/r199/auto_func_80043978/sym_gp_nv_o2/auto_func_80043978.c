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

extern u8 data_80096c0c[];
extern u8 data_800127c8[];
extern u8 data_8009e880[];
extern u8 data_8009e96c[];
extern u8 data_8008aa24[];
extern u8 data_8008aa28[];
extern u8 data_8008aa2c[];
extern u8 data_8008aa30[];
extern u8 data_800127d4[];
extern u8 data_8009e8c0[];
extern u8 data_800ed0ec[];
extern u8 data_800127ec[];
extern u8 data_800ed110[];
extern u8 data_80012804[];
extern u8 data_800ed0e4[];
extern u8 data_8001281c[];
extern u8 data_8009e81c[];
extern u8 data_8009e7e0[];
extern u8 data_80012834[];
extern u8 data_8009e7ec[];
extern u8 data_8001284c[];
extern u8 data_8009e830[];
extern u8 data_80012864[];
extern u8 data_8009e778[];
extern u8 data_8001287c[];
extern u8 data_8009e740[];
extern u8 data_8009e82c[];
extern u8 data_8009e834[];
extern u32 gp_w_a8 __asm__("168($gp)");
extern u32 gp_w_ac __asm__("172($gp)");
extern int libapi_printf(),libapi_strcmp(),auto_func_80069e04(),xbuild_8001dbb0();
int auto_func_80043978(const s16 *codes){
    char text[21];int i;
    for(i=0;i<20;i++)text[i]=B(((u32)data_80096c0c)+codes[i]);text[i]=0;
    libapi_printf(((u32)data_800127c8),text);
    if(!libapi_strcmp(text,gp_w_a8))I(((u32)data_8009e880))=1;
    else if(!libapi_strcmp(text,gp_w_ac))I(((u32)data_8009e96c))=31;
    else if(!libapi_strcmp(text,W(((u32)data_8008aa24))))W(((u32)data_8009e96c))|=0x11;
    else if(!libapi_strcmp(text,W(((u32)data_8008aa28))))W(((u32)data_8009e96c))|=0x12;
    else if(!libapi_strcmp(text,W(((u32)data_8008aa2c))))W(((u32)data_8009e96c))|=0x16;
    else if(!libapi_strcmp(text,W(((u32)data_8008aa30))))W(((u32)data_8009e96c))|=0x18;
    else if(!libapi_strcmp(text,((u32)data_800127d4))){I(((u32)data_8009e8c0))=1;I(((u32)data_800ed0ec))=1;}
    else if(!libapi_strcmp(text,((u32)data_800127ec))){I(((u32)data_8009e8c0))=1;I(((u32)data_800ed110))=1;}
    else if(!libapi_strcmp(text,((u32)data_80012804)))I(((u32)data_800ed0e4))=1;
    else if(!libapi_strcmp(text,((u32)data_8001281c))){I(((u32)data_8009e81c))=1;W(((u32)data_8009e7e0))^=1;W(((u32)data_800ed110))^=1;}
    else if(!libapi_strcmp(text,((u32)data_80012834))){I(((u32)data_8009e7e0))=1;I(((u32)data_8009e7ec))=1;}
    else if(!libapi_strcmp(text,((u32)data_8001284c)))I(((u32)data_8009e830))=1;
    else if(!libapi_strcmp(text,((u32)data_80012864)))I(((u32)data_8009e778))=1;
    else if(!libapi_strcmp(text,((u32)data_8001287c))){
        I(((u32)data_8009e830))=1;I(((u32)data_8009e7ec))=1;I(((u32)data_8009e7e0))=1;I(((u32)data_8009e880))=1;I(((u32)data_8009e740))=1;I(((u32)data_8009e8c0))=1;I(((u32)data_8009e82c))=1;I(((u32)data_8009e96c))=31;I(((u32)data_8009e834))=1;I(((u32)data_800ed0ec))=1;I(((u32)data_800ed0e4))=1;I(((u32)data_800ed110))=1;
    }else return 0;
    auto_func_80069e04(4,0,1);xbuild_8001dbb0();return 1;
}
