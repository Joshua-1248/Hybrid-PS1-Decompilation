/* Actual retail writer and both dispatcher routes: flat-plane translation
 * at either pole must not change projected sprite dimensions. */
#define R143_TEST_EMBEDDED
#include "test_r143_billboard.c"
static void measure(const double q[4][3],int sn,int cs,double *w,double *hgt){
 double s=sn/4096.0,c=cs/4096.0,sx[4],sy[4];
 for(int i=0;i<4;i++){
  double z=s*q[i][1]+c*q[i][2];assert(z>=1);
  sx[i]=256*q[i][0]/z;sy[i]=256*(c*q[i][1]-s*q[i][2])/z;
 }
 *w=fabs(sx[1]-sx[0]);*hgt=fabs(sy[2]-sy[0]);
 assert(fabs(sy[1]-sy[0])<.001&&fabs(sx[2]-sx[0])<.001);
}
static void check(const char*exe,int x,int y,int z,int sn,int cs,int flip,int micro){
 double q[4][3],w,ht;unsigned pixels;
 fixture(exe,x,y,z,sn,cs,flip,micro,1,q,&pixels);
 measure(q,sn,cs,&w,&ht);
 double depth=(sn*y+cs*z)/4096.0;
 double ew=2*sprite_w*256/depth,eh=2*sprite_h*256/depth;
 if(fabs(w-ew)>.01||fabs(ht-eh)>.01){fprintf(stderr,"position %d,%d,%d pitch %d,%d route %d: width %.6f expected %.6f; height %.6f expected %.6f\n",x,y,z,sn,cs,dispatch_entity,w,ew,ht,eh);exit(1);}
}
int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h);unsigned n=0;
 const int direction[][2]={{0,0},{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
 for(dispatch_entity=0;dispatch_entity<3;dispatch_entity++)for(int micro=0;micro<2;micro++)for(int flip=0;flip<2;flip++)for(int aspect=0;aspect<2;aspect++){
  sprite_w=aspect?16:32;sprite_h=32;
  for(int pole=-1;pole<=1;pole+=2)for(int depth=64;depth<=128;depth+=64)for(unsigned d=0;d<sizeof direction/sizeof *direction;d++)for(int offset=16;offset<=48;offset+=16){
   if(!d&&offset!=16)continue;
   check(argv[1],direction[d][0]*offset,pole*depth,direction[d][1]*offset,pole*4096,0,flip,micro);n++;
  }
  /* Normal approach/retreat and off-center motion at ordinary pitches. */
  for(int depth=64;depth<=128;depth+=64)for(int x=-32;x<=32;x+=32){
   check(argv[1],x,0,depth,0,4096,flip,micro);n++;
   check(argv[1],x,depth,depth,2896,2896,flip,micro);n++;
  }
 }
 printf("R146 %u depth-size cases: all eight movement directions, both poles, two heights, normal/oblique projection, both aspect ratios and dispatcher paths PASS\n",n);free(h);return 0;}
