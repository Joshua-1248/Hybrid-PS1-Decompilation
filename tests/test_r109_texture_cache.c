/* Resident texture dependency regression, including direct native writes
 * while an experimental ordered tile run is pending. No retail assets. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
static void draw(int mode){
 unsigned tp=15|(1<<4)|(mode<<7),clut=(480u<<6)|63u;
 g0(0xe1000000|tp);g0(0xe2000000);g0(0xe6000000);
 g0(0x27808080);g0(xy(10,10));g0((clut<<16)|0x0280);g0(xy(90,10));g0((tp<<16)|0x0280);g0(xy(10,90));g0(0x0280);
}
static void sequence(int mode,int gl,int narrow){
 setup(PC_TRUE_COLOR,960,720);
 unsigned x=(960+(mode==0?128/4:mode==1?128/2:128))&1023;
 unsigned index=mode==0?7:40, next=index+1;
 h->vram[258*1024+x]=mode==2?0x9c1f:index;
 if(mode<2){h->vram[480*1024+((1008+index)&1023)]=0x83e0;h->vram[480*1024+((1008+next)&1023)]=0xfc00;}
 draw(mode);uint64_t a=0,b=0,c=0,d=0;glp_transfer_stats(&a,NULL,NULL,NULL);
 h->vram[258*1024+400]^=0xffff;draw(mode);glp_transfer_stats(&b,NULL,NULL,NULL);
 h->vram[258*1024+x]=mode==2?0xfc00:next;draw(mode);glp_transfer_stats(&c,NULL,NULL,NULL);
 if(mode<2){h->vram[480*1024+((1008+next)&1023)]=0x9c1f;draw(mode);}glp_transfer_stats(&d,NULL,NULL,NULL);
 if(!gl){snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);return;}
 snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));
 assert(c>b);if(mode<2)assert(d>c);if(narrow)assert(a==b);else assert(b>a);
 uint64_t bt,tt,tile,br;glr_batch_stats(&bt,&tt,&tile,&br);
 printf("mode=%d narrow=%d unrelated_bytes=%"PRIu64" texture_bytes=%"PRIu64" palette_bytes=%"PRIu64" batches=%"PRIu64" texture_breaks=%"PRIu64" exact=1\n",mode,narrow,b-a,c-b,d-c,bt,br);
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R109 texture cache",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int m=0;m<3;m++)for(int narrow=0;narrow<2;narrow++)for(int tile=0;tile<2;tile++){
  glp_stop();gpu_window_release(h);gpu_color_release(h);sequence(m,0,narrow);gpu_window_release(h);gpu_color_release(h);
  setenv("HYBRID_GL_TEXTURE_NARROW",narrow?"1":"0",1);setenv("HYBRID_GL_TILE_BATCH",tile?"1":"0",1);assert(glp_start(count_resolve,current));glr_enable(1);sequence(m,1,narrow);glp_stop();
 }
 puts("PASS 12 native texture mutation fixtures (4/8/15-bit, wrapped pages and CLUT, immediate/ordered tile)");gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}
