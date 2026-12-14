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

extern int auto_func_8001d658(),auto_func_80046328(),auto_func_80046c08(),auto_func_800491ac(),auto_func_8005a5e8(),auto_func_8005b754(),func_80046bcc(),muf_loader(),split_80047238(),xbuild_8001d204(),xbuild_8001d5c0(),xbuild_8004849c();
void auto_func_8005be58(void){
    u32 a[7],b[8]; u8 *s=(u8*)a,*t=(u8*)b;int i;u32 p;
    I(0x8009e738)=1;
    if(!I(0x8009e8c0)){W(0x8009e96c)|=0x10|(1U<<(SH(0x8009e8ce)&31));if(SH(0x8009e764)==2){I(0x8009e880)=1;I(0x800ed110)=1;}}
    do{muf_loader();if(!split_80047238(0x80015164))break;auto_func_8005b754(1,0x8001517c);}while(1);
    for(i=0;i<7;i++)a[i]=W(0x8001518c+i*4);s[15]='J';s[22]=H(0x8009e8ce)+'0';
    while((u16)func_80046bcc(a))auto_func_8005b754(1,a);
    xbuild_8001d204(0);auto_func_8001d658(5);xbuild_8004849c(0,0,0);auto_func_800491ac(640);auto_func_80046c08(1);
    while(H(0x80176218)&0x20){}while(!(H(0x80176218)&0x20)){}
    auto_func_80046328(1);xbuild_8001d204(1);xbuild_8001d5c0();
    for(i=0;i<7;i++)a[i]=W(0x800151a8+i*4);s[16]='J';s[21]=H(0x8009e8ce)+'0';s[22]=H(0x8009e764)+'0';
    for(i=0;i<7;i++)b[i]=W(0x800151c4+i*4);t[28]=B(0x800151e0);t[16]='J';t[21]='J';t[22]=H(0x8009e8ce)+'0';t[23]=H(0x8009e764)+'0';
    auto_func_8005a5e8(a,b,5);auto_func_80046328(1);
    for(i=0;i<5;i++)a[i]=W(0x800151e4+i*4);H(s+20)=H(0x800151f8);
    I(0x8009e738)=0;p=(I(0x8009e880)&&I(0x8009e82c))?0x800151fc:0x80015214;
    auto_func_8005a5e8(a,p,5);I(0x8009e738)=1;auto_func_80046328(3);I(0x8009e738)=0;
}
