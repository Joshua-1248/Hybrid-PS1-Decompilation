/* R40 actual GP0 enhanced destination-dependent parity. Reuse the R37
 * SDL/OpenGL harness and CPU renderer; no game assets required. */
#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
int main(void){
 h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));
 SDL_Window*w=p_SDL_CreateWindow("R40 blend",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 enum {MAX_CASES=560};uint64_t ref[MAX_CASES],native[MAX_CASES];unsigned cases=0;
 for(int pass=0;pass<2;pass++){
  if(pass)assert(glp_start(resolve,current));
  cases=0;
  for(int color=0;color<2;color++)for(int semi=-1;semi<4;semi++)for(int mode=-1;mode<3;mode++)for(int raw=0;raw<=(mode>=0);raw++)for(int gouraud=0;gouraud<2;gouraud++)for(int mask=0;mask<4;mask++){
   if(semi<0&&mask<2)continue;
   setup(color?PC_TRUE_COLOR:0,960,720);
   /* Initial destination contains independently varied mask bits and RGB.
    * Repeat overlapping draws to exercise ordering and hot commits. */
   polygon(mode,raw,semi,gouraud,cases%2,mask,0,0);
   polygon(mode,raw,semi,gouraud,cases%2,mask,1,0);
   polygon(mode,raw,semi,gouraud,cases%2,mask,0,0);
   uint64_t f=snapshot(actual_frame,960,720),n=hash(h->vram,sizeof h->vram);assert(cases<MAX_CASES);
   if(!pass){ref[cases]=f;native[cases]=n;}else{if(f!=ref[cases]||n!=native[cases])fprintf(stderr,"mismatch case=%u color=%d mode=%d semi=%d raw=%d mask=%d gouraud=%d\n",cases,color,mode,semi,raw,mask,gouraud);assert(f==ref[cases]&&n==native[cases]);}cases++;
  }
  printf("%s: %u destination-dependent GP0 sequences PASS\n",pass?"GL":"CPU",cases);
 }
 uint64_t d,b,c,f,cc;glh_dest_stats(&d,&b,&c);glh_stats(NULL,NULL,&f,NULL);glh_span_stats(NULL,NULL,&cc);
 printf("blend/mask commits=%"PRIu64" destination_upload_bytes=%"PRIu64" oracle_checks=%"PRIu64" compact_checks=%"PRIu64" failures=%"PRIu64"\n",d,b,c,cc,f);/* The optional R44 layout has its own compact first-use oracle. */
 int schedule=!!(glh_policy_active()&GLH_POLICY_SCHEDULE);
 assert(cases==504&&d>500&&b&&c>100&&!f&&cc>=4&&cc<=(schedule?8:4));
 /* Separate exact mask-only and blend payload accounting, both color modes. */
 for(int color=0;color<2;color++){
  uint64_t bytes[2];
  for(int semi=0;semi<2;semi++){glp_stop();assert(glp_start(resolve,current));setup(color?PC_TRUE_COLOR:0,960,720);polygon(-1,0,semi?0:-1,0,0,2,0,0);glh_dest_stats(NULL,&bytes[semi],NULL);assert(bytes[semi]);}
  assert(bytes[0]==(((bytes[1]/4/(color?3u:2u)*(color?2u:3u))+31)/32)*4);assert(bytes[0]*20<bytes[1]);printf("mask-only upload color=%d bytes=%"PRIu64" versus blend snapshot=%"PRIu64" PASS\n",color,bytes[0],bytes[1]);
 }
 /* Exact CPU replay on corrupted destination-dependent first result. */
 glp_stop();setup(PC_TRUE_COLOR,960,720);polygon(2,0,2,1,1,3,0,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(resolve,current));setup(PC_TRUE_COLOR,960,720);malformed=1;polygon(2,0,2,1,1,3,0,0);snapshot(actual_frame,960,720);glh_stats(NULL,NULL,&f,NULL);assert(!malformed&&f==1&&!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("corrupted blend/mask readback: exact CPU fallback PASS");
 glp_stop();assert(!setenv("HYBRID_GL_ENHANCED_BLEND","0",1));assert(glp_start(resolve,current));setup(PC_TRUE_COLOR,960,720);polygon(2,0,2,1,1,3,0,0);snapshot(actual_frame,960,720);glh_dest_stats(&d,&b,&c);assert(!d&&!b&&!c&&!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));
 polygon(-1,0,-1,0,0,0,0,0);polygon(-1,0,-1,0,0,0,1,0);polygon(-1,0,-1,0,0,0,0,0);glh_stats(&d,&c,&f,NULL);assert(d&&c&&!f);puts("blend override preserves opaque OpenGL and exact CPU fallback PASS");unsetenv("HYBRID_GL_ENHANCED_BLEND");
 glp_stop();gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}
