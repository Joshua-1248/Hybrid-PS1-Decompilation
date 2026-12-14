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

extern volatile s16 gp_sh_1730 __asm__("5936($gp)");
extern volatile s16 gp_sh_14e4 __asm__("5348($gp)");
extern volatile u16 gp_h_14e0 __asm__("5344($gp)");
extern volatile s16 gp_sh_14e0 __asm__("5344($gp)");
extern volatile u16 gp_h_1704 __asm__("5892($gp)");
extern volatile s16 gp_sh_1704 __asm__("5892($gp)");
extern volatile s16 gp_sh_17a2 __asm__("6050($gp)");
extern volatile s16 gp_sh_18ec __asm__("6380($gp)");
extern int auto_func_80068330(),auto_func_800692e4(),auto_trap_80060e74();
void auto_func_80024340(void) {
    s16 offset, level; s32 index, value; u8 *seq, *object; u16 pos[3];
    if (gp_sh_1730 != 0) {
        gp_sh_1730 -= 8;
        if (gp_sh_1730 < 0) gp_sh_1730 = 0;
    }
    offset=gp_sh_14e4;
    if(offset!=0){
        index=I(0x80156dbc); seq=PTR(0x80089c94)+index*64;
        gp_h_14e0++;
        if(seq[offset+1]<gp_sh_14e0){
            gp_sh_14e4=offset+2; gp_h_14e0=0;
            switch(seq[gp_sh_14e4]){
            case 0xfd: gp_sh_14e4=0;gp_sh_1730=0;break;
            case 0xfe: gp_sh_14e4=0;
                if(index>=4) auto_func_800692e4(0x8009d364,0,3,0,0,0,0,0,256,256);
                value=(s16)(gp_h_1704-2)>>2;goto adjust;
            case 0xff: gp_sh_14e4=0;value=(gp_sh_1704>>2)+1;
            adjust:
                gp_h_1704=value;if(value>=10) gp_h_1704=9;
                level=gp_sh_1704; gp_sh_1730=level*768;
                gp_sh_17a2=((s32)((u32)(level*3)<<24)>>22)+20;
                break;
            }
            index=I(0x80156dbc); value=B(0x80089c94+index*64+gp_sh_14e4);
            gp_sh_18ec=value;
            if(value==220){
                pos[1]=H(0x8009e8c6)+32;pos[0]=H(0x800ee2e4);pos[2]=H(0x800ee2e6);
                auto_trap_80060e74(0x800ee2d0,pos,SH(0x800ee2ee),I(0x80156dbc),SH(0x8008968c+index*44),1,0);
                object=PTR(0x8008968c)+I(0x80156dbc)*44;
                auto_func_80068330(SH(object+32),SH(object+38));
            }
        }
    }else gp_h_1704=gp_sh_1730>>10;
    gp_sh_18ec=B(0x80089c94+I(0x80156dbc)*64+gp_sh_14e4);
}
