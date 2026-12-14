#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "disc.h"
#include "audio.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static H*h;
static unsigned expected,matched,bad;
static void sink(const int16_t *f,unsigned n,void*u){(void)u;for(unsigned i=0;i<n;i++){int l=f[2*i],r=f[2*i+1];if(!l&&!r)continue;if(l>=((int)expected*1000-5)&&l<=(int)expected*1000&&r<=-(int)expected*1000+5&&r>=-(int)expected*1000-5)matched++;else bad++;}}
static void wr(unsigned idx,unsigned reg,unsigned v){writemem(h,0x1f801800,idx,1);writemem(h,0x1f801800+reg,v,1);assert(!h->stopped);}
static unsigned rd(unsigned idx,unsigned reg){writemem(h,0x1f801800,idx,1);return readmem(h,0x1f801800+reg,1);}
static void advance(unsigned n){h->steps+=n;spu_update(h);cdrom_update(h);}
static unsigned wait(void){for(int i=0;i<20000;i++){unsigned f=rd(1,3)&7;if(f)return f;advance(1000);}assert(0);return 0;}
static void ack(void){wr(1,3,7);}
static unsigned cmd(unsigned c,const uint8_t*p,unsigned n,uint8_t*r,unsigned len){for(unsigned i=0;i<n;i++)wr(0,2,p[i]);wr(0,1,c);unsigned f=wait();for(unsigned i=0;i<len;i++)r[i]=rd(0,1);ack();return f;}
static void spu(unsigned off,unsigned v){writemem(h,0x1f801c00+off,v,2);}
int main(int argc,char**argv){assert(argc==2);Disc d;assert(disc_open(&d,argv[1]));assert(d.track_count==6);for(int t=2;t<=6;t++){assert(d.track[t].audio&&!d.track[t].missing);uint8_t b[2352];assert(disc_read(&d,d.track[t].start,b));assert((b[0]|b[1]<<8)==t*1000);assert(disc_play_position(&d,d.track[t].start/75*75)==d.track[t].start);}
cdrom_set_root(argv[1]);h=calloc(1,sizeof *h);assert(h);audio_reset();audio_set_sink(sink,NULL);spu(0x1aa,0xc001);spu(0x180,0x3fff);spu(0x182,0x3fff);spu(0x1b0,0x7fff);spu(0x1b2,0x7fff);
uint8_t r[8],mode=3;assert(cmd(0x13,NULL,0,r,3)==3&&r[2]==6);assert(cmd(0x0e,&mode,1,r,1)==3);
for(unsigned t=2;t<=6;t++){uint8_t tn=to_bcd(t);assert(cmd(0x14,&tn,1,r,3)==3);uint8_t loc[]={r[1],r[2],0};assert(cmd(2,loc,3,r,1)==3);if(t%2){assert(cmd(0x16,NULL,0,r,1)==3);assert(wait()==2);ack();}expected=t;matched=bad=0;assert(cmd(3,NULL,0,r,1)==3);for(int i=0;i<500;i++)advance(10000);assert(matched>5000&&bad==0);assert(cmd(0x11,NULL,0,r,8)==3&&r[0]==tn);assert(cmd(0x09,NULL,0,r,1)==3);assert(wait()==2);ack();for(int i=0;i<80;i++)advance(10000);printf("track %u: %u matching stereo samples, %u wrong-track samples\n",t,matched,bad);}
// Check an end-of-track with autopause; exact sector end (not pregap).
uint8_t pos[3];lba_to_bcd_msf(d.track[2].start+d.track[2].length-2,pos);expected=2;matched=bad=0;assert(cmd(2,pos,3,r,1)==3);assert(cmd(3,NULL,0,r,1)==3);assert(wait()==4);ack();for(int i=0;i<100;i++)advance(10000);assert(matched>0&&bad==0);printf("Auto-pause end boundary PASS\n");
disc_close(&d);cdrom_free(h);free(h);return 0;}
