#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
#include "geometry_projection.h"
static unsigned count_native(uint16_t c){unsigned n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]==c;return n;}
static unsigned count_high(uint32_t c){assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);unsigned n=0;for(int i=0;i<width*height;i++)n+=(out[i]&0xffffff)==c;return n;}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++)for(int tex=0;tex<3;tex++){
  setup(PC_WINDOW_3D|PC_TRUE_COLOR|(micro?PC_MICRO_OPT:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),(uint16_t[]){0x03e0,0x83e0,0}[tex]);g0(0xe4000000|(239u<<10)|319u);
  retail_quad(-1200,1200,0);
  unsigned n=count_native(0),hi=count_high(0);
  printf("retail saturated quad micro=%d fix=%d tex=%d drawn=%u/%u tags:",micro,fix,tex,320*240-n,640*480-hi);
  for(int i=0;i<4;i++){uint32_t a=0x80160028+12*i;PCVertex v=pc_vertex_read(h,a,readmem(h,a,4));printf(" %.0f/%.0f/%.4f",v.x,v.y,v.invz);}puts("");
#ifdef R82_BASELINE
  assert(n==320*240&&hi==640*480);
#else
  assert((fix&&tex==0)?(n==320*240-26240&&hi==640*480-104960):(n==320*240&&hi==640*480));
#endif
 }
#ifndef R82_BASELINE
 /* Verify metadata never changes actual GTE state, and excludes near-plane
  * divide saturation, behind-camera and excessively large projections. */
 unsigned cases=0;
 for(int axis=0;axis<2;axis++)for(int sign=-1;sign<=1;sign+=2)for(int depth=0;depth<5;depth++)for(int option=0;option<2;option++){
  const int z=(int[]){512,32,-512,512,512}[depth];
  int pos=sign*(depth==3?20000:depth==4?400:2400);
  setup(option?PC_GEOMETRY_CRACK_FIX:0,0);
  memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->pc_sxy,0,sizeof h->pc_sxy);
  gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,26,1,256);
  gte_write(h,0,0,xy(axis?0:pos,axis?pos:0));gte_write(h,1,0,(uint16_t)z);
  H *b=malloc(sizeof *b);assert(b);memcpy(b,h,sizeof *b);
  gte_cmd(h,0x01880001u);unsigned opts=pc_options;pc_options=0;gte_cmd(b,0x01880001u);pc_options=opts;
  assert(!memcmp(h->gte_data,b->gte_data,sizeof h->gte_data)&&!memcmp(h->gte_ctrl,b->gte_ctrl,sizeof h->gte_ctrl));free(b);
  PCVertex v=h->pc_sxy[2];assert((v.invz==PC_GEOMETRY_SATURATED)==(option&&depth==0));
  if(v.invz==PC_GEOMETRY_SATURATED){assert((axis?v.y:v.x)==pos/2);w(0x80160020,0);pc_store_sxy(h,0x80160020,14);assert(pc_vertex_read(h,0x80160020,v.word).invz==PC_GEOMETRY_SATURATED);w(0x80160020,v.word);assert(pc_vertex_read(h,0x80160020,v.word).invz==0);}
  cases++;
 }
 printf("%u GTE projection metadata tests: register/FLAG parity, near-plane, negative depth, bound and overwrite rejection PASS\n",cases);
#endif
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;
}
