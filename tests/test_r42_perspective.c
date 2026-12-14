/* R42: exercise real tagged DMA GP0 packets, not a synthetic shader-only oracle. */
#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
static void draw_tagged(int mode,int raw,int semi,int gouraud,int mask,int variant,int depths,int partial,int tie){
 uint32_t a=0x160020,op=0x24u|(raw?1u:0)|(semi>=0?2u:0)|(gouraud?16u:0);
 uint32_t tp=10|16|((semi<0?0:semi)<<5)|(mode<<7);
 int x[3]={variant?-11:8,220,40},y[3]={12,25,177};
 if(tie){x[0]=0;x[1]=255;x[2]=0;y[0]=y[1]=0;y[2]=239;}
 uint32_t uv[3]={0x0607,0x27c8,0xc825};if(tie){uv[0]=0;uv[1]=255;uv[2]=0;}
 double z[3]={1.0,0.287,0.913};if(depths==1){z[0]=0.0625;z[1]=4.375;z[2]=0.451;}if(depths==2)z[0]=z[1]=z[2]=1;if(depths==3){z[0]=1.0/65536;z[1]=4096;z[2]=0.0625;}
 if(variant){int q=x[1];x[1]=x[2];x[2]=q;q=y[1];y[1]=y[2];y[2]=q;uint32_t u=uv[1];uv[1]=uv[2];uv[2]=u;double d=z[1];z[1]=z[2];z[2]=d;}
 g0(0xe1000200|tp);g0(0xe6000000|mask);g0(0xe2000000|(variant?0x68c63u:0));
 if(partial)memset(h->pc_vertex_tags,0,sizeof h->pc_vertex_tags);
 unsigned n=1;writemem(h,a+4,(op<<24)|0x9d7040,4);
 for(int i=0;i<3;i++){
  if(i&&gouraud)writemem(h,a+4+4*n++,i==1?0x20f080:0x9070f0,4);
  uint32_t rawxy=xy(x[i],y[i]);h->gte_data[12+i]=rawxy;h->pc_sxy[i]=(PCVertex){x[i]+.375,y[i]+.625,z[i],rawxy};
  uint32_t addr=a+4+4*n++;if(!partial||i!=2)pc_store_sxy(h,addr,12+i);else writemem(h,addr,rawxy,4);
  writemem(h,a+4+4*n++,uv[i]|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0),4);
 }
 writemem(h,a,(n<<24)|0xffffff,4);writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,a,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);
}
static void pframe(int i){g0(0xe6000000);g0(0x60004080);g0(xy(0,0));g0(xy(320,240));for(int j=0;j<6;j++)draw_tagged(j%3,j%2,-1,j%2,0,i%2,j%2,0,0);}
static void pbench(int gl,int color){double t[3];for(int i=0;i<3;i++){setup(PC_NO_AFFINE|(color?PC_TRUE_COLOR:0),960,720);for(int j=0;j<3;j++)pframe(j);double start=sec();for(int j=0;j<20;j++){pframe(j);snapshot(actual_frame,960,720);}t[i]=20/(sec()-start);printf("perspective %s color=%d rep=%d FPS=%.3f hash=%016"PRIx64" native=%016"PRIx64"\n",gl?"GL":"CPU",color,i,t[i],hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));}if(t[0]>t[1]){double s=t[0];t[0]=t[1];t[1]=s;}if(t[1]>t[2]){double s=t[1];t[1]=t[2];t[2]=s;}if(t[0]>t[1])t[1]=t[0];printf("perspective %s color=%d median %.3f FPS %.3f ms\n",gl?"GL":"CPU",color,t[1],1000/t[1]);}
int main(void){
 h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R42 perspective",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 enum{N=240};uint64_t ref[N],vr[N];unsigned n=0;for(int pass=0;pass<2;pass++){
  if(pass)assert(glp_start(resolve,current));
  n=0;
  for(int color=0;color<2;color++)for(int mode=0;mode<3;mode++)for(int raw=0;raw<2;raw++)for(int semi=-1;semi<4;semi++)for(int mask=0;mask<4;mask++){
   setup(PC_NO_AFFINE|(color?PC_TRUE_COLOR:0),960,720);
   for(int j=0;j<3;j++)draw_tagged(mode,raw,semi,(n+j)%2,mask,j%2,j%2,0,0);
   uint64_t f=snapshot(actual_frame,960,720),v=hash(h->vram,sizeof h->vram);assert(n<N);
   if(pass){if(f!=ref[n]||v!=vr[n])fprintf(stderr,"case %u mismatch\n",n);assert(f==ref[n]&&v==vr[n]);}else{ref[n]=f;vr[n]=v;}n++;
  }
  printf("%s %u tagged perspective GP0 sequences PASS\n",pass?"GL":"CPU",n);
 }
 uint64_t d,c,a,f;glh_persp_stats(&d,&c,&a);glh_stats(NULL,NULL,&f,NULL);printf("perspective commits=%"PRIu64" checks=%"PRIu64" ambiguous=%"PRIu64" failures=%"PRIu64"\n",d,c,a,f);assert(n==N&&d>100&&c>20&&!f);
 /* Test equal-depth rounding ties, repeated draws, partial tags, and disabled path. */
 for(int color=0;color<2;color++){
  glp_stop();setup(PC_NO_AFFINE|(color?PC_TRUE_COLOR:0),960,720);draw_tagged(2,0,-1,1,0,0,2,0,1);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  assert(glp_start(resolve,current));setup(PC_NO_AFFINE|(color?PC_TRUE_COLOR:0),960,720);draw_tagged(2,0,-1,1,0,0,2,0,1);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));glh_persp_stats(&d,&c,&a);glh_stats(NULL,NULL,&f,NULL);assert(a==1&&!d&&!c&&!f);printf("color=%d explicit UV tie: exact CPU fallback PASS\n",color);
 }
 glp_stop();setup(PC_NO_AFFINE,960,720);draw_tagged(2,0,-1,1,0,0,0,0,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(resolve,current));setup(PC_NO_AFFINE,960,720);malformed=1;draw_tagged(2,0,-1,1,0,0,0,0,0);snapshot(actual_frame,960,720);glh_stats(NULL,NULL,&f,NULL);assert(!malformed&&f==1&&!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("perspective malformed result preserves CPU frame and VRAM PASS");
 glp_stop();assert(!setenv("HYBRID_GL_HIGH_PERSPECTIVE","0",1));assert(glp_start(resolve,current));setup(PC_NO_AFFINE,960,720);draw_tagged(2,0,-1,1,0,0,0,0,0);snapshot(actual_frame,960,720);glh_persp_stats(&d,&c,&a);assert(!d&&!c&&!a&&!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));
 polygon(-1,0,-1,0,0,0,0,0);polygon(-1,0,-1,0,0,0,0,0);polygon(-1,0,-1,0,0,0,0,0);glh_stats(&d,&c,&f,NULL);assert(d&&c&&!f);puts("perspective override preserves affine OpenGL PASS");unsetenv("HYBRID_GL_HIGH_PERSPECTIVE");
 /* Missing tags must remain affine, never invent a reciprocal depth. */
 glp_stop();setup(PC_NO_AFFINE,960,720);draw_tagged(2,0,-1,1,0,0,0,1,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(resolve,current));setup(PC_NO_AFFINE,960,720);draw_tagged(2,0,-1,1,0,0,0,1,0);snapshot(actual_frame,960,720);glh_persp_stats(&d,&c,&a);assert(!d&&!c&&!a&&!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("partial vertex tags retain affine output PASS");
 /* Extreme accepted positive depths and a quicksave/replay boundary. */
 glp_stop();setup(PC_NO_AFFINE|PC_TRUE_COLOR,960,720);draw_tagged(2,0,-1,1,0,0,3,0,0);draw_tagged(2,0,-1,1,0,0,3,0,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(resolve,current));setup(PC_NO_AFFINE|PC_TRUE_COLOR,960,720);draw_tagged(2,0,-1,1,0,0,3,0,0);draw_tagged(2,0,-1,1,0,0,3,0,0);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));glh_stats(NULL,NULL,&f,NULL);assert(!f);puts("extreme bounded reciprocal-depth full display/VRAM parity PASS");
 h->pc=0x80010000;char save[]="/tmp/hybrid-r42-persp-XXXXXX",message[160];int fd=mkstemp(save);assert(fd>=0);close(fd);assert(quicksave_write(h,save,message,sizeof message));draw_tagged(2,0,1,1,0,1,1,0,0);uint64_t next=snapshot(actual_frame,960,720),next_native=hash(h->vram,sizeof h->vram);
 draw_tagged(1,1,-1,0,0,0,1,0,0);assert(quicksave_load(h,save,message,sizeof message));snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));draw_tagged(2,0,1,1,0,1,1,0,0);assert(next==snapshot(actual_frame,960,720)&&next_native==hash(h->vram,sizeof h->vram));unlink(save);glh_stats(NULL,NULL,&f,NULL);assert(!f);puts("perspective quicksave/restore and next tagged DMA replay PASS");
 glp_stop();pbench(0,0);pbench(0,1);assert(glp_start(resolve,current));pbench(1,0);pbench(1,1);glh_persp_stats(&d,&c,&a);glh_stats(NULL,NULL,&f,NULL);printf("perspective benchmark commits=%"PRIu64" checks=%"PRIu64" ambiguous=%"PRIu64" failures=%"PRIu64"\n",d,c,a,f);assert(d>100&&!f);
 glp_stop();gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
