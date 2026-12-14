#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
#include "micro_dispatch.h"
#include "geometry_projection.h"
static const uint32_t scratch=0x1f800020u,packet=0x80160020u,verts=0x80162000u,ot=0x80161000u,sp=0x801ff000u;
static void block(int micro){assert((micro&&micro_dispatch(h))||aot_dispatch(h));assert(!h->stopped);}
static void project(int micro,int saturated){
 h->at=0;h->r[11]=scratch;h->r[4]=scratch-12;h->r[3]=verts;h->r[29]=sp;w(sp+16,2);
 for(int i=0;i<6;i++){int x=(i&1)?(saturated?2400:400):(saturated?-2400:40),y=i>=2?200:40;w(verts+8*i,xy(x,y));w(verts+8*i+4,512);}
 memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->pc_sxy,0,sizeof h->pc_sxy);
 gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,26,1,256);
 h->pc=0x8002a52c;h->limit=h->steps+100000;h->ldreg=0;block(micro);assert(h->pc==0x8002a52c);block(micro);assert(h->pc==0x8002a578);
}
static void flat_quad(int micro){
 h->at=0;w(0x8009e888,packet);w(0x8009e78c,ot);w(ot+128,0xffffff);w(0x8016300c,0);w(0x80164000,0);w(0x80164004,0);
 h->r[9]=0x80163000;h->r[18]=0x80164000;h->r[16]=0xff000000;h->r[15]=0xffffff;
 h->r[7]=0;h->r[6]=1;h->r[25]=2;h->r[17]=3;h->pc=0x8002a82c;h->limit=h->steps+100000;h->ldreg=0;block(micro);assert(h->pc==0x8002b2e8);
 h->at=0;assert(readmem(h,packet,4)==0x05ffffff&&readmem(h,packet+4,4)==0x28000000&&readmem(h,ot+128,4)==(packet&0xffffff));
}
static unsigned count_black(void){unsigned n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]==0;return n;}
static unsigned count_high(void){assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);unsigned n=0;for(int i=0;i<width*height;i++)n+=(out[i]&0xffffff)==0;return n;}
static void draw(void){w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,packet);w(0x1f8010a8,0x01000401);}
static void prepare(int fix,int micro){setup(PC_WINDOW_3D|PC_TRUE_COLOR|(fix?PC_GEOMETRY_CRACK_FIX:0)|(micro?PC_MICRO_OPT:0),0);g0(0xe4000000|(239u<<10)|319u);g0(0x60ffffff);g0(0);g0(xy(320,240));}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++)for(int saturated=0;saturated<2;saturated++){
  prepare(fix,micro);project(micro,saturated);flat_quad(micro);unsigned tags=0;
  for(int i=0;i<4;i++){uint32_t raw=readmem(h,scratch+4*i,4);assert(readmem(h,packet+8+4*i,4)==raw);PCVertex s=pc_vertex_read(h,scratch+4*i,raw),d=pc_vertex_read(h,packet+8+4*i,raw);assert(s.invz==d.invz&&s.x==d.x&&s.y==d.y);tags+=d.invz!=0;}
  draw();unsigned n=count_black(),hi=count_high();printf("original model projection + F4 writer micro=%d fix=%d saturated=%d tags=%u pixels=%u/%u\n",micro,fix,saturated,tags,n,hi);fflush(stdout);
#ifndef BASELINE
  assert(tags==(fix?4:0));if(saturated)assert(fix?(n>25000&&hi>100000):(!n&&!hi));else assert(n>14000&&hi>55000);
#else
  assert(!tags);if(saturated)assert(!n&&!hi);
#endif
 }
