/* R35 GP0 quad parity and repeatable synthetic frame audit. Compile against
 * R34 without R35_BATCH to measure the identical baseline workload. */
#define _POSIX_C_SOURCE 200809L
#define R35_TEST_EMBEDDED 1
#include "test_r33_gl.c"
#undef R35_TEST_EMBEDDED
#include <time.h>
static void quad(int mode,int raw,int semi,int shade,int mask,int x,int y,int variant){
 unsigned tp=10|(1<<4)|((semi<0?0:semi)<<5)|((mode<0?0:mode)<<7);
 g0(0xe1000200u|tp);g0(0xe6000000u|(unsigned)mask);g0(0xe2000000u|(variant==2?0x68c63u:0));
 unsigned cmd=0x28u|(mode>=0?4u:0u)|(raw?1u:0u)|(semi>=0?2u:0u)|(shade?16u:0u);
 const uint32_t cols[4]={0x6387cd,0xf02913,0x19ff90,0x6a31de};
 const unsigned uv[4]={0x0203,0xee19,0x31ec,0xefea};
 int xx[4]={x,x+80,x,x+80},yy[4]={y,y,y+80,y+80};
 if(variant==1){xx[3]=x+4;yy[3]=y+5;} /* overlap, opposite winding */
 if(variant==3){xx[3]=x+79;yy[3]=y+1;} /* skinny second triangle */
 g0(cmd<<24|cols[0]);
 for(int i=0;i<4;i++){if(i&&shade)g0(cols[i]);g0(xy(xx[i],yy[i]));if(mode>=0)g0(uv[i]|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0));}
}
static uint64_t quad_hash[4*5*2*2*2*4];
static void parity(int usegl){
 int n=0;
 for(int mode=-1;mode<3;mode++)for(int semi=-1;semi<4;semi++)for(int raw=0;raw<=(mode>=0);raw++)for(int shade=0;shade<2;shade++)for(int mask=0;mask<2;mask++){
  prep(9000+(unsigned)n);
  for(int variant=0;variant<4;variant++){
   quad(mode,raw,semi,shade,mask?3:0,5,8,variant);
   uint64_t value=hash(h->vram,sizeof h->vram);
   if(usegl){if(value!=quad_hash[n])fprintf(stderr,"quad case %d mismatch\n",n);assert(value==quad_hash[n]);}else quad_hash[n]=value;n++;
  }
 }
 printf("%s quad parity: %d full-VRAM comparisons\n",usegl?"GL":"CPU",n);
}
static double sec(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec*1e-9;}
static void frame(int f){
 /* Native 320x240 synthetic scene: 12 textured/blended quads. No presentation,
  * guest execution, audio, pacing or hashing inside timed region. */
 g0(0x02000000);g0(xy(0,0));g0(xy(320,240));
 for(int j=0;j<12;j++)quad(j%3,j%2,j%5-1,1,0,(j%4)*78,(j/4)*76,(f+j)%3==0?2:0);
}
static uint64_t benchmark(int usegl){
 enum { N=30, REPS=3 };double rates[REPS];uint64_t result=0;
 for(int rep=0;rep<REPS;rep++){
  prep(2026);for(int i=0;i<8;i++)frame(i);
  double start=sec();for(int i=0;i<N;i++)frame(i);double elapsed=sec()-start;
  rates[rep]=N/elapsed;uint64_t v=hash(h->vram,sizeof h->vram);if(rep)assert(v==result);result=v;
  printf("%s synthetic rep=%d frames=%d seconds=%.6f fps=%.3f ms=%.3f hash=%016"PRIx64"\n",usegl?"GL":"CPU",rep,N,elapsed,rates[rep],elapsed*1000/N,v);
 }
 for(int i=0;i<REPS;i++)for(int j=i+1;j<REPS;j++)if(rates[i]>rates[j]){double t=rates[i];rates[i]=rates[j];rates[j]=t;}
 printf("%s median %.3f FPS %.3f ms/frame\n",usegl?"GL":"CPU",rates[1],1000/rates[1]);return result;
}
int main(void){
 h=calloc(1,sizeof *h);assert(h);parity(0);uint64_t cpu=benchmark(0);
 void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);
 assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R35 quad test",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);
 SDL_Renderer*r=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}
 assert(r);assert(glp_start(p_SDL_GL_GetProcAddress,current));parity(1);
 uint64_t g,c,f;glp_stats(&g,&c,&f);assert(!f&&g>0&&c>0);printf("parity gpu=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64"\n",g,c,f);
 #ifdef R35_BATCH
 uint64_t batches,reads;glp_batch_stats(&batches,&reads);assert(batches>0&&reads==g+c-batches);printf("parity batches=%"PRIu64" readbacks=%"PRIu64" unbatched=%"PRIu64"\n",batches,reads,g+c);
 #endif
 glp_stop();assert(glp_start(p_SDL_GL_GetProcAddress,current));assert(benchmark(1)==cpu);glp_stats(&g,&c,&f);assert(!f&&g>0);
 uint64_t u,uc,rb,hit;glp_transfer_stats(&u,&uc,&rb,&hit);printf("benchmark gpu=%"PRIu64" checks=%"PRIu64" upload=%"PRIu64" readback bytes=%"PRIu64"\n",g,c,u,rb);
 #ifdef R35_BATCH
 glp_batch_stats(&batches,&reads);assert(batches>0&&reads==g+c-batches);printf("benchmark batches=%"PRIu64" readbacks=%"PRIu64" unbatched=%"PRIu64"\n",batches,reads,g+c);
 #endif
 glp_stop();p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
