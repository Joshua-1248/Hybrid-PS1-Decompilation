#define _POSIX_C_SOURCE 200809L
#include "disc.h"
#include "xa_decode.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
static unsigned rnd=1234;static unsigned next(void){rnd=rnd*1664525u+1013904223u;return rnd;}
static void samples(void){uint8_t g[128];static const int a[]={0,60,115,98},b[]={0,0,-52,-55};for(unsigned n=0;n<100000;n++){for(unsigned i=0;i<128;i++)g[i]=next()>>24;int wide=n&1;unsigned u=next()%(wide?4:8),i=next()%28;int16_t h[2]={(int16_t)(next()>>16),(int16_t)(next()>>16)};int old=h[0],older=h[1],shift=g[4+u]&15,f=(g[4+u]>>4)&3;if(shift>12)shift=9;int x=g[16+4*i+(wide?u:u/2)];if(!wide)x=(x>>((u&1)*4))&15;if(x>=(wide?128:8))x-=wide?256:16;int v=(x*(wide?256:4096)>>shift)+((old*a[f]+older*b[f]+32)>>6);if(v>32767)v=32767;if(v<-32768)v=-32768;assert(xa_decode_sample(g,u,i,wide,h)==v&&h[0]==v&&h[1]==old);}}
static void fixture(const char*path,unsigned stride){FILE*f=fopen(path,"wb");assert(f);uint8_t buf[2324];for(unsigned s=0;s<16;s++){memset(buf,0,sizeof buf);for(unsigned g=0;g<(stride==2048?16:18);g++){memset(buf+g*128,4,16);memset(buf+g*128+16,1+g+s,112);}assert(fwrite(buf,1,stride,f)==stride);}assert(!fclose(f));}
int main(void){samples();char root[]="/tmp/hybrid-r59-xa-XXXXXX",p[512],a[3][512];assert(mkdtemp(root));snprintf(p,sizeof p,"%s/game",root);assert(!mkdir(p,0700));const char*names[]={"AKIKO.XA","ALIEN.XA","BRAD.XA"};unsigned sizes[]={2048,2304,2324};for(int i=0;i<3;i++){snprintf(a[i],sizeof a[i],"%s/game/%s",root,names[i]);fixture(a[i],sizes[i]);}Disc d;assert(disc_open(&d,root));unsigned count=0;for(uint32_t l=d.meta_sectors;l<d.track[1].length;l++){uint32_t end=disc_reconstructed_xa_end(&d,l);if(!end)continue;assert(end==l+16);for(unsigned s=0;s<16;s++){uint8_t b[2352];assert(disc_read(&d,l+s,b));assert(b[16]==1&&b[17]==s&&b[18]==0x64);assert(b[24+15*128+16]==16+s);assert(b[24+17*128+16]==(count?18+s:0));}count++;l=end-1;}assert(count==3);disc_close(&d);for(int i=0;i<3;i++)unlink(a[i]);rmdir(p);rmdir(root);puts("100000 XA decoder comparisons; 48 synthesized sectors in all 3 formats; final group preservation PASS");}
