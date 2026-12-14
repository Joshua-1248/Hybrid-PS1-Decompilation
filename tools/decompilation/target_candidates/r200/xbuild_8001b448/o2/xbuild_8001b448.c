/* R200 C89 reconstruction candidate; not a verified match. Derived from R188 M2C and retail instruction review. */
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

extern s32 auto_func_800199d8();
extern s32 auto_func_8001a264();
extern s32 func_80044880();
extern s32 libapi_firstfile2();
extern s32 libapi_nextfile();
extern s32 libapi_strncpy();
extern s32 xbuild_80019f84();
s32 xbuild_8001b448(s32 arg0, void *arg1, u8 *arg2, s32 *arg3) {
    u32 dir[10]; u8 path[32]; u32 block0[32], block1[96];
    s32 count, blocks, i, j; u8 *record;
    *arg3=0;
    xbuild_80019f84(arg0,arg1,0x80010A90,path);
    if(auto_func_800199d8(arg0,arg1)!=0) return -1;
    if(libapi_firstfile2(path,dir)==0) return 0;
    if(auto_func_800199d8(arg0,arg1)!=0) return -1;
    count=0; record=arg2;
    do {
        libapi_strncpy(record+228,dir,20); record[248]=0;
        blocks=((s32)dir[6]+8191)/8192;
        if(blocks<=0) blocks=1;
        W(record+252)=blocks; *arg3+=blocks; count++; record+=256;
        if(count==16) break;
        if(count>1 && auto_func_800199d8(arg0,arg1)!=0) return -1;
    } while(libapi_nextfile(dir)!=0);
    for(i=0,record=arg2;i<count;i++,record+=256){
        xbuild_80019f84(arg0,arg1,record+228,path);
        if(auto_func_8001a264(path,block0,0)!=0){
            for(j=63;j>=0;j--)record[j]=0;
            for(j=15;j>=0;j--)H(record+128+j*2)=0x8fff;
            H(record+160)=0;
        }else{
            func_80044880(record+160,(u8*)block0+4,32);
            for(j=0;j<16;j++)H(record+128+j*2)=H((u8*)block0+96+j*2);
            if(auto_func_8001a264(path,block1,1)!=0){
                for(j=127;j>=0;j--)record[j]=0;
            }else for(j=0;j<128;j++)record[j]=((u8*)block1)[j];
        }
    }
    return count;
}