#ifndef BASELINE
 /* Execute the eight original face emitters with a common valid fixture.
  * This checks the mapped register lifetimes, not just synthetic stores. */
 const uint32_t entries[]={0x8002a75c,0x8002a82c,0x8002a910,0x8002aab4,0x8002acc4,0x8002adbc,0x8002aed4,0x8002b0a8};
 unsigned emitted=0;
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++)for(unsigned j=0;j<8;j++){
  prepare(fix,micro);project(micro,1);h->at=0;
  w(0x8009e888,packet);w(0x8009e78c,ot);w(ot+128,0xffffff);
  for(unsigned i=0;i<8;i++)w(0x80163000+4*i,0);
  for(unsigned i=0;i<18;i++)w(0x80164000+4*i,0);
  h->r[9]=0x80163000;h->r[18]=0x80164000;h->r[24]=0x80164000;h->r[16]=0xff000000;h->r[15]=0xffffff;
  h->r[7]=0;h->r[6]=1;h->r[25]=2;h->r[17]=3;h->r[21]=0;h->r[20]=0x10a;
  h->pc=entries[j];h->ldreg=0;h->limit=h->steps+100000;
  for(int k=0;k<64&&h->pc!=0x8002b2e8;k++)block(micro);
  assert(h->pc==0x8002b2e8);h->at=0;
  unsigned n=3+(j&1),stride=(unsigned[]){4,4,8,8,8,8,12,12}[j];
  for(unsigned i=0;i<n;i++){uint32_t raw=readmem(h,scratch+4*i,4),dst=packet+8+stride*i;
   assert(readmem(h,dst,4)==raw);PCVertex t=pc_vertex_read(h,dst,raw);if(t.invz!=(fix?PC_GEOMETRY_SATURATED:0)){fprintf(stderr,"face j=%u i=%u micro=%d fix=%d tag=%g\n",j,i,micro,fix,t.invz);abort();}}
  emitted++;
 }
 printf("%u original F3/F4/G3/G4/FT3/FT4/GT3/GT4 face emissions preserve packet coordinates and correct tags\n",emitted);
 /* Every authenticated copy site, with source selection by the live original
  * index/pointer. Identical raw coordinates at different depths must not alias. */
 static const unsigned rows[][5]={
 {0x8002a7ec,7,4,8,1},{0x8002a800,6,4,12,1},{0x8002a814,25,4,16,1},
 {0x8002a8bc,7,4,8,1},{0x8002a8d0,6,4,12,1},{0x8002a8e4,25,4,16,1},{0x8002a8f8,17,4,20,1},
 {0x8002aa88,7,5,8,0},{0x8002aa94,6,5,16,0},{0x8002aaa0,4,5,24,0},
 {0x8002ac8c,8,5,8,0},{0x8002ac98,7,5,16,0},{0x8002aca4,6,5,24,0},{0x8002acb0,4,5,32,0},
 {0x8002ad54,7,4,8,1},{0x8002ad68,6,4,16,1},{0x8002ad7c,25,4,24,1},
 {0x8002ae4c,7,4,8,1},{0x8002ae60,6,4,16,1},{0x8002ae74,25,4,24,1},{0x8002ae88,17,4,32,1},
 {0x8002b07c,7,4,8,0},{0x8002b088,6,4,20,0},{0x8002b094,5,4,32,0},
 {0x8002b2b8,8,5,8,0},{0x8002b2c4,7,5,20,0},{0x8002b2d0,6,5,32,0},{0x8002b2dc,4,5,44,0}};
 unsigned cases=0;
 for(unsigned k=0;k<sizeof rows/sizeof*rows;k++)for(unsigned mode=0;mode<9;mode++){
  prepare(1,0);h->r[11]=scratch;h->r[4]=scratch;
  uint32_t raw=xy(40,40);for(unsigned i=0;i<2;i++){h->gte_data[12+i]=raw;h->pc_sxy[i]=(PCVertex){40,40,1.0/(i+1),raw};h->at=0x8002a558+4*i;pc_store_sxy(h,scratch+4*i,12+i);}
  uint32_t dest=packet+rows[k][3];h->r[rows[k][2]]=packet;h->r[rows[k][1]]=rows[k][4]?1:scratch+4;h->r[2]=raw;
  if(mode==1){h->at=0;w(scratch+4,raw);} /* overwritten */
  if(mode==2)h->vblanks+=4; /* stale */
  if(mode==3)pc_options=0;
  if(mode==4)h->r[11]=scratch+4;
  if(mode==5)h->irq_active=1;
  if(mode==6){h->r[2]=raw^1;raw^=1;}
  if(mode==7)dest+=4;
  h->at=rows[k][0]+(mode==8?4:0);w(dest,raw);PCVertex d=pc_vertex_read(h,dest,raw);assert(d.invz==(mode==0?0.5:0));h->irq_active=0;cases++;
 }
 printf("%u exact-site model copy checks: raw-word identity, freshness, option, source/destination, IRQ and unrelated writer rejection PASS\n",cases);
 prepare(1,0);project(0,0);uint32_t raw=readmem(h,scratch+16,4);assert(pc_vertex_read(h,scratch+16,raw).invz>0);h->r[4]=scratch;h->at=0x8002a558;pc_store_sxy(h,scratch,12);assert(!pc_vertex_read(h,scratch+16,raw).invz);puts("new model clears stale tail tags PASS");
#endif
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}
