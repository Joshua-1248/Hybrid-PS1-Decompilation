/* Local snapshots must resume deterministically, including a fresh process
 * and the other compiler build. Only owner-supplied retail files are used. */
#include "quicksave.h"
#include "pc_options.h"
#include "gpu_window.h"
#include "audio.h"
#include "controls.h"
#include "pc_menu.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openssl/sha.h>
extern void bios_set_root(const char *);
static void run(H*h,uint64_t target){h->yield_at=target;execute(h,1);assert(!h->stopped&&!h->irq_active&&!h->exec_depth);timing_sync(h);}
static void bind_test(void){Controls c,d;controls_defaults(&c);assert(c.modern[0][19]==62&&c.modern[0][20]==66);PCMenu m={.open=1,.page=MENU_KEY,.row=19,.options=PC_MODERN};menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_KEY,63));m.page=MENU_PAD;m.row=20;menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_PAD,-13));char file[128];snprintf(file,sizeof file,"/tmp/qsbind-%ld.cfg",(long)getpid());assert(controls_save(&c,file)&&controls_load(&d,file)&&!memcmp(&c,&d,sizeof c));unlink(file);}
static uint64_t audio_hash;
static void sink(const int16_t*f,unsigned n,void*u){(void)u;for(unsigned i=0;i<n*2;i++)audio_hash=(audio_hash^(uint16_t)f[i])*1099511628211ull;}
static void frame_hash(H*h,unsigned char sha[32]){uint32_t*p=malloc(640u*480u*4u);assert(p);int w,ht;gpu_window_frame(h,p,&w,&ht);assert(w==640&&ht==480);SHA256((unsigned char*)p,(size_t)w*ht*4,sha);free(p);}
static void print_state(H*h){unsigned char sha[32];SHA256(h->ram,sizeof h->ram,sha);printf("pc=%08x steps=%llu VBlank=%llu samples=%llu RAM=",h->pc,(unsigned long long)h->steps,(unsigned long long)h->vblanks,(unsigned long long)audio_samples_generated());for(int i=0;i<32;i++)printf("%02x",sha[i]);SHA256((const unsigned char*)h->vram,sizeof h->vram,sha);printf(" VRAM=");for(int i=0;i<32;i++)printf("%02x",sha[i]);puts("");}
int main(int argc,char**argv){assert(argc==5);bind_test();H*h=calloc(1,sizeof *h);assert(h);char msg[160];cdrom_set_root(argv[2]);bios_set_root(argv[2]);assert(load_exe(h,argv[1]));h->timing_active=1;h->limit=UINT64_MAX;audio_set_sink(sink,NULL);pc_options=PC_MODERN|PC_MICRO_OPT|PC_WINDOW_3D|PC_TRUE_COLOR;
 if(!strcmp(argv[4],"save")){
  /* Native retail run before saving, with high-resolution buffers populated. */
  gpu_color_prepare(h);gpu_window_prepare(h,640,480);run(h,300000000);assert(quicksave_write(h,argv[3],msg,sizeof msg));puts(msg);print_state(h);
  unsigned char saved_frame[32],after_frame[32],replay_frame[32];frame_hash(h,saved_frame);
  audio_hash=0;uint64_t until=h->steps+4000000;run(h,until);print_state(h);frame_hash(h,after_frame);uint64_t expected_audio=audio_hash;
  unsigned char ram[32],vram[32];SHA256(h->ram,sizeof h->ram,ram);SHA256((const unsigned char*)h->vram,sizeof h->vram,vram);uint64_t samples=audio_samples_generated(),vblanks=h->vblanks;uint32_t pc=h->pc;
  /* Simulate the stopped/dead state; load must not depend on current PC. */
  h->stopped=1;h->pc=RETURN_PC;memset(h->ram,0,sizeof h->ram);memset(h->vram,0,sizeof h->vram);audio_reset();assert(quicksave_load(h,argv[3],msg,sizeof msg));assert(!h->stopped);puts(msg);frame_hash(h,replay_frame);assert(!memcmp(saved_frame,replay_frame,32));audio_hash=0;run(h,until);print_state(h);frame_hash(h,replay_frame);assert(!memcmp(after_frame,replay_frame,32)&&audio_hash==expected_audio);unsigned char got[32];SHA256(h->ram,sizeof h->ram,got);assert(!memcmp(ram,got,32));SHA256((const unsigned char*)h->vram,sizeof h->vram,got);assert(!memcmp(vram,got,32));assert(h->pc==pc&&h->vblanks==vblanks&&audio_samples_generated()==samples);
  /* Tampering must leave the old state untouched. */
  char bad[4096];snprintf(bad,sizeof bad,"%s.bad",argv[3]);FILE*f=fopen(bad,"wb");assert(f);fputs("truncated",f);fclose(f);assert(!quicksave_load(h,bad,msg,sizeof msg));assert(h->pc==pc&&h->vblanks==vblanks);unlink(bad);puts("Stopped-state restore, replay equivalence, rejection and binding persistence PASS");
 }else{if(!strcmp(argv[4],"menu")){run(h,1500000000ull);printf("Before load from retail menu checkpoint: ");print_state(h);}assert(quicksave_load(h,argv[3],msg,sizeof msg));puts(msg);print_state(h);run(h,h->steps+4000000);print_state(h);puts("Fresh process restore PASS");}
 gpu_window_release(h);gpu_color_release(h);cdrom_free(h);free(h);return 0;}
