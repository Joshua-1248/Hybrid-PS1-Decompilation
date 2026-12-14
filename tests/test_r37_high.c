#define _POSIX_C_SOURCE 200809L
#define R35_TEST_EMBEDDED 1
#include "test_r33_gl.c"
#undef R35_TEST_EMBEDDED
#include <time.h>
#include <unistd.h>
#include "quicksave.h"
#define WMAX 960
#define HMAX 720
static uint32_t expected_frame[WMAX*HMAX],actual_frame[WMAX*HMAX];
static uint16_t expected_vram[1024*512];
static void g1(uint32_t v){writemem(h,0x1f801814,v,4);assert(!h->stopped);}
static void setup(unsigned flags,int w,int ht){prep(12405);pc_options=PC_WINDOW_3D|flags;g1(0x08000001);g1(0x03000000);g1(0x07000000|(240u<<10));gpu_color_prepare(h);gpu_window_prepare(h,w,ht);}
static uint64_t snapshot(uint32_t *out,int w,int ht){int x,y;assert(gpu_window_frame(h,out,&x,&y)&&x==w&&y==ht);return hash(out,(size_t)w*ht*4);}
static void compare(int mode,int raw,int gouraud,int dither,int mask,int color,int variant,int w,int ht){
 unsigned flags=color?PC_TRUE_COLOR:0;setup(flags,w,ht);polygon(mode,raw,-1,gouraud,dither,mask,variant,0);polygon(mode,raw,-1,gouraud,dither,mask,!variant,0);snapshot(actual_frame,w,ht);
}
static void (*real_read)(unsigned,ptrdiff_t,ptrdiff_t,void*);static int corrupt,malformed,corrupt_compact;
static void inject_read(unsigned t,ptrdiff_t o,ptrdiff_t n,void*p){real_read(t,o,n,p);if(corrupt_compact){corrupt_compact=0;((uint32_t*)p)[0]^=1u;}if(malformed){malformed=0;((uint32_t*)p)[1]|=0x80000000u;}if(corrupt){corrupt=0;uint32_t *v=p;for(size_t i=0;i<(size_t)n/4;i++)if(v[i]<=65535){v[i]^=1;break;}}}
static void *resolve(const char*n){void*p=p_SDL_GL_GetProcAddress(n);if(!strcmp(n,"glGetBufferSubData")){memcpy(&real_read,&p,sizeof p);void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=inject_read;memcpy(&p,&f,sizeof p);}return p;}
/* R43 CPU-verified cache entries and hits are not direct GPU commits. */
static uint64_t replay_activity(void){uint64_t h,s;glh_replay_stats(&h,NULL,&s,NULL);return h+s;}
static double sec(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec*1e-9;}
static void frame(int n){g0(0xe6000000);g0(0x60004080);g0(xy(0,0));g0(xy(320,240));for(int i=0;i<12;i++)polygon(i%4-1,i%3==0, i%5==4?1:-1,i%2,1,i%7==0?2:0,(i+n)%2,0);}
static double bench(int usegl,int color){double fps[3];for(int k=0;k<3;k++){setup(color?PC_TRUE_COLOR:0,960,720);for(int i=0;i<3;i++)frame(i);double t=sec();for(int i=0;i<20;i++){frame(i);snapshot(actual_frame,960,720);}double d=sec()-t;fps[k]=20/d;printf("%s color=%d rep=%d frames=20 fps=%.3f ms=%.3f hash=%016"PRIx64" native=%016"PRIx64"\n",usegl?"GL":"CPU",color,k,fps[k],1000/fps[k],hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));}if(fps[0]>fps[1]){double t=fps[0];fps[0]=fps[1];fps[1]=t;}if(fps[1]>fps[2]){double t=fps[1];fps[1]=fps[2];fps[2]=t;}if(fps[0]>fps[1])fps[1]=fps[0];printf("%s color=%d median %.3f FPS %.3f ms\n",usegl?"GL":"CPU",color,fps[1],1000/fps[1]);return fps[1];}

static void tag_packet(int partial){
 uint32_t a=0x160020;writemem(h,a,0x09ffffff,4);writemem(h,a+4,0x349d7040,4);
 uint32_t raw[3]={xy(8,12),xy(220,25),xy(40,177)};
 for(int i=0;i<3;i++){uint32_t p=a+8+12*i;if(i)writemem(h,p-4,i==1?0x20f080:0x9070f0,4);
  h->gte_data[12+i]=raw[i];h->pc_sxy[i]=(PCVertex){(i==0?8:i==1?220:40)+.375,(i==0?12:i==1?25:177)+.625,i==1?.25:1,raw[i]};
  if(!partial||i!=2)pc_store_sxy(h,p,12+i);else writemem(h,p,raw[i],4);
  writemem(h,p+4,i==0?((480u<<6)|8u)<<16:i==1?0x011a00c8:0xc800,4);
 }
 writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,a,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);
}
static uint64_t wide_case(int flags,int tagged,int partial){
 setup(flags,1920,1440);if(tagged)tag_packet(partial);else {polygon(2,0,-1,1,1,1,0,0);polygon(2,0,-1,1,1,1,1,0);polygon(2,0,-1,1,1,1,0,0);}
 uint32_t *pixels=malloc(1920u*1440u*4);assert(pixels);uint64_t f=snapshot(pixels,1920,1440);free(pixels);return f;
}

