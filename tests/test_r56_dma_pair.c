/* GP0/DMA cross-packet ordering, transfer boundaries and readback counts. */
#define R52_QUAD_EMBEDDED 1
#include "test_r52_quad_schedule.c"
#undef R52_QUAD_EMBEDDED
static uint32_t stream[512];static unsigned n;
static void word(uint32_t v){assert(n<512);stream[n++]=v;}
static void tri(int mode,int i,int semi,int feedback){
 unsigned tp=(feedback?0:26)|((mode<0?0:mode)<<7),op=0x30|(mode>=0?4:0)|(semi?2:0);
 int x=5+i%5*8,y=4+i%7*3;unsigned uv[3]={0x0203,0xee19,0x31ec};int xx[]={x,x+145,x+20},yy[]={y,y+12,y+130};
 for(int j=0;j<3;j++){word((j?0:op<<24)|(j==0?0x6387cd:j==1?0xf02913:0x19ff90));word(xy(xx[j],yy[j]));if(mode>=0)word(uv[j]|(j==0?((480u<<6)|8u)<<16:j==1?tp<<16:0));}
}
static void send(int linked,int bad){
 uint32_t a=0x160000;writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);
 if(linked){for(unsigned pos=0,node=0;pos<n;node++){unsigned k=n-pos;if(k>13)k=13;uint32_t p=a+node*128;writemem(h,p,(k<<24)|(pos+k==n?(bad?0x600000:0xffffff):p+128),4);for(unsigned j=0;j<k;j++)writemem(h,p+4+4*j,stream[pos+j],4);pos+=k;}}
 else{for(unsigned i=0;i<n;i++)writemem(h,a+4*i,stream[i],4);writemem(h,0x1f8010a4,0x10000|n,4);}
 writemem(h,0x1f8010a0,a,4);writemem(h,0x1f8010a8,linked?0x01000401:0x01000201,4);assert(!!h->stopped==!!bad);h->stopped=0;n=0;
}
static void scene(int f,int kind){
 g0(0xe1000200);g0(0xe6000000);g0(0xe2000000);n=0;for(int j=0;j<12;j++)tri(j%4-1,j+f,0,0);
 if(kind){tri(2,3,0,0);switch(kind){
 case 2:word(0xe6000001);tri(2,4,0,0);break;
 case 3:word(0x02008040);word(xy(0,0));word(xy(32,20));tri(2,4,0,0);break;
 case 4:tri(2,4,1,0);break;
 case 5:tri(2,4,0,1);break;
 case 6:word(0xc0000000);word(xy(20,20));word(xy(2,1));break;
 case 8:word(0x2000ff00);word(xy(3,4));break;
 }}send(kind!=1,kind==7);
 if(kind==6){uint32_t read=readmem(h,0x1f801810,4);assert(read==((uint32_t)h->vram[20*1024+20]|(uint32_t)h->vram[20*1024+21]<<16));}
 if(kind==8){g0(xy(140,4));g0(xy(3,140));}
}
static uint64_t ref[2][2][9],vr[2][2][9],bench_hash[2],bench_vr[2];
static const char *policy_env[]={"HYBRID_GL_HIGH_QUAD","HYBRID_GL_HIGH_SCHEDULE","HYBRID_GL_HIGH_DMA_PAIR","HYBRID_GL_HIGH_WARP","HYBRID_GL_HIGH_REPLAY"};
static void automatic_policy(int enabled){for(unsigned i=0;i<5;i++){if(enabled)assert(!unsetenv(policy_env[i]));else assert(!setenv(policy_env[i],"0",1));}}
#ifndef R58_RUN_EMBEDDED
int main(int argc,char**argv){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R56 DMA pair",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 int automatic=argc>1&&(!strcmp(argv[1],"defaults")||!strcmp(argv[1],"defaults-save"));
 if(automatic)automatic_policy(1);else{setenv("HYBRID_GL_HIGH_QUAD","1",1);setenv("HYBRID_GL_HIGH_SCHEDULE","1",1);}
 if(argc>1&&(!strcmp(argv[1],"save")||!strcmp(argv[1],"defaults-save"))){
  if(!automatic){setenv("HYBRID_GL_HIGH_DMA_PAIR","1",1);}assert(glp_start(count_resolve,current));if(automatic)assert(glh_policy_active()==GLH_POLICY_DEFAULT);setup(PC_TRUE_COLOR,960,720);for(int j=0;j<3;j++)scene(j,0);
  uint64_t batches;glh_dma_pair_stats(&batches,NULL);assert(batches);
  h->pc=0x80010000;char save[]="/tmp/hybrid-r56-dma-XXXXXX",msg[160];int fd=mkstemp(save);assert(fd>=0);close(fd);
  snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);assert(quicksave_write(h,save,msg,sizeof msg));
  scene(7,3);uint64_t next=snapshot(actual_frame,960,720),vnext=hash(h->vram,sizeof h->vram);
  assert(quicksave_load(h,save,msg,sizeof msg));unlink(save);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));
  scene(7,3);assert(snapshot(actual_frame,960,720)==next&&hash(h->vram,sizeof h->vram)==vnext);uint64_t f;glh_stats(NULL,NULL,&f,NULL);assert(!f);puts("active cross-packet True Color quicksave and next DMA replay PASS");glp_stop();goto done;
 }

 for(int pass=0;pass<3;pass++){
 if(pass){if(automatic)automatic_policy(pass==2);else setenv("HYBRID_GL_HIGH_DMA_PAIR",pass==2?"1":"0",1);assert(glp_start(count_resolve,current));if(automatic)assert(glh_policy_active()==(pass==2?GLH_POLICY_DEFAULT:0));}
 for(int color=0;color<2;color++)for(int wide=0;wide<2;wide++){
 int ww=wide?1920:960,hh=wide?1440:720;uint32_t*out=malloc((size_t)ww*hh*4);assert(out);
 for(int kind=0;kind<9;kind++){
 setup((color?PC_TRUE_COLOR:0)|PC_NO_WARP|PC_NO_AFFINE|PC_GEOMETRY_CRACK_FIX,ww,hh);for(int j=0;j<3;j++)scene(j,0);scene(4,kind);uint64_t a=snapshot(out,ww,hh),b=hash(h->vram,sizeof h->vram);
 if(!pass){ref[color][wide][kind]=a;vr[color][wide][kind]=b;}else{if(a!=ref[color][wide][kind]||b!=vr[color][wide][kind])fprintf(stderr,"mismatch pass=%d color=%d wide=%d kind=%d\n",pass,color,wide,kind);assert(a==ref[color][wide][kind]&&b==vr[color][wide][kind]);}
 }free(out);}
 for(int color=0;color<2;color++){
 double fps[3];uint64_t rc=0;
 for(int rep=0;rep<3;rep++){
 setup(color?PC_TRUE_COLOR:0,960,720);for(int j=0;j<3;j++)scene(j,0);uint64_t before=reads;double t=sec();for(int j=0;j<12;j++){scene(j,0);int x,y;assert(gpu_window_frame(h,actual_frame,&x,&y));}fps[rep]=12/(sec()-t);rc+=reads-before;
 uint64_t a=hash(actual_frame,sizeof actual_frame),b=hash(h->vram,sizeof h->vram);if(!pass&&!rep){bench_hash[color]=a;bench_vr[color]=b;}else assert(a==bench_hash[color]&&b==bench_vr[color]);}
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(fps[j]<fps[i]){double tmp=fps[i];fps[i]=fps[j];fps[j]=tmp;}
 printf("pass=%d color=%d median=%.3f FPS %.3f ms reads=%"PRIu64"\n",pass,color,fps[1],1000/fps[1],rc);if(pass==2)assert(rc==216);if(pass==1)assert(rc==432);fflush(stdout);
 }
 uint64_t b,c,rr,f;glh_pair_stats(&b,&c,&rr);glh_stats(NULL,NULL,&f,NULL);assert(!f);uint64_t db,dc;glh_dma_pair_stats(&db,&dc);assert(db==b&&dc==c);if(pass==2)assert(b&&c&&rr==b+c);else assert(!rr);printf("pass=%d exact cases=36 pairs=%"PRIu64" checks=%"PRIu64" reads=%"PRIu64" failures=%"PRIu64"\n",pass,b,c,rr,f);fflush(stdout);glp_stop();
 }
 setup(PC_TRUE_COLOR,960,720);scene(0,0);scene(1,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(count_resolve,current));setup(PC_TRUE_COLOR,960,720);scene(0,0);uint64_t before;glh_pair_stats(NULL,NULL,&before);invalid_pair=1;scene(1,0);snapshot(actual_frame,960,720);uint64_t after;glh_pair_stats(NULL,NULL,&after);assert(after==before+1);
 uint64_t f;glh_stats(NULL,NULL,&f,NULL);assert(!invalid_pair&&f==1);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("malformed output: exact CPU replay PASS");glp_stop();
 done:
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}

#endif
