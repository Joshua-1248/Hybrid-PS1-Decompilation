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

extern int auto_func_80068330(),auto_func_800692e4(),auto_trap_80060e74();
void auto_func_80024340(void) {
    s16 offset, level; s32 index, value; u8 *seq, *object; u16 pos[3];
    if (SH(GP(0x1730)) != 0) {
        SH(GP(0x1730)) -= 8;
        if (SH(GP(0x1730)) < 0) SH(GP(0x1730)) = 0;
    }
    offset=SH(GP(0x14e4));
    if(offset!=0){
        index=I(0x80156dbc); seq=PTR(0x80089c94)+index*64;
        H(GP(0x14e0))++;
        if(seq[offset+1]<SH(GP(0x14e0))){
            SH(GP(0x14e4))=offset+2; H(GP(0x14e0))=0;
            switch(seq[SH(GP(0x14e4))]){
            case 0xfd: SH(GP(0x14e4))=0;SH(GP(0x1730))=0;break;
            case 0xfe: SH(GP(0x14e4))=0;
                if(index>=4) auto_func_800692e4(0x8009d364,0,3,0,0,0,0,0,256,256);
                value=(s16)(H(GP(0x1704))-2)>>2;goto adjust;
            case 0xff: SH(GP(0x14e4))=0;value=(SH(GP(0x1704))>>2)+1;
            adjust:
                H(GP(0x1704))=value;if(value>=10) H(GP(0x1704))=9;
                level=SH(GP(0x1704)); SH(GP(0x1730))=level*768;
                SH(GP(0x17a2))=((s32)((u32)(level*3)<<24)>>22)+20;
                break;
            }
            index=I(0x80156dbc); value=B(0x80089c94+index*64+SH(GP(0x14e4)));
            SH(GP(0x18ec))=value;
            if(value==220){
                pos[1]=H(0x8009e8c6)+32;pos[0]=H(0x800ee2e4);pos[2]=H(0x800ee2e6);
                auto_trap_80060e74(0x800ee2d0,pos,SH(0x800ee2ee),I(0x80156dbc),SH(0x8008968c+index*44),1,0);
                object=PTR(0x8008968c)+I(0x80156dbc)*44;
                auto_func_80068330(SH(object+32),SH(object+38));
            }
        }
    }else H(GP(0x1704))=SH(GP(0x1730))>>10;
    SH(GP(0x18ec))=B(0x80089c94+I(0x80156dbc)*64+SH(GP(0x14e4)));
}
