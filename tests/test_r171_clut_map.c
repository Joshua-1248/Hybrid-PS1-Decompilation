/* Production DMA CPU-oracle comparison for alternating indexed palettes. */
#define R111_TEST_EMBEDDED
#include "test_r111_texture_scope.c"
#undef R111_TEST_EMBEDDED
static const unsigned pxs[]={1008,320,576,832,64,0,16,32,48,256,512,768};
static const unsigned cols[]={0x001f,0x03e0,0x7c00,0x03ff,0x7fe0,0x1234,0x2345,0x3456,0x4567,0x5678,0x6789,0x789a};
static void multi_sample(int mode,unsigned pal,int x,int y){
 unsigned tp=15|16|(mode<<7),clut=((480u+pal)<<6)|(pxs[pal]/16);
 word(0x25808080);word(xy(x,y));word((clut<<16)|0x0280);word(xy(x+12,y));word((tp<<16)|0x0280);word(xy(x,y+12));word(0x0280);
}
static void multi_run(int mode,int linked,int color,int gl,unsigned count){
 setup((color?PC_TRUE_COLOR:0)|PC_NO_AFFINE|PC_NO_WARP,960,720);
 unsigned tx=(960+(mode==0?32:64))&1023,idx=mode==0?7:40;
 h->vram[258*1024+tx]=idx;
 for(unsigned j=0;j<count;j++)h->vram[(480+j)*1024+((pxs[j]+idx)&1023)]=cols[j];
 n=0;word(0xe2000000);word(0xe6000000);
 for(unsigned round=0;round<3;round++)for(unsigned j=0;j<count;j++)multi_sample(mode,j,10+j*20,10+round*20);
 /* GP0 upload invalidates all proofs for the modified band, not only the last key. */
 upload((pxs[0]+idx)&1023,480,0x7fff);
 for(unsigned j=0;j<count;j++)multi_sample(mode,j,10+j*20,80);
 send(linked,0);gpu_native_sync(h);
 for(unsigned round=0;round<3;round++)for(unsigned j=0;j<count;j++)assert(h->vram[(12+round*20)*1024+12+j*20]==cols[j]);
 for(unsigned j=0;j<count;j++)assert(h->vram[82*1024+12+j*20]==(j?cols[j]:0x7fff));
 /* Out-of-band host writes between DMA calls must invalidate the proof scope. */
 h->vram[481*1024+((pxs[1]+idx)&1023)]=0x4210;
 n=0;for(unsigned j=0;j<count;j++)multi_sample(mode,j,10+j*20,100);send(linked,0);gpu_native_sync(h);
 assert(h->vram[102*1024+32]==0x4210);
 if(!gl){snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);return;}
 snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R171 multi-palette proofs",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 setenv("HYBRID_GL_TEXTURE_NARROW","1",1);setenv("HYBRID_GL_TEXTURE_SCOPE","1",1);setenv("HYBRID_GL_TILE_BATCH","0",1);setenv("HYBRID_GL_CLUT_CACHE","1",1);setenv("HYBRID_GL_CLUT_FOUR","1",1);
 for(int mode=0;mode<2;mode++)for(int linked=0;linked<2;linked++)for(int color=0;color<2;color++)for(unsigned ci=0;ci<4;ci++){
  unsigned count=(unsigned[]){4,5,8,12}[ci];
  glp_stop();multi_run(mode,linked,color,0,count);uint64_t c[2],s[2],i[2];
  for(int pass=0;pass<2;pass++){setenv("HYBRID_GL_CLUT_SINGLE","0",1);setenv("HYBRID_GL_CLUT_FOUR",pass?"0":"1",1);assert(glp_start(count_resolve,current));glr_enable(1);multi_run(mode,linked,color,1,count);glr_texture_scope_stats(c+pass,s+pass,i+pass);glp_stop();}
  assert(i[0]==i[1]);assert(c[0]>=c[1]&&s[1]>=s[0]);assert(c[0]-c[1]==s[1]-s[0]);if(count>4)assert(c[0]>c[1]);else assert(c[0]==c[1]);
  printf("R171 mode=%d linked=%d color=%d palettes=%u compared_before=%"PRIu64" after=%"PRIu64" saved=%"PRIu64" PASS\n",mode,linked,color,count,c[0],c[1],c[0]-c[1]);fflush(stdout);
 }
 gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R171 32 production DMA multi-palette A/B cases PASS");return 0;
}
