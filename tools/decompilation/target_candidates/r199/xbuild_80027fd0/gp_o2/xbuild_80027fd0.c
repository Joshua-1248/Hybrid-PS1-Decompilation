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

extern volatile s32 gp_i_1740 __asm__("5952($gp)");
extern volatile u32 gp_w_1868 __asm__("6248($gp)");
extern int resetgraph(),auto_leaf_8006e220(),setdefdrawenv(),setdefdispenv(),setdispmask(),clearotagr(),putdrawenv(),putdispenv(),drawotag(),drawsync(),vsync();
/* Nonreturning display test loop, not normal frame presentation. */
void xbuild_80027fd0(int mode){
    int i;u8 counter;u8 *p,*env;u32 link;
    resetgraph(0);auto_leaf_8006e220(0);
    setdefdrawenv(0x800f8dc0,0,0,320,240);setdefdrawenv(0x800f8ec0,0,240,320,240);
    setdefdispenv(0x800f8e1c,0,240,320,240);setdefdispenv(0x800f8f1c,0,0,320,240);
    for(i=0;i<2;i++){p=PTR(0x800f8e38)+i*256;B(p+3)=3;B(p+7)=2;H(p+12)=320;H(p+14)=240;}
    H(0x800f8e40)=0;H(0x800f8e42)=0;H(0x800f8f40)=0;H(0x800f8f42)=240;
    gp_i_1740=0;setdispmask(1);
    counter=0;
    for(;;){
        i=1-gp_i_1740;gp_i_1740=i;gp_w_1868=0x800f8dc0+i*256;
        p=PTR(0x800f8e38)+i*256;
        if(mode){B(p+4)=(counter&1)?255:0;p=PTR(0x800f8e38)+gp_i_1740*256;B(p+5)=(counter&mode)?255:0;B(0x800f8e3e + gp_i_1740*256)=counter<<((mode+1)&31);}
        else {B(p+4)=32;B(p+5)=0;B(p+6)=counter;}
        clearotagr(gp_w_1868+0x70,2);
        env=PTR(gp_w_1868);W(env+0x78)=(W(env+0x78)&0xff000000U)|(W(env+0x70)&MASK24);
        link=(u32)(env+0x78)&MASK24; W(env+0x70)=(W(env+0x70)&0xff000000U)|link;
        putdrawenv(env);putdispenv(gp_w_1868+0x5c);drawotag(gp_w_1868+0x78);
        if(!mode){drawsync(0);vsync(0);}counter++;
    }
}
