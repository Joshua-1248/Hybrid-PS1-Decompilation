/* Retail-only test. Pass main EXE, project root, bootstrap EXE, and scratch save prefix. */
#include "bootstrap.h"
#include "quicksave.h"
#include "audio.h"
#include "gpu_window.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
extern void machine_set_exe(const char*);
extern void bios_set_root(const char*);
static void run(H*h,uint64_t delta){h->yield_at=h->steps+delta;execute(h,1);if(h->stopped)fprintf(stderr,"STOP %s\n",h->reason);assert(!h->stopped&&!h->exec_depth);timing_sync(h);}
static void save(H*h,const char*p){char msg[256];for(int i=0;h->irq_active&&i<200;i++)run(h,10000);if(!quicksave_write(h,p,msg,sizeof msg)){fprintf(stderr,"%s\n",msg);abort();}}
static void load(H*h,const char*p){char msg[256];if(!quicksave_load(h,p,msg,sizeof msg)){fprintf(stderr,"%s\n",msg);abort();}}
static void digest(H*h,unsigned char d[96]){SHA256(h->ram,sizeof h->ram,d);SHA256((unsigned char*)h->vram,sizeof h->vram,d+32);SHA256((unsigned char*)&h->mdec,sizeof h->mdec,d+64);}
int main(int argc,char**argv){assert(argc==5);H*h=calloc(1,sizeof *h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);machine_set_exe(argv[1]);assert(machine_reset(h));char menu[4096],movie[4096];snprintf(menu,sizeof menu,"%s.menu",argv[4]);snprintf(movie,sizeof movie,"%s.movie",argv[4]);run(h,300000000);save(h,menu);uint32_t menu_pc=h->pc;uint64_t menu_steps=h->steps;unsigned char a[96],b[96],c[96];digest(h,a);
 assert(machine_reset(h)&&boot_load(h,argv[3]));while(h->steps<750000000&&h->mdec.blocks<30000)run(h,1000000);assert(h->boot_phase&&h->mdec.blocks>=30000&&h->mdec.dma_out);save(h,movie);printf("Live retail movie checkpoint: PC %08x, blocks %llu, DMA1 %llu, GPU status %08x\n",h->pc,(unsigned long long)h->mdec.blocks,(unsigned long long)h->mdec.dma_out,h->gpu_status);fflush(stdout);uint64_t movie_steps=h->steps;run(h,5000000);digest(h,b);uint64_t samples=audio_samples_generated(),steps=h->steps;load(h,movie);assert(h->steps==movie_steps&&h->boot_phase);run(h,5000000);digest(h,c);assert(!memcmp(b,c,sizeof b)&&samples==audio_samples_generated()&&steps==h->steps);puts("FMV snapshot deterministic RAM/VRAM/MDEC/audio sample count replay PASS");
 load(h,menu);digest(h,b);assert(!h->boot_phase&&h->pc==menu_pc&&h->steps==menu_steps&&!memcmp(a,b,sizeof a));puts("Live FMV interrupted by main-program Quickload PASS");load(h,movie);assert(h->boot_phase);load(h,menu);assert(!h->boot_phase);puts("Repeated cross-phase Quickload PASS");remove(menu);remove(movie);cdrom_free(h);gpu_window_release(h);gpu_color_release(h);free(h);return 0;}
