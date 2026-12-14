/* Exercise original distant-face fade block and GTE output; synthetic geometry. */
#include "render_distance.h"
#include "micro_dispatch.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static H *h;
static void reset(void){memset(h,0,sizeof *h);h->limit=UINT64_MAX;}
static unsigned color(unsigned raw){gte_write(h,6,0,0x00808080);gte_write(h,8,0,raw);gte_cmd(h,0x00780010);return gte_read(h,22,0)&255;}
int main(void){h=calloc(1,sizeof *h);assert(h);unsigned n=0;
 /* Native 8002a62c block stores face mode and writes fixed IR0. */
 for(int draw=1;draw<=5;draw++)for(int fog=1;fog<=5;fog++)for(unsigned z=0;z<=65536;z+=256){reset();pc_draw_distance=draw;pc_fog_distance=fog;h->pc=0x8002a62c;h->r[29]=0x80190000;h->r[23]=1;h->r[7]=z;assert(aot_dispatch(h)&&!h->stopped&&h->pc==0x8002a64c);assert(readmem(h,0x80190018,4)==1&&h->r[4]==255);unsigned expected=fog==1?3700:fog==5?0:z/fog>3700?3700:z/fog;assert(gte_read(h,8,0)==expected);gte_write(h,6,0,0x00808080);gte_cmd(h,0x00780010);assert((gte_read(h,22,0)&255)==((128*(4096-expected))>>12));assert((gte_read(h,22,0)&255)>=12);n++;}
 printf("%u original model-face fade block/GTE cases PASS\n",n);
 const unsigned sites[]={0x80032bf4,0x80032c34,0x80032c70,0x80032cb4,0x8002bcf8,0x8002c194,0x8002cb28,0x8002cf50,0x8002a5e0};n=0;
 for(unsigned i=0;i<sizeof sites/sizeof *sites;i++)for(int z=-1024;z<=4096;z+=16){reset();pc_draw_distance=1;pc_fog_distance=1;h->at=sites[i];unsigned base=color((unsigned)z);for(int draw=2;draw<=5;draw++){pc_draw_distance=draw;assert(color((unsigned)z)==base);assert(gte_read(h,8,0)==(unsigned)z);n++;}}
 printf("%u draw-only signed depth/color parity cases PASS\n",n);
 n=0;for(unsigned i=0;i<sizeof sites/sizeof *sites;i++)for(int draw=2;draw<=5;draw++)for(unsigned z=4097;z<=65535;z+=251){reset();pc_draw_distance=draw;pc_fog_distance=1;h->at=sites[i];assert(color(z)==0&&gte_read(h,8,0)==4096);n++;}printf("%u far depth non-wrap cases PASS\n",n);free(h);return 0;}
