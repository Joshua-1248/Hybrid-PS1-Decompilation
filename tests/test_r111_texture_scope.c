/* DMA-local texture proof regression: actual GP0 native writes, wrapping
 * pages/CLUT, both DMA modes, and direct host mutation between invocations. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
static unsigned color15(unsigned p){return ((p&31)<<3)|(((p>>5)&31)<<11)|(((p>>10)&31)<<19);}
static void paint(unsigned x,unsigned y,unsigned p){word(0x20000000|color15(p));word(xy(x,y));word(xy(x+3,y));word(xy(x,y+3));}
static void sample(int mode,int x){unsigned tp=15|16|(mode<<7),clut=(480u<<6)|63u;word(0x25808080);word(xy(x,10));word((clut<<16)|0x0280);word(xy(x+20,10));word((tp<<16)|0x0280);word(xy(x,30));word(0x0280);}
static void upload(unsigned x,unsigned y,unsigned p){word(0xa0000000);word(xy(x,y));word(xy(1,1));word(p);}
static void run(int mode,int linked,int color,int gl,int enabled){
 setup((color?PC_TRUE_COLOR:0)|PC_NO_AFFINE|PC_NO_WARP,960,720);
 unsigned tx=(960+(mode==0?32:mode==1?64:128))&1023;
 unsigned idx=mode==0?7:40,next=idx+1;unsigned px=(1008+next)&1023;
 unsigned initial=mode==2?0x001f:idx,changed=mode==2?0x03e0:next;
 h->vram[258*1024+tx]=initial;
 if(mode<2){h->vram[480*1024+((1008+idx)&1023)]=0x001f;h->vram[480*1024+px]=0x03e0;}
 n=0;word(0xe2000000);word(0xe6000000);
 sample(mode,10);sample(mode,35);sample(mode,60);
 paint(tx,258,changed);sample(mode,85);sample(mode,110);
 if(mode<2)paint(px,480,0x7c00);else paint(tx,258,0x7c00);
 sample(mode,135);sample(mode,160);
 if(mode<2)upload(px,480,0x03ff);else upload(tx,258,0x03ff);
 sample(mode,185);sample(mode,210);send(linked,0);gpu_native_sync(h);
 /* New DMA invocation must not reuse previous proofs, even when the
  * host modifies native memory outside GP0 between commands. */
 if(mode<2)h->vram[480*1024+px]=0x7fe0;else h->vram[258*1024+tx]=0x7fe0;
 n=0;sample(mode,235);sample(mode,260);send(linked,0);gpu_native_sync(h);
 assert(h->vram[12*1024+12]==0x001f);assert(h->vram[12*1024+87]==0x03e0);assert(h->vram[12*1024+137]==0x7c00);assert(h->vram[12*1024+187]==0x03ff);assert(h->vram[12*1024+237]==0x7fe0);
 if(!gl){snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);return;}
 uint64_t c,s,i;glr_texture_scope_stats(&c,&s,&i);assert((s>0)==enabled);assert(c>0);if(enabled)assert(i>0);
 uint64_t before=reads;assert(gpu_window_present(h,960,720));assert(reads==before);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));
 printf("mode=%d linked=%d color=%d scope=%d compared=%"PRIu64" skipped=%"PRIu64" invalidations=%"PRIu64" exact=1\n",mode,linked,color,enabled,c,s,i);
}
#ifndef R111_TEST_EMBEDDED
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R111 texture scope",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 setenv("HYBRID_GL_TEXTURE_NARROW","1",1);setenv("HYBRID_GL_TILE_BATCH","0",1);
 for(int mode=0;mode<3;mode++)for(int linked=0;linked<2;linked++)for(int color=0;color<2;color++){
  glp_stop();run(mode,linked,color,0,0);
  for(int enabled=0;enabled<2;enabled++){setenv("HYBRID_GL_TEXTURE_SCOPE",enabled?"1":"0",1);assert(glp_start(count_resolve,current));glr_enable(1);run(mode,linked,color,1,enabled);glp_stop();}
 }
 puts("PASS 24 scope on/off comparisons: texture/CLUT native polygon writes, CPU upload, direct host mutation between DMA calls, 4/8/15-bit, block/linked lists, True Color.");gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

#endif
