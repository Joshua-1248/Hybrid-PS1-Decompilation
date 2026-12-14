/* Independently authored mixed native/extended GPU transactions. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
static int fault;
static void fault_read(unsigned t,ptrdiff_t o,ptrdiff_t n,void*p){counted_read(t,o,n,p);if(fault){assert(n>=8);((uint32_t*)p)[0]=0x10000;fault=0;}}
static void*resolve_fault(const char*n){void*p=count_resolve(n);if(!strcmp(n,"glGetBufferSubData")){void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=fault_read;memcpy(&p,&f,sizeof p);}return p;}
static uint32_t native_ref[640*480],native_actual[640*480];
static void ref_snapshot(void){snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);int w,ht;gpu_frame(h,native_ref,&w,&ht);}
static void compare_all(void){gpu_native_sync(h);assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));int w,ht;gpu_frame(h,native_actual,&w,&ht);assert(!memcmp(native_ref,native_actual,(size_t)w*ht*4));snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));}
static void rectcmd(int op,int x,int y,int u,int v,int w,int ht){word((op<<24)|0x8cd074);word(xy(x,y));if(op&4)word((((480u<<6)|63u)<<16)|(v&255)<<8|(u&255));if(!(op&24))word(xy(w,ht));}
static void linecmd(int op,int x,int y,int x2,int y2){word((op<<24)|0x987ade);word(xy(x,y));if(op&16)word(0x20e030);word(xy(x2,y2));}
static void mixed(int mode,int blend,int mask,int flip,int linked,int feedback){
 tagged_run(5,2,2,0);
 n=0;word(0xe1000000u|15u|16u|(mode<<7)|(blend<<5)|0x200u|((flip&1)<<12)|((flip&2)<<12));word(0xe2000000|(flip?0x68c63:0));word(0xe6000000|mask);
 rectcmd(0x64,-5,30,249,253,43,17);rectcmd(0x67,12,23,223,249,38,28);rectcmd(0x7c,25,45,5,80,0,0);rectcmd(0x6d,35,37,80,90,0,0);rectcmd(0x74,42,30,240,250,0,0);
 rectcmd(0x60,70,42,0,0,31,23);rectcmd(0x62,80,45,0,0,31,23);
 linecmd(0x40,75,22,140,66);linecmd(0x52,140,66,75,22);linecmd(0x50,100,90,85,-12);linecmd(0x42,12,16,12,16);linecmd(0x50,1,15,1,70);linecmd(0x50,80,40,2,41);linecmd(0x50,6,78,100,78);linecmd(0x50,70,80,60,15);
 if(feedback){/* A texture source in destination: force ordered CPU fallback. */word(0xe1000100u);rectcmd(0x65,15,15,12,12,22,22);}
 word(0xe6000000);word(0xe2000000);send(linked,0);
 tagged_run(3,2,1,0);
}
static void texture_write_then_sample(int mode){
 /* An ordinary sprite can write into a future texture page. Pending
  * GPU writes must become visible before a later texture lookup. */
 unsigned tx=640+(mode==0?2:mode==1?5:10),ty=260;
 n=0;word(0xe2000000);word(0xe6000000);word(0xe1000000|10u|16u|(mode<<7));
 word(0x6000f800);word(xy(tx,ty));word(xy(1,1));
 rectcmd(0x65,10,10,10,4,1,1);send(1,0);
}
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R114 GPU 2D",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 setenv("HYBRID_GL_NATIVE_RUN","2",1);setenv("HYBRID_GL_NATIVE_2D","1",1);int cases=0;uint64_t total=0;
 for(int mode=0;mode<3;mode++)for(int blend=0;blend<4;blend++)for(int mask=0;mask<4;mask++){
 int flip=(mode+blend+mask)%4,linked=(blend+mask)%2,feedback=mask==3;
 glp_stop();setup(options(2,1),960,720);mixed(mode,blend,mask,flip,linked,feedback);ref_snapshot();
 assert(glp_start(count_resolve,current));glr_enable(1);setup(options(2,1),960,720);uint64_t before=reads;mixed(mode,blend,mask,flip,linked,feedback);assert(gpu_window_present(h,960,720));uint64_t blits=glr_native_run_blits();assert(blits==15);if(!feedback)assert(reads==before);compare_all();uint64_t t,runs,bytes,replay;glr_native_run_stats(&t,&runs,&bytes,&replay);assert(!replay);printf("texture=%d blend=%d mask=%d flip=%d linked=%d feedback=%d blits=%"PRIu64" runs=%"PRIu64" exact=1\n",mode,blend,mask,flip,linked,feedback,blits,runs);total+=blits;cases++;}
 for(int mode=0;mode<3;mode++){
  glp_stop();setup(options(2,1),960,720);texture_write_then_sample(mode);ref_snapshot();
  assert(glp_start(count_resolve,current));glr_enable(1);setup(options(2,1),960,720);uint64_t before=reads;texture_write_then_sample(mode);assert(reads==before+1);assert(glr_native_run_blits()==2);compare_all();
  puts("GPU sprite texture write then sample: ordered source sync PASS");
 }
 glp_stop();setup(options(2,1),960,720);mixed(2,3,2,3,1,0);ref_snapshot();assert(glp_start(resolve_fault,current));glr_enable(1);setup(options(2,1),960,720);mixed(2,3,2,3,1,0);fault=1;gpu_native_sync(h);uint64_t replay;glr_native_run_stats(NULL,NULL,NULL,&replay);assert(!fault&&replay==1);compare_all();puts("mixed triangle/line/sprite malformed gather: ordered native replay PASS");
 glp_stop();assert(glp_start(count_resolve,current));glr_enable(1);setup(options(2,1),960,720);mixed(2,3,2,3,1,0);char save[256],msg[256];snprintf(save,sizeof save,"/tmp/hybrid-r114-%ld.hqs",(long)getpid());assert(quicksave_write(h,save,msg,sizeof msg));mixed(1,1,0,0,0,1);assert(quicksave_load(h,save,msg,sizeof msg));gpu_window_prepare(h,960,720);compare_all();unlink(save);puts("mixed native GPU transaction quicksave/load PASS");
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);printf("PASS %d mixed cases, %"PRIu64" GPU 2D commands, feedback fallback, malformed gather, quicksave\n",cases,total);return 0;}
