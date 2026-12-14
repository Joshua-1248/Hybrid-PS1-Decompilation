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

extern u8 data_800f7db8[];
extern u8 data_8009e738[];
extern u8 data_8008b110[];
extern u8 data_800150cc[];
extern u8 data_80176218[];
extern int auto_func_8001d658(),auto_func_80045ed0(),auto_func_80046274(),auto_func_80046c08(),auto_func_80048b30(),auto_func_80048c94(),auto_func_800491ac(),auto_func_8005b754(),auto_leaf_80045064(),func_80046bcc(),xbuild_8001d204(),xbuild_8001d5c0(),xbuild_80044f14(),xbuild_8004507c(),xbuild_800458b4(),xbuild_8004849c(),xbuild_8005a1e0();
void auto_func_8005a5e8(int file,int title,int sound){
    int stride,top=256,step=1,mode=2,y,line;u16 *first= (u16*)((u32)data_800f7db8),*p,*begin,*second=0;u16 end;
    if(I(((u32)data_8009e738))){stride=20;xbuild_8004507c(W(((u32)data_8008b110)),18,20);}else stride=16;
    while((u16)func_80046bcc(file)!=0)auto_func_8005b754(1,((u32)data_800150cc));
    xbuild_8005a1e0(title);auto_leaf_80045064(255,255,255);
    if(sound){xbuild_8001d204(0);auto_func_8001d658((u16)sound);}
    xbuild_8004849c(0,0,0);auto_func_800491ac(640);
    do {
        auto_func_80046c08(0);p=first;line=0;y=top;
        while(*p){
            if(line==1)second=p;line++;begin=p;
            while(*p&&*p!=10)p++;
            end=*p;*p=0;xbuild_80044f14(begin);auto_func_80046274(y);auto_func_80045ed0();
            if(end){*p=10;p++;}y+=stride;if(y>=257)break;
        }
        top-=step;xbuild_800458b4();if(top< -32){top+=stride;first=second;}
        auto_func_80048c94();auto_func_80048c94();auto_func_80048b30(mode);
        if(y<=0||((*(volatile u16 *)((u32)data_80176218))&0x8f0))break;
        step=2;if((*(volatile u16 *)((u32)data_80176218))&0x1000)mode=2;else {step=1;mode=((*(volatile u16 *)((u32)data_80176218))&0x4000)?4:2;}
    }while(1);
    if(sound){xbuild_8001d5c0();xbuild_8001d204(1);}
}
