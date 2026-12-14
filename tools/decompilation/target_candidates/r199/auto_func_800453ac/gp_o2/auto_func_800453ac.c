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

extern volatile u32 gp_w_15bc __asm__("5564($gp)");
extern volatile u8 gp_b_15b8 __asm__("5560($gp)");
extern volatile u8 gp_b_15b9 __asm__("5561($gp)");
extern volatile u8 gp_b_15ba __asm__("5562($gp)");
extern int SetDrawMode(),auto_func_80044acc();
#define ALLOC(p,n) do{(p)=PTR(W(0x8009e888));W(0x8009e888)=(u32)((p)+(n));}while(0)
#define LINK(p) do{u8 *ot=PTR(W(0x8009e78c))+128;W(p)=(W(p)&0xff000000U)|(W(ot)&MASK24);W(ot)=(W(ot)&0xff000000U)|((u32)(p)&MASK24);}while(0)
void auto_func_800453ac(int frame){
    u32 i,maxwidth=0,width,units;int wide=W(W(0x8009e78c)+0x98)==640;u16 x,y,u,v,x2,y2;u8 *p,*tex;
    if(W(0x8009e860)<W(0x8009e888))return;
    for(i=0;i<gp_w_15bc;i++){
        units=W(0x800a5570+i*4);if(!units)continue;
        tex=PTR(0x80105364)+i*20;x=H(0x800a55b8+i*4);y=H(0x800a55ba+i*4);u=H(tex+10);v=H(tex+12);width=units*16;
        if(wide){
            ALLOC(p,40);B(p+3)=9;B(p+7)=0x2c;B(p+4)=gp_b_15b8;B(p+5)=gp_b_15b9;B(p+6)=gp_b_15ba;
            x2=x+units*32-1;y2=y+16;H(p+8)=x;H(p+10)=y;H(p+16)=x2;H(p+18)=y;H(p+24)=x;H(p+26)=y2;H(p+32)=x2;H(p+34)=y2;
            B(p+12)=u;B(p+13)=v;B(p+20)=u+width-1;B(p+21)=v;B(p+28)=u;B(p+29)=v+16;B(p+36)=u+width-1;B(p+37)=v+16;H(p+14)=H(tex+6);H(p+22)=H(tex+8);LINK(p);
        }else{
            ALLOC(p,20);B(p+3)=4;B(p+7)=0x64;B(p+4)=gp_b_15b8;B(p+5)=gp_b_15b9;B(p+6)=gp_b_15ba;H(p+8)=x;H(p+10)=y;B(p+12)=u;B(p+13)=v;H(p+14)=H(tex+6);H(p+16)=width;H(p+18)=16;LINK(p);
            ALLOC(p,12);SetDrawMode(p,0,1,H(tex+8),0);LINK(p);
        }
        if(maxwidth<width)maxwidth=width;
    }
    if(frame)auto_func_80044acc((s16)(H(0x800a55b8)-3),(s16)(H(0x800a55ba)-3),(s16)(maxwidth+5),(s16)(gp_w_15bc*16+5),24,24,24,0);
}
