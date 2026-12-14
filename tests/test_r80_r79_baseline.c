#define main old_main
#include "test_r78_cracks.c"
#undef main
int main(void){h=calloc(1,sizeof *h);out=malloc(640*480*4);assert(h&&out);for(int micro=0;micro<2;micro++){setup(PC_GEOMETRY_CRACK_FIX|PC_WINDOW_3D|(micro?PC_MICRO_OPT:0),0x03e0);g0(0xe4000000|(239u<<10)|319u);retail_quad(-600,600,1);unsigned n=0,hn=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)n+=h->vram[y*1024+x]!=0;assert(gpu_window_frame(h,out,&width,&height));for(int i=0;i<width*height;i++)hn+=(out[i]&0xffffff)!=0;printf("R79 fix ON, original emitter, erased SXY metadata, micro=%d native=%u scaled=%u\n",micro,n,hn);assert(n==0&&hn==0);}gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}