#ifdef R40_TEST_EMBEDDED
int r37_embedded_main(void){
#else
int main(void){
#endif
 h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R37 enhanced",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 /* CPU and GPU full display/native VRAM hashes across two independent
  * passes. The runtime first-use gate compares whole rectangles pixel by
  * pixel; the mixed, failure and save tests below use exact byte compares. */
 enum {HIGH_CASES=112};static uint64_t ref[HIGH_CASES],native[HIGH_CASES];int count=0;
 for(int usegl=0;usegl<2;usegl++){
  if(usegl)assert(glp_start(resolve,current));
  count=0;
  for(int color=0;color<2;color++)for(int mode=-1;mode<3;mode++)for(int raw=0;raw<=(mode>=0);raw++)for(int gouraud=0;gouraud<2;gouraud++)for(int dither=0;dither<2;dither++)for(int mask=0;mask<2;mask++){
   int width=count%3==0?640:count%3==1?800:960,height=count%3==2?720:480;compare(mode,raw,gouraud,dither,mask,color,count%2,width,height);uint64_t f=hash(actual_frame,(size_t)width*height*4),n=hash(h->vram,sizeof h->vram);assert(count<HIGH_CASES);
   if(usegl){if(f!=ref[count]||n!=native[count])fprintf(stderr,"case %d mode %d raw %d g %d d %d mask %d color %d mismatch\n",count,mode,raw,gouraud,dither,mask,color);assert(f==ref[count]&&n==native[count]);}else{ref[count]=f;native[count]=n;}count++;
  }
  printf("%s enhanced GP0 sequence hashes %d PASS\n",usegl?"GL":"CPU",count);
 }
 uint64_t d,c,f,b;glh_stats(&d,&c,&f,&b);printf("enhanced gpu=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64" bytes=%"PRIu64"\n",d,c,f,b);assert(d+replay_activity()>0&&c>0&&!f);
 /* Complete byte comparison across a mixed sequence, including fallback. */
 glp_stop();setup(PC_TRUE_COLOR,960,720);for(int i=0;i<4;i++)frame(i);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(resolve,current));setup(PC_TRUE_COLOR,960,720);for(int i=0;i<4;i++)frame(i);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));glh_stats(&d,&c,&f,&b);assert(d+replay_activity()>0&&!f);puts("mixed enhanced/CPU fallback: exact full frame and VRAM PASS");
 glp_stop();setup(0,960,720);polygon(-1,0,-1,0,0,0,0,0);snapshot(expected_frame,960,720);assert(glp_start(resolve,current));setup(0,960,720);corrupt=1;polygon(-1,0,-1,0,0,0,0,0);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));glh_stats(&d,&c,&f,&b);assert(!corrupt&&f==1&&d==0);puts("corrupted first enhanced result: CPU oracle preserved PASS");
 /* Both a verified malformed readback and a context reset must leave
  * the enhanced CPU surface authoritative and safe for later operations. */
 glp_stop();setup(0,960,720);polygon(-1,0,-1,0,0,0,0,0);polygon(-1,0,-1,0,0,0,1,0);snapshot(expected_frame,960,720);
 assert(glp_start(resolve,current));setup(0,960,720);polygon(-1,0,-1,0,0,0,0,0);malformed=1;polygon(-1,0,-1,0,0,0,1,0);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));glh_stats(&d,&c,&f,&b);assert(!malformed&&f==1&&d==0&&c==1&&glp_available());puts("malformed verified enhanced result: CPU fallback preserves full frame PASS");
 const char*spanopt=getenv("HYBRID_GL_COMPACT");if(!spanopt||strcmp(spanopt,"0")){
  glp_stop();assert(glp_start(resolve,current));setup(0,960,720);polygon(-1,0,-1,0,0,0,0,0);corrupt_compact=1;polygon(-1,0,-1,0,0,0,1,0);
  snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));uint64_t cd,cs,cc;glh_stats(&d,&c,&f,&b);glh_span_stats(&cd,&cs,&cc);
  assert(!corrupt_compact&&f==1&&d==0&&cc==1&&!cd&&glp_available());puts("corrupted first compact span result: whole-rectangle CPU oracle preserved PASS");
 }

 glp_stop();uint64_t wide[5];unsigned opts[5]={0,PC_TRUE_COLOR,PC_NO_WARP,PC_NO_AFFINE,PC_GEOMETRY_CRACK_FIX};for(int i=0;i<5;i++)wide[i]=wide_case(opts[i],i>=2,i==4);
 assert(glp_start(resolve,current));for(int i=0;i<5;i++){uint64_t before,checks,bytes;glh_stats(&before,&checks,NULL,&bytes);assert(wide_case(opts[i],i>=2,i==4)==wide[i]);glh_stats(&d,&c,&f,&b);assert(!f);if(i==2||i==4)assert(d==before&&c==checks&&b==bytes);else if(i==3)assert(d>before||c>checks);}assert(d+replay_activity()>0);puts("1920x1440 native-grid and True Color plus tagged perspective compute and subpixel/seam CPU fallback: 5 exact frame hashes PASS");
 glp_stop();assert(!setenv("HYBRID_GL_ENHANCED","0",1));assert(glp_start(resolve,current));setup(0,960,720);polygon(-1,0,-1,0,0,0,0,0);polygon(-1,0,-1,0,0,0,1,0);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));glh_stats(&d,&c,&f,&b);assert(!d&&!c&&!f&&glp_available());unsetenv("HYBRID_GL_ENHANCED");puts("enhanced compute override leaves native OpenGL available PASS");
 /* High shadow snapshot/replay, CPU texture mutation, then reenter native
  * compute without recreating the context: no stale GPU VRAM or surface. */
 glp_stop();assert(glp_start(resolve,current));setup(PC_TRUE_COLOR,960,720);frame(0);h->pc=0x80010000;char save[]="/tmp/hybrid-r37-high-XXXXXX",message[160];int fd=mkstemp(save);assert(fd>=0);close(fd);
 snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);assert(quicksave_write(h,save,message,sizeof message));
 frame(1);uint64_t next=snapshot(actual_frame,960,720),next_native=hash(h->vram,sizeof h->vram);
 g0(0xa0000000);g0(xy(640,258));g0(xy(2,1));g0(0x12345678);frame(0);
 assert(quicksave_load(h,save,message,sizeof message));snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));
 frame(1);assert(snapshot(actual_frame,960,720)==next&&hash(h->vram,sizeof h->vram)==next_native);unlink(save);glh_stats(&d,&c,&f,&b);assert(d+replay_activity()>0&&!f);puts("active enhanced True Color quicksave/restore: exact full display and native VRAM; next frame replay PASS");
 pc_options=0;gpu_color_prepare(h);gpu_window_release(h);polygon(2,0,-1,1,1,0,0,0);polygon(2,0,-1,1,1,0,1,0);uint64_t native_after=hash(h->vram,sizeof h->vram);glp_stats(&d,&c,&f);assert(d>0&&c>0&&!f);
 glp_stop();setup(PC_TRUE_COLOR,960,720);frame(0);frame(1);pc_options=0;gpu_color_prepare(h);gpu_window_release(h);polygon(2,0,-1,1,1,0,0,0);polygon(2,0,-1,1,1,0,1,0);assert(native_after==hash(h->vram,sizeof h->vram));puts("enhanced-to-native compute transition: identical VRAM to CPU PASS");
 /* Exact rounding ties at 3x: an affine 0..255 ramp across 255 native
  * pixels has samples exactly at n+0.5. Exercise both coverage windings
  * and an additional clipped gradient, retaining precise CPU tie behavior. */
 uint64_t ties[2];glp_stop();for(int pass=0;pass<2;pass++){
  if(pass)assert(glp_start(resolve,current));
  for(int color=0;color<2;color++){
   setup(color?PC_TRUE_COLOR:0,960,720);g0(0xe1000200);g0(0xe6000000);
   for(int j=0;j<3;j++){
    int x=j==2?-13:0,y=j==1?1:0;
    g0(0x30000000);g0(xy(x,y));g0(j==1?0:0x00ffffff);g0(j==1?xy(x,y+239):xy(x+255,y));g0(j==1?0x00ffffff:0);g0(j==1?xy(x+255,y):xy(x,y+239));
   }
   uint64_t result=snapshot(actual_frame,960,720);if(pass)assert(result==ties[color]);else ties[color]=result;
  }
 }
 glh_stats(&d,&c,&f,&b);uint64_t compact_checks;glh_span_stats(NULL,NULL,&compact_checks);assert(d+compact_checks+replay_activity()>=4&&c==2&&!f);puts("exact half-step interpolation ties, clipped gradient and winding reversal PASS");
 glp_stop();bench(0,0);bench(0,1);assert(glp_start(resolve,current));bench(1,0);bench(1,1);glh_stats(&d,&c,&f,&b);printf("enhanced benchmark commits=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64" bytes=%"PRIu64"\n",d,c,f,b);uint64_t span_draws,span_saved,span_checks;glh_span_stats(&span_draws,&span_saved,&span_checks);printf("compact benchmark draws=%"PRIu64" checks=%"PRIu64" saved_bytes=%"PRIu64"\n",span_draws,span_checks,span_saved);uint64_t dest_draws,dest_bytes,dest_checks;glh_dest_stats(&dest_draws,&dest_bytes,&dest_checks);printf("destination benchmark draws=%"PRIu64" upload_bytes=%"PRIu64" checks=%"PRIu64"\n",dest_draws,dest_bytes,dest_checks);const char*compact_opt=getenv("HYBRID_GL_COMPACT");if(!compact_opt||strcmp(compact_opt,"0"))assert(span_draws>0&&span_saved>0&&span_checks>=2);assert(d>0&&!f);
 glp_stop();gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
