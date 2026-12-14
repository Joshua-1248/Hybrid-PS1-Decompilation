/* R149: sustained overdraw with saturated and mixed destinations. */
#define R148_TEST_EMBEDDED
#include "test_r148_close_effects.c"
#undef R148_TEST_EMBEDDED
static void rapid(int blend,int mask,int layers){
 unsigned tp=26u|(2u<<7)|(blend<<5);n=0;word(0xe1000200|tp);word(0xe2000000);word(0xe6000000|mask);
 for(int j=0;j<layers;j++){
  int x=-40+(j%5)*4,y=-80+(j%7)*3;int xx[]={x,x+400,x,x+400},yy[]={y,y,y+400,y+400};
  word(0x3e80e0c0);
  for(int k=0;k<4;k++){if(k)word((k&1)?0x60f0ff:0x80b0c0);word(xy(xx[k],yy[k]));word(((k&1)?127u:0u)|((k&2)?127u<<8:0u)|(k==1?tp<<16:0));}
 }
 word(0xe6000000);send(1,0);
}
static void rapid_setup(int color,int white,int pattern){effect_setup(color,pattern);if(white){g0(0x02ffffff);g0(xy(0,0));g0(xy(320,240));}}
#ifndef R149_TEST_EMBEDDED
int main(int argc,char**argv){
 (void)argv;
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R149 sustained effects",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 int cases=0;
 if(argc==1)for(int color=0;color<2;color++)for(int blend=0;blend<4;blend++)for(int mask=0;mask<4;mask++)for(int white=0;white<2;white++){
   glp_stop();rapid_setup(color,white,mask);rapid(blend,mask,24);gpu_native_sync(h);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
   assert(glp_start(effect_resolve,current));glr_enable(1);rapid_setup(color,white,mask);assert(glr_active());rapid(blend,mask,24);gpu_native_sync(h);snapshot(actual_frame,960,720);
   uint64_t t;glr_stats(&t,NULL,NULL,NULL,NULL,NULL);assert(t>=48);
   if(memcmp(expected_frame,actual_frame,sizeof actual_frame)||memcmp(expected_vram,h->vram,sizeof expected_vram)){fprintf(stderr,"mismatch %d %d %d %d\n",color,blend,mask,white);return 1;}
   cases++;printf("color=%d blend=%d mask=%d white=%d triangles=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",color,blend,mask,white,t,hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));fflush(stdout);
 }
 if(cases)printf("PASS %d sustained 24-quad full frame/native VRAM comparisons\n",cases);
 glp_stop();assert(glp_start(effect_resolve,current));glr_enable(1);
 void(*finish)(void)=NULL;void*ptr=p_SDL_GL_GetProcAddress("glFinish");memcpy(&finish,&ptr,sizeof finish);assert(finish);
 for(int white=0;white<2;white++){
  rapid_setup(1,white,0);rapid(1,0,24);gpu_native_sync(h);snapshot(expected_frame,960,720);
  double ts[5];for(int j=0;j<5;j++){rapid_setup(1,white,0);finish();double start=sec();rapid(1,0,24);gpu_native_sync(h);finish();ts[j]=(sec()-start)*1000;snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));}
  for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(ts[j]<ts[i]){double tmp=ts[j];ts[j]=ts[i];ts[i]=tmp;}
  printf("WARM white=%d median_ms=%.3f min=%.3f max=%.3f frame=%016"PRIx64" vram=%016"PRIx64"\n",white,ts[2],ts[0],ts[4],hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));fflush(stdout);
 }
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

#endif
