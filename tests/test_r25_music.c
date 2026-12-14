#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "disc.h"
#include "audio.h"
#include "wav_pcm.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static H*h;static int16_t pcm[44100*8*2];static unsigned captured;
static void sink(const int16_t *f,unsigned n,void*u){(void)u;assert(captured+n<=44100*8);memcpy(pcm+captured*2,f,n*4);captured+=n;}
static void wr(unsigned idx,unsigned reg,unsigned v){writemem(h,0x1f801800,idx,1);writemem(h,0x1f801800+reg,v,1);assert(!h->stopped);}
static unsigned rd(unsigned idx,unsigned reg){writemem(h,0x1f801800,idx,1);return readmem(h,0x1f801800+reg,1);}
static void advance(unsigned n){h->steps+=n;spu_update(h);cdrom_update(h);}
static unsigned wait(void){for(int i=0;i<20000;i++){unsigned f=rd(1,3)&7;if(f)return f;advance(1000);}assert(0);return 0;}
static void ack(void){wr(1,3,7);}
static unsigned cmd(unsigned c,const uint8_t*p,unsigned n,uint8_t*r,unsigned len){for(unsigned i=0;i<n;i++)wr(0,2,p[i]);wr(0,1,c);unsigned f=wait();for(unsigned i=0;i<len;i++)r[i]=rd(0,1);ack();return f;}
static void spu(unsigned off,unsigned v){writemem(h,0x1f801c00+off,v,2);}
static void compare_track(Disc*d,int t){
 DiscTrack*tr=&d->track[t];assert(tr->audio&&!tr->missing&&tr->file);uint8_t expected[2352],actual[2352];
 for(unsigned i=0;i<tr->length;i++){uint64_t off=(uint64_t)i*2352;size_t n=tr->pcm_bytes-off>2352?2352:(size_t)(tr->pcm_bytes-off);memset(expected,0,sizeof expected);assert(!fseek(tr->file,(long)(tr->pcm_offset+off),SEEK_SET)&&fread(expected,1,n,tr->file)==n);assert(disc_read(d,tr->start+i,actual)&&!memcmp(expected,actual,2352));}
 printf("Track %02d: %llu PCM frames, %u sectors match source bytes\n",t,(unsigned long long)tr->pcm_bytes/4,tr->length);
}
static void test_header(void){
 uint8_t good[]={ 'R','I','F','F',42,0,0,0,'W','A','V','E','f','m','t',' ',18,0,0,0,1,0,2,0,0x44,0xac,0,0,0x10,0xb1,2,0,4,0,16,0,0,0,'d','a','t','a',4,0,0,0,1,2,3,4};
 for(int kind=0;kind<5;kind++){uint8_t b[sizeof good];memcpy(b,good,sizeof b);size_t n=sizeof b;if(kind==1)b[4]-=2;if(kind==2)n--;if(kind==3)b[4]-=4;if(kind==4){b[4]-=2;b[36]=1;}FILE*f=tmpfile();assert(f);assert(fwrite(b,1,n,f)==n);fflush(f);uint64_t off=0,bytes=0;int ok=wav_pcm_info(f,&off,&bytes);assert(ok==(kind<=1));if(ok)assert(off==46&&bytes==4);fclose(f);}
 puts("WAV canonical and exact fmt18 RIFF anomaly accepted; three malformed variants rejected");
}
int main(int argc,char**argv){test_header();assert(argc==2);Disc d;assert(disc_open(&d,argv[1])&&d.track_count==6);for(int t=2;t<=6;t++)compare_track(&d,t);
 cdrom_set_root(argv[1]);h=calloc(1,sizeof *h);assert(h);audio_reset();spu(0x1aa,0xc001);spu(0x180,0x3fff);spu(0x182,0x3fff);spu(0x1b0,0x7fff);spu(0x1b2,0x7fff);
 uint8_t r[8],mode=3;assert(cmd(0x13,NULL,0,r,3)==3&&r[2]==6);assert(cmd(0x0e,&mode,1,r,1)==3);
 for(unsigned t=2;t<=6;t++){
  uint8_t tn=to_bcd(t);assert(cmd(0x14,&tn,1,r,3)==3);uint8_t loc[]={r[1],r[2],0};assert(cmd(2,loc,3,r,1)==3);if(t%2){assert(cmd(0x16,NULL,0,r,1)==3);assert(wait()==2);ack();}
  captured=0;audio_set_sink(sink,NULL);assert(cmd(3,NULL,0,r,1)==3);for(int i=0;i<12000;i++)advance(10000);audio_set_sink(NULL,NULL);
  assert(cmd(0x11,NULL,0,r,8)==3&&r[0]==tn);assert(cmd(0x09,NULL,0,r,1)==3);assert(wait()==2);ack();for(int i=0;i<80;i++)advance(10000);
  // Match a substantial contiguous audible segment, after source silence,
  // applying the same documented SPU master and CD volume attenuation.
  int16_t*src=malloc(44100*4*4);assert(src);DiscTrack*tr=&d.track[t];assert(!fseek(tr->file,(long)tr->pcm_offset,SEEK_SET));size_t n=fread(src,4,44100*4,tr->file);assert(n==44100*4);
  for(size_t j=0;j<n*2;j++){int s=src[j];src[j]=(int16_t)((((s*32767)>>15)*16383)>>14);}
  size_t base=0;while(base+4096<n&&abs(src[base*2])+abs(src[base*2+1])<500)base++;assert(base+4096<n);
  size_t i=0;for(;i+4096<captured;i++){if(pcm[i*2]!=src[base*2]||pcm[i*2+1]!=src[base*2+1])continue;if(!memcmp(pcm+i*2,src+base*2,4096*4))break;}
  assert(i+4096<captured);printf("Track %02u: original GetTD/Setloc%s/Play route, GetlocP track identity, 4096 contiguous real PCM stereo frames matched after volume scaling\n",t,t%2?"/SeekP":"");free(src);
 }
 disc_close(&d);cdrom_free(h);free(h);return 0;
}
