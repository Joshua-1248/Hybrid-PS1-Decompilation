/* R47: deterministic visual option matrix, real GP0/DMA commands.
 * Timings exclude setup, warmup, and final hash. No commercial assets used. */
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

static void visual_frame(int f){
 g0(0xe5000000u);g0(0xe6000000);g0(0x60004081);g0(xy(0,0));g0(xy(320,240));
 for(int i=0;i<6;i++)draw_tagged(i%3,i%2,i%3==2?1:-1,i%2,i%3==1?2:0,(i+f)%2,i%2,i==5,0);
 g0(0xe5000000u|((unsigned)(f*3%17))|((unsigned)(f*5%13)<<11));
 for(int i=0;i<5;i++)polygon(i%4-1,i%2,i%3==0?i%4:-1,i%2,1,i%3,(i+f)%2,0);
 /* Include large textured rectangles (HUD / sprite-like) and masked/blended
  * destinations, including source feedback and native-to-enhanced mirroring. */
 for(int i=0;i<8;i++){
   unsigned tpage=(i==7?0u:10u|16u|((unsigned)(i%3)<<7))|((unsigned)(i%4)<<5);
   g0(0xe1000000u|tpage|((i&1)?0x1000:0));g0(0xe6000000u|(i%4));g0(0xe2000000u|(i&1?0x68c63u:0));
   g0((0x64000000u|((i%3==1)?0x02000000u:0)|((i%3==2)?0x01000000u:0))|0x007c91ad);
   g0(xy(12+i*18,24+i*14));g0((((480u<<6)|8u)<<16)|0x0712);g0(xy(93,57));
 }
 g0(0xe5000000);g0(0xe6000001);g0(0x20887159);g0(xy(30,30));g0(xy(200,42));g0(xy(82,170));
}
static uint32_t *out;
static int audit_w=960,audit_h=720;
static unsigned flag(unsigned n){return (n&1?PC_WINDOW_3D:0)|(n&2?PC_TRUE_COLOR:0)|(n&4?PC_NO_DITHER:0)|(n&8?PC_NO_AFFINE:0)|(n&16?PC_NO_WARP:0)|(n&32?PC_GEOMETRY_CRACK_FIX:0);}
static void run(unsigned n,int gl,int reps,int frames){
 double fps[3];uint64_t final=0,native=0;
 for(int rep=0;rep<reps;rep++){
  prep(12405);pc_options=flag(n);g1(0x08000001);g1(0x03000000);g1(0x07000000|(240u<<10));gpu_color_prepare(h);if(n&1)gpu_window_prepare(h,audit_w,audit_h);
  int w,ht;visual_frame(0);assert(gpu_window_frame(h,out,&w,&ht));double start=sec();
  for(int i=0;i<frames;i++){visual_frame(i);assert(gpu_window_frame(h,out,&w,&ht));}
  fps[rep]=frames/(sec()-start);uint64_t a=hash(out,(size_t)w*ht*4),b=hash(h->vram,sizeof h->vram);if(rep){assert(a==final&&b==native);}final=a;native=b;
 }
 for(int i=0;i<reps;i++)for(int j=i+1;j<reps;j++)if(fps[i]>fps[j]){double x=fps[i];fps[i]=fps[j];fps[j]=x;}
 printf("visual gl=%d mask=%02u FPS=%.3f ms=%.3f frame=%016"PRIx64" native=%016"PRIx64"\n",gl,n,fps[reps/2],1000/fps[reps/2],final,native);fflush(stdout);
}
int main(int argc,char**argv){
 int gl=argc>1?atoi(argv[1]):0,full=argc>2?atoi(argv[2]):0;
 if(full==2){audit_w=1920;audit_h=1440;}h=calloc(1,sizeof *h);out=malloc((size_t)audit_w*audit_h*4);assert(h&&out);
 void*lib=NULL;SDL_Window*w=NULL;SDL_Renderer*r=NULL;
 if(gl){lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));w=p_SDL_CreateWindow("R47 visual",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r&&glp_start(resolve,current));}
 const unsigned selected[]={0,1,2,3,4,5,9,17,33,63};
 if(full==2){run(1,gl,3,6);run(3,gl,3,6);run(63,gl,3,6);}
 else if(full==1)for(unsigned n=0;n<64;n++)run(n,gl,1,2);
 else for(unsigned i=0;i<sizeof selected/sizeof selected[0];i++)run(selected[i],gl,3,8);
 if(gl){uint64_t d,c,f,b;glh_stats(&d,&c,&f,&b);printf("enhanced commits=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64" readback=%"PRIu64"\n",d,c,f,b);assert(!f);glp_stop();p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);}
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;
}
