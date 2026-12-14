#define main old_crack_main
#include "test_r78_cracks.c"
#undef main
#include "micro_dispatch.h"
static const uint32_t p=0x80160020u,sp=0x801ff000u,ot=0x80161000u;
static void sh(uint32_t a,uint32_t v){writemem(h,a,v,2);assert(!h->stopped);}
static void prep(unsigned opts){setup(opts,0x03e0);h->irq_active=h->boot_phase=0;h->ldreg=0;h->r[7]=p;h->r[29]=sp;w(0x8009e888,p+40);w(0x8009e78c,ot);w(ot+0x80,0xffffff);w(p,0x09ffffff);w(p+4,0x2c808080);h->r[19]=0;h->r[22]=64;h->r[23]=64;w(0x80101d90,0);w(0x80101d94,0);w(0x80101d98,0x10a);w(0x80101d9c,0);}
static void project(int saturated){
 memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->gte_data,0,sizeof h->gte_data);memset(h->pc_sxy,0,sizeof h->pc_sxy);
 gte_write(h,0,1,4096);gte_write(h,2,1,4096);gte_write(h,4,1,4096);gte_write(h,26,1,256);
 for(int i=0;i<4;i++){int x=i&1?(saturated?2400:280):(saturated?-2400:40),y=i&2?200:40,z=512+(i&1)*64;gte_write(h,0,0,xy(x,y));gte_write(h,1,0,z);gte_cmd(h,0x80001);pc_store_sxy(h,sp+0x48+8*i,14);}
}
static unsigned emit(int micro){h->pc=0x8002cc00u;h->r[2]=0x10a;h->limit=h->steps+100000;h->ldreg=0;for(unsigned k=0;k<16&&h->pc!=0x8002cd34u;k++){assert((micro&&micro_dispatch(h))||aot_dispatch(h));assert(!h->stopped);}assert(h->pc==0x8002cd34u);h->at=0;assert(readmem(h,ot+0x80,4)==(p&0xffffff));unsigned tags=0;for(unsigned i=0;i<4;i++){uint32_t raw=readmem(h,sp+0x48+8*i,4),dst=p+8+8*i;assert(readmem(h,dst,4)==raw);PCVertex s=pc_vertex_read(h,sp+0x48+8*i,raw),d=pc_vertex_read(h,dst,raw);if(d.invz!=0){assert(d.invz==s.invz&&d.x==s.x&&d.y==s.y&&d.word==raw);tags++;}}return tags;}
#ifndef ECD_FIXTURE_ONLY
int main(void){h=calloc(1,sizeof*h);assert(h);unsigned lost=0,expected=0,cases=0;
 for(int micro=0;micro<2;micro++)for(unsigned mask=0;mask<8;mask++)for(int sat=0;sat<2;sat++){
  unsigned opts=(micro?PC_MICRO_OPT:0)|(mask&1?PC_GEOMETRY_CRACK_FIX:0)|(mask&2?PC_NO_WARP:0)|(mask&4?PC_NO_AFFINE:0);prep(opts);project(sat);unsigned want=0;for(int i=0;i<4;i++){uint32_t a=sp+0x48+8*i;want+=pc_vertex_read(h,a,readmem(h,a,4)).invz!=0;}
  unsigned got=emit(micro);assert(got<=want);lost+=want-got;expected+=want;cases++;
#ifndef BASELINE
  uint64_t oldwarp=h->pc_precise_triangles,oldaffine=h->pc_affine_triangles;
  w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,p);w(0x1f8010a8,0x01000401);
  if(!sat){assert(h->pc_precise_triangles-oldwarp==((mask&2)?2u:0u));assert(h->pc_affine_triangles-oldaffine==((mask&4)?2u:0u));}
#endif
 }
 printf("%u original ECD FT4 packet cases, %u eligible projected words, %u lost tags\n",cases,expected,lost);fflush(stdout);
#ifdef BASELINE
 assert(lost>0);
#else
 assert(expected>0&&!lost);
 /* Exact halfword completion: wrong source, altered first half, stale tag,
  * wrong allocator, wrong store, disabled options, IRQ, boot phase. */
 unsigned safety=0;for(unsigned i=0;i<4;i++)for(unsigned mode=0;mode<11;mode++){
  prep(PC_NO_WARP|PC_NO_AFFINE);project(0);uint32_t src=sp+0x48+8*i,dst=p+8+8*i,raw=readmem(h,src,4);
  assert(pc_vertex_read(h,src,raw).invz>0);sh(dst,raw^(mode==1?1:0));
  if(mode==2)w(src,raw);if(mode==3)h->vblanks+=4;if(mode==4)w(0x8009e888,p+44);if(mode==5)pc_options=0;if(mode==6)h->irq_active=1;if(mode==7)h->boot_phase=1;
  h->r[2]=(raw>>16)^(mode==8?1:0);h->at=(unsigned[]){0x8002cc1c,0x8002cc34,0x8002cc4c,0x8002cc64}[i]+(mode==9?4:0);
  sh(dst+2+(mode==10?8:0),raw>>16);uint32_t d=readmem(h,dst,4);assert((pc_vertex_read(h,dst,d).invz>0)==(mode==0));h->irq_active=h->boot_phase=0;safety++;
 }
 printf("%u exact-site copy safety cases PASS\n",safety);
#endif
 gpu_window_release(h);gpu_color_release(h);free(h);return 0;}

#endif
