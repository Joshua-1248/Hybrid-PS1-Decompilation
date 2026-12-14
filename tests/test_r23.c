#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include "controls.h"
#include "pc_menu.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
static H*h;
static void w(uint32_t a,uint32_t v){writemem(h,a,v,4);assert(!h->stopped);}
static void g0(uint32_t v){w(0x1f801810,v);}
static void g1(uint32_t v){w(0x1f801814,v);}
static uint32_t xy(int x,int y){return (uint16_t)x|((uint32_t)(uint16_t)y<<16);}
static void clear(void){gpu_reset(h);memset(h->vram,0,sizeof h->vram);g0(0xe3000000);g0(0xe407ffff);g1(0x03000000);g1(0x07000000|(240u<<10));}
static void window(void){pc_options=PC_WINDOW_3D;clear();gpu_window_prepare(h,512,480);g0(0x200000ff);g0(xy(0,0));g0(xy(4,0));g0(xy(0,4));uint32_t*out=calloc(512*480,4);assert(out);int x,y;assert(gpu_window_frame(h,out,&x,&y)&&x==512&&y==480);assert(h->vram[3]==31&&out[6]==0xff0000&&out[7]==0);g0(0x6000ff00);g0(xy(10,10));g0(0x00010001);gpu_window_frame(h,out,&x,&y);assert(out[20*512+20]==0xff00&&out[21*512+21]==0xff00);gpu_window_release(h);free(out);puts("window resolution: independent subpixel triangle coverage, 2D rectangle and exact output dimensions PASS");}
static void packet(int tagged,int shift){uint32_t a=0x160020;w(a,0x07ffffff);w(a+4,0x25000000);uint32_t raw[3]={xy(10,10),xy(110,10),xy(10,110)};for(int i=0;i<3;i++){uint32_t p=a+8+8*i;if(tagged){h->gte_data[12+i]=raw[i];h->pc_sxy[i]=(PCVertex){(i==1?110:10)+(shift?.75:0),i==2?110:10,i==1?.25:1,raw[i]};pc_store_sxy(h,p,12+i);assert(pc_vertex_read(h,p,raw[i]).invz>0);}else w(p,raw[i]);w(p+4,i==1?0x010a0064:i==2?0x6400:0);}w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);}
static void projection(void){pc_options=PC_NO_AFFINE;clear();for(int j=0;j<128;j++)for(int i=0;i<128;i++)h->vram[j*1024+640+i]=i<40?31:0x3e0;packet(0,0);assert(h->vram[10*1024+60]==0x3e0);packet(1,0);assert(h->vram[10*1024+60]==31&&h->pc_affine_triangles==1);pc_options=PC_NO_WARP;packet(1,1);assert(h->pc_precise_triangles==1);w(0x160028,xy(10,10));assert(!pc_vertex_read(h,0x160028,xy(10,10)).invz);memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,7,1,1000);gte_write(h,26,1,500);gte_write(h,0,0,xy(11,13));gte_cmd(h,0x80001);pc_store_sxy(h,0x160100,14);PCVertex v=pc_vertex_read(h,0x160100,gte_read(h,14,0));assert(v.invz>0&&v.x>5&&v.x<6&&v.y>6&&v.y<7);puts("GTE projection, RAM tag invalidation, DMA polygon metadata, perspective texture sampling and geometry precision PASS");}
/* Adjacent opaque triangles with a one-native-pixel gap. The conservative
 * coverage should close it at 2x, without modifying untagged or semi packets. */
