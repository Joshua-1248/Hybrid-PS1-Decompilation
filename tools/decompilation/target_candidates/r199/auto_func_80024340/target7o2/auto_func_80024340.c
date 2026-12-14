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

extern u8 data_80156dbc[];
extern u8 data_80089c94[];
extern u8 data_8009d364[];
extern u8 data_8009e8c6[];
extern u8 data_800ee2e4[];
extern u8 data_800ee2e6[];
extern u8 data_800ee2d0[];
extern u8 data_800ee2ee[];
extern u8 data_8008968c[];
extern s16 gp_sh_1730 __asm__("5936($gp)");
extern s16 gp_sh_14e4 __asm__("5348($gp)");
extern u16 gp_h_14e0 __asm__("5344($gp)");
extern s16 gp_sh_14e0 __asm__("5344($gp)");
extern u16 gp_h_1704 __asm__("5892($gp)");
extern s16 gp_sh_1704 __asm__("5892($gp)");
extern s16 gp_sh_17a2 __asm__("6050($gp)");
extern s16 gp_sh_18ec __asm__("6380($gp)");
extern int auto_func_80068330(),auto_func_800692e4(),auto_trap_80060e74();
void auto_func_80024340(void) {
    s16 offset, level; int count; s32 index, value; u8 *seq, *object; u16 pos[3];
    if (gp_sh_1730 != 0) {
        gp_sh_1730 -= 8;
        if (gp_sh_1730 < 0) gp_sh_1730 = 0;
    }
    offset=gp_sh_14e4;
    if(offset!=0){
        { register u8 *base __asm__("$2") = data_80089c94;
          register int c __asm__("$3") = gp_h_14e0;
          index=I(((u32)data_80156dbc));
          c++; gp_h_14e0=c; count=(s16)c;
          __asm__ volatile("" : "=r"(base), "=r"(c) : "0"(base), "1"(c));
          seq=base+index*64;
        }
        if(seq[offset+1]<(s16)count){
            gp_sh_14e4=offset+2; gp_h_14e0=0;
            switch(seq[gp_sh_14e4]){
            case 0xfd: gp_sh_14e4=0;gp_sh_1730=0;break;
            case 0xfe: gp_sh_14e4=0;
                if(index>=4) auto_func_800692e4(((u32)data_8009d364),0,3,0,0,0,0,0,256,256);
                {register int v __asm__("$2")=(s16)(gp_h_1704-2)>>2; __asm__ volatile("" : "=r"(v):"0"(v)); value=v;}goto adjust;
            case 0xff: gp_sh_14e4=0;{register int v __asm__("$2")=(gp_sh_1704>>2)+1; __asm__ volatile("" : "=r"(v):"0"(v)); value=v;}
            adjust:
                gp_h_1704=value;if(value>=10) gp_h_1704=9;
                level=gp_sh_1704; gp_sh_1730=level*768;
                gp_sh_17a2=((s32)((u32)(level*3)<<24)>>22)+20;
                break;
            }
            { register u8 *base __asm__("$3")=data_80089c94; register int idx __asm__("$9")=I(((u32)data_80156dbc)); register int off __asm__("$4")=gp_sh_14e4;
              __asm__ volatile("" : "=r"(base),"=r"(idx),"=r"(off):"0"(base),"1"(idx),"2"(off));
              index=idx; value=*(base+idx*64+off); __asm__ volatile("" : : "r"(idx));
            }
            gp_sh_18ec=value;
            if(value==220){
                pos[1]=H(((u32)data_8009e8c6))+32;pos[0]=H(((u32)data_800ee2e4));pos[2]=H(((u32)data_800ee2e6));
                auto_trap_80060e74(((u32)data_800ee2d0),pos,SH(((u32)data_800ee2ee)),*(volatile int*)data_80156dbc,SH(((u32)data_8008968c)+index*44),1,0);
                object=PTR(((u32)data_8008968c))+I(((u32)data_80156dbc))*44;
                auto_func_80068330(SH(object+32),SH(object+38));
            }
        }
    }else gp_h_1704=gp_sh_1730>>10;
    { register u8 *base __asm__("$3")=data_80089c94; register int idx __asm__("$2")=I(((u32)data_80156dbc)); register int off __asm__("$4")=gp_sh_14e4;
        __asm__ volatile("" : "=r"(base),"=r"(idx),"=r"(off):"0"(base),"1"(idx),"2"(off));
        gp_sh_18ec=*(base+idx*64+off);
    }
}
