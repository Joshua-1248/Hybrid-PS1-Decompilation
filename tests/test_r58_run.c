/* Large enhanced DMA runs: exercise actual GP0 packets and the unchanged CPU oracle. */
#define R58_RUN_EMBEDDED
#include "test_r56_dma_pair.c"
#undef R58_RUN_EMBEDDED
static void scene58(int f,int kind){
 if(kind<9){scene(f,kind);return;}
 g0(0xe1000200);g0(0xe6000000);g0(0xe2000000);n=0;
 for(int j=0;j<24;j++){
  if(kind==9&&j%3==0){word(0x386387cd);word(xy(0,0));word(0xf02913);word(xy(145,0));word(0x19ff90);word(xy(0,130));word(0x6a31de);word(xy(145,130));}
  else tri(j%4-1,j+f,0,0);
 }
 send(kind==9,0);
}
static uint64_t rf[2][2][11],rv[2][2][11],bf[2],bv[2];
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R58 DMA runs",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 automatic_policy(1);unsetenv("HYBRID_GL_AUDIT");
 uint64_t bench_reads[3][2]={{0}};
 for(int pass=0;pass<3;pass++){
  if(pass){if(pass==1)setenv("HYBRID_GL_HIGH_RUN","2",1);else unsetenv("HYBRID_GL_HIGH_RUN");assert(glp_start(count_resolve,current));assert(glh_run_limit()==(pass==1?2:16));glp_timing_enable(1);}
  for(int color=0;color<2;color++)for(int wide=0;wide<2;wide++){
   int ww=wide?1920:960,hh=wide?1440:720;uint32_t*out=malloc((size_t)ww*hh*4);assert(out);
   for(int k=0;k<11;k++){
    setup((color?PC_TRUE_COLOR:0)|PC_NO_WARP|PC_NO_AFFINE|PC_GEOMETRY_CRACK_FIX,ww,hh);for(int j=0;j<3;j++)scene58(j,0);scene58(4,k);uint64_t a=snapshot(out,ww,hh),b=hash(h->vram,sizeof h->vram);
    if(!pass){rf[color][wide][k]=a;rv[color][wide][k]=b;}else{if(a!=rf[color][wide][k]||b!=rv[color][wide][k])fprintf(stderr,"mismatch pass=%d color=%d wide=%d case=%d\n",pass,color,wide,k);assert(a==rf[color][wide][k]&&b==rv[color][wide][k]);}
   }free(out);
  }
  for(int color=0;color<2;color++){
   double fps[3],wait=0;uint64_t rc=0;
   for(int rep=0;rep<3;rep++){
    setup(color?PC_TRUE_COLOR:0,960,720);for(int j=0;j<3;j++)scene58(j,0);uint64_t before=reads;double wt0,wt1;glp_readback_timing(NULL,&wt0);double t=sec();for(int j=0;j<12;j++){scene58(j,0);int x,y;assert(gpu_window_frame(h,actual_frame,&x,&y));}fps[rep]=12/(sec()-t);rc+=reads-before;glp_readback_timing(NULL,&wt1);wait+=wt1-wt0;
    uint64_t a=hash(actual_frame,sizeof actual_frame),b=hash(h->vram,sizeof h->vram);if(!pass&&!rep){bf[color]=a;bv[color]=b;}else assert(a==bf[color]&&b==bv[color]);
   }
   for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(fps[j]<fps[i]){double tmp=fps[i];fps[i]=fps[j];fps[j]=tmp;}
   bench_reads[pass][color]=rc;printf("pass=%d color=%d median=%.3f FPS %.3f ms reads=%"PRIu64" blocking_ms=%.3f (36 frames)\n",pass,color,fps[1],1000/fps[1],rc,wait*1000);fflush(stdout);
  }
  uint64_t ac,aa;glh_run_admission_stats(&ac,&aa);if(pass==2)assert(ac&&aa>ac);else assert(!ac&&!aa);printf("admission new_job_checks=%"PRIu64" prior_job_rescans_avoided=%"PRIu64"\n",ac,aa);
  uint64_t b,t,c,rr,f;glh_run_stats(&b,&t,&c,&rr);glh_stats(NULL,NULL,&f,NULL);assert(!f);if(pass==2)assert(b&&t>=3*b&&c&&rr==b+c);else assert(!b&&!rr);printf("pass=%d exact cases=44 runs=%"PRIu64" triangles=%"PRIu64" checks=%"PRIu64" reads=%"PRIu64" failures=%"PRIu64"\n",pass,b,t,c,rr,f);fflush(stdout);glp_stop();
 }
 for(int color=0;color<2;color++)assert(bench_reads[2][color]<bench_reads[1][color]);
 /* Fail-closed with malformed readback from an already warmed long run. */
 setup(PC_TRUE_COLOR,960,720);scene58(0,0);scene58(1,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(count_resolve,current));setup(PC_TRUE_COLOR,960,720);scene58(0,0);uint64_t before;glh_run_stats(NULL,NULL,NULL,&before);invalid_pair=1;scene58(1,0);snapshot(actual_frame,960,720);uint64_t after,f;glh_run_stats(NULL,NULL,NULL,&after);glh_stats(NULL,NULL,&f,NULL);assert(!invalid_pair&&f==1&&after>before);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("malformed long-run readback: exact CPU replay PASS");glp_stop();
 /* Save and restore only after synchronous DMA completion. */
 assert(glp_start(count_resolve,current));setup(PC_TRUE_COLOR,960,720);for(int j=0;j<3;j++)scene58(j,0);uint64_t batches;glh_run_stats(&batches,NULL,NULL,NULL);assert(batches);
 h->pc=0x80010000;char save[]="/tmp/hybrid-r58-run-XXXXXX",msg[160];int fd=mkstemp(save);assert(fd>=0);close(fd);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);assert(quicksave_write(h,save,msg,sizeof msg));scene58(7,9);uint64_t next=snapshot(actual_frame,960,720),vnext=hash(h->vram,sizeof h->vram);assert(quicksave_load(h,save,msg,sizeof msg));unlink(save);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));scene58(7,9);assert(snapshot(actual_frame,960,720)==next&&hash(h->vram,sizeof h->vram)==vnext);glh_stats(NULL,NULL,&f,NULL);assert(!f);puts("long-run True Color quicksave and next DMA replay PASS");glp_stop();
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
