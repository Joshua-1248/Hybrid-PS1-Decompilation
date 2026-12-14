#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
#include "gl_high_dependencies.h"
static void planner(void){
 uint32_t rng=42;uint64_t checked=0;
 for(int i=0;i<20000;i++){
  int32_t p[50]={0};p[6]=100;p[9]=100;p[12]=(i&1)*256;p[13]=i%3;p[16]=i%512;
  double inv=1.0/40000.0;float f=(float)inv;uint64_t bits;memcpy(&bits,&inv,8);p[36]=(uint32_t)bits;p[37]=bits>>32;memcpy(p+38,&f,4);
  rng=rng*1664525u+1013904223u;p[17]=rng&0xfffff;
  rng=rng*1664525u+1013904223u;p[23]=rng>>24;
  rng=rng*1664525u+1013904223u;p[28]=rng>>24;
  rng=rng*1664525u+1013904223u;p[33]=rng>>24;
  uint32_t mask=glh_texture_bands(p,1),full=glh_texture_bands(p,0);assert(!(mask&~full));
  int lo=p[23],hi=lo;for(int k=28;k<=33;k+=5){if(p[k]<lo)lo=p[k];if(p[k]>hi)hi=p[k];}if(lo>0)lo--;if(hi<255)hi++;
  unsigned my=((p[17]>>5)&31)*8,oy=((p[17]>>15)&31)*8;
  uint32_t ref=0;for(int v=lo;v<=hi;v++){unsigned y=(v&~my)|(oy&my);ref|=1u<<((p[12]+y)/16);checked++;}
  if(p[13]<2)ref|=1u<<(p[16]/16);
  assert(mask==ref);p[39]=1;assert(glh_texture_bands(p,1)==full);p[39]=0;if(!p[12]){p[12]=1;assert(glh_texture_bands(p,1)==glh_texture_bands(p,0));p[12]=0;}p[36]^=1;assert(glh_texture_bands(p,1)==full);
 }
 printf("20000 layouts, %"PRIu64" mapped texture rows PASS\n",checked);
}
static void narrow_draw(int mode,int v,int window){
 unsigned tp=10|16|(mode<<7);g0(0xe1000000u|tp);g0(0xe6000000);g0(0xe2000000u|window);
 g0(0x25808080);g0(xy(8,10));g0(((480u<<6)|8u)<<16|(unsigned)v<<8|3);
 g0(xy(220,20));g0(tp<<16|(unsigned)(v+3)<<8|100);g0(xy(40,180));g0((unsigned)(v+6)<<8|75);
}
static uint64_t reference[2][3][20][2];
static void sequence(int pass,int narrow){
 uint64_t saved=0,draws=0,upload=0;double start=sec();
 for(int color=0;color<2;color++)for(int mode=0;mode<3;mode++){
  setup(color?PC_TRUE_COLOR:0,960,720);
  for(int i=0;i<20;i++){
   int v=(i/4)*48+2,window=i%2?((12<<5)|(10<<15)):0;
   int row=(v&~(((window>>5)&31)*8))|(((window>>15)&31)*8&(((window>>5)&31)*8));
   for(int x=0;x<256;x++){h->vram[(256+row)*1024+640+x]=(uint16_t)(0x1234+i*0x102+x);h->vram[(256+((row+80)&255))*1024+640+x]=(uint16_t)(0x4567+i+x);}
   for(int x=0;x<256;x++)h->vram[480*1024+128+x]=(uint16_t)(i*231+x*127);
   narrow_draw(mode,v,window);uint64_t f=snapshot(actual_frame,960,720),n=hash(h->vram,sizeof h->vram);
   if(!pass){reference[color][mode][i][0]=f;reference[color][mode][i][1]=n;}else assert(f==reference[color][mode][i][0]&&n==reference[color][mode][i][1]);
  }
 }
 glh_dependency_stats(&saved,&draws);glp_transfer_stats(&upload,NULL,NULL,NULL);uint64_t f;glh_stats(NULL,NULL,&f,NULL);assert(!f);
 printf("pass=%d narrow=%d 120 frame/VRAM hashes, omitted=%"PRIu64" draws=%"PRIu64" upload=%"PRIu64" elapsed=%.3f\n",pass,narrow,saved,draws,upload,sec()-start);
 if(pass){assert(narrow?draws>0:draws==0);assert(narrow?saved>0:saved==0);}
}
int main(void){
 planner();h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R50 texture bands",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 sequence(0,0);for(int narrow=0;narrow<2;narrow++){assert(!setenv("HYBRID_GL_HIGH_NARROW_DEPS",narrow?"1":"0",1));assert(glp_start(resolve,current));sequence(1,narrow);glp_stop();}
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
