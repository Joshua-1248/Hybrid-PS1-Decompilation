#include "runtime.h"
#include "audio.h"
#include <stdlib.h>
#include <inttypes.h>
extern void bios_set_root(const char*);
static uint64_t tracks[7];
static void sink(const int16_t*f,unsigned n,void*u){(void)u;for(unsigned i=0;i<n;i++){int l=f[2*i],r=f[2*i+1];if(l<100||r> -100)continue;for(int t=2;t<=6;t++)if(l>t*1000-100&&l<=t*1000&&r>=-t*1000-100&&r< -t*1000+100)tracks[t]++;}}
int main(int argc,char**argv){H*h=calloc(1,sizeof *h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);if(!load_exe(h,argv[1]))return 1;audio_set_sink(sink,0);h->timing_active=1;h->limit=UINT64_MAX;h->yield_at=argc>3?strtoull(argv[3],0,0):200000000;execute(h,1);fprintf(stderr,"Retail work=%"PRIu64" stop=%s selected=%u volume=%04x/%04x SPUCNT=%04x\n",h->steps,h->reason,readmem(h,0x8009fa28,4),readmem(h,0x1f801db0,2),readmem(h,0x1f801db2,2),readmem(h,0x1f801daa,2));for(int t=2;t<=6;t++)fprintf(stderr,"PCM track %d matched %"PRIu64"\n",t,tracks[t]);return h->stopped;}
