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

extern u8 data_8009e738[];
extern u8 data_8009e8c0[];
extern u8 data_8009e96c[];
extern u8 data_8009e8ce[];
extern u8 data_8009e764[];
extern u8 data_8009e880[];
extern u8 data_800ed110[];
extern u8 data_80015164[];
extern u8 data_8001517c[];
extern u8 data_8001518c[];
extern u8 data_80176218[];
extern u8 data_800151a8[];
extern u8 data_800151c4[];
extern u8 data_800151e0[];
extern u8 data_800151e4[];
extern u8 data_800151f8[];
extern u8 data_8009e82c[];
extern u8 data_800151fc[];
extern u8 data_80015214[];
extern int auto_func_8001d658(),auto_func_80046328(),auto_func_80046c08(),auto_func_800491ac(),auto_func_8005a5e8(),auto_func_8005b754(),func_80046bcc(),muf_loader(),split_80047238(),xbuild_8001d204(),xbuild_8001d5c0(),xbuild_8004849c();
void auto_func_8005be58(void){
    u32 a[7],b[8]; u8 *s=(u8*)a,*t=(u8*)b;int i;u32 p;
    I(((u32)data_8009e738))=1;
    if(!I(((u32)data_8009e8c0))){W(((u32)data_8009e96c))|=0x10|(1U<<(SH(((u32)data_8009e8ce))&31));if(SH(((u32)data_8009e764))==2){I(((u32)data_8009e880))=1;I(((u32)data_800ed110))=1;}}
    do{muf_loader();if(!split_80047238(((u32)data_80015164)))break;auto_func_8005b754(1,((u32)data_8001517c));}while(1);
    for(i=0;i<7;i++)a[i]=W(((u32)data_8001518c)+i*4);s[15]='J';s[22]=H(((u32)data_8009e8ce))+'0';
    while((u16)func_80046bcc(a))auto_func_8005b754(1,a);
    xbuild_8001d204(0);auto_func_8001d658(5);xbuild_8004849c(0,0,0);auto_func_800491ac(640);auto_func_80046c08(1);
    while((*(volatile u16 *)((u32)data_80176218))&0x20){}while(!((*(volatile u16 *)((u32)data_80176218))&0x20)){}
    auto_func_80046328(1);xbuild_8001d204(1);xbuild_8001d5c0();
    for(i=0;i<7;i++)a[i]=W(((u32)data_800151a8)+i*4);s[16]='J';s[21]=H(((u32)data_8009e8ce))+'0';s[22]=H(((u32)data_8009e764))+'0';
    for(i=0;i<7;i++)b[i]=W(((u32)data_800151c4)+i*4);t[28]=B(((u32)data_800151e0));t[16]='J';t[21]='J';t[22]=H(((u32)data_8009e8ce))+'0';t[23]=H(((u32)data_8009e764))+'0';
    auto_func_8005a5e8(a,b,5);auto_func_80046328(1);
    for(i=0;i<5;i++)a[i]=W(((u32)data_800151e4)+i*4);H(s+20)=H(((u32)data_800151f8));
    I(((u32)data_8009e738))=0;p=(I(((u32)data_8009e880))&&I(((u32)data_8009e82c)))?((u32)data_800151fc):((u32)data_80015214);
    auto_func_8005a5e8(a,p,5);I(((u32)data_8009e738))=1;auto_func_80046328(3);I(((u32)data_8009e738))=0;
}
