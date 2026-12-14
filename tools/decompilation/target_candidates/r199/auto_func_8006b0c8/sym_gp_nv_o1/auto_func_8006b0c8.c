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

extern u8 data_8009e764[];
extern u8 data_80156d8c[];
extern u8 data_8009e8ce[];
extern u8 data_80156da0[];
extern u8 data_80156d9c[];
extern u8 data_80156dac[];
extern u8 data_80156db4[];
extern u8 data_8009e82c[];
extern u8 data_8009e740[];
extern u8 data_8009e880[];
extern u8 data_8009e96c[];
extern u8 data_800ed0e4[];
extern u8 data_800ed110[];
extern u8 data_80156d90[];
extern u8 data_80089c34[];
extern u8 data_80156da8[];
extern u8 data_80089c44[];
extern u8 data_80156da4[];
extern u8 data_80089c1c[];
extern u8 data_80156db0[];
extern u8 data_80089c24[];
extern u8 data_80156db8[];
extern u8 data_80089c2c[];
extern u8 data_80156d94[];
extern u8 data_80156d98[];
extern u8 data_80156dbc[];
extern u8 data_80156dc4[];
extern u8 data_8009e824[];
extern u8 data_800db638[];
extern u8 data_800db646[];
extern u8 data_8008968c[];
extern u8 data_800897ec[];
extern u8 data_80089c0c[];
extern u8 data_80089aac[];
extern u32 gp_w_1670 __asm__("5744($gp)");
extern int auto_leaf_800241c0();
void auto_func_8006b0c8(u8 *in){
    int i,j,k,flag,amount;u8 *obj;
    gp_w_1670=W(in);SH(((u32)data_8009e764))=B(in+20);I(((u32)data_80156d8c))=(W(in+16)>>10)&1;SH(((u32)data_8009e8ce))=B(in+21);
    I(((u32)data_80156da0))=B(in+24);I(((u32)data_80156d9c))=B(in+25);I(((u32)data_80156dac))=B(in+26);I(((u32)data_80156db4))=B(in+27);
    flag=(W(in+16)>>9)&1;I(((u32)data_8009e82c))=(W(in+16)>>8)&1;I(((u32)data_8009e740))=flag;
    W(((u32)data_8009e880))|=(W(in+16)>>11)&1;k=B(in+22);W(((u32)data_8009e96c))|=k;
    if(flag)I(((u32)data_800ed0e4))=1;if(W(((u32)data_8009e880)))I(((u32)data_800ed110))=1;
    I(((u32)data_80156d90))=B(in+23)?SH(((u32)data_80089c34)+2*SH(((u32)data_8009e764))):0;
    I(((u32)data_80156da8))=B(in+24)?SH(((u32)data_80089c44)+2*SH(((u32)data_8009e764))):0;
    I(((u32)data_80156da4))=B(in+25)?SH(((u32)data_80089c1c)+2*SH(((u32)data_8009e764))):0;
    I(((u32)data_80156db0))=B(in+26)?SH(((u32)data_80089c24)+2*SH(((u32)data_8009e764))):0;
    I(((u32)data_80156db8))=B(in+27)?SH(((u32)data_80089c2c)+2*SH(((u32)data_8009e764))):0;
    I(((u32)data_80156d94))=B(in+28)*4;I(((u32)data_80156d98))=B(in+29)*4;I(((u32)data_80156dbc))=B(in+30);auto_leaf_800241c0(B(in+30),flag,k);
    I(((u32)data_80156dc4))=B(in+31);SH(((u32)data_8009e824))=B(in+19);
    for(i=0;i<7;i++)H(((u32)data_800db638)+i*2)=H(in+36+i*2);H(((u32)data_800db646))=0;
    for(i=0,obj=PTR(((u32)data_8008968c));i<8;i++,obj+=44){B(obj+9)=0;H(obj+18)=0;}
    for(i=8,obj=PTR(((u32)data_800897ec));i<32;i++,obj+=44){B(obj+9)=0;H(obj+18)=(W(in+32)>>(i-8))&1;}
    k=SH(((u32)data_8009e8ce));H(((u32)data_8008968c)+k*44+18)=1;H(((u32)data_8008968c)+(k+4)*44+18)=1;
    for(i=0;i<8;i++){
        if(SH(((u32)data_80089c0c)+2*i)<SH(((u32)data_800db638)+2*i)){
            for(j=24,obj=PTR(((u32)data_80089aac));j>=4;j--,obj-=44){
                if(H(obj+18)&&SB(obj+16)==i&&SB(obj+11)>0){amount=SH(((u32)data_800db638)+2*i)-SH(((u32)data_80089c0c)+2*i);if(SB(obj+11)<amount)amount=SB(obj+11);B(obj+9)=amount;H(((u32)data_800db638)+2*i)-=amount;}
            }
            if(SH(((u32)data_80089c0c)+2*i)<SH(((u32)data_800db638)+2*i))H(((u32)data_800db638)+2*i)=H(((u32)data_80089c0c)+2*i);
        }
    }
}
