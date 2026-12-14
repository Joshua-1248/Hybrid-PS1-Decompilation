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

extern volatile u32 gp_w_1670 __asm__("5744($gp)");
extern int auto_leaf_800241c0();
void auto_func_8006b0c8(u8 *in){
    int i,j,k,flag,amount;u8 *obj;
    gp_w_1670=W(in);SH(0x8009e764)=B(in+20);I(0x80156d8c)=(W(in+16)>>10)&1;SH(0x8009e8ce)=B(in+21);
    I(0x80156da0)=B(in+24);I(0x80156d9c)=B(in+25);I(0x80156dac)=B(in+26);I(0x80156db4)=B(in+27);
    flag=(W(in+16)>>9)&1;I(0x8009e82c)=(W(in+16)>>8)&1;I(0x8009e740)=flag;
    W(0x8009e880)|=(W(in+16)>>11)&1;k=B(in+22);W(0x8009e96c)|=k;
    if(flag)I(0x800ed0e4)=1;if(W(0x8009e880))I(0x800ed110)=1;
    I(0x80156d90)=B(in+23)?SH(0x80089c34+2*SH(0x8009e764)):0;
    I(0x80156da8)=B(in+24)?SH(0x80089c44+2*SH(0x8009e764)):0;
    I(0x80156da4)=B(in+25)?SH(0x80089c1c+2*SH(0x8009e764)):0;
    I(0x80156db0)=B(in+26)?SH(0x80089c24+2*SH(0x8009e764)):0;
    I(0x80156db8)=B(in+27)?SH(0x80089c2c+2*SH(0x8009e764)):0;
    I(0x80156d94)=B(in+28)*4;I(0x80156d98)=B(in+29)*4;I(0x80156dbc)=B(in+30);auto_leaf_800241c0(B(in+30),flag,k);
    I(0x80156dc4)=B(in+31);SH(0x8009e824)=B(in+19);
    for(i=0;i<7;i++)H(0x800db638+i*2)=H(in+36+i*2);H(0x800db646)=0;
    for(i=0,obj=PTR(0x8008968c);i<8;i++,obj+=44){B(obj+9)=0;H(obj+18)=0;}
    for(i=8,obj=PTR(0x800897ec);i<32;i++,obj+=44){B(obj+9)=0;H(obj+18)=(W(in+32)>>(i-8))&1;}
    k=SH(0x8009e8ce);H(0x8008968c+k*44+18)=1;H(0x8008968c+(k+4)*44+18)=1;
    for(i=0;i<8;i++){
        if(SH(0x80089c0c+2*i)<SH(0x800db638+2*i)){
            for(j=24,obj=PTR(0x80089aac);j>=4;j--,obj-=44){
                if(H(obj+18)&&SB(obj+16)==i&&SB(obj+11)>0){amount=SH(0x800db638+2*i)-SH(0x80089c0c+2*i);if(SB(obj+11)<amount)amount=SB(obj+11);B(obj+9)=amount;H(0x800db638+2*i)-=amount;}
            }
            if(SH(0x80089c0c+2*i)<SH(0x800db638+2*i))H(0x800db638+2*i)=H(0x80089c0c+2*i);
        }
    }
}
