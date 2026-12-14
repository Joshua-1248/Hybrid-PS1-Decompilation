/* Real retail ECD packet writer and DMA. Hold the object and eye fixed,
 * vary pitch independently, and recover the 3D corners from packet tags. */
#define main r138_main
#include "test_r138_full_view.c"
#undef main
#include <math.h>
static int enhanced;
/* R144: enter the real ECD dispatcher (scratchpad stack) when selected. */
static int dispatch_entity;
static int sprite_w=32,sprite_h=32;
static void fixture(const char *exe,int x,int y,int z,int sn,int cs,int flip,int micro,int enabled,double q[4][3],unsigned *pixels){
 if(enhanced){gpu_window_release(h);gpu_color_release(h);}
 start(exe);pc_true_3d=enabled;if(micro)pc_options|=PC_MICRO_OPT;
 gpu_reset(h);for(int j=0;j<32;j++)for(int i=0;i<32;i++)h->vram[j*1024+640+i]=0x03e0;
 if(enhanced){pc_options|=PC_TRUE_COLOR;put(0x1f801814,0x08000001);put(0x1f801814,0x03000000);put(0x1f801814,0x07000000|(240u<<10));gpu_color_prepare(h);gpu_window_prepare(h,640,480);}
 put(0x1f801810,0xe3000000);put(0x1f801810,0xe4000000|319|(239<<10));
 unsigned p=0x80160020,ot=0x80161000,e=0x80162000,t=0x80101d90;
 put(0x8009e888,p);put(0x8009e860,p+256);put(0x8009e78c,ot);put(ot+128,0xffffff);
 put(e+8,65536);writemem(h,t+14,sprite_w,2);writemem(h,t+16,sprite_h,2);writemem(h,t+8,0x10a,2);writemem(h,0x80101005,96,1);
 h->gte_ctrl[0]=4096;h->gte_ctrl[2]=(uint16_t)cs|((uint32_t)(uint16_t)-sn<<16);h->gte_ctrl[3]=(uint32_t)(uint16_t)sn<<16;h->gte_ctrl[4]=cs;
 h->gte_ctrl[24]=160<<16;h->gte_ctrl[25]=120<<16;h->gte_ctrl[26]=256;
 writemem(h,e+0x14,x,2);writemem(h,e+0x16,z,2);writemem(h,e+0x18,y+sprite_h,2);
 h->r[4]=0;h->r[5]=0;h->r[6]=e;h->r[7]=0x200|(flip?0x2000:0);h->r[31]=RETURN_PC;h->pc=0x8002bae4;
 if(dispatch_entity){
  uint32_t d=0x80163000;put(e+4,dispatch_entity==2?0:0x80000000u);writemem(h,e+0x4c,0,2);put(0x8008e55c,d);
  if(dispatch_entity==2){put(e+0xc,0x80164000);writemem(h,0x80164000,0,2);}
  writemem(h,d,0x201|(flip?0x2000:0),2);writemem(h,d+2,0,2);
  h->r[4]=e;h->r[28]=0x8009d054;h->pc=0x8002ef20;
 }
 execute(h,0);if(h->stopped)fprintf(stderr,"dispatcher=%d stop=%s pc=%x sp=%x\n",dispatch_entity,h->reason,h->pc,h->r[29]);assert(!h->stopped&&h->pc==RETURN_PC);assert(h->r[29]==0x801ff000);uint32_t end=readmem(h,0x8009e888,4);
 if(end!=p+40&&(enabled||end!=p))fprintf(stderr,"dispatcher=%d end=%x expected=%x pitch=%d,%d\n",dispatch_entity,end,p+40,sn,cs);assert(end==p+40||(!enabled&&end==p));if(end==p){*pixels=0;return;}
 PCVertex header=pc_vertex_read(h,p,readmem(h,p,4));if((header.invz==PC_GEOMETRY_BILLBOARD_LINK)!=enabled)fprintf(stderr,"dispatcher=%d expected tag=%d got invz=%g\n",dispatch_entity,enabled,header.invz);assert((header.invz==PC_GEOMETRY_BILLBOARD_LINK)==enabled);
 if(enabled){
  double s=sn/4096.0,c=cs/4096.0,det=s*s+c*c;
  for(int i=0;i<4;i++){
   PCVertex v=pc_vertex_read(h,p+8+8*i,readmem(h,p+8+8*i,4));
   double xx,yy,zz;
   if(v.invz>0){zz=1/v.invz;xx=(v.x-160)*zz/256;yy=(v.y-120)*zz/256;}
   else{assert(v.invz>=PC_GEOMETRY_NEAR_Z_BASE-65535&&v.invz<=PC_GEOMETRY_NEAR_Z_BASE+1);zz=v.invz-PC_GEOMETRY_NEAR_Z_BASE;xx=(v.x-160*zz)/256;yy=(v.y-120*zz)/256;}
   q[i][0]=xx;q[i][1]=(c*yy+s*zz)/det;q[i][2]=(-s*yy+c*zz)/det;
  }
 }
 h->at=0;put(0x1f8010f0,0x800);put(0x1f801814,0x04000002);put(0x1f8010a0,p);put(0x1f8010a8,0x01000401);gpu_native_sync(h);assert(!h->stopped);
 *pixels=0;for(unsigned j=0;j<240;j++)for(unsigned i=0;i<320;i++)*pixels+=h->vram[j*1024+i]!=0;
}
/* R146 retains the rigid world-corner invariant with the sprite's
 * projected rectangle invariant. The inverse-pitch decode still checks
 * the original center. */
