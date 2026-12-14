#include "crosshair.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint16_t vram[1024*512];
static uint32_t image[640*480];
static void put16(uint8_t*p,unsigned v){p[0]=v;p[1]=v>>8;}
/* Optional owner-disc validation: locate sprite 676's one-fragment 4bpp
 * record, use only the local file's texels, and verify capture/rendering. */
static void retail(const char*path){
 FILE*f=fopen(path,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long size=ftell(f);assert(size>0&&size<16*1024*1024);rewind(f);uint8_t*d=malloc((size_t)size);assert(d&&fread(d,1,(size_t)size,f)==(size_t)size);fclose(f);
 const uint8_t header[]={4,164,2,32,0,24,0,1,0,0};size_t found=0;unsigned matches=0;
 for(size_t n=0;n+28+384<=(size_t)size;n++)if(!memcmp(d+n,header,sizeof header)){found=n+28;matches++;}
 assert(matches==1);uint8_t entry[20]={0};put16(entry+8,18);put16(entry+10,12);put16(entry+12,21);put16(entry+14,32);put16(entry+16,24);memset(vram,0,sizeof vram);
 unsigned count=0;for(unsigned y=0;y<24;y++)for(unsigned x=0;x<32;x++){unsigned idx=(d[found+y*16+x/2]>>((x&1)*4))&15,u=12+x;vram[(256+21+y)*1024+128+u/4]|=idx<<((u&3)*4);count+=idx!=0;}
 CrosshairSprite sprite={0};assert(cross_capture(&sprite,entry,vram));assert(count==55&&sprite.mask[12*32+15]);for(unsigned y=0;y<24;y++)for(unsigned x=0;x<32;x++)assert(sprite.mask[y*32+x]==(((d[found+y*16+x/2]>>((x&1)*4))&15)!=0));
 CrosshairSettings c=cross_defaults();c.enabled=1;memset(image,0,sizeof image);cross_draw(image,320,240,&c,&sprite);count=0;for(unsigned i=0;i<320*240;i++)count+=image[i]!=0;assert(count==55&&image[120*320+160]==0x40ff00);printf("Owner disc reticle capture and centered render PASS: %s\n",path);free(d);
}
int main(int argc,char**argv){
 uint8_t entry[20]={0};CrosshairSprite sprite={0};CrosshairSettings c=cross_defaults();
 assert(!cross_capture(&sprite,entry,vram));
 put16(entry+6,64*33+5);put16(entry+8,18);put16(entry+10,13);put16(entry+12,21);put16(entry+14,32);put16(entry+16,24);
 assert(!cross_capture(&sprite,entry,vram));
 /* Palette intentionally stays zero: the host tint uses the sprite indices. */
 /* Synthetic disconnected cross: no original asset bytes in this test. */
 const unsigned pts[][2]={{15,12},{15,2},{15,21},{2,12},{28,12}};
 for(unsigned i=0;i<5;i++){unsigned u=13+pts[i][0],v=21+pts[i][1];vram[(256+v)*1024+128+u/4]|=2u<<((u&3)*4);}
 assert(cross_capture(&sprite,entry,vram));unsigned count=0;for(unsigned i=0;i<sizeof sprite.mask;i++)count+=sprite.mask[i];assert(count==5);
 c.enabled=1;c.value[0]=200;c.value[1]=40;c.value[2]=100;c.value[3]=50;
 cross_draw(image,320,240,&c,&sprite);assert(image[120*320+160]==0x641432);assert(!image[110*320+145]);count=0;for(unsigned i=0;i<320*240;i++)count+=image[i]!=0;assert(count==5);
 memset(image,0,sizeof image);c.value[4]=200;cross_draw(image,640,480,&c,&sprite);count=0;for(unsigned i=0;i<640*480;i++)count+=image[i]!=0;assert(count==80);assert(image[240*640+320]==0x641432);
 memset(image,0,sizeof image);c.value[3]=100;cross_draw(image,640,480,&c,&sprite);for(unsigned i=0;i<640*480;i++)assert(!image[i]);
 c.value[3]=0;c.value[4]=300;cross_draw_at(image,640,480,0,0,480,&c,&sprite);assert(image[0]==0xc82864);
 put16(entry+14,31);assert(!cross_capture(&sprite,entry,vram));memset(image,0,sizeof image);cross_draw(image,640,480,&c,&sprite);for(unsigned i=0;i<640*480;i++)assert(!image[i]);
 puts("Native descriptor and 4-bit index capture, centered reticle, gaps, scaling, RGB, transparency, clipping, unavailable sprite PASS");for(int i=1;i<argc;i++)retail(argv[i]);return 0;
}
