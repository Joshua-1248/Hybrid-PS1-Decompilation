/* Reuse the R78 GP0/DMA setup and its original packet writer provenance fixture. */
#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
static void oversized(int vertical,int source,int tagged,int stale){
 uint32_t a=0x160020;h->at=0;
 int xs[]={vertical?20:-600,vertical?100:600,vertical?20:-600,vertical?100:600};
 int ys[]={vertical?-300:20,vertical?-300:20,vertical?300:100,vertical?300:100};
 for(int i=0;i<4;i++){
  uint32_t p=a+4+12*i;w(p,i?0x808080:0x3e808080);uint32_t raw=xy(xs[i],ys[i]);
  if(tagged){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){xs[i],ys[i],1,raw};pc_store_sxy(h,p+4,12);}else w(p+4,raw);
  w(p+8,(i==1?tpage<<16:i==0?clut<<16:0)|(unsigned[]){0,0x7f,0x7f00,0x7f7f}[i]);
 }
 h->at=source?0x80032d9c:0;w(a,0x0cffffff);h->at=0;
 if(stale)w(a,0x0cffffff);
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
static unsigned check_native(unsigned color){unsigned n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]==color;return n;}
static unsigned check_high(unsigned color){assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);unsigned n=0;for(int i=0;i<width*height;i++)n+=(out[i]&0xffffff)==color;return n;}
int main(void){h=calloc(1,sizeof *h);out=malloc(640*480*4);assert(h&&out);unsigned cases=0;
 for(int vertical=0;vertical<2;vertical++)for(int high=0;high<2;high++)for(int rgb=0;rgb<2;rgb++)for(int mode=0;mode<7;mode++){
  unsigned opts=(high?PC_WINDOW_3D:0)|(rgb?PC_TRUE_COLOR:0)|(mode?PC_GEOMETRY_CRACK_FIX:0);
  uint16_t tex=mode==5?0x83e0:mode==6?0:0x03e0;setup(opts,tex);g0(0xe4000000|(239u<<10)|319u);
  oversized(vertical,mode!=2,mode!=3,mode==4);
  unsigned n=check_native(0x03e0),expect=vertical?80*240:320*80;
  if(mode==1||mode==3){assert(n>=expect);assert(h->vram[50*1024+50]==0x03e0);if(high)assert(check_high(0)>0&&check_high(0)<640*480-expect*4+1);}
  else{assert(n==0&&check_native(0)==320*240);if(high)assert(check_high(0)==640*480);}
  for(int y=0;y<240;y++)assert(!h->vram[y*1024+320]);cases++;
 }
 printf("%u oversized horizontal/vertical 3E cases: authenticated projected or canonical integer opaque coverage restored, clipping, STP, zero and stale/unrelated rejection PASS\n",cases);
 /* Mixed texture: some texels are opaque, some STP, some zero. Only the
  * opaque region of a previously rejected primitive can be restored. */
 for(int rgb=0;rgb<2;rgb++){
  setup(PC_GEOMETRY_CRACK_FIX|PC_WINDOW_3D|(rgb?PC_TRUE_COLOR:0),0);g0(0xe4000000|(239u<<10)|319u);
  for(int y=0;y<128;y++)for(int x=0;x<128;x++)h->vram[y*1024+640+x]=y<40?0x03e0:y<80?0x83e0:0;
  oversized(0,1,1,0);assert(h->vram[30*1024+50]==0x03e0);assert(!h->vram[55*1024+50]&&!h->vram[85*1024+50]);
  assert(gpu_window_frame(h,out,&width,&height));assert(out[60*640+100]&&!out[110*640+100]&&!out[170*640+100]);
 }
 puts("Mixed opaque/STP/transparent texture: only opaque region recovered on native and enhanced surfaces PASS");
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++){
  setup(PC_WINDOW_3D|(micro?PC_MICRO_OPT:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),0x03e0);
  g0(0xe4000000|(239u<<10)|319u);
  retail_quad(-600,600,0);unsigned n=320u*240u-check_native(0),black=check_high(0);
  printf("Retail 0x80032610 oversized room quad: micro=%d fix=%d native nonblack=%u high nonblack=%u\n",micro,fix,n,640u*480u-black);
  assert(fix?n>=320u*80u:n==0);assert(fix?black<640u*480u:black==640u*480u);
 }
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}
