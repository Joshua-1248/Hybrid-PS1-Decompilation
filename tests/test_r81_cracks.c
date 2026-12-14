#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
static unsigned count_native(uint16_t c){unsigned n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]==c;return n;}
static unsigned count_high(uint32_t c){assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);unsigned n=0;for(int i=0;i<width*height;i++)n+=(out[i]&0xffffff)==c;return n;}
static void dma(uint32_t a){h->at=0;w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);}
static void flat_quad(int vertical,int op,int variant){uint32_t a=0x160020,p=a+4;int gouraud=!!(op&16);h->at=0;
 int l=vertical?20:-600,r=vertical?100:600,t=vertical?-300:20,b=vertical?300:100;
 if(variant==2)l=-1024;if(variant==3)r=1448;
 for(int i=0;i<4;i++){if(i==0||gouraud){w(p,(i?0:((unsigned)op<<24))|0x00ff00);p+=4;}w(p,xy(i&1?r:l,i&2?b:t));p+=4;}
 h->at=variant==1?0:0x800325dc;w(a,((p-a-4)/4<<24)|0xffffff);h->at=0;if(variant==4)w(a,readmem(h,a,4));if(variant==5)h->vblanks+=4;dma(a);
}
/* The actual original black-quad emitter, with a nonblack background to
 * make recovered black coverage observable. No altered GP0 color. */
static void retail_black(int drop){const uint32_t a=0x80160020,ot=0x80161000,v=0x80162000;
 w(0x8009e888,a);w(0x8009e78c,ot);w(ot+128,0xffffff);
 for(int i=0;i<4;i++){w(v+i*8,xy(i&1?1200:-1200,i&2?200:40));w(v+i*8+4,512);}
 memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->gte_data,0,sizeof h->gte_data);memset(h->pc_sxy,0,sizeof h->pc_sxy);
 gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,26,1,256);
 h->pc=0x8003207c;h->r[4]=v;h->r[29]=0x801ff000;h->r[31]=RETURN_PC;h->limit=h->steps+100000;h->ldreg=0;execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC);h->at=0;
 assert(readmem(h,a,4)==0x05ffffff&&readmem(h,a+4,4)==0x28000000);
 if(pc_options&PC_GEOMETRY_CRACK_FIX)assert(pc_vertex_read(h,a,0x05ffffff).invz<0);
 if(drop)for(int i=0;i<4;i++){uint32_t p=a+8+4*i;w(p,readmem(h,p,4));assert(!pc_vertex_read(h,p,readmem(h,p,4)).invz);}dma(a);
}
#ifndef R81_BASELINE
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned cases=0;
 for(int vertical=0;vertical<2;vertical++)for(int high=0;high<2;high++)for(int rgb=0;rgb<2;rgb++)for(int fix=0;fix<2;fix++)for(int type=0;type<4;type++)for(int variant=0;variant<6;variant++){
  /* In the vertical cases the noncanonical right coordinate would make
   * only one triangle oversized horizontally; the vertical span itself
   * is always oversized. Both triangles must reject all unsafe vertices. */
  setup((high?PC_WINDOW_3D:0)|(rgb?PC_TRUE_COLOR:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),0);g0(0xe4000000|(239u<<10)|319u);
  flat_quad(vertical,(int[]){0x28,0x38,0x2a,0x3a}[type],variant);
  int expect=fix&&type<2&&variant==0;unsigned n=count_native(0x03e0);
  if(expect){assert(n>=(unsigned)(vertical?80*240:320*80));if(high)assert(count_high(0)<640*480);}
  else{assert(count_native(0)==320*240);if(high)assert(count_high(0)==640*480);}
  for(int y=0;y<240;y++)assert(!h->vram[y*1024+320]);cases++;
 }
 printf("%u flat/Gouraud oversized polygon cases PASS (horizontal/vertical, native/high, true color, fix-off, blended and unsafe provenance rejection)\n",cases);
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++){
  setup(PC_WINDOW_3D|PC_TRUE_COLOR|(micro?PC_MICRO_OPT:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),0);g0(0xe4000000|(239u<<10)|319u);g0(0x600000ff);g0(0);g0((240u<<16)|320u);
  assert(count_native(0x1f)==320*240&&count_high(0xff0000)==640*480);retail_black(1);
  unsigned n=count_native(0),hi=count_high(0);printf("JP 0x8003207c black room emitter, tags erased micro=%d fix=%d native=%u high=%u\n",micro,fix,n,hi);
  assert(fix?n>=320*80:n==0);assert(fix?hi>=640*160:hi==0);
 }
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;
}
#endif
