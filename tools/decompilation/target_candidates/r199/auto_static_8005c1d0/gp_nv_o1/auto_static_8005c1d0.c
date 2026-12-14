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

extern int auto_func_80046c08(),auto_func_800488d8(),auto_func_80048c94(),auto_func_800491ac(),auto_func_800595b8(),auto_func_8005b754(),auto_func_8005b9d8(),func_80046bcc(),muf_loader(),split_80047238(),vsync(),xbuild_80047a14(),xbuild_8004849c();
void auto_static_8005c1d0(void){
    int sel=0,down=1,up=1,confirm=1,blink=0,elapsed;u32 tick,phase=0;
    do {muf_loader();if(!split_80047238(0x8001522c))break;auto_func_8005b754(1,0x80015244);}while(1);
    while((u16)func_80046bcc(0x80015254))auto_func_8005b754(1,0x8001526c);
    xbuild_8004849c(0,0,0);auto_func_800491ac(640);tick=(*(volatile u32 *)0x800ed114);
    for(;;){
        phase++;if(phase>=10){phase=0;blink^=1;}
        auto_func_80046c08(0);if((*(volatile s32 *)0x800ed0d4))auto_func_8005b9d8(1,1);
        if(blink&1)xbuild_80047a14(SH(0x8008cd24+4*sel),SH(0x8008cd26+4*sel),H(0x8008cd38+2*sel),1,96,96,96);
        if((*(volatile u32 *)0x800ed114)<tick)tick=(*(volatile u32 *)0x800ed114);
        elapsed=((*(volatile u32 *)0x800ed114)-tick)/960U;
        if((*(volatile s32 *)0x800ed0d4)){auto_func_8005b9d8(0,1);tick=(*(volatile u32 *)0x800ed114);}else auto_func_800595b8(540,24,(s16)(30-elapsed));
        if(elapsed>=31)elapsed=30;if(elapsed==30)break;
        auto_func_80048c94();auto_func_800488d8();vsync(0);
        if((*(volatile u16 *)0x80176218)&0x820){if(!confirm)break;}else confirm=0;
        if((*(volatile u16 *)0x80176218)&0x8000){if(!up){sel--;up=1;if(sel<0)sel=4;}}else up=0;
        if((*(volatile u16 *)0x80176218)&0x2000){if(!down){sel++;down=1;if(sel>=5)sel=0;}}else down=0;
    }
    I(0x8009d204)=B(0x8009d2f8+sel);
}
