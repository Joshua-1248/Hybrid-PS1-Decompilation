/* Exercise existing production DMA fixture with only palette caching toggled. */
#define R111_TEST_EMBEDDED
#include "test_r111_texture_scope.c"
#undef R111_TEST_EMBEDDED
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R169 palette proofs",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 setenv("HYBRID_GL_TEXTURE_NARROW","1",1);setenv("HYBRID_GL_TEXTURE_SCOPE","1",1);setenv("HYBRID_GL_TILE_BATCH","0",1);
 for(int mode=0;mode<3;mode++)for(int linked=0;linked<2;linked++)for(int color=0;color<2;color++){
  glp_stop();run(mode,linked,color,0,0);uint64_t c[2],s[2],i[2];
  for(int pass=0;pass<2;pass++){setenv("HYBRID_GL_CLUT_CACHE",pass?"1":"0",1);assert(glp_start(count_resolve,current));glr_enable(1);run(mode,linked,color,1,1);glr_texture_scope_stats(c+pass,s+pass,i+pass);glp_stop();}
  assert(i[0]==i[1]);assert(c[0]>=c[1]&&s[1]>=s[0]);assert(c[0]-c[1]==s[1]-s[0]);assert((c[0]>c[1])==(mode<2));
  printf("R169 mode=%d linked=%d color=%d compared_before=%"PRIu64" after=%"PRIu64" saved=%"PRIu64" PASS\n",mode,linked,color,c[0],c[1],c[0]-c[1]);fflush(stdout);
 }
 gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R169 12 production DMA palette cache A/B cases PASS");return 0;
}