static void shape(double q[4][3],int x,int y,int z,int sn,int cs,int flip){
 double s=sn/4096.0,c=cs/4096.0,cy=c*y-s*z,cz=s*y+c*z;
 double center[3]={x,y,z};
 for(int j=0;j<3;j++)assert(fabs((q[0][j]+q[1][j]+q[2][j]+q[3][j])*.25-center[j])<.001);
 if(cz<1)return;
 double size=64*256/cz;
 for(int i=0;i<4;i++){
  double zz=s*q[i][1]+c*q[i][2];assert(fabs(zz-cz)<.01);
  double sx=160+256*q[i][0]/zz,sy=120+256*(c*q[i][1]-s*q[i][2])/zz;
  assert(fabs(sx-(160+256*x/cz+(((i&1)!=0)^flip?1:-1)*size/2))<.01);
  assert(fabs(sy-(120+256*cy/cz+(i&2?1:-1)*size/2))<.01);
 }
}
#ifndef R143_TEST_EMBEDDED
int main(int argc,char **argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h);
 const int positions[][3]={{40,60,150},{20,120,24},{-20,-120,24},{10,0,4},{0,120,0},{0,-120,0},{0,0,-120}};
 const int pitches[][2]={{-4096,0},{-3547,2048},{-2896,2896},{-2048,3547},{0,4096},{2048,3547},{2896,2896},{3547,2048},{4096,0}};
 unsigned cases=0,visible=0,hidden=0;
 for(int micro=0;micro<2;micro++)for(int flip=0;flip<2;flip++)for(unsigned k=0;k<sizeof positions/sizeof *positions;k++){
  int x=positions[k][0],y=positions[k][1],z=positions[k][2];double base[4][3],q[4][3];unsigned pixels;
  fixture(argv[1],x,y,z,0,4096,flip,micro,1,base,&pixels);shape(base,x,y,z,0,4096,flip);
  for(unsigned p=0;p<sizeof pitches/sizeof *pitches;p++){
   fixture(argv[1],x,y,z,pitches[p][0],pitches[p][1],flip,micro,1,q,&pixels);shape(q,x,y,z,pitches[p][0],pitches[p][1],flip);
   if(k==6&&p==4)assert(!pixels);if(k==4&&p==8)assert(pixels);if(k==5&&p==0)assert(pixels);
   cases++;if(pixels)visible++;else hidden++;
  }
 }
 for(int micro=0;micro<2;micro++){
  double q[4][3];unsigned pixels;fixture(argv[1],0,0,0,0,4096,0,micro,1,q,&pixels);assert(!pixels);
  fixture(argv[1],0,0,128,0,4096,0,micro,0,q,&pixels);assert(pixels);
 }
 printf("R146 center and projected rectangle: %u pitch/position/mirror/dispatch cases (%u visible, %u clipped); exact-eye and legacy cases PASS\n",cases,visible,hidden);free(h);
}
#endif
