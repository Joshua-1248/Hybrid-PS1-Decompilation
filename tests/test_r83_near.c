#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
#include "geometry_projection.h"
/* Real original room leaf rejection, with its exact reservation and DMA2
 * ordering-table path. Camera-space rectangle spans from behind to in front.
 * Verify that rejected original packets stay absent with the option off,
 * and only fully opaque texels appear when the option is on. */
static unsigned count_drawn(void){unsigned n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]!=0;return n;}
static void draw_case(int micro,int fix,int pattern,int tex,int lose,int *emitted,unsigned *pixels,unsigned *highpixels){
 setup(PC_WINDOW_3D|PC_TRUE_COLOR|(micro?PC_MICRO_OPT:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),(uint16_t[]){0x03e0,0x83e0,0,0x03e0}[tex]);g0(0xe4000000|(239u<<10)|319u);
 const uint32_t a=0x80160020,ot=0x80161000,verts=0x80162000,uv=0x80162100;
 if(tex==3)for(int y=0;y<128;y++)for(int x=32;x<128;x++)h->vram[y*1024+640+x]=0x801f;
 h->at=0;w(0x8009e888,a);w(0x8009e78c,ot);w(ot+0x80,0x00ffffff);w(0x8009e84c,0x3e808080);w(uv,tex==3?0x40400000u:0);
 h->r[28]=0x80100000;writemem(h,h->r[28]+0x191c,0x010a,2);writemem(h,0x8009e972,0,2);
 const int x[]={-80,80,-80,80},y[]={-40,-40,40,40};
 const int depths[][4]={{-64,512,-64,512},{512,512,512,-64},{-64,-64,-64,512},{-64,-64,-64,-64},{512,512,512,512},{512,-64,512,-64}};
 for(int i=0;i<4;i++){w(verts+8*i,xy(x[i],y[i]));w(verts+8*i+4,(uint16_t)depths[pattern][i]);}
 memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->pc_sxy,0,sizeof h->pc_sxy);
 gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,24,1,160u<<16);gte_write(h,25,1,120u<<16);gte_write(h,26,1,256);
 h->pc=0x80032610;h->r[4]=verts;h->r[5]=2;h->r[6]=uv;h->r[29]=0x801ff000;h->r[31]=RETURN_PC;h->limit=h->steps+100000;h->ldreg=0;execute(h,0);
 if(h->stopped)fprintf(stderr,"retail emit: %s\n",h->reason);
 assert(!h->stopped&&h->pc==RETURN_PC);
 h->at=0;*emitted=readmem(h,ot+128,4)==(a&0xffffff);if(*emitted){
  assert(readmem(h,0x8009e888,4)==a+52);
  if(pattern!=4){assert(fix);assert(pc_vertex_read(h,a,readmem(h,a,4)).invz==PC_GEOMETRY_NEAR_LINK);for(int i=0;i<4;i++)assert(readmem(h,a+8+12*i,4)==0);}
  if(lose==1)w(a+8,readmem(h,a+8,4));
  if(lose==2)w(a,readmem(h,a,4));
  if(lose==3)pc_options&=~PC_GEOMETRY_CRACK_FIX;
  w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
 }
 *pixels=count_drawn();assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);*highpixels=0;for(int i=0;i<width*height;i++)*highpixels+=(out[i]&0xffffff)!=0;
}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned cases=0;for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++)for(int pattern=0;pattern<6;pattern++)for(int tex=0;tex<3;tex++){
 int emitted;unsigned n,hi;draw_case(micro,fix,pattern,tex,0,&emitted,&n,&hi);
 printf("micro=%d fix=%d pattern=%d tex=%d emitted=%d native=%u high=%u\n",micro,fix,pattern,tex,emitted,n,hi);fflush(stdout);
 if(pattern==4){assert(emitted);assert(tex==0?n>0&&hi>0:tex==2?!n&&!hi:n>0&&hi>0);}else if(pattern==3||!fix){assert(!emitted&&!n&&!hi);}else{assert(emitted);assert(tex==0?n>0&&hi>0:!n&&!hi);}cases++;
 }
 for(int lose=1;lose<=3;lose++){int e;unsigned n,hi;draw_case(0,1,0,0,lose,&e,&n,&hi);assert(e&&!n&&!hi);cases++;}
 for(int micro=0;micro<2;micro++){
  int e;unsigned n,hi;draw_case(micro,1,0,0,0,&e,&n,&hi);
  assert(e&&n>8000&&n<11000&&hi>32000&&hi<44000);
  assert(h->vram[120*1024+130]!=0&&h->vram[120*1024+80]==0&&h->vram[120*1024+220]==0);
  draw_case(micro,1,0,3,0,&e,&n,&hi);assert(e&&n>0&&hi>0&&n<9000);
  for(int y=0;y<240;y++)for(int x=0;x<320;x++)assert(!(h->vram[y*1024+x]&31));
  for(int i=0;i<width*height;i++)assert(!(out[i]&0xff0000));
  cases+=2;
 }
 printf("%u near-plane original-emitter cases PASS (including mixed texels and analytical bounds)\n",cases);gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}
