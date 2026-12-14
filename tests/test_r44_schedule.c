#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
#include "gl_high_schedule.h"
static void plan_test(void){
 int32_t rows[3*512]={0},table[16384];unsigned seed=42;uint64_t lanes=0;
 for(int t=0;t<1000;t++){
  int height=1+t%512,group=2+t%2;size_t expected=0;
  for(int y=0;y<height;y++){seed=1664525u*seed+1013904223u;rows[3*y+1]=(int)(seed%2049);expected+=((rows[3*y+1]+group-1)/group+63)/64;}
  size_t n=glh_schedule_rows(rows,height,group,table,16384);assert(n==expected);
  size_t k=0;for(int y=0;y<height;y++){int count=(rows[3*y+1]+group-1)/group;for(int x=0;x<count;x+=64){assert((unsigned)table[k++]==((unsigned)y<<16|(unsigned)x));lanes+=(unsigned)(count-x<64?count-x:64);}}
  assert(k==n);if(n>1)assert(!glh_schedule_rows(rows,height,group,table,n-1));
 }
 printf("schedule plan: 1000 randomized layouts, %"PRIu64" active lanes PASS\n",lanes);
}
static void moving_frame(int n){g0(0xe5000000u|((unsigned)(n*3%37))|((unsigned)(n*5%29)<<11));frame(n);}
static uint64_t refs[2][24],native_refs[2][24];
static void moving_bench(int mode,int color){
 double fps[3];for(int r=0;r<3;r++){
  setup(color?PC_TRUE_COLOR:0,960,720);double start=sec();
  for(int i=0;i<24;i++){moving_frame(i);uint64_t f=snapshot(actual_frame,960,720),n=hash(h->vram,sizeof h->vram);if(!mode&&!r){refs[color][i]=f;native_refs[color][i]=n;}else assert(f==refs[color][i]&&n==native_refs[color][i]);}
  fps[r]=24/(sec()-start);
 }
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(fps[i]>fps[j]){double t=fps[i];fps[i]=fps[j];fps[j]=t;}
 printf("moving mode=%d color=%d median %.3f FPS %.3f ms (72 frame comparisons)\n",mode,color,fps[1],1000/fps[1]);
}
static int schedule_fault;
static void fault_read(unsigned target,ptrdiff_t off,ptrdiff_t n,void*out){
 real_read(target,off,n,out);uint64_t draws;glh_schedule_stats(&draws,NULL,NULL);
 if(schedule_fault&&draws){((uint32_t*)out)[0]^=1u;schedule_fault=0;}
}
static void *fault_resolve(const char*name){
 void*p=resolve(name);if(!strcmp(name,"glGetBufferSubData")){void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=fault_read;memcpy(&p,&f,sizeof p);}return p;
}
int main(void){
 plan_test();h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R44 moving benchmark",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 assert(!setenv("HYBRID_GL_HIGH_REPLAY","0",1));for(int mode=0;mode<3;mode++){
  assert(!setenv("HYBRID_GL_HIGH_SCHEDULE",mode==2?"1":"0",1));if(mode)assert(glp_start(resolve,current));
  for(int color=0;color<2;color++)moving_bench(mode,color);
  uint64_t d,s,t,f;glh_schedule_stats(&d,&s,&t);glh_stats(NULL,NULL,&f,NULL);printf("mode=%d scheduled=%"PRIu64" groups_saved=%"PRIu64" rectangular_groups=%"PRIu64" failures=%"PRIu64"\n",mode,d,s,t,f);assert(!f);if(mode==2)assert(d&&s&&t>s);else assert(!d&&!s);glp_stop();
 }
 assert(glp_start(fault_resolve,current));setup(0,960,720);schedule_fault=1;
 for(int i=0;i<24;i++){moving_frame(i);assert(snapshot(actual_frame,960,720)==refs[0][i]&&hash(h->vram,sizeof h->vram)==native_refs[0][i]);}
 uint64_t failures;glh_stats(NULL,NULL,&failures,NULL);assert(!schedule_fault&&failures==1);puts("first scheduled readback corruption: exact CPU fallback PASS");glp_stop();
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
