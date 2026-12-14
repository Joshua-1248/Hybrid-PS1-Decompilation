/* Real retail dispatcher: an off-axis sprite must keep the same projected
 * width/height aspect and camera-depth scaling. */
#define R143_TEST_EMBEDDED
#include "test_r143_billboard.c"
static void proportions(const double q[4][3],int x,int y,int z,int sn,int cs,int flip){
 double s=sn/4096.0,c=cs/4096.0,cy=c*y-s*z,cz=s*y+c*z;
 if(cz<1)return;
 double width=2*sprite_w*256/cz,height=2*sprite_h*256/cz;
 double sx[4],sy[4];
 for(int i=0;i<4;i++){
  double zz=s*q[i][1]+c*q[i][2];
  if(fabs(zz-cz)>.01){fprintf(stderr,"corner depth %.6f differs from center %.6f at %d,%d,%d pitch %d,%d\n",zz,cz,x,y,z,sn,cs);abort();}
  sx[i]=160+256*q[i][0]/zz;sy[i]=120+256*(c*q[i][1]-s*q[i][2])/zz;
 }
 for(int i=0;i<4;i++){
  double ex=160+256*x/cz+(((i&1)!=0)^flip?1:-1)*width/2;
  double ey=120+256*cy/cz+(i&2?1:-1)*height/2;
  assert(fabs(sx[i]-ex)<.01&&fabs(sy[i]-ey)<.01);
 }
}
int main(int argc,char **argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h);
 const int positions[][3]={{24,96,20},{-24,96,20},{48,96,4},{-48,96,4},{0,96,0},{1,96,-1},{-1,96,1},{24,-96,20},{-24,-96,20},{96,0,4},{-96,0,4},{0,0,128},{0,0,64},{0,0,-128},{20,20,1},{20,20,0},{20,20,-1}};
 const int pitches[][2]={{-4096,0},{-3784,1567},{-2896,2896},{-1567,3784},{0,4096},{1567,3784},{2896,2896},{3784,1567},{4096,0}};
 unsigned count=0,drawn=0;
 for(dispatch_entity=0;dispatch_entity<3;dispatch_entity++)for(int micro=0;micro<2;micro++)for(int flip=0;flip<2;flip++)for(unsigned i=0;i<sizeof positions/sizeof *positions;i++)for(unsigned p=0;p<sizeof pitches/sizeof *pitches;p++){
  int x=positions[i][0],y=positions[i][1],z=positions[i][2],sn=pitches[p][0],cs=pitches[p][1];double q[4][3];unsigned pixels;
  fixture(argv[1],x,y,z,sn,cs,flip,micro,1,q,&pixels);proportions(q,x,y,z,sn,cs,flip);
  if((sn*y+cs*z)/4096.0<1)assert(!pixels);count++;drawn+=!!pixels;
 }
 /* Include non-square pickups, with the same midpoint and depth scaling. */
 for(dispatch_entity=1;dispatch_entity<3;dispatch_entity++)for(int flip=0;flip<2;flip++)for(int aspect=0;aspect<2;aspect++){
  sprite_w=aspect?32:16;sprite_h=aspect?16:32;
  for(int k=0;k<4;k++)for(int p=5;p<9;p++){
   int x=positions[k][0],y=positions[k][1],z=positions[k][2],sn=pitches[p][0],cs=pitches[p][1];double q[4][3];unsigned pixels;
   fixture(argv[1],x,y,z,sn,cs,flip,1,1,q,&pixels);proportions(q,x,y,z,sn,cs,flip);count++;drawn+=!!pixels;
  }
 }
 printf("R146 %u real writer/dispatcher proportion cases PASS (%u visible)\n",count,drawn);free(h);return 0;}
