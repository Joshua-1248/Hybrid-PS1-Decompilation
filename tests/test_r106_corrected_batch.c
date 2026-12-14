/* GP0 DMA2 integration test: original local renderer fixtures, no external code. */
#define R58_RUN_EMBEDDED
#include "test_r56_dma_pair.c"
#undef R58_RUN_EMBEDDED
/* Each node is one textured Gouraud triangle. Use fractional projection
 * coordinates and per-vertex reciprocal depths; vary UVs independently. */
static void tagged_run(int count,int style,int variation,int split){
 const uint32_t start=0x160000;g0(0xe6000000);g0(0xe2000000);
 for(int j=0;j<count;j++){
  uint32_t a=start+j*64;unsigned tp=0x11a;int tagged=style!=3||j%2;
  uint32_t col[]={0x806090,0x90d070,0xc080c0};
  int x[]={8+j%5,174+j%5,17+j%5},y[]={12+j%3,17+j%3,142+j%3};
  if(variation){x[1]-=j%4;y[2]+=j%3;}
  writemem(h,a,0x09000000u|((j+1==count||split)?0xffffff:a+64),4);
  for(int i=0;i<3;i++){
   uint32_t p=a+8+i*12,raw=xy(x[i],y[i]);writemem(h,p-4,col[i]|(i==0?0x34000000:0),4);
   h->gte_data[12+i]=raw;h->pc_sxy[i]=(PCVertex){x[i]+.5,y[i]+.25,i==0?1.0:i==1?.75:.625,raw};
   if(tagged)pc_store_sxy(h,p,12+i);else writemem(h,p,raw,4);
   unsigned uv=variation==2?(unsigned[]){0x0312,0x5d6f,0x7425}[i]:0x3421;
   writemem(h,p+4,uv|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0),4);
  }
 }
 writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);
 for(int j=0;j<(split?count:1);j++){writemem(h,0x1f8010a0,start+j*64,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);}
}
static int overlay_fault;
static void overlay_fault_read(unsigned target,ptrdiff_t off,ptrdiff_t n,void*p){
 counted_read(target,off,n,p);
 if(overlay_fault){assert(n>=4);((uint32_t*)p)[n/4-1]=1;overlay_fault=0;}
}
static void*overlay_resolve(const char*n){void*p=count_resolve(n);if(!strcmp(n,"glGetBufferSubData")){void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=overlay_fault_read;memcpy(&p,&f,sizeof p);}return p;}
static unsigned options(int style,int color){return (color?PC_TRUE_COLOR:0)|(style==0?PC_NO_WARP:style==1?PC_NO_AFFINE:PC_NO_WARP|PC_NO_AFFINE);}
#ifndef R106_TEST_EMBEDDED
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R106 corrected batches",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t before_reads[2][4]={0},packed_bytes[2][4]={0};
 for(int color=0;color<2;color++)for(int style=0;style<4;style++){
  unsigned opts=options(style,color);setup(opts,960,720);tagged_run(12,style,0,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  for(int pass=0;pass<3;pass++){
   setenv("HYBRID_GL_CORRECTED_BATCH",pass?"1":"0",1);setenv("HYBRID_GL_HIGH_RESIDENT",pass==2?"1":"0",1);assert(glp_start(count_resolve,current));
   setup(opts,960,720);for(int j=0;j<4;j++)tagged_run(12,style,0,0);
   uint64_t r0=reads,bytes0,bytes1;glh_stats(NULL,NULL,NULL,&bytes0);double elapsed=0;
   for(int j=0;j<6;j++){setup(opts,960,720);double t=sec();tagged_run(12,style,0,0);elapsed+=sec()-t;snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));}
   double ms=elapsed*1000;uint64_t rr=reads-r0,b,c,nt,a,f,ob,ot,os,oc;glh_corrected_stats(&b,&nt,&c,&a);glh_overlay_stats(&ob,&ot,&os,&oc);glh_stats(NULL,NULL,&f,&bytes1);assert(!f);
   printf("color=%d style=%d pass=%d 72 triangles reads=%"PRIu64" bytes=%"PRIu64" draw_ms=%.3f corrected_batches=%"PRIu64" corrected_triangles=%"PRIu64" first_use=%"PRIu64" ambiguous=%"PRIu64" overlay_batches=%"PRIu64" overlay_triangles=%"PRIu64" overlay_saved=%"PRIu64" overlay_checks=%"PRIu64"\n",color,style,pass,rr,bytes1-bytes0,ms,b,nt,c,a,ob,ot,os,oc);fflush(stdout);
   if(!pass){before_reads[color][style]=rr;assert(!b&&!ob);}else{assert(b&&nt&&c&&rr<before_reads[color][style]);if(pass==1){packed_bytes[color][style]=bytes1-bytes0;assert(!ob);}else{assert(ob&&ot&&os&&oc&&bytes1-bytes0<packed_bytes[color][style]);}}
   glp_stop();
  }
  /* Mixed corrected and normal draws, varying UVs, different run lengths,
   * then a separate GP0 packet. Full VRAM and frame, not hash-only parity. */
  for(int i=0;i<6;i++){
   int n=2+i*3;setup(opts,960,720);tagged_run(n,style,2,0);tagged_run(1,style,1,1);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
   assert(glp_start(count_resolve,current));setup(opts,960,720);tagged_run(n,style,2,0);tagged_run(1,style,1,1);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));uint64_t f;glh_stats(NULL,NULL,&f,NULL);assert(!f);glp_stop();
  }
 }
 puts("48 mixed varying-UV fixtures plus 144 timed frame comparisons PASS");
 /* Fault after warming the corrected gate: reject whole batch and replay. */
 setup(options(2,1),960,720);tagged_run(12,2,0,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(count_resolve,current));setup(options(2,1),960,720);for(int i=0;i<4;i++)tagged_run(12,2,0,0);uint64_t b;glh_corrected_stats(&b,NULL,NULL,NULL);assert(b);setup(options(2,1),960,720);invalid_pair=1;tagged_run(12,2,0,0);snapshot(actual_frame,960,720);uint64_t f;glh_stats(NULL,NULL,&f,NULL);assert(!invalid_pair&&f==1&&!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("malformed corrected run: exact ordered replay PASS");glp_stop();
 /* The ambiguity flag may be set even by a covered pixel overwritten by
  * a later polygon. The full transaction must fall back, not partially commit. */
 assert(glp_start(overlay_resolve,current));setup(options(2,1),960,720);for(int i=0;i<4;i++)tagged_run(12,2,0,0);glh_overlay_stats(&b,NULL,NULL,NULL);assert(b);
 setup(options(2,1),960,720);overlay_fault=1;tagged_run(12,2,0,0);snapshot(actual_frame,960,720);uint64_t a;glh_corrected_stats(NULL,NULL,NULL,&a);glh_stats(NULL,NULL,&f,NULL);assert(!overlay_fault&&a==1&&!f&&!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("injected overlay ambiguity: exact ordered replay, backend retained PASS");glp_stop();
 gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

#endif
