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

extern u8 data_8009fa34[];
extern u8 data_80010fec[];
extern u8 data_800ed114[];
extern int auto_func_80081c98(),auto_func_80081cb8(),auto_func_80081d08(),auto_func_800820d0(),auto_func_80082134(),libapi_printf(),xbuild_8001be24(),xbuild_8001beb8();
/* CD sector read with 12 bytes of saved prefix and hardware status retries. */
int xbuild_8001cbf0(u8 *loc,u8 *dst,int size){
    int remaining=(size+2047)/2048,tail=size-(remaining*2048-2051),tries,status,n;u32 prefix[3],start;
    prefix[0]=W(dst-12);prefix[1]=W(dst-8);prefix[2]=W(dst-4);
    if(remaining<=0)return 0;
    tries=16;
retry_count:
    --tries;
retry:
    if(!auto_func_80081d08(6,loc,((u32)data_8009fa34))){
        if(tries<=0)return -2;if((*(volatile u8 *)((u32)data_8009fa34))&16)return -5;
        libapi_printf(((u32)data_80010fec),(*(volatile u8 *)((u32)data_8009fa34)));start=(*(volatile u32 *)((u32)data_800ed114));
        while((*(volatile u32 *)((u32)data_800ed114))-start<61U){if(auto_func_80081c98(1,((u32)data_8009fa34)))break;}
        goto retry_wait;
    }
    do{status=auto_func_80081c98(1,((u32)data_8009fa34));}while(!status);
    if(status==5){if(tries<=0)return -2;goto retry_wait;}
next_sector:
    do{status=auto_func_80081cb8(1,((u32)data_8009fa34));if((*(volatile u8 *)((u32)data_8009fa34))&16)return -5;}while(!status);
    if(status==5)goto retry_error;
    n=(remaining==1)?tail:2048;
    if(!auto_func_800820d0(dst-12,(n+12)>>2)||auto_func_80082134(0))goto retry_error;
    if((dst[-10]!=loc[2]||dst[-11]!=loc[1]||dst[-12]!=loc[0])&&tries>0)goto retry_count;
    W(dst-12)=prefix[0];W(dst-8)=prefix[1];W(dst-4)=prefix[2];--remaining;
    if(remaining>0){dst+=2048;prefix[0]=W(dst-12);prefix[1]=W(dst-8);prefix[2]=W(dst-4);xbuild_8001be24(loc);goto next_sector;}
    return 0;
retry_error:
    --tries;if(tries<=0)return -2;goto retry;
retry_wait:
    xbuild_8001beb8(160);--tries;goto retry;
}
