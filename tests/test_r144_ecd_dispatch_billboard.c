/* Enter actual retail ECD dispatcher with a billboard descriptor. The
 * dispatcher switches SP to 1f800400 before calling 8002bae4. */
#define R143_TEST_EMBEDDED
#include "test_r143_billboard.c"
int main(int argc,char **argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h);
 const int positions[][3]={{40,60,150},{20,120,24},{-20,-120,24},{10,0,4},{0,120,0},{0,-120,0},{0,0,-120}};
 const int pitches[][2]={{-4096,0},{-3547,2048},{-2896,2896},{-2048,3547},{0,4096},{2048,3547},{2896,2896},{3547,2048},{4096,0}};
 unsigned n=0;
 for(int micro=0;micro<2;micro++)for(int flip=0;flip<2;flip++)for(unsigned k=0;k<sizeof positions/sizeof *positions;k++)for(unsigned p=0;p<sizeof pitches/sizeof *pitches;p++){
  int x=positions[k][0],y=positions[k][1],z=positions[k][2];double a[4][3],b[4][3];unsigned ap,bp;
  dispatch_entity=0;fixture(argv[1],x,y,z,pitches[p][0],pitches[p][1],flip,micro,1,a,&ap);
  for(dispatch_entity=1;dispatch_entity<=2;dispatch_entity++){fixture(argv[1],x,y,z,pitches[p][0],pitches[p][1],flip,micro,1,b,&bp);
  shape(b,x,y,z,pitches[p][0],pitches[p][1],flip);assert(ap==bp);for(int i=0;i<4;i++)for(int j=0;j<3;j++)assert(fabs(a[i][j]-b[i][j])<.001);n++;}
 }
 for(int micro=0;micro<2;micro++){double q[4][3];unsigned p;dispatch_entity=1;fixture(argv[1],0,0,128,0,4096,0,micro,0,q,&p);assert(p);}
 printf("R144 %u real ECD dispatcher versus direct billboard comparisons PASS; legacy dispatcher PASS\n",n);free(h);return 0;}
