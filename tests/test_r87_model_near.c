/* Exercise the original model projection and face emitters, not synthetic
 * host-created camera tags. Baseline variant uses unmodified R86 objects. */
#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
#include "micro_dispatch.h"
#include "geometry_projection.h"
static const uint32_t scratch=0x1f800020u,packet=0x80160020u,verts=0x80162000u,ot=0x80161000u,sp=0x801ff000u;
static void block(int micro){assert((micro&&micro_dispatch(h))||aot_dispatch(h));assert(!h->stopped);}
static void draw(void){w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,packet);w(0x1f8010a8,0x01000401);}
static uint16_t fixture_tex=0x03e0;
static void prepare(int fix,int micro){setup(PC_WINDOW_3D|PC_TRUE_COLOR|(fix?PC_GEOMETRY_CRACK_FIX:0)|(micro?PC_MICRO_OPT:0),fixture_tex);g0(0xe4000000|(239u<<10)|319u);g0(0x60ffffff);g0(0);g0(xy(320,240));}

static void project_points(int micro,const int xyz[6][3]){
 h->at=0;h->r[11]=scratch;h->r[4]=scratch-12;h->r[3]=verts;h->r[29]=sp;w(sp+16,2);
 for(int i=0;i<6;i++){w(verts+8*i,xy(xyz[i][0],xyz[i][1]));w(verts+8*i+4,(uint16_t)xyz[i][2]);}
 memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->pc_sxy,0,sizeof h->pc_sxy);
 gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,24,1,160u<<16);gte_write(h,25,1,120u<<16);gte_write(h,26,1,256);
 h->pc=0x8002a52c;h->limit=h->steps+100000;h->ldreg=0;block(micro);assert(h->pc==0x8002a52c);block(micro);assert(h->pc==0x8002a578);
}
static void project_near(int micro,int pattern){
 const int xx[]={-80,80,-80,80,0,0},yy[]={-40,-40,40,40,0,0};
 const int dz[][6]={{-64,512,-64,512,512,512},{512,512,512,-64,512,512},{-64,-64,-64,-64,512,512},{512,512,512,512,512,512},{64,512,64,512,512,512},{0,512,0,512,512,512}};
 int xyz[6][3];for(int i=0;i<6;i++){xyz[i][0]=xx[i];xyz[i][1]=yy[i];xyz[i][2]=dz[pattern][i];}project_points(micro,xyz);
}
static void face(int micro,unsigned j){
 const uint32_t entries[]={0x8002a75c,0x8002a82c,0x8002a910,0x8002aab4,0x8002acc4,0x8002adbc,0x8002aed4,0x8002b0a8};
 h->at=0;w(0x8009e888,packet);w(0x8009e78c,ot);w(ot+128,0xffffff);
 for(unsigned i=0;i<8;i++)w(0x80163000+4*i,0);
 for(unsigned i=0;i<18;i++)w(0x80164000+4*i,0);
 h->r[9]=0x80163000;h->r[18]=0x80164000;h->r[24]=0x80164000;h->r[16]=0xff000000;h->r[15]=0xffffff;
 h->r[7]=0;h->r[6]=1;h->r[25]=2;h->r[17]=3;h->r[21]=0;h->r[20]=0x10a;
 h->pc=entries[j];h->ldreg=0;h->limit=h->steps+100000;
 for(int k=0;k<64&&h->pc!=0x8002b2e8;k++)block(micro);
 assert(h->pc==0x8002b2e8);h->at=0;
}
static unsigned changed_native(void){unsigned n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]!=0x7fff;return n;}
static unsigned changed_high(void){assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);unsigned n=0;for(int i=0;i<width*height;i++)n+=(out[i]&0xffffff)!=0xffffff;return n;}

#ifndef R87_CULL_FIXTURE
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned cases=0;
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++)for(int pattern=0;pattern<6;pattern++)for(unsigned j=0;j<8;j++){
  prepare(fix,micro);project_near(micro,pattern);face(micro,j);unsigned nv=3+(j&1),stride=(unsigned[]){4,4,8,8,8,8,12,12}[j];unsigned special=0;
  for(unsigned i=0;i<nv;i++){uint32_t raw=readmem(h,scratch+4*i,4),dst=packet+8+stride*i;assert(readmem(h,dst,4)==raw);PCVertex t=pc_vertex_read(h,dst,raw),s=pc_vertex_read(h,scratch+4*i,raw);assert(t.invz==s.invz&&t.x==s.x&&t.y==s.y);special+=pc_model_near_tag(t.invz);}
  draw();unsigned n=changed_native(),hi=changed_high();
  printf("micro=%d fix=%d pattern=%d face=%u special=%u pixels=%u/%u\n",micro,fix,pattern,j,special,n,hi);fflush(stdout);
#ifndef BASELINE
  static const unsigned expected[][4]={{1,0,1,0},{0,0,0,1},{1,1,1,1},{0,0,0,0},{1,0,1,0},{1,0,1,0}};
  unsigned e=0;for(unsigned i=0;i<nv;i++)e+=expected[pattern][i];assert(special==(fix?e:0));
  if(fix&&j==1&&pattern==0){assert(n>8000&&n<11000&&hi>32000&&hi<44000);assert(h->vram[120*1024+130]==0&&h->vram[120*1024+80]!=0&&h->vram[120*1024+220]!=0);}
  if(fix&&pattern==2)assert(!n&&!hi);
  if(fix&&pattern==0)assert(n==(j&1?9839:5387)&&hi==(j&1?39126:21340));
#else
  assert(!special);
#endif
  cases++;
 }
#ifndef BASELINE
 /* Actual GT3/GT4 semitransparency commands: only opaque texels may be
  * recovered. Texture zero and STP-marked texels must remain untouched. */
 for(int micro=0;micro<2;micro++)for(unsigned j=6;j<8;j++)for(int t=0;t<3;t++){
  fixture_tex=(uint16_t[]){0,0x83e0,0x03e0}[t];prepare(1,micro);project_near(micro,0);face(micro,j);draw();unsigned n=changed_native(),hi=changed_high();assert((n>0)==(t==2)&&(hi>0)==(t==2));
 }
 fixture_tex=0x03e0;puts("12 original GT3/GT4 texture-zero/STP/opaque cases PASS");
 /* Stale tags and overwritten packet words must not authorize clipping.
  * R87 falls back to the ordinary rasterizer in the absence of complete tags. */
 for(int micro=0;micro<2;micro++)for(int lose=0;lose<3;lose++){
  prepare(1,micro);project_near(micro,0);face(micro,1);
  if(lose==0)w(packet+8,readmem(h,packet+8,4));
  if(lose==1)w(packet,readmem(h,packet,4));
  if(lose==2)h->vblanks+=4;
  draw();assert(changed_native()!=9839);
 }
 puts("6 stale/incomplete model metadata cases PASS");
#endif
 printf("%u model near-plane emission cases complete\n",cases);gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}

#endif
