/* R41 actual GL exact cache reuse, mutations, viewport changes and context reset. */
#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
static uint64_t frames[32],vrams[32];
static void check_step(int pass,unsigned i,int w,int ht){
 uint64_t f=snapshot(actual_frame,w,ht),v=hash(h->vram,sizeof h->vram);
 if(!pass){frames[i]=f;vrams[i]=v;}else{assert(f==frames[i]);assert(v==vrams[i]);}
}
static void sequence(int pass){
 unsigned i=0;
 for(int color=0;color<2;color++){
  setup(color?PC_TRUE_COLOR:0,960,720);
  for(int k=0;k<6;k++){polygon(-1,0,-1,0,0,2,0,0);check_step(pass,i++,960,720);}
  /* A CPU draw changes actual destination mask, not merely the geometry. */
  g0(0xe6000001);g0(0x60004080);g0(xy(24,24));g0(xy(32,32));
  polygon(-1,0,-1,0,0,2,0,0);check_step(pass,i++,960,720);
  polygon(2,0,1,1,1,3,1,0);check_step(pass,i++,960,720);
  setup(color?PC_TRUE_COLOR:0,640,480);
  for(int k=0;k<3;k++){polygon(-1,0,-1,0,0,2,0,0);check_step(pass,i++,640,480);}
  setup(color?PC_TRUE_COLOR:0,960,720);
  polygon(-1,0,-1,0,0,2,0,0);check_step(pass,i++,960,720);
 }
 assert(i==24);
}
int main(void){
 h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));
 SDL_Window*w=p_SDL_CreateWindow("R41 exact cache",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 sequence(0);
 for(int pass=1;pass<=2;pass++){
  assert(glp_start(resolve,current));sequence(1);
  uint64_t ds,ps,dh,ph,f;glh_upload_stats(&ds,&ps,&dh,&ph);glh_stats(NULL,NULL,&f,NULL);
  printf("context session %d: 24 exact display/VRAM comparisons, destination_saved=%"PRIu64" plan_saved=%"PRIu64" destination_hits=%"PRIu64" plan_hits=%"PRIu64" failures=%"PRIu64"\n",pass,ds,ps,dh,ph,f);
  assert(ds&&ps&&dh&&ph&&!f);glp_stop();glh_upload_stats(&ds,&ps,&dh,&ph);assert(!ds&&!ps&&!dh&&!ph);
 }
 assert(!setenv("HYBRID_GL_HIGH_UPLOAD_CACHE","0",1));assert(glp_start(resolve,current));sequence(1);uint64_t ds,ps,dh,ph;glh_upload_stats(&ds,&ps,&dh,&ph);assert(!ds&&!ps&&!dh&&!ph);puts("cache disabled: all 24 exact display/VRAM comparisons PASS");
 glp_stop();gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
