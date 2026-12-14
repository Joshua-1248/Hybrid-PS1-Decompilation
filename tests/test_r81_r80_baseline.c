#define R81_BASELINE
#include "test_r81_cracks.c"
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);
 for(int micro=0;micro<2;micro++){
  setup(PC_WINDOW_3D|PC_TRUE_COLOR|PC_GEOMETRY_CRACK_FIX|(micro?PC_MICRO_OPT:0),0);g0(0xe4000000|(239u<<10)|319u);g0(0x600000ff);g0(0);g0((240u<<16)|320u);retail_black(1);
  unsigned n=count_native(0),hi=count_high(0);printf("R80 GPU with fix ON: original black emitter, lost tags micro=%d native=%u high=%u\n",micro,n,hi);assert(n==0&&hi==0);
 }
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}
