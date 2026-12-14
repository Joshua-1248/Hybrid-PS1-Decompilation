/* Real GP0 enhanced quads, production renderer and exact CPU comparison. */
#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
static uint64_t reads;static int invalid_pair;
static void counted_read(unsigned t,ptrdiff_t o,ptrdiff_t n,void*p){reads++;inject_read(t,o,n,p);if(invalid_pair){invalid_pair=0;((uint32_t*)p)[1]|=0x20000000u;}}
static void*count_resolve(const char*n){void*p=resolve(n);if(!strcmp(n,"glGetBufferSubData")){void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=counted_read;memcpy(&p,&f,sizeof p);}return p;}
static void quad(int mode,int raw,int shade,int mask,int semi,int variant,int feedback){
 unsigned tp=(feedback?0u:26u)|((mode<0?0:mode)<<7)|((semi<0?0:semi)<<5);
 g0(0xe1000200u|tp);g0(0xe6000000u|mask);g0(0xe2000000u|(variant%3==2?0x68c63u:0));
 unsigned cmd=0x28u|(mode>=0?4u:0u)|(raw?1u:0u)|(semi>=0?2u:0u)|(shade?16u:0u);
 const uint32_t cols[4]={0x6387cd,0xf02913,0x19ff90,0x6a31de};const unsigned uv[4]={0x0203,0xee19,0x31ec,0xefea};
 int x=variant%5*3-5,y=variant%7*2+3,xx[4]={x,x+145,x,x+145},yy[4]={y,y,y+130,y+130};
 if(variant%4==1){xx[3]=x+18;yy[3]=y+21;} /* overlap */
 if(variant%4==3){xx[3]=x+144;yy[3]=y+2;} /* skinny */
 g0(cmd<<24|cols[0]);for(int i=0;i<4;i++){if(i&&shade)g0(cols[i]);g0(xy(xx[i],yy[i]));if(mode>=0)g0(uv[i]|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0));}
}
static uint64_t frame_ref[2][2][72],vram_ref[2][2][72];
static void cases(int pass,int color,int wide){
 int w=wide?1920:960,ht=wide?1440:720;uint32_t*out=malloc((size_t)w*ht*4);assert(out);setup(color?PC_TRUE_COLOR:0,w,ht);
 for(int i=0;i<72;i++){
  int mode=(i/8)%4-1,raw=mode>=0&&((i/4)&1),shade=(i/2)&1,mask=i%11==0?2:i%7==0?1:0,semi=i%13==0?1:-1,feedback=i%17==0&&mode>=0;
  quad(mode,raw,shade,mask,semi,i,feedback);
  if(i%9==0){g0(0xa0000000);g0(xy(640,258));g0(xy(2,1));g0(0x12345678u+i);}
  uint64_t f=snapshot(out,w,ht),v=hash(h->vram,sizeof h->vram);
  if(pass){if(f!=frame_ref[color][wide][i]||v!=vram_ref[color][wide][i])fprintf(stderr,"mismatch pass=%d color=%d wide=%d step=%d\n",pass,color,wide,i);assert(f==frame_ref[color][wide][i]&&v==vram_ref[color][wide][i]);}
  else{frame_ref[color][wide][i]=f;vram_ref[color][wide][i]=v;}
 }
 free(out);
}
static void benchframe(int f){g0(0xe6000000);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));for(int j=0;j<8;j++)quad(j%4-1,0,1,0,-1,(j+f)%11,0);}
static uint64_t bench_ref[2],bench_vram[2];
static void benchmark(int pass,int color){double fps[3];uint64_t total_reads=0,b0=0,b1=0,d0,s0,d1,s1;glh_pair_stats(&b0,NULL,NULL);glh_pair_schedule_stats(&d0,&s0);
 for(int rep=0;rep<3;rep++){setup(color?PC_TRUE_COLOR:0,960,720);for(int j=0;j<3;j++)benchframe(j);uint64_t before=reads;double t=sec();for(int f=0;f<12;f++){benchframe(f);int w,ht;assert(gpu_window_frame(h,actual_frame,&w,&ht));}fps[rep]=12/(sec()-t);total_reads+=reads-before;uint64_t v=hash(h->vram,sizeof h->vram),f=hash(actual_frame,sizeof actual_frame);if(pass||rep)assert(f==bench_ref[color]&&v==bench_vram[color]);else{bench_ref[color]=f;bench_vram[color]=v;}}
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(fps[j]<fps[i]){double d=fps[i];fps[i]=fps[j];fps[j]=d;}
 glh_pair_stats(&b1,NULL,NULL);glh_pair_schedule_stats(&d1,&s1);printf("paired schedule bench pass=%d color=%d draws=%"PRIu64" avoided=%"PRIu64"\n",pass,color,d1-d0,s1-s0);
 printf("quad bench pass=%d color=%d median=%.3f FPS ms=%.3f reads=%"PRIu64" pair_commits=%"PRIu64" hash=%016"PRIx64"\n",pass,color,fps[1],1000/fps[1],total_reads,b1-b0,bench_ref[color]);fflush(stdout);
}

