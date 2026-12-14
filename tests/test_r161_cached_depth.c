/* Test the actual enhanced depth shader with overlapping textured jobs.
 * R160-style uncached and R161 cached destinations must agree exactly.
 * This direct backend fixture complements the original GP0/model tests. */
#define R159_TEST_EMBEDDED
#include "test_r159_pair_batch.c"
#undef R159_TEST_EMBEDDED
static void fbits(int32_t *p,float f){memcpy(p,&f,4);}
static void dbits(int32_t *p,double d){uint64_t u;memcpy(&u,&d,8);p[0]=(uint32_t)u;p[1]=(uint32_t)(u>>32);}
static void depth_effects(int blend,int color){
 glr_dma_begin();
 for(int j=0;j<24;j++){
  GLHighPrimitive job={0};int32_t *p=job.p;
  int x=-24+j%7*3,y=-32+j%5*5,w=1200,hgt=960;
  p[0]=p[1]=0;p[2]=960;p[3]=720;
  int xx[]={x,x+w,x},yy[]={y,y,y+hgt};
  for(int i=0;i<3;i++){
   p[4+2*i]=xx[i]*256;p[5+2*i]=yy[i]*256;
   p[19+i*5]=128+i*16;p[20+i*5]=128+j%5*12;p[21+i*5]=96+i*40;
   p[22+i*5]=i==1?127:0;p[23+i*5]=i==2?127:0;
   double z=.125+((j+i*3)%7)*.0625;dbits(p+40+2*i,z);fbits(p+46+i,(float)z);
  }
  p[10]=GLP_TEXTURED|GLP_GOURAUD|((j%5)?GLP_SEMI:0)|(color?GLH_COLOR:0);p[11]=640;p[12]=256;p[13]=2;p[14]=blend;
  p[34]=p[35]=3;double inv=1.0/(256.0*256*w*hgt);dbits(p+36,inv);fbits(p+38,(float)inv);p[39]=1;p[49]=256;
  int64_t b[]={0,0,0};assert(glr_depth_draw(h->vram,&job,b,0,0));
 }
 glr_dma_end();
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,nm,a) *(void**)(&p_##nm)=dlsym(lib,#nm);assert(p_##nm);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R161 cached depth",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 unsigned cases=0;
 for(int blend=0;blend<4;blend++)for(int color=0;color<2;color++){
  for(int on=0;on<2;on++){
   glp_stop();if(on)unsetenv("HYBRID_GL_DEPTH_CACHE");else setenv("HYBRID_GL_DEPTH_CACHE","0",1);
   assert(glp_start(batch_resolve,current));glr_enable(1);glr_pair_batch_enable(1);rapid_setup(color,blend&1,blend);
   uint64_t b0,t0;glr_depth_batch_stats(&b0,&t0);uint64_t c0;glr_depth_cache_stats(&c0,NULL);
   depth_effects(blend,color);snapshot(actual_frame,960,720);
   uint64_t b,t,c,tiles;glr_depth_batch_stats(&b,&t);glr_depth_cache_stats(&c,&tiles);
   assert(b>b0&&t-t0==24&&tiles>0);assert(on?c-c0==b-b0:c==c0);
   printf("blend=%d color=%d cache=%d depth_batches=%"PRIu64" cached=%"PRIu64" tiles=%"PRIu64"\n",blend,color,on,b-b0,c-c0,tiles);fflush(stdout);
   if(!on){memcpy(ref_frame,actual_frame,sizeof actual_frame);memcpy(ref_vram,h->vram,sizeof ref_vram);}
   else{assert(!memcmp(ref_frame,actual_frame,sizeof actual_frame)&&!memcmp(ref_vram,h->vram,sizeof ref_vram));}
  }cases++;
 }
 printf("R161 %u textured depth cache A/B frame/native comparisons PASS\n",cases);
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}
