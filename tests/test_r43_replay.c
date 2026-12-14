#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
#include "gl_high_replay.h"
static uint64_t images[80],vram_hashes[80];
static void step(int pass,int i){uint64_t f=snapshot(actual_frame,960,720),v=hash(h->vram,sizeof h->vram);if(pass){assert(f==images[i]&&v==vram_hashes[i]);}else{images[i]=f;vram_hashes[i]=v;}}
static void sequence(int pass){int i=0;
 for(int color=0;color<2;color++)for(int mode=-1;mode<3;mode++){
  setup(color?PC_TRUE_COLOR:0,960,720);
  for(int k=0;k<5;k++){polygon(mode,0,-1,1,1,0,0,0);step(pass,i++);}
  uint64_t hits=0,after=0;glh_replay_stats(&hits,NULL,NULL,NULL);
  if(pass&&mode>=0){/* exact full-page dependency changes, even if pixel not sampled */
   h->vram[256*1024+640]^=0x7fff;polygon(mode,0,-1,1,1,0,0,0);glh_replay_stats(&after,NULL,NULL,NULL);assert(hits==after);step(pass,i++);
   polygon(mode,0,-1,1,1,0,0,0);glh_replay_stats(&after,NULL,NULL,NULL);assert(after==hits+1);step(pass,i++);
  }else if(mode>=0){h->vram[256*1024+640]^=0x7fff;polygon(mode,0,-1,1,1,0,0,0);step(pass,i++);polygon(mode,0,-1,1,1,0,0,0);step(pass,i++);}
  if(mode==0||mode==1){glh_replay_stats(&hits,NULL,NULL,NULL);h->vram[480*1024+128]^=0x7fff;polygon(mode,0,-1,1,1,0,0,0);step(pass,i++);glh_replay_stats(&after,NULL,NULL,NULL);if(pass)assert(after==hits);}
  /* Destination-dependent draws are not replayable. */
  glh_replay_stats(&hits,NULL,NULL,NULL);polygon(mode,0,1,1,1,2,0,0);step(pass,i++);polygon(mode,0,1,1,1,2,0,0);step(pass,i++);glh_replay_stats(&after,NULL,NULL,NULL);assert(hits==after);
 }
 printf("%s: %d exact frame/native VRAM hash comparisons\n",pass?"OpenGL replay":"CPU",i);assert(i<=80);
}
int main(void){
 /* Wrapped texture and palette snapshots at right edge, outside mutation,
  * last row and last texel. */
 uint16_t *v=calloc(1024*512,sizeof *v);assert(v);int32_t p[40]={0};p[10]=GLP_TEXTURED;p[11]=960;p[12]=256;p[15]=1008;p[16]=0;
 for(int mode=0;mode<4;mode++){p[13]=mode;size_t n=glh_replay_source_words(p);uint16_t*s=malloc(n*2);assert(s);assert(glh_replay_source(p,v,s,0));assert(glh_replay_source(p,v,s,1));v[17*1024+512]^=1;assert(glh_replay_source(p,v,s,1));v[511*1024+960]^=1;assert(!glh_replay_source(p,v,s,1));v[511*1024+960]^=1;if(mode==1){v[0]^=1;assert(!glh_replay_source(p,v,s,1));v[0]^=1;}if(mode>=1){v[511*1024]^=1;assert(!glh_replay_source(p,v,s,1));v[511*1024]^=1;}free(s);}free(v);
 h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R43 replay",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 sequence(0);assert(!setenv("HYBRID_GL_HIGH_REPLAY","1",1));assert(glp_start(resolve,current));sequence(1);
 uint64_t hits,bytes,stores,misses,f;glh_replay_stats(&hits,&bytes,&stores,&misses);glh_stats(NULL,NULL,&f,NULL);printf("hits=%"PRIu64" bytes=%"PRIu64" stores=%"PRIu64" misses=%"PRIu64" failures=%"PRIu64"\n",hits,bytes,stores,misses,f);assert(hits&&bytes&&stores&&!f);glp_stop();glh_replay_stats(&hits,&bytes,&stores,&misses);assert(!hits&&!bytes&&!stores&&!misses);
 /* Corrupt a well-formed result after the ordinary mode and compact
  * gates have passed. The per-entry oracle must not publish it. */
 setup(0,960,720);for(int k=0;k<3;k++)polygon(-1,0,-1,1,1,0,0,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(resolve,current));setup(0,960,720);for(int k=0;k<2;k++)polygon(-1,0,-1,1,1,0,0,0);
 corrupt_compact=1;polygon(-1,0,-1,1,1,0,0,0);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));glh_stats(NULL,NULL,&f,NULL);glh_replay_stats(&hits,NULL,&stores,NULL);assert(!corrupt_compact&&f==1&&!hits&&!stores);glp_stop();puts("corrupted cache candidate rejected: exact CPU frame preserved PASS");
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);puts("R43 replay dependency and context reset PASS");return 0;
}