static void seam_packet(int x,int right,int tagged,int semi){
 uint32_t a=0x160020;w(a,0x04ffffff);w(a+4,(semi?0x22000000:0x20000000)|0xff);
 uint32_t raw[3]={xy(x,10),xy(x,30),xy(right,20)};
 for(int i=0;i<3;i++){uint32_t p=a+8+4*i;if(tagged){h->gte_data[12+i]=raw[i];h->pc_sxy[i]=(PCVertex){i==2?right:x,i==0?10:i==1?30:20,1,raw[i]};pc_store_sxy(h,p,12+i);}else w(p,raw[i]);}
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
static void seams(void){
 uint32_t*out=calloc(512*480,4);assert(out);int x,y;
 for(int mode=0;mode<4;mode++){
  pc_options=PC_WINDOW_3D|(mode?PC_GEOMETRY_CRACK_FIX:0);clear();gpu_window_prepare(h,512,480);
  seam_packet(20,10,mode!=2,mode==3);seam_packet(21,31,mode!=2,mode==3);
  assert(gpu_window_frame(h,out,&x,&y)&&x==512&&y==480);
  assert((out[40*512+40]!=0)==(mode==1));assert((out[40*512+41]!=0)==(mode==1));
  assert(out[40*512+36]!=0&&out[40*512+45]!=0);gpu_window_release(h);
 }
 free(out);puts("Geometry crack fix: one-pixel seam closed, untagged/semitransparent coverage unchanged PASS");
}
static void controls(void){Controls c;controls_defaults(&c);PCMenu m={.open=1,.page=MENU_CONTROLS,.row=6};menu_nav(&m,&c,MENU_ACCEPT);assert(m.options&PC_MODERN);m.page=MENU_KEY;m.row=14;menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_KEY,5));assert(c.modern[0][14]==5&&c.binding[0][14]!=5);assert(pc_modern_pad((1u<<14)|(1u<<4)|(1u<<12))==0x10c0);pc_options=PC_MODERN;h->pc_modern_scope=1;h->at=0x80026000;writemem(h,0x8009e908,0x1234,2);assert(readmem(h,0x8009e908,2)==0x40);pc_options=0;assert(readmem(h,0x8009e908,2)==0x1234);h->pc_modern_scope=0;Controls d;char path[128];snprintf(path,sizeof path,"/tmp/hybrid-r23-%ld.cfg",(long)getpid());c.saved_options=PC_MODERN|PC_WINDOW_3D|PC_NO_AFFINE|PC_NO_WARP|PC_NO_TARGET_LOCK|PC_GEOMETRY_CRACK_FIX;assert(controls_save(&c,path)&&controls_load(&d,path)&&!memcmp(&c,&d,sizeof c));unlink(path);puts("Classic/Modern independent binding, persistent renderer options and native action mask override PASS");}
static void native(const char*exe){memset(h,0,sizeof *h);assert(load_exe(h,exe));h->limit=10000000;h->r[29]=0x801ff000;h->pc=0x80026884;h->r[28]=0x80100000;h->r[2]=0x80110000;pc_options=PC_NO_TARGET_LOCK;h->yield_at=1;execute(h,0);assert(!h->stopped&&!readmem(h,0x8010170c,4));h->yield_at=0;uint32_t a=0x800ee34c,b=a+124;w(a+4,0x18);w(b+4,0x18);writemem(h,a+0x1a,92,2);writemem(h,b+0x1a,20,2);writemem(h,a+0x48,100,2);writemem(h,b+0x48,100,2);assert(pc_enemy_candidate(h,a)&&!pc_enemy_candidate(h,b));h->kill_pending=1;pc_kill_enemies(h);if(h->stopped)fprintf(stderr,"enemy test: %s\n",h->reason);assert(!h->stopped&&!h->kill_pending&&(int16_t)readmem(h,a+0x48,2)<=0&&readmem(h,b+0x48,2)==100);/* Damage gates must not hide live enemies, and zero HP is not dead. */
 uint32_t cases[]={a+2*124,a+3*124,a+4*124,a+232*124};
 uint32_t flags[]={0x20000018u,0x80000008u,0x18u,0x18u};
 unsigned hp[]={100,100,0,32767};
 for(unsigned i=0;i<4;i++){w(cases[i]+4,flags[i]);writemem(h,cases[i]+0x1a,92+i,2);writemem(h,cases[i]+0x48,hp[i],2);assert(pc_enemy_candidate(h,cases[i]));}
 h->kill_pending=1;pc_kill_enemies(h);assert(!h->stopped&&!h->kill_pending);
 for(unsigned i=0;i<4;i++){assert((int16_t)readmem(h,cases[i]+0x48,2)<0);assert((readmem(h,cases[i]+4,4)&0x20000018u)==(flags[i]&0x20000018u));}
 assert(readmem(h,b+0x48,2)==100&&!pc_enemy_candidate(h,a));
 puts("native target lock suppression and hostile-only damage, dormant/protected/zero-health/final-slot enemies PASS");
 /* Execute the original movement tail, including vertical bounds and sector relinking. */
 const uint32_t player=0x800ee2d0u, secbase=0x801575a0u;
 h->exec_depth=0;h->yield_at=0;pc_options=PC_FULL_NOCLIP;
 w(0x8009e978,4);writemem(h,player+0x12,0,2);
 for(unsigned i=0;i<4;i++){writemem(h,secbase+i*104+0x20,1000,2);writemem(h,secbase+i*104+0x22,0,2);}
 writemem(h,player+0x56,20,2);writemem(h,player+0x18,100,2);w(player+0x34,100u<<16);w(player+0x40,100u<<16);
 uint32_t grid=0x800f8ff8+63*256+63*2;writemem(h,grid,1,2);writemem(h,0x800dbf8a,1,2);writemem(h,0x800dbf8c,0xffff,2);
 uint32_t s=secbase+104;int xx[4]={-100,-100,100,100},yy[4]={-100,100,-100,100};for(int i=0;i<4;i++){writemem(h,s+i*8,xx[i],2);writemem(h,s+i*8+4,yy[i],2);}
 /* Disconnected sector deliberately absent from the native grid. */
 for(int i=0;i<4;i++){writemem(h,secbase+208+i*8,xx[i]+6000,2);writemem(h,secbase+208+i*8+4,yy[i]-6000,2);}
 /* Additional disconnected sector near signed coordinate limits. */
 for(int i=0;i<4;i++){writemem(h,secbase+312+i*8,xx[i]-32000,2);writemem(h,secbase+312+i*8+4,yy[i]+32000,2);}
 w(secbase+0x60,player);w(player+0x20,0);
 int points[][2]={{1000,2000},{2000,3000},{2000,3000},{32760,-32760},{0,0},{-2000,-3000},{6000,-6000},{6100,-6000},{7000,-7000},{-32000,32000},{-31950,32050},{0,0}};
 int sectors[]={0,0,0,0,1,1,2,2,2,3,3,1};
 for(unsigned i=0;i<sizeof points/sizeof points[0];i++){
  int x=points[i][0],z=points[i][1];unsigned old=readmem(h,player+0x12,2);w(0x80156e90,0);
  h->pc=0x8002225c;h->r[31]=0x80027720;h->r[4]=player;h->r[5]=1;h->r[18]=player;h->r[19]=old;h->r[29]=0x801fef00;
  w(h->r[29]+0xcc,RETURN_PC);
  w(player+0x2c,(uint32_t)(uint16_t)x<<16);w(player+0x30,(uint32_t)(uint16_t)z<<16);
  writemem(h,player+0x14,x,2);writemem(h,player+0x16,z,2);
  execute(h,0);
  if(h->stopped)fprintf(stderr,"noclip tail point %u: %s\n",i,h->reason);
  assert(!h->stopped&&h->pc==RETURN_PC&&h->exec_depth==0);
  assert((int16_t)readmem(h,player+0x14,2)==x&&(int16_t)readmem(h,player+0x16,2)==z);
  assert((int16_t)readmem(h,player+0x3a,2)==x&&(int16_t)readmem(h,player+0x3e,2)==z);
  assert(readmem(h,player+0x12,2)==(unsigned)sectors[i]);
  assert(readmem(h,secbase+104*sectors[i]+0x60,4)==player);
  for(unsigned j=0;j<4;j++)if(j!=(unsigned)sectors[i])assert(!readmem(h,secbase+j*104+0x60,4));
  assert(readmem(h,0x8009e7b6,2)==(unsigned)sectors[i]);
  assert(readmem(h,0x80156e90,4)==(old!=(unsigned)sectors[i]));
  assert(readmem(h,0x8009e8c4,2)==(uint16_t)x&&readmem(h,0x8009e8ca,2)==(uint16_t)z);
 }
 h->exec_depth=1;h->pc=0x8002225c;h->r[31]=0x80027720;h->r[4]=a;assert(!pc_full_noclip(h));
 h->r[4]=player;h->r[31]=0x80022864;assert(!pc_full_noclip(h));
 h->r[31]=0x80027720;writemem(h,player+0x12,0xffff,2);assert(!pc_full_noclip(h));
 puts("full noclip: native movement tail, repeated void travel, stationary void, signed-coordinate edge, unindexed sector reentry, sector lists and camera publication PASS");}

int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof *h);assert(h);window();projection();seams();controls();native(argv[1]);free(h);return 0;}
