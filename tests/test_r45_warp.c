/* R45 bounded subpixel GPU geometry through actual tagged DMA packets. */
#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
static int fine_grid;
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
  uint32_t rawxy=xy(x[i],y[i]);h->gte_data[12+i]=rawxy;h->pc_sxy[i]=(PCVertex){x[i]+(fine_grid?.00390625:.375),y[i]+(fine_grid?.00390625:.625),z[i],rawxy};
  uint32_t addr=a+4+4*n++;if(!partial||i!=2)pc_store_sxy(h,addr,12+i);else writemem(h,addr,rawxy,4);
  writemem(h,a+4+4*n++,uv[i]|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0),4);
 }
 writemem(h,a,(n<<24)|0xffffff,4);writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,a,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);
}

#include "gl_high_spans.h"
static void grid_plan(void){
 uint32_t seed=123;uint64_t lanes=0;int32_t p[10]={0},rows[3*64];
 for(int k=0;k<2000;k++){
  int grid=2<<(k%8);p[0]=3;p[1]=2;p[2]=48;p[3]=40;
  for(int j=4;j<10;j++){seed=1664525u*seed+1013904223u;p[j]=(int)(seed%((unsigned)grid*72))-grid*8;}
  int64_t area=(int64_t)(p[6]-p[4])*(p[9]-p[5])-(int64_t)(p[7]-p[5])*(p[8]-p[4]);if(area<0){int x=p[6],y=p[7];p[6]=p[8];p[7]=p[9];p[8]=x;p[9]=y;}
  if(!area)continue;
  int group=2+k%2,words=group==2?3:2,max;size_t n=glh_plan_spans_grid(p,group,words,rows,&max,grid),offset=0;
  for(int y=0;y<p[3];y++){int first=rows[3*y],count=rows[3*y+1];assert(rows[3*y+2]==(int)offset);offset+=(size_t)((count+group-1)/group)*words;
   for(int x=0;x<p[2];x++){int covered=1;for(int e=0;e<3;e++){int j=(e+1)%3;int64_t dx=p[4+2*j]-p[4+2*e],dy=p[5+2*j]-p[5+2*e];int64_t qx=grid*(p[0]+x)+grid/2-p[4+2*e],qy=grid*(p[1]+y)+grid/2-p[5+2*e];if(dx*qy-dy*qx+(dy<0||(dy==0&&dx>0)?0:-1)<0)covered=0;}assert(covered==(x>=first&&x<first+count));lanes++;}
  }assert(n==offset);
 }printf("subpixel span coverage: %"PRIu64" samples PASS\n",lanes);
}
static void warp_frame(int i){g0(0xe6000000);g0(0x60004080);g0(xy(0,0));g0(xy(320,240));for(int j=0;j<6;j++)draw_tagged(j%3,j%2,j==5?1:-1,j%2,0,i%2,j%2,0,0);}
static uint64_t frame_ref[2][2][12],vram_ref[2][2][12];
static void warp_bench(int mode,int color,int perspective){double fps[3];for(int r=0;r<3;r++){
 setup(PC_NO_WARP|(perspective?PC_NO_AFFINE:0)|(color?PC_TRUE_COLOR:0),960,720);double start=sec();for(int i=0;i<12;i++){warp_frame(i);uint64_t f=snapshot(actual_frame,960,720),v=hash(h->vram,sizeof h->vram);if(!mode&&!r){frame_ref[color][perspective][i]=f;vram_ref[color][perspective][i]=v;}else assert(f==frame_ref[color][perspective][i]&&v==vram_ref[color][perspective][i]);}fps[r]=12/(sec()-start);}
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(fps[i]>fps[j]){double t=fps[i];fps[i]=fps[j];fps[j]=t;}
 printf("warp mode=%d color=%d perspective=%d median %.3f FPS %.3f ms\n",mode,color,perspective,fps[1],1000/fps[1]);}