#ifndef R52_QUAD_EMBEDDED
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R52 scheduled enhanced quads",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int pass=0;pass<5;pass++){if(pass){setenv("HYBRID_GL_HIGH_QUAD",pass==2||pass==4?"1":"0",1);setenv("HYBRID_GL_HIGH_SCHEDULE",pass>=3?"1":"0",1);assert(glp_start(count_resolve,current));}for(int c=0;c<2;c++)for(int z=0;z<2;z++)cases(pass,c,z);uint64_t b,k,rr,f;glh_pair_stats(&b,&k,&rr);glh_stats(NULL,NULL,&f,NULL);printf("case pass=%d 288 frames: pairs=%"PRIu64" checks=%"PRIu64" reads=%"PRIu64" failures=%"PRIu64"\n",pass,b,k,rr,f);assert(!f);if(pass==2||pass==4)assert(b&&k&&rr==b+k);else assert(!b&&!k&&!rr);uint64_t sd,ss;glh_pair_schedule_stats(&sd,&ss);printf("paired scheduling pass=%d draws=%"PRIu64" avoided=%"PRIu64"\n",pass,sd,ss);if(pass==4)assert(sd&&ss);else assert(!sd&&!ss);for(int c=0;c<2;c++)benchmark(pass,c);glp_stop();}
 setenv("HYBRID_GL_HIGH_SCHEDULE","0",1);
 /* First-use paired layout corruption: both CPU high draws retained. */
 setup(0,960,720);quad(-1,0,0,0,-1,0,0);quad(-1,0,0,0,-1,1,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(count_resolve,current));setup(0,960,720);quad(-1,0,0,0,-1,0,0);corrupt_compact=1;quad(-1,0,0,0,-1,1,0);snapshot(actual_frame,960,720);
 uint64_t b,k,rr,f;glh_pair_stats(&b,&k,&rr);glh_stats(NULL,NULL,&f,NULL);assert(!corrupt_compact&&k==1&&rr==1&&f==1&&!b);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("first paired readback corruption: whole-rectangle CPU result retained PASS");glp_stop();
 /* Explicit unsupported cases must not increment pair read count. */
 assert(glp_start(count_resolve,current));setup(PC_TRUE_COLOR,960,720);
 for(int i=0;i<4;i++)quad(2,0,1,0,-1,i,0);
 glh_pair_stats(&b,&k,&rr);assert(b&&k);uint64_t before=rr;
 quad(2,0,1,0,-1,0,1);quad(2,0,1,2,-1,0,0);quad(2,0,1,0,1,0,0);
 glh_pair_stats(NULL,NULL,&rr);assert(rr==before);puts("texture feedback / mask-check / blend: ordinary ordered path PASS");
 /* Active pair backend save and restore; both CPU and enhanced pixels are
  * authoritative at every packet exit. */
 h->pc=0x80010000;char save[]="/tmp/hybrid-r51-quad-XXXXXX",message[160];int fd=mkstemp(save);assert(fd>=0);close(fd);
 snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);assert(quicksave_write(h,save,message,sizeof message));
 quad(2,0,1,0,-1,2,0);uint64_t next=snapshot(actual_frame,960,720),native=hash(h->vram,sizeof h->vram);
 assert(quicksave_load(h,save,message,sizeof message));snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));
 quad(2,0,1,0,-1,2,0);assert(snapshot(actual_frame,960,720)==next&&hash(h->vram,sizeof h->vram)==native);unlink(save);puts("active quad backend quicksave and exact next draw replay PASS");
 /* A malformed result after the gate must not commit either triangle. */
 glh_pair_stats(NULL,NULL,&before);h->pc=0x80010000;char fail_save[]="/tmp/hybrid-r51-fail-XXXXXX";fd=mkstemp(fail_save);assert(fd>=0);close(fd);assert(quicksave_write(h,fail_save,message,sizeof message));
 quad(2,0,1,0,-1,0,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(quicksave_load(h,fail_save,message,sizeof message));unlink(fail_save);invalid_pair=1;quad(2,0,1,0,-1,0,0);snapshot(actual_frame,960,720);
 glh_pair_stats(NULL,NULL,&rr);glh_stats(NULL,NULL,&f,NULL);assert(!invalid_pair&&f==1&&rr==before+2);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("malformed verified pair: both CPU triangles retained PASS");glp_stop();
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;}

#endif
