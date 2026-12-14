/* Time the full CPU execution loop of an authenticated retail checkpoint;
 * no window or enhanced rasterization. Compare exact replay hashes between
 * builds; private retail input and checkpoint are not distributed. */
#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "quicksave.h"
#include "pc_options.h"
#include "audio.h"
#include "pad.h"
#include "gpu_window.h"
#include <assert.h>
#include <stdlib.h>
#include <inttypes.h>
#include <time.h>
extern void bios_set_root(const char*);extern void machine_set_exe(const char*);
static uint64_t hash(uint64_t v,const void*p,size_t n){const uint8_t*b=p;while(n--){v^=*b++;v*=1099511628211ull;}return v;}
static double sec(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(int argc,char**argv){assert(argc==4);H*h=calloc(1,sizeof*h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);machine_set_exe(argv[1]);assert(machine_reset(h));char msg[256];pc_options=PC_MICRO_OPT;assert(quicksave_load(h,argv[3],msg,sizeof msg));pc_options=PC_MICRO_OPT;gpu_window_release(h);gpu_color_release(h);
 uint64_t hsh=14695981039346656037ull,steps0=h->steps,vb0=h->vblanks,irq0=h->irq_deliveries;double time=0;
 for(unsigned f=0;f<120;f++){pad_host_set(0,1,f%40>=8&&f%40<16?PAD_RIGHT:f%40>=20&&f%40<28?PAD_UP:0);double t=sec();h->yield_at=h->steps+clock_frame_budget(h,263u*1073u);execute(h,1);timing_sync(h);audio_submit_pending();time+=sec()-t;if(h->stopped){fprintf(stderr,"stop %s\n",h->reason);return 1;}hsh=hash(hsh,h->ram,sizeof h->ram);hsh=hash(hsh,h->vram,sizeof h->vram);hsh=hash(hsh,h->r,sizeof h->r);hsh=hash(hsh,&h->pc,sizeof h->pc);}
 printf("frames=120 guest_steps=%"PRIu64" VBlanks=%"PRIu64" IRQ=%"PRIu64" hash=%016"PRIx64" ms=%.3f\n",h->steps-steps0,h->vblanks-vb0,h->irq_deliveries-irq0,hsh,time*1000);cdrom_free(h);free(h);return 0;}