int main(void){
 grid_plan();h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R45 subpixel",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 assert(!setenv("HYBRID_GL_HIGH_REPLAY","0",1));assert(!setenv("HYBRID_GL_HIGH_WARP","1",1));
 enum{N=120};uint64_t ref[N],vr[N];unsigned n;for(int pass=0;pass<2;pass++){
 if(pass)assert(glp_start(resolve,current));
 n=0;
 for(int color=0;color<2;color++)for(int persp=0;persp<2;persp++)for(int mode=0;mode<3;mode++)for(int semi=-1;semi<4;semi++)for(int mask=0;mask<2;mask++){
 setup(PC_NO_WARP|(persp?PC_NO_AFFINE:0)|(color?PC_TRUE_COLOR:0),960,720);for(int j=0;j<3;j++)draw_tagged(mode,j%2,semi,j%2,mask,j%2,j%2,0,0);
 uint64_t f=snapshot(actual_frame,960,720),v=hash(h->vram,sizeof h->vram);assert(n<N);if(pass){if(f!=ref[n]||v!=vr[n])fprintf(stderr,"warp case %u mismatch\n",n);assert(f==ref[n]&&v==vr[n]);}else{ref[n]=f;vr[n]=v;}n++;}
 printf("%s %u tagged warp sequences PASS\n",pass?"GL":"CPU",n);}
 uint64_t d,c,f;glh_stats(&d,&c,&f,NULL);printf("warp commits=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64"\n",d,c,f);assert(d>40&&c>10&&!f);glp_stop();
 for(int mode=0;mode<3;mode++){
 assert(!setenv("HYBRID_GL_HIGH_WARP",mode==2?"1":"0",1));if(mode)assert(glp_start(resolve,current));
 for(int color=0;color<2;color++)for(int persp=0;persp<2;persp++)warp_bench(mode,color,persp);
 glh_stats(&d,&c,&f,NULL);printf("warp benchmark mode=%d commits=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64"\n",mode,d,c,f);assert(!f);if(mode==2)assert(d>40);else assert(!d&&!c);glp_stop();}
 uint32_t*wide=malloc(1920u*1440u*4);assert(wide);setenv("HYBRID_GL_HIGH_WARP","1",1);for(int color=0;color<2;color++){
 unsigned flags=PC_NO_WARP|(color?PC_TRUE_COLOR:0);setup(flags,1920,1440);for(int i=0;i<3;i++)draw_tagged(2,0,-1,1,0,i%2,0,0,0);uint64_t a=snapshot(wide,1920,1440),b=hash(h->vram,sizeof h->vram);assert(glp_start(resolve,current));setup(flags,1920,1440);for(int i=0;i<3;i++)draw_tagged(2,0,-1,1,0,i%2,0,0,0);assert(a==snapshot(wide,1920,1440)&&b==hash(h->vram,sizeof h->vram));glh_stats(&d,&c,&f,NULL);assert(d&&!f);glp_stop();}free(wide);puts("1920x1440 subpixel parity PASS");
 /* A full 1/256 grid can exceed safe int32 edge bounds. No quantization. */
 fine_grid=1;setup(PC_NO_WARP,960,720);draw_tagged(2,0,-1,1,0,0,0,0,0);uint64_t a=snapshot(expected_frame,960,720),b=hash(h->vram,sizeof h->vram);assert(glp_start(resolve,current));setup(PC_NO_WARP,960,720);draw_tagged(2,0,-1,1,0,0,0,0,0);assert(a==snapshot(actual_frame,960,720)&&b==hash(h->vram,sizeof h->vram));glh_stats(&d,&c,&f,NULL);assert(!d&&!c&&!f);glp_stop();fine_grid=0;puts("full fine-grid overflow: exact CPU fallback PASS");
 setup(PC_NO_WARP,960,720);draw_tagged(2,0,-1,1,0,0,0,0,0);a=snapshot(expected_frame,960,720);b=hash(h->vram,sizeof h->vram);assert(glp_start(resolve,current));setup(PC_NO_WARP,960,720);malformed=1;draw_tagged(2,0,-1,1,0,0,0,0,0);assert(a==snapshot(actual_frame,960,720)&&b==hash(h->vram,sizeof h->vram));glh_stats(&d,&c,&f,NULL);assert(!malformed&&!d&&f==1);glp_stop();puts("malformed subpixel output: exact CPU fallback PASS");
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
