/* R158-Claude-GL01: ordered paired batches.
 * Every case renders the same DMA list three ways: CPU software reference
 * (no GL), GL with ordered paired batching (the default) and GL with the
 * per-triangle dispatch. Complete 960x720 frame and complete native VRAM
 * must be identical in all three. Covers overlap depth (1..40 quads, more
 * than one 32-job batch), all four blend modes, mask set/check, opaque /
 * semi-transparent / zero texels (the effect texture contains all three),
 * native and True Color, flat-colour quads, disjoint scattered sprites,
 * a VRAM upload into the texture page in the middle of the list (forces a
 * batch flush before the upload) and a draw-area change mid-list. */
#define R149_TEST_EMBEDDED
#include "test_r149_rapid_effects.c"
#undef R149_TEST_EMBEDDED
static uint64_t launches,groups;
static void (*real_dispatch)(unsigned,unsigned,unsigned);
static void dispatch_count(unsigned x,unsigned y,unsigned z){launches++;groups+=(uint64_t)x*y*z;real_dispatch(x,y,z);}
static void *batch_resolve(const char*nm){void*p=effect_resolve(nm);if(!strcmp(nm,"glDispatchCompute")){memcpy(&real_dispatch,&p,sizeof p);__typeof__(&dispatch_count) f=&dispatch_count;memcpy(&p,&f,sizeof p);}return p;}
static __typeof__(actual_frame) ref_frame;static uint16_t ref_vram[1024*512];
/* kind: 0 overlapping effects, 1 scattered small sprites, 2 upload mid-list,
 * 3 flat untextured quads, 4 draw-area change mid-list */
static void pb_scene(int kind,int blend,int mask,int layers){
 unsigned tp=26u|(2u<<7)|(blend<<5);n=0;word(0xe1000200|tp);word(0xe2000000);word(0xe6000000|mask);
 for(int j=0;j<layers;j++){
  int x,y,s;
  if(kind==1){x=(j*53)%300-10;y=(j*37)%220-10;s=12+(j%3)*6;}
  else{x=-40+(j%5)*4;y=-80+(j%7)*3;s=400;}
  int xx[]={x,x+s,x,x+s},yy[]={y,y,y+s,y+s};
  if(kind==3){word(0x2a000000|(0x203040u+(unsigned)j*0x070503u));for(int k=0;k<4;k++)word(xy(xx[k],yy[k]));}
  else{word(0x3e80e0c0);for(int k=0;k<4;k++){if(k)word((k&1)?0x60f0ff:0x80b0c0);word(xy(xx[k],yy[k]));word(((k&1)?127u:0u)|((k&2)?127u<<8:0u)|(k==1?tp<<16:0));}}
  if(kind==2&&j==layers/2){word(0xa0000000);word(xy(640,256+(j%40)));word(xy(4,2));word(0x7fff8123);word(0x00000123);word(0x7c1f7c1f);word(0x03e003e0);}
  if(kind==4&&j==layers/2){word(0xe3000000|(20u<<10)|10u);word(0xe4000000|(200u<<10)|280u);}
 }
 if(kind==4){word(0xe3000000);word(0xe4000000|(239u<<10)|319u);}
 word(0xe6000000);send(1,0);
}
#ifndef R159_TEST_EMBEDDED
int main(int argc,char **argv){
 int smoke=argc==2&&!strcmp(argv[1],"--smoke");
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,nm,a) *(void**)(&p_##nm)=dlsym(lib,#nm);assert(p_##nm);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R159 pair batch",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 static const int layer_set[]={1,2,5,24,40};
 int cases=0;uint64_t on_l=0,on_g=0,off_l=0,off_g=0,b0=0,t0=0;
 for(int kind=0;kind<5;kind++)for(int color=0;color<2;color++)for(int blend=0;blend<4;blend++)for(int li=0;li<5;li++){
  int layers=layer_set[li],mask=(blend+li+kind)&3;
  if(smoke && (color!=1 || li!=(kind==0?3:2)))continue;
  if(kind==1&&layers<5)continue;
  glp_stop();rapid_setup(color,blend&1,mask);pb_scene(kind,blend,mask,layers);gpu_native_sync(h);snapshot(ref_frame,960,720);memcpy(ref_vram,h->vram,sizeof ref_vram);
  for(int batch=1;batch>=0;batch--){
   assert(glp_start(batch_resolve,current));glr_enable(1);glr_pair_batch_enable(batch);rapid_setup(color,blend&1,mask);assert(glr_active());
   uint64_t pb,pt;glr_pair_batch_stats(&pb,&pt);launches=groups=0;
   pb_scene(kind,blend,mask,layers);gpu_native_sync(h);snapshot(actual_frame,960,720);
   uint64_t pb2,pt2;glr_pair_batch_stats(&pb2,&pt2);
   if(memcmp(ref_frame,actual_frame,sizeof actual_frame)||memcmp(ref_vram,h->vram,sizeof ref_vram)){fprintf(stderr,"MISMATCH kind=%d color=%d blend=%d mask=%d layers=%d batch=%d\n",kind,color,blend,mask,layers,batch);return 1;}
   if(batch){on_l+=launches;on_g+=groups;b0+=pb2-pb;t0+=pt2-pt;}else{off_l+=launches;off_g+=groups;assert(pb2==pb);}
   glp_stop();
  }
  cases++;
 }
 printf("PASS %d cases x {software reference, GL batched, GL per-triangle}: identical full frame and native VRAM\n",cases);
 printf("batched: launches=%"PRIu64" workgroups=%"PRIu64" pair_batches=%"PRIu64" batched_triangles=%"PRIu64"\n",on_l,on_g,b0,t0);
 printf("per-triangle: launches=%"PRIu64" workgroups=%"PRIu64"\n",off_l,off_g);
 assert(b0>0&&t0>b0&&on_l<off_l);
 gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

#endif
