/* Load an actual older retail snapshot and prove repeatable R71 execution. */
#include "quicksave.h"
#include "audio.h"
#include "gpu_window.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
extern void machine_set_exe(const char*);
extern void bios_set_root(const char*);
static void load(H*h,const char*p){char msg[256];if(!quicksave_load(h,p,msg,sizeof msg)){fprintf(stderr,"%s\n",msg);abort();}}
static void run(H*h){h->yield_at=h->steps+5000000;execute(h,1);assert(!h->stopped&&!h->exec_depth);timing_sync(h);}
static void hash(H*h,unsigned char d[64]){SHA256(h->ram,sizeof h->ram,d);SHA256((const unsigned char*)h->vram,sizeof h->vram,d+32);}
int main(int argc,char**argv){assert(argc==4);H*h=calloc(1,sizeof *h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);machine_set_exe(argv[1]);assert(machine_reset(h));load(h,argv[3]);uint64_t start=h->steps,initial=audio_samples_generated();uint32_t pc=h->pc;unsigned char a[64],b[64],d[64];hash(h,a);assert(start>0);run(h);hash(h,b);uint64_t end=h->steps,samples=audio_samples_generated();assert(end>start&&samples>initial);load(h,argv[3]);hash(h,d);assert(h->pc==pc&&h->steps==start&&initial==audio_samples_generated()&&!memcmp(a,d,64));run(h);hash(h,d);assert(h->steps==end&&samples==audio_samples_generated()&&!memcmp(b,d,64));printf("Older full retail snapshot restored twice from PC %08x; deterministic RAM/VRAM and sample-count progression PASS\n",pc);cdrom_free(h);gpu_window_release(h);gpu_color_release(h);free(h);return 0;}
