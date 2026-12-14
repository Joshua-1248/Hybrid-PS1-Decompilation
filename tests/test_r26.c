#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "disc.h"
#include "audio.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
extern void pc_language_text_mode(H*);
static H *h;
static unsigned positive,negative;
static void sink(const int16_t *s,unsigned n,void*u){(void)u;for(unsigned i=0;i<n;i++){if(s[2*i]>0)positive++;if(s[2*i]<0)negative++;}}
static void wr(unsigned idx,unsigned reg,unsigned v){writemem(h,0x1f801800,idx,1);writemem(h,0x1f801800+reg,v,1);assert(!h->stopped);}
static unsigned rd(unsigned idx,unsigned reg){writemem(h,0x1f801800,idx,1);return readmem(h,0x1f801800+reg,1);}
static void advance(unsigned n){h->steps+=n;spu_update(h);cdrom_update(h);}
static unsigned wait_irq(void){for(int i=0;i<30000;i++){unsigned f=rd(1,3)&7;if(f)return f;advance(1000);}assert(0);return 0;}
static void ack(void){wr(1,3,7);}
static void cmd(unsigned c,const uint8_t *p,unsigned n){for(unsigned i=0;i<n;i++)wr(0,2,p[i]);wr(0,1,c);assert(wait_irq()==3);(void)rd(0,1);ack();}
static void spu(unsigned off,unsigned v){writemem(h,0x1f801c00+off,v,2);}
static void fixture(const char *path,int first){FILE*f=fopen(path,"wb");assert(f);for(unsigned sec=0;sec<32;sec++){uint8_t s[2048]={0};for(unsigned g=0;g<16;g++){memset(s+128*g,4,16);memset(s+128*g+16,first&&sec%16==3?0x22:0xee,112);}assert(fwrite(s,1,sizeof s,f)==sizeof s);}assert(!fclose(f));}
static void voice_test(void){char root[]="/tmp/hybrid-r26-xa-XXXXXX",p[256],a[256],b[256];assert(mkdtemp(root));snprintf(p,sizeof p,"%s/bin",root);assert(!mkdir(p,0700));snprintf(p,sizeof p,"%s/bin/game",root);assert(!mkdir(p,0700));snprintf(p,sizeof p,"%s/bin/game/GUNS",root);assert(!mkdir(p,0700));snprintf(a,sizeof a,"%s/AKIKO.XA",p);snprintf(b,sizeof b,"%s/ALIEN.XA",p);fixture(a,1);fixture(b,0);Disc d;assert(disc_open(&d,root));uint32_t start=0,end=0;for(uint32_t l=d.meta_sectors;l<d.track[1].length;l++){if(disc_reconstructed_xa_end(&d,l)){start=l;end=disc_reconstructed_xa_end(&d,l);break;}}assert(start&&end==start+32&&disc_reconstructed_xa_end(&d,end)==end+32);disc_close(&d);
 for(unsigned filter=0;filter<2;filter++){
  memset(h,0,sizeof *h);pc_options=0;cdrom_set_root(root);audio_reset();audio_set_sink(sink,NULL);spu(0x1aa,0xc001);spu(0x180,0x3fff);spu(0x182,0x3fff);spu(0x1b0,0x7fff);spu(0x1b2,0x7fff);
  uint8_t mode=0xc0|(filter?8:0),sel[]={1,3},msf[3];lba_to_bcd_msf(start,msf);cmd(0x0e,&mode,1);cmd(0x0d,sel,2);cmd(2,msf,3);positive=negative=0;cmd(6,NULL,0);
  /* Observe beyond first file end: neighboring character is all negative. */
  assert(wait_irq()==4);ack();for(int i=0;i<800;i++)advance(10000);assert(positive>6000&&negative==0);printf("XA mode %02x: %u selected samples, %u other-channel/file samples PASS\n",mode,positive,negative);cdrom_free(h);
 }
 unlink(a);unlink(b);rmdir(p);snprintf(p,sizeof p,"%s/bin/game",root);rmdir(p);snprintf(p,sizeof p,"%s/bin",root);rmdir(p);rmdir(root);
}
static void text_test(const char *exe,const char *enc){assert(load_exe(h,exe));h->limit=1000000;h->r[28]=0x8009d054;h->r[29]=0x801fe000;h->r[31]=0x800433b0;h->r[5]=0x801fd000;strcpy((char*)h->ram+0x1fd000,"\\LEV01\\ENTERJ10.ENC");writemem(h,0x8009e738,1,4);h->pc=0x8005a27c;pc_options=0;pc_language_text_mode(h);assert(readmem(h,0x8009e738,4)==1);pc_options=PC_ENGLISH;pc_language_text_mode(h);assert(!readmem(h,0x8009e738,4));FILE*f=fopen(enc,"rb");assert(f);uint32_t a=0x801fc000;char expected[128];unsigned n=0;while(n<127){int lo=fgetc(f),hi=fgetc(f);assert(lo>=0&&hi>=0);unsigned ch=(~(lo|(hi<<8)))&65535;if(ch==10||ch==13||!ch)break;assert(ch>=32&&ch<127);expected[n]=(char)ch;writemem(h,a+2*n++,ch,2);}fclose(f);assert(n>3);expected[n]=0;writemem(h,a+2*n,0,2);call_aot4(h,0x80044f14,a,0,0,0);assert(!h->stopped);assert(!strcmp((char*)h->ram+0xa5428,expected));h->pc=0x800433b0;pc_language_text_mode(h);assert(readmem(h,0x8009e738,4)==1);printf("Native narrow text copy: %s (mode restored) PASS\n",expected);}
static void ray_test(const char*exe){
 for(int i=-1;i<=1;i++){
  memset(h,0,sizeof *h);assert(load_exe(h,exe));h->limit=10000;h->r[29]=0x801fe000;h->r[31]=0x80060bd4;h->pc=0x8006039c;pc_options=PC_VERTICAL_RAY;
  uint32_t sp=h->r[29],ptr=sp+0x40;writemem(h,sp+0x10,ptr,4);writemem(h,sp+0x18,0x800ee2d0,4);writemem(h,sp+0x24,1,4);writemem(h,0x80156e7c,(uint32_t)(i*256),4);
  h->yield_at=1;execute(h,0);assert(!h->stopped&&h->pc==0x8006052c&&readmem(h,sp+0x24,4)==0);int32_t slope=(int32_t)readmem(h,ptr,4);assert(i==0?slope==0:(i*slope>26000&&i*slope<28000));printf("Player hitscan pitch %d: slope %d PASS\n",i*256,slope);
 }
 memset(h,0,sizeof *h);assert(load_exe(h,exe));h->limit=10000;h->r[29]=0x801fe000;h->r[31]=0x80060bd4;h->pc=0x8006039c;pc_options=PC_VERTICAL_RAY;writemem(h,0x801fe010,0x801fe040,4);writemem(h,0x801fe018,0x800ee34c,4);writemem(h,0x801fe024,1,4);writemem(h,0x801fe040,1234,4);h->yield_at=1;execute(h,0);assert(!h->stopped&&readmem(h,0x801fe040,4)==1234&&readmem(h,0x801fe024,4)==1);puts("NPC ray arguments unchanged PASS");
}
static void muf_test(const char*exe,const char*root){
 static const char *paths[]={"\\FRONT\\OPTIONS.MUF","\\FRONT\\MAINMENU.MUF","\\FRONT\\MADMENU.MUF","\\FRONT\\DPASW.MUF","\\FRONT\\LOADSEL\\LOADING.MUF","\\FRONT\\LOADSEL\\MEMCARD\\MEMCARD.MUF","\\FRONT\\PROPFONT.MUF","\\STARTUP\\PROPFONT.MUF","\\FRONT\\PASENTER.TIM"};
 memset(h,0,sizeof *h);assert(load_exe(h,exe));cdrom_set_root(root);h->r[5]=0x801fd000;char *p=(char*)h->ram+0x1fd000;h->limit=1000000;
 Disc d;assert(disc_open(&d,root));for(unsigned i=0;i<sizeof paths/sizeof *paths;i++){
  char original[64],alias[64];snprintf(original,sizeof original,"%s;1",paths[i]);strcpy(alias,original);strrchr(alias,'\\')[1]='E';
  assert(disc_has_asset(&d,original)&&disc_has_asset(&d,alias));
  strcpy(p,original);pc_options=0;pc_language_path(h);assert(!strcmp(p,original));
  pc_options=PC_ENGLISH;pc_language_path(h);assert(!strcmp(p,alias));
  h->r[29]=0x801fe000;writemem(h,h->r[29]+0x44,RETURN_PC,4);h->pc=0x80083d58;h->yield_at=h->steps+1;execute(h,0);if(h->stopped||strcmp(p,original))fprintf(stderr,"MUF restore %s: %s (stop=%d %s)\n",original,p,h->stopped,h->reason);assert(!h->stopped&&!strcmp(p,original));
  printf("Regional menu path %s -> %s (restored) PASS\n",original,alias);
 }
 strcpy(p,"\\LEV01\\P69_01.MUF;1");pc_language_path(h);assert(!strcmp(p,"\\LEV01\\P69_01.MUF;1"));
 assert(!disc_has_asset(&d,"\\FRONT\\MISSING.MUF;1"));disc_close(&d);cdrom_free(h);
}
int main(int argc,char **argv){assert(argc==3||argc==4);h=calloc(1,sizeof *h);assert(h);text_test(argv[1],argv[2]);ray_test(argv[1]);voice_test();if(argc==4)muf_test(argv[1],argv[3]);free(h);return 0;}
