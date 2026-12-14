#define RG_UNIFORM_TEST 1
#define R168_FIXTURE_ONLY 1
#include "test_r168_barriers.c"
static uint64_t probes_ref,calls_ref,saved_ref;
static void uniform_run(GLPContext current,int linear,int depth,int scale,int layers,int batch){
 if(linear)setenv("HYBRID_GL_UNIFORM_INDEX","0",1);else unsetenv("HYBRID_GL_UNIFORM_INDEX");
 assert(glp_start(resolve,current));glr_enable(1);glr_pair_batch_enable(batch);
 size_t n=1024u*512u,en=n*scale*scale;
 uint16_t*v=malloc(n*2),*e=malloc(en*2);uint32_t*rgb=malloc(n*4),*ergb=malloc(en*4);assert(v&&e&&rgb&&ergb);
 for(size_t i=0;i<n;i++){v[i]=0x4210;rgb[i]=0x808080;}
 for(int y=256;y<384;y++)for(int x=640;x<768;x++)v[y*1024+x]=(x+y)%11==0?0:((x+y)%3?0x83ff:0x7c1f);
 for(size_t i=0;i<en;i++){e[i]=0x4210;ergb[i]=0x808080;}
 assert(glr_begin(e,ergb,scale,scale));assert(rg_uniform_linear==linear);rg_uniform_probes=0;
 int64_t bias[3]={0};int32_t fixed[11]={0};
 /* Multiple lists to exercise warm uniform locations, and different shader families. */
 for(int pass=0;pass<3;pass++){
  glr_dma_begin();
  if(!depth){int32_t q[39]={8,8,12,12};q[10]=GLH_COLOR;q[19]=192;q[20]=64;q[21]=128;q[27]=1;assert(glr_native_run_blit(v,rgb,q));}
  for(int j=0;j<layers;j++){GLHighPrimitive a=job(scale,j,depth,pass),native=job(1,j,depth,pass);if(depth)assert(glr_depth_draw(v,&a,bias,0,0));else assert(glr_native_pair_draw(v,rgb,&native,bias,0,0,fixed,&a,bias,0,0));}
  glr_dma_end();if(!depth)assert(glr_native_run_finish(v,rgb));
 }
 assert(glr_sync_cpu());assert(!glr_pair_faulted());size_t changed=0;for(size_t i=0;i<en;i++)changed+=e[i]!=0x4210;assert(changed);
 if(linear){vref=malloc(n*2);rgbref=malloc(n*4);eref=malloc(en*2);ergbref=malloc(en*4);assert(vref&&rgbref&&eref&&ergbref);memcpy(vref,v,n*2);memcpy(rgbref,rgb,n*4);memcpy(eref,e,en*2);memcpy(ergbref,ergb,en*4);probes_ref=rg_uniform_probes;calls_ref=rg.uniform_calls;saved_ref=rg.uniform_saved;}
 else{assert(!memcmp(vref,v,n*2)&&!memcmp(rgbref,rgb,n*4)&&!memcmp(eref,e,en*2)&&!memcmp(ergbref,ergb,en*4));assert(calls_ref==rg.uniform_calls&&saved_ref==rg.uniform_saved);assert(rg_uniform_probes<probes_ref);free(vref);free(rgbref);free(eref);free(ergbref);}
 printf("depth=%d scale=%d layers=%d batch=%d linear=%d probes=%"PRIu64" uniforms=%"PRIu64" saved=%"PRIu64" PASS\n",depth,scale,layers,batch,linear,rg_uniform_probes,rg.uniform_calls,rg.uniform_saved);fflush(stdout);
 glp_stop();free(v);free(rgb);free(e);free(ergb);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R172 uniform index",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int depth=0;depth<2;depth++)for(int batch=0;batch<2;batch++)for(int linear=1;linear>=0;linear--)uniform_run(current,linear,depth,1+batch,batch?33:8,batch);
 p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R172 four full-surface uniform index A/B comparisons PASS");return 0;}
