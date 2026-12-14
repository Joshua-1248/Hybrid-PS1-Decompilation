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

extern u8 data_80010878[];
extern u8 data_800874c4[];
extern u8 data_800874c8[];
extern u8 data_800874cc[];
extern u8 data_800874d8[];
extern u8 data_8001088c[];
extern u8 data_800108a8[];
extern u8 data_800108c8[];
extern u8 data_800108e4[];
extern u8 data_800874d0[];
extern u8 data_800108f8[];
extern u8 data_80010914[];
extern u8 data_80010934[];
extern u8 data_80010948[];
extern u8 data_8001095c[];
extern u8 data_80010a44[];
extern u8 data_800874d4[];
extern u8 data_80010970[];
extern u8 data_80010980[];
extern u8 data_8001099c[];
extern u8 data_800109a0[];
extern u8 data_800109a4[];
extern u8 data_800109b0[];
extern u8 data_800109bc[];
extern u8 data_800109d8[];
extern u8 data_800109f0[];
extern u8 data_80010a08[];
extern u8 data_80010a24[];
extern u8 data_80010a50[];
extern u8 data_80010a6c[];
extern u8 data_80010a80[];
extern int _card_clear(),auto_func_800194bc(),auto_func_800194f0(),auto_func_800196d0(),auto_func_800197e4(),auto_func_8001980c(),auto_func_8001987c(),auto_leaf_80027db4(),libapi_card_info(),libapi_card_load(),libapi_card_status(),libapi_card_wait(),vsync(),xbuild_80019990();
int auto_func_80019ac8(int port,int slot,int load){
    int retries=0,force,id,info,status,events,a,b,i;u32 buf[2];u8 *msg=(u8*)buf;u32 err;
    for(;;){
        force=0;auto_func_800194bc(((u32)data_80010878));id=port*16|(slot&3);
        I(((u32)data_800874c4))=0;I(((u32)data_800874c8))=0;I(((u32)data_800874cc))=0;I(((u32)data_800874d8))=0;
        libapi_card_wait(id);xbuild_80019990(port,slot);auto_func_800197e4();info=libapi_card_info(id);
        if(info!=1){auto_func_800194bc(((u32)data_8001088c));goto io_failure;}
        events=auto_func_8001980c();if(events&4){auto_func_800194bc(((u32)data_800108a8));return -2;}
        if(events&2){err=((u32)data_800108c8);goto retry;}
        I(((u32)data_800874c4))=info;
        if(events&8){force=1;auto_func_800194bc(((u32)data_800108e4));I(((u32)data_800874d0))=info;xbuild_80019990(port,slot);auto_func_800197e4();
            if(_card_clear(id)!=1){auto_func_800194bc(((u32)data_800108f8));goto io_failure;}
            status=auto_func_8001987c();xbuild_80019990(port,slot);if(!(status&16)){err=((u32)data_80010914);goto retry;}auto_func_800194bc(((u32)data_80010934));
        }else auto_func_800194bc(((u32)data_80010948));
        auto_func_800194bc(((u32)data_8001095c));I(((u32)data_800874cc))=1;
        if(!force&&!load){auto_func_800194bc(((u32)data_80010a44));return 0;}
        libapi_card_wait(id);I(((u32)data_800874d4))=0;auto_func_800194bc(((u32)data_80010970));auto_func_800197e4();info=libapi_card_load(id);
        if(info!=1){auto_func_800194bc(((u32)data_80010980));goto io_failure;}
        a=libapi_card_status(id);events=auto_func_8001980c();b=libapi_card_status(id);
        buf[0]=W(((u32)data_8001099c));msg[4]=B(((u32)data_800109a0));msg[0]=auto_leaf_80027db4((a&0xf0)>>4);msg[1]=auto_leaf_80027db4(a&15);auto_func_800194bc(((u32)data_800109a4));auto_func_800194bc(msg);
        msg[0]=auto_leaf_80027db4((b&0xf0)>>4);msg[1]=auto_leaf_80027db4(b&15);auto_func_800194bc(((u32)data_800109b0));auto_func_800194bc(msg);
        if(events&8){auto_func_800194bc(((u32)data_800109bc));return 0;}
        if(events&1){auto_func_800194bc(((u32)data_800109d8));I(((u32)data_800874d4))=info;return 0;}
        err=(events&4)?((u32)data_800109f0):(events&2)?((u32)data_80010a08):((u32)data_80010a24);goto retry;
    io_failure:I(((u32)data_800874d8))=1;err=((u32)data_80010a50);
    retry:auto_func_800194bc(err);auto_func_800194bc(((u32)data_80010a6c));I(((u32)data_800874c8))=1;auto_func_800196d0();for(i=0;i<5;i++)vsync(0);auto_func_800194f0(1);
        if(retries>=8)return I(((u32)data_800874d8))?-3:-1;retries++;auto_func_800194bc(((u32)data_80010a80));
    }
}
