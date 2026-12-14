#define _POSIX_C_SOURCE 200809L
#define R35_TEST_EMBEDDED 1
#include "test_r33_gl.c"
#undef R35_TEST_EMBEDDED
#include <time.h>
static double seconds(void){struct timespec ts;assert(!clock_gettime(CLOCK_MONOTONIC,&ts));return ts.tv_sec+ts.tv_nsec*1e-9;}
/* Each frame updates a texture word and a CLUT word, including adjacent
 * band boundaries; 3 different textured modes and moving geometry. */
static void sparse_frame(int i){
 h->vram[(256+(i%256))*1024+640+(i%64)]^=(uint16_t)(1+(i%32767));
 h->vram[480*1024+128+(i%256)]^=(uint16_t)(1+(i%127));
 polygon(i%3,1,-1,0,0,0,i%2,0);
}
enum {N=360};
static uint64_t sparse_expected;
static double run(int mode,GLPContext current,uint64_t *uploads,uint64_t *calls){
 glp_stop();assert(!setenv("HYBRID_GL_VRAM_PARTIAL",mode==2?"1":"0",1));
 if(mode)assert(glp_start(p_SDL_GL_GetProcAddress,current));
 prep(16101);
 for(int i=0;i<12;i++)sparse_frame(i);
 uint64_t u0=0,c0=0;glp_transfer_stats(&u0,&c0,NULL,NULL);
 double start=seconds();for(int i=0;i<N;i++)sparse_frame(i+12);double elapsed=seconds()-start;
 uint64_t got=hash(h->vram,sizeof h->vram);if(!mode)sparse_expected=got;else assert(sparse_expected==got);
 uint64_t u,c,f,g;glp_transfer_stats(&u,&c,NULL,NULL);glp_stats(&g,NULL,&f);assert(!f&&(!mode||g>=N));
 *uploads=u-u0;*calls=c-c0;printf("sparse mode=%d draws=%d %.3f synthetic FPS %.3f ms hash=%016"PRIx64" upload=%"PRIu64" calls=%"PRIu64"\n",mode,N,N/elapsed,elapsed*1000/N,got,*uploads,*calls);
 return N/elapsed;
}
int main(void){
 h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R46 sparse VRAM",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 double timings[3][5];uint64_t u[3],c[3];for(int rep=0;rep<5;rep++){
  timings[0][rep]=run(0,current,&u[0],&c[0]);int first=rep%2?2:1,second=3-first;
  timings[first][rep]=run(first,current,&u[first],&c[first]);timings[second][rep]=run(second,current,&u[second],&c[second]);
  assert(u[2]<u[1]&&c[1]==c[2]);
 }
 for(int m=0;m<3;m++){for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(timings[m][i]>timings[m][j]){double t=timings[m][i];timings[m][i]=timings[m][j];timings[m][j]=t;}
  printf("sparse mode=%d median %.3f FPS %.3f ms upload=%"PRIu64" calls=%"PRIu64"\n",m,timings[m][2],1000/timings[m][2],u[m],c[m]);}
 glp_stop();p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
