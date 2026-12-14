/* Private retail checkpoint made using actual SDL input. Test all eight
 * combinations of visual corrections at 1x, 4x and Unlimited, twice per case.
 * Repeat-load determinism is not an original-hardware visual oracle. */
#include "runtime.h"
#include "quicksave.h"
#include "gpu_window.h"
#include "audio.h"
#include "pc_options.h"
#include "pad.h"
#include "render_distance.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <openssl/sha.h>
extern void bios_set_root(const char*);extern void machine_set_exe(const char*);
static uint32_t frame[640*480];
static void printhex(const unsigned char*d){for(int j=0;j<32;j++)printf("%02x",d[j]);}
static void ppm(const char*dir,int draw,int fog,int f,int w,int ht){if(!dir)return;char path[1024];snprintf(path,sizeof path,"%s/d%d-f%d-%02d.ppm",dir,draw,fog,f);FILE*out=fopen(path,"wb");assert(out);fprintf(out,"P6\n%d %d\n255\n",w,ht);for(int i=0;i<w*ht;i++){unsigned char p[3]={(unsigned char)(frame[i]>>16),(unsigned char)(frame[i]>>8),(unsigned char)frame[i]};fwrite(p,1,3,out);}fclose(out);}
static void replay(H*h,const char*save,int draw,int fog,unsigned opt,const char*dir,unsigned char digest[32],unsigned char ram[32],uint64_t *samples){
 char msg[200];pc_options=opt;pc_draw_distance=draw;pc_fog_distance=fog;if(!quicksave_load(h,save,msg,sizeof msg)){fprintf(stderr,"%s\n",msg);abort();}/* Keep the complete saved projection cache, including overflow slots. */
 pad_host_set(1,0,0);unsigned char per_frame[24][32];uint64_t start=h->vblanks,steps=h->steps;
 for(int f=0;f<24;f++){pad_host_set(0,1,f>=8&&f<16?PAD_RIGHT:0);gpu_color_prepare(h);gpu_window_release(h);h->yield_at=h->steps+clock_frame_budget(h,263u*1073u);execute(h,1);if(h->stopped){fprintf(stderr,"draw %d fog %d frame %d stopped: %s\n",draw,fog,f,h->reason);abort();}timing_sync(h);audio_submit_pending();int w,ht;gpu_window_frame(h,frame,&w,&ht);assert(w>0&&ht>0&&w*ht<=640*480);SHA256((const unsigned char*)frame,w*ht*4,per_frame[f]);if(f==7||f==15||f==23)ppm(dir,draw,fog,f,w,ht);}
 pad_host_set(0,1,0);assert(h->steps>steps&&h->vblanks>=start+22);SHA256((const unsigned char*)per_frame,sizeof per_frame,digest);SHA256(h->ram,sizeof h->ram,ram);*samples=audio_samples_generated();
}
int main(int argc,char**argv){assert(argc==4);H*h=calloc(1,sizeof*h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);machine_set_exe(argv[1]);assert(machine_reset(h));
 const int dist[]={1,4,5};unsigned cases=0;
 for(unsigned mode=0;mode<8;mode++)for(unsigned k=0;k<3;k++){
  unsigned opt=PC_MICRO_OPT|(mode&1?PC_GEOMETRY_CRACK_FIX:0)|(mode&2?PC_NO_WARP:0)|(mode&4?PC_NO_AFFINE:0);int draw=dist[k],fog=dist[k];
  unsigned char d1[32],d2[32],r1[32],r2[32];uint64_t s1,s2;
  replay(h,argv[3],draw,fog,opt,NULL,d1,r1,&s1);replay(h,argv[3],draw,fog,opt,NULL,d2,r2,&s2);assert(!memcmp(d1,d2,32)&&!memcmp(r1,r2,32)&&s1==s2);
  printf("mode=%u draw=%d fog=%d ",mode,draw,fog);printhex(d1);printf(" ");printhex(r1);printf(" %"PRIu64"\n",s1);fflush(stdout);cases++;
#ifdef BASELINE
  if(mode==0&&k==2)goto done;
#endif
 }
#ifdef BASELINE
 done:
#endif
 printf("%u option/distance combinations, %u guest frame advances, repeat-load determinism PASS\n",cases,cases*48);cdrom_free(h);gpu_window_release(h);gpu_color_release(h);free(h);return 0;}
