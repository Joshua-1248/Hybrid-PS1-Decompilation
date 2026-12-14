#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
/* Every model vertex is below the authenticated near plane (129), but at
 * least one has positive Z. R90 incorrectly sends those faces to GP0. */
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned cases=0,bad=0;
 for(int micro=0;micro<2;micro++)for(int pattern=0;pattern<4;pattern++)for(unsigned j=0;j<8;j++){
  const int zz[][4]={{64,64,64,64},{128,128,128,128},{64,-64,128,-64},{-64,64,0,128}};
  int xyz[6][3]={{-80,-40,0},{80,-40,0},{-80,40,0},{80,40,0},{0,0,512},{0,0,512}};
  for(unsigned i=0;i<4;i++)xyz[i][2]=zz[pattern][i];
  prepare(1,micro);project_points(micro,xyz);face(micro,j);draw();unsigned n=changed_native(),hi=changed_high();bad+=(n||hi);cases++;
  printf("micro=%d case=%d face=%u coverage=%u/%u\n",micro,pattern,j,n,hi);
 }
 printf("%u wholly-near model faces: %u visible when all vertices below plane\n",cases,bad);
#ifdef BASELINE
 assert(bad);
#else
 assert(!bad);
#endif
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;
}
