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

extern u8 data_8009e888[];
extern u8 data_8009e78c[];
extern int xbuild_8004790c();
#define ALLOC(p,n) do{(p)=PTR(W(((u32)data_8009e888)));W(((u32)data_8009e888))=(u32)((p)+(n));}while(0)
#define LINK(p) do{u8 *ot=PTR(W(((u32)data_8009e78c)))+128;W(p)=(W(p)&0xff000000U)|(W(ot)&MASK24);W(ot)=(W(ot)&0xff000000U)|((u32)(p)&MASK24);}while(0)
#define LINE(p,xa,ya,xb,yb,r,g,b) do{ALLOC(p,16);B(p+3)=3;B(p+7)=0x40;B(p+4)=r;B(p+5)=g;B(p+6)=b;H(p+8)=xa;H(p+10)=ya;H(p+12)=xb;H(p+14)=yb;LINK(p);}while(0)
void auto_func_80044acc(s16 x,s16 y,int w,int h,int r,int g,int b,int blend){
    u8 *p; s16 x2,y2;u8 hi_r,hi_g,hi_b,lo_r,lo_g,lo_b;
    if((u8)blend)xbuild_8004790c(blend&3);
    x2=x+w;y2=y+h;hi_r=r+32;hi_g=g+32;hi_b=b+32;lo_r=r-24;lo_g=g-24;lo_b=b-24;
    LINE(p,x,y,x2,y,hi_r,hi_g,hi_b);LINE(p,x2,y,x2,y2,hi_r,hi_g,hi_b);LINE(p,x,y2,x2,y2,lo_r,lo_g,lo_b);LINE(p,x,y,x,y2,lo_r,lo_g,lo_b);
    ALLOC(p,24);B(p+3)=5;B(p+7)=0x28;H(p+8)=x;H(p+10)=y;H(p+12)=x2;H(p+14)=y;H(p+16)=x;H(p+18)=y2;H(p+20)=x2;H(p+22)=y2;B(p+4)=r;B(p+5)=g;B(p+6)=b;
    if((u8)blend)B(p+7)|=2;else B(p+7)&=0xfd;LINK(p);
    if((u8)blend)xbuild_8004790c(0);
}
