/* Private Japanese retail EXE/disc and marked synthetic PCM tracks.
 * No copyrighted audio is needed. Test fixture has track N constant
 * (+1000*N,-1000*N) stereo PCM; this is not the original soundtrack.
 * Uses real CD/SPU paths, samples each nominal video-frame boundary. */
#include "../src/audio.c"
#include "bootstrap.h"
#include "disc.h"
#include <assert.h>
#include <inttypes.h>
extern void bios_set_root(const char*);
extern void machine_set_exe(const char*);
static uint64_t submitted,marker_at[7],hits[7];
static void sink(const int16_t*f,unsigned n,void*u){(void)u;for(unsigned i=0;i<n;i++){int l=f[2*i],r=f[2*i+1];for(int t=2;t<=6;t++)if(l>=t*1000-5&&l<=t*1000&&r>=-t*1000-5&&r<=-t*1000+5){if(!hits[t])marker_at[t]=submitted+i;hits[t]++;}}submitted+=n;}
int main(int argc,char**argv){assert(argc==4||argc==5);H*h=calloc(1,sizeof *h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);machine_set_exe(argv[1]);assert(machine_reset(h));if(argc==5)assert(boot_load(h,argv[4]));audio_set_sink(sink,NULL);uint64_t limit=strtoull(argv[3],NULL,0);uint64_t frames=0;
 while(h->steps<limit&&!hits[2]){h->yield_at=h->steps+282239;execute(h,1);assert(!h->stopped);timing_sync(h);audio_submit_pending();frames++;}
 printf("First intro marker: submitted sample %"PRIu64" (%.6f seconds), guest step %"PRIu64", frame %"PRIu64", SPUCNT %04x, CD backlog %u, marker hits %"PRIu64"\n",marker_at[2],marker_at[2]/44100.0,h->steps,frames,S.spucnt,S.cd_write-S.cd_read,hits[2]);fflush(stdout);assert(hits[2]>0&&!h->boot_phase);assert(S.cd_write-S.cd_read<=1176);
 uint64_t first=marker_at[2],oldhits=hits[2];for(unsigned i=0;i<120;i++){h->yield_at=h->steps+282239;execute(h,1);assert(!h->stopped);timing_sync(h);audio_submit_pending();}printf("Two-second follow-up: intro markers %"PRIu64", first marker unchanged %s, queue backlog %u\n",hits[2]-oldhits,marker_at[2]==first?"yes":"no",S.cd_write-S.cd_read);assert(hits[2]-oldhits>80000&&S.cd_write-S.cd_read<=1176);assert(submitted==audio_samples_generated());cdrom_free(h);free(h);return 0;}
