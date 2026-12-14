/* R55: enabled enhancements must not reject untagged affine quads. */
#define R52_QUAD_EMBEDDED 1
#include "test_r52_quad_schedule.c"
#undef R52_QUAD_EMBEDDED
static const unsigned flags=PC_NO_WARP|PC_NO_AFFINE|PC_GEOMETRY_CRACK_FIX;
/* Real DMA tags ensure corrected polygons remain outside the batch path. */
static void tagged_quad(int partial){
 uint32_t a=0x160020,tp=26u|(2u<<7),n=1;int x[4]={12,145,12,145},y[4]={15,15,140,140};
 g0(0xe1000200|tp);g0(0xe6000000);g0(0xe2000000);memset(h->pc_vertex_tags,0,sizeof h->pc_vertex_tags);
 writemem(h,a+4,0x2c807060,4);
 for(int i=0;i<4;i++){
  unsigned reg=12+i%3;uint32_t rawxy=xy(x[i],y[i]);h->gte_data[reg]=rawxy;h->pc_sxy[i%3]=(PCVertex){x[i]+.375,y[i]+.625,1.0/(i+1),rawxy};
  uint32_t addr=a+4+4*n++;if(!partial||i==1)pc_store_sxy(h,addr,reg);else writemem(h,addr,rawxy,4);
  unsigned uv=(i&1?0xee:0x10)|(i&2?0xd0:0x10)<<8;writemem(h,a+4+4*n++,uv|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0),4);
 }
 writemem(h,a,(n<<24)|0xffffff,4);writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,a,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);
}
static void scene(int i){g0(0xe6000000);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));for(int j=0;j<8;j++)quad(j%4-1,0,1,0,-1,(j+i)%11,0);}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R55 quad options",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t ref[2][2][12],vr[2][2][12],tagref[2][2],tagvr[2][2];
 setenv("HYBRID_GL_HIGH_WARP","1",1);setenv("HYBRID_GL_HIGH_SCHEDULE","1",1);
 for(int pass=0;pass<4;pass++){
  if(pass){setenv("HYBRID_GL_HIGH_QUAD",pass>=2?"1":"0",1);setenv("HYBRID_GL_HIGH_REPLAY",pass==3?"1":"0",1);assert(glp_start(count_resolve,current));}
  for(int color=0;color<2;color++)for(int wide=0;wide<2;wide++){
   int ww=wide?1920:960,ht=wide?1440:720;uint32_t*out=malloc((size_t)ww*ht*4);assert(out);
   setup(flags|(color?PC_TRUE_COLOR:0),ww,ht);
   for(int i=0;i<3;i++)scene(i);
   uint64_t rb=reads;double t=sec();
   for(int i=0;i<12;i++){scene(i);uint64_t a=snapshot(out,ww,ht),b=hash(h->vram,sizeof h->vram);if(!pass){ref[color][wide][i]=a;vr[color][wide][i]=b;}else assert(a==ref[color][wide][i]&&b==vr[color][wide][i]);}
   double elapsed=sec()-t;printf("pass=%d color=%d %dx%d %.3f FPS %.3f ms reads=%"PRIu64"\n",pass,color,ww,ht,12/elapsed,1000*elapsed/12,reads-rb);fflush(stdout);free(out);
  }
  for(int color=0;color<2;color++)for(int partial=0;partial<2;partial++){
   setup(flags|(color?PC_TRUE_COLOR:0),960,720);uint64_t before,after;glh_pair_stats(NULL,NULL,&before);tagged_quad(partial);glh_pair_stats(NULL,NULL,&after);assert(before==after);
   uint64_t a=snapshot(actual_frame,960,720),b=hash(h->vram,sizeof h->vram);if(!pass){tagref[color][partial]=a;tagvr[color][partial]=b;}else assert(a==tagref[color][partial]&&b==tagvr[color][partial]);
  }
  puts("tagged and partially tagged crack-corrected quads: unbatched exact parity PASS");
  uint64_t b,k,rr,f;glh_pair_stats(&b,&k,&rr);glh_stats(NULL,NULL,&f,NULL);printf("pass=%d pairs=%"PRIu64" checks=%"PRIu64" reads=%"PRIu64" failures=%"PRIu64"\n",pass,b,k,rr,f);assert(!f);if(pass>=2)assert(b&&k&&rr==b+k);else assert(!b&&!k&&!rr);glp_stop();
 }
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
