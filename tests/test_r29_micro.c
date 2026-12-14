#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_options.h"
#include "audio.h"
#include "pad.h"
#include <assert.h>
#include <inttypes.h>
#include <stdlib.h>
#include <time.h>
extern void bios_set_root(const char*);
static uint64_t ah=1469598103934665603ull,frames;
static uint64_t hash(uint64_t h,const void*p,size_t n){const uint8_t*b=p;while(n--){h^=*b++;h*=1099511628211ull;}return h;}
static void sink(const int16_t*f,unsigned n,void*u){(void)u;frames+=n;ah=hash(ah,f,(size_t)n*4);}
int main(int argc,char**argv){assert(argc==5);H*h=calloc(1,sizeof *h);assert(h&&load_exe(h,argv[1]));cdrom_set_root(argv[2]);bios_set_root(argv[2]);audio_set_sink(sink,0);pad_host_set(0,1,0);pc_options=atoi(argv[3])?PC_MICRO_OPT:0;h->timing_active=1;h->limit=UINT64_MAX;h->yield_at=strtoull(argv[4],0,0);struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);execute(h,1);clock_gettime(CLOCK_MONOTONIC,&b);assert(!h->stopped);uint64_t rh=hash(1469598103934665603ull,h->ram,sizeof h->ram),vh=hash(1469598103934665603ull,h->vram,sizeof h->vram),regs=hash(1469598103934665603ull,h->r,sizeof h->r);printf("steps=%"PRIu64" pc=%08x ram=%016"PRIx64" vram=%016"PRIx64" registers=%016"PRIx64" vblank=%"PRIu64" audio=%016"PRIx64" frames=%"PRIu64"\n",h->steps,h->pc,rh,vh,regs,h->vblanks,ah,frames);fprintf(stderr,"elapsed %.6f s\n",(b.tv_sec-a.tv_sec)+(b.tv_nsec-a.tv_nsec)*1e-9);cdrom_free(h);free(h);}
