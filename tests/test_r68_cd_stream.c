/* Exercise actual register paths; fixture sectors are synthetic. */
#define _POSIX_C_SOURCE 200809L
#include "../src/cdrom.c"
#include <assert.h>
#include <sys/stat.h>
#include <unistd.h>
static H *h;
static Cdrom *cd;
static unsigned marked,nonzero;
static void sink(const int16_t *f,unsigned n,void *u){(void)u;for(unsigned i=0;i<n;i++){int l=f[2*i],r=f[2*i+1];if(l||r)nonzero++;if(l>=1995&&l<=2000&&r>=-2005&&r<=-1995)marked++;}}
static void spu(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));}
static void wr(unsigned i,unsigned r,unsigned v){assert(cdrom_write(h,0x1f801800u,1,i));assert(cdrom_write(h,0x1f801800u+r,1,v));assert(!h->stopped);}
static unsigned rd(unsigned i,unsigned r){uint32_t x;assert(cdrom_write(h,0x1f801800u,1,i));assert(cdrom_read(h,0x1f801800u+r,1,&x));return x;}
static void at(uint64_t t){assert(t>=device_now(h));h->steps+=t-device_now(h);cdrom_update(h);spu_update(h);}
static void cmd(unsigned c,const uint8_t *p,unsigned n){for(unsigned i=0;i<n;i++)wr(0,2,p[i]);wr(0,1,c);at(device_now(h)+ACK_DELAY);assert((rd(1,3)&7)==3);rd(0,1);wr(1,3,7);}
static void loc(uint32_t lba){uint8_t p[3];lba_to_bcd_msf(lba,p);cmd(2,p,3);}
static void setup(void){cdrom_free(h);memset(h,0,sizeof *h);audio_reset();cd=state(h);assert(ensure_disc(h,cd));audio_set_sink(sink,NULL);marked=nonzero=0;spu(0x180,0x3fff);spu(0x182,0x3fff);spu(0x1b0,0x7fff);spu(0x1b2,0x7fff);spu(0x1aa,0xc001);}
int main(int argc,char **argv){assert(argc==2);h=calloc(1,sizeof *h);assert(h);cdrom_set_root(argv[1]);setup();assert(cd->disc.track_count==6&&!cd->disc.track[2].missing);
 uint8_t mode=3,t=2,zero=0;cmd(0x0e,&mode,1);cmd(3,&t,1);uint64_t d=cd->next_sector;at(d);assert(cd->playing);uint32_t l=cd->lba;d=cd->next_sector;cmd(3,NULL,0);assert(cd->lba==l&&cd->next_sector==d);cmd(3,&zero,1);assert(cd->lba==l&&cd->next_sector==d);loc(l);cmd(3,NULL,0);assert(!cd->setloc_pending&&cd->lba==l&&cd->next_sector==d);puts("CDDA redundant Play (no argument, zero, same next LBA) preserves stream deadline PASS");
 at(d);audio_submit_pending();assert(marked==588);puts("All 588 CDDA samples survive redundant Play commands PASS");l=cd->lba;d=cd->next_sector;
 loc(l+10);cmd(3,NULL,0);assert(cd->lba==l+10&&cd->next_sector!=d);cmd(3,&t,1);assert(cd->lba==cd->disc.track[2].start);puts("CDDA new target and explicit track still restart PASS");
 setup();mode=0xc8;cmd(0x0e,&mode,1);uint8_t filter[]={1,0};cmd(0x0d,filter,2);uint32_t voice=0;for(uint32_t x=cd->disc.meta_sectors;x<cd->disc.track[1].length;x++){if(disc_reconstructed_xa_end(&cd->disc,x)){voice=x;break;}}assert(voice);loc(voice);cmd(6,NULL,0);at(cd->next_sector);assert(cd->reading);l=cd->lba;d=cd->next_sector;uint32_t end=cd->xa_end;assert(end>l);cmd(6,NULL,0);assert(cd->lba==l&&cd->next_sector==d&&cd->xa_end==end);cmd(0x1b,NULL,0);assert(cd->lba==l&&cd->next_sector==d);loc(l);cmd(6,NULL,0);assert(!cd->setloc_pending&&cd->lba==l&&cd->next_sector==d);puts("XA redundant ReadN/ReadS and same-next-LBA preserve stream and file boundary PASS");
 at(d);audio_submit_pending();printf("Retail XA first sector: %u nonzero output samples before next sector\n",nonzero);l=cd->lba;d=cd->next_sector;
 loc(l+16);cmd(0x1b,NULL,0);assert(cd->lba==l+16&&cd->next_sector!=d);puts("XA changed Setloc still restarts stream PASS");
 cdrom_free(h);free(h);return 0;}
