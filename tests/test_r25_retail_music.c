#include "runtime.h"
#include "audio.h"
#include "pad.h"
#include <stdlib.h>
#include <assert.h>
#include <inttypes.h>
extern void bios_set_root(const char*);
static uint64_t count,nonzero;static int peak;
static void sink(const int16_t*f,unsigned n,void*u){(void)u;count+=n;for(unsigned i=0;i<n;i++){int a=abs(f[i*2]),b=abs(f[i*2+1]);if(a||b)nonzero++;if(a>peak)peak=a;if(b>peak)peak=b;}}
int main(int argc,char**argv){assert(argc>=3);H*h=calloc(1,sizeof*h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);assert(load_exe(h,argv[1]));audio_set_sink(sink,0);h->timing_active=1;h->limit=UINT64_MAX;pad_host_set(0,1,0);h->yield_at=argc>3?strtoull(argv[3],0,0):2100000000ull;execute(h,1);fprintf(stderr,"Retail work=%"PRIu64" selected=%u audio frames=%"PRIu64" nonzero=%"PRIu64" peak=%d pc=%08x stop=%s\n",h->steps,readmem(h,0x8009fa28,4),count,nonzero,peak,h->pc,h->reason);assert(!h->stopped&&nonzero>44100);cdrom_free(h);free(h);return 0;}
