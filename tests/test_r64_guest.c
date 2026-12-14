/* Load a valid retail checkpoint from current states that the save writer
 * would reject. A saved snapshot is the destination, never the source of
 * the current machine's PC/IRQ/display mode. */
#include "quicksave.h"
#include "audio.h"
#include "gpu_window.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
extern void bios_set_root(const char*);
extern void machine_set_exe(const char*);
static void run(H*h,uint64_t steps){h->yield_at=steps;execute(h,1);assert(!h->stopped&&!h->exec_depth);timing_sync(h);}
static void verify(H*h,const char*path,uint32_t pc,uint64_t steps,uint64_t samples,const unsigned char*ram,const unsigned char*vram){
 char msg[160];unsigned char got[32];assert(quicksave_load(h,path,msg,sizeof msg));assert(h->pc==pc&&h->steps==steps&&!h->irq_active&&!h->reset_request&&!h->stopped&&audio_samples_generated()==samples);SHA256(h->ram,sizeof h->ram,got);assert(!memcmp(got,ram,32));SHA256((const unsigned char*)h->vram,sizeof h->vram,got);assert(!memcmp(got,vram,32));}
int main(int argc,char**argv){assert(argc==4);H*h=calloc(1,sizeof *h);assert(h);char msg[160];cdrom_set_root(argv[2]);bios_set_root(argv[2]);machine_set_exe(argv[1]);assert(machine_reset(h));pc_options=PC_MODERN|PC_MICRO_OPT|PC_WINDOW_3D|PC_TRUE_COLOR;
 assert(quicksave_load(h,argv[3],msg,sizeof msg));uint32_t pc=h->pc;uint64_t steps=h->steps,samples=audio_samples_generated();unsigned char ram[32],vram[32];SHA256(h->ram,sizeof h->ram,ram);SHA256((const unsigned char*)h->vram,sizeof h->vram,vram);
 /* Real freshly booted machine, before any guest instruction. */
 assert(machine_reset(h));verify(h,argv[3],pc,steps,samples,ram,vram);puts("Fresh power-on boundary restore PASS");
 /* Find the first authentic 24-bit display interval, with output enabled.
  * This is evidence of a video-mode boundary, not visual proof of an FMV. */
 assert(machine_reset(h));int found=0;for(uint64_t t=282239;t<1500000000ull;t+=282239){run(h,t);if((h->gpu_status&(1u<<21))&&!(h->gpu_status&(1u<<23))){printf("Retail 24-bit display checkpoint PC=%08x steps=%llu\n",h->pc,(unsigned long long)h->steps);verify(h,argv[3],pc,steps,samples,ram,vram);found=1;puts("Retail 24-bit display boundary restore PASS");break;}}
 if(!found)puts("Retail 24-bit display boundary not observed in scan");
 /* Deliberately constructed adversarial current state, not retail trace. */
 h->irq_active=1;h->reset_request=1;h->stopped=1;h->pc=RETURN_PC;h->gpu_status|=1u<<21;memset(h->vram,0,sizeof h->vram);memset(h->ram,0,sizeof h->ram);audio_reset();verify(h,argv[3],pc,steps,samples,ram,vram);puts("Synthetic IRQ/reset/stopped/24-bit current state restore PASS");
 h->exec_depth=1;assert(!quicksave_load(h,argv[3],msg,sizeof msg)&&h->exec_depth==1&&h->pc==pc);h->exec_depth=0;puts("Nested host execution remains protected PASS");
 cdrom_free(h);gpu_window_release(h);gpu_color_release(h);free(h);return 0;}
