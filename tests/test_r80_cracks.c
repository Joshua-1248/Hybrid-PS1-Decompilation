#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
static unsigned check_native(unsigned color){unsigned n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]==color;return n;}
static unsigned check_high(unsigned color){assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);unsigned n=0;for(int i=0;i<width*height;i++)n+=(out[i]&0xffffff)==color;return n;}
/* Untagged original packet coordinates are usable only when canonical and
 * away from GTE saturation. Retain the original rejection for ambiguous data. */
static void raw_quad(int left,int right,int top,int bottom,int tagmask,int known,int stale){
 uint32_t a=0x160020;h->at=0;
 for(int i=0;i<4;i++){
  uint32_t p=a+4+12*i;w(p,i?0x808080:0x3e808080);
  uint32_t raw=xy(i&1?right:left,i&2?bottom:top);
  if(tagmask&(1<<i)){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){i&1?right:left,i&2?bottom:top,1,raw};pc_store_sxy(h,p+4,12);}else w(p+4,raw);
  w(p+8,(i==1?tpage<<16:i==0?clut<<16:0)|(unsigned[]){0,0x7f,0x7f00,0x7f7f}[i]);
 }
 h->at=known?0x80032d9c:0;w(a,0x0cffffff);h->at=0;if(stale)w(a,0x0cffffff);
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
int main(void){h=calloc(1,sizeof *h);out=malloc(640*480*4);assert(h&&out);unsigned cases=0;
 for(int high=0;high<2;high++)for(int rgb=0;rgb<2;rgb++)for(int fix=0;fix<2;fix++)for(int tag=0;tag<2;tag++)for(int tex=0;tex<3;tex++)for(int mode=0;mode<6;mode++){
  setup((high?PC_WINDOW_3D:0)|(rgb?PC_TRUE_COLOR:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),(uint16_t[]){0x03e0,0x83e0,0}[tex]);g0(0xe4000000|(239u<<10)|319u);
  int left=mode==1?-1024:mode==3?1448:-600,right=mode==2?1023:600;
  raw_quad(left,right,20,100,tag?1:0,mode!=4,mode==5);
  int expect=fix&&tex==0&&mode==0;
  if(expect){assert(check_native(0x03e0)>=320u*80u);if(high)assert(check_high(0)<640u*480u);}
  else {assert(check_native(0)==320u*240u);if(high)assert(check_high(0)==640u*480u);}
  cases++;
 }
 printf("%u canonical/partial, saturated, noncanonical, stale, unrelated and transparent oversized cases PASS\n",cases);
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++){
  setup(PC_WINDOW_3D|(micro?PC_MICRO_OPT:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),0x03e0);g0(0xe4000000|(239u<<10)|319u);
  retail_quad(-600,600,1);unsigned n=320u*240u-check_native(0),hn=640u*480u-check_high(0);
  printf("JP original room emitter, SXY tags erased, micro=%d fix=%d: native=%u high=%u\n",micro,fix,n,hn);
  assert(fix?n>=320u*80u:n==0);assert(fix?hn>=320u*80u*4:hn==0);
 }
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;
}
