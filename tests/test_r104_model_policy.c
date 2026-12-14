/* Compare real retail model face emitters with Geometry Holes toggled.
 * Model silhouette is protected; room seam repair remains active. */
#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
int main(void){
 h=calloc(1,sizeof*h);out=malloc(640*480*4);uint16_t*base=malloc(sizeof h->vram);uint32_t*rgb=malloc(640*480*4);assert(h&&out&&base&&rgb);
 unsigned cases=0,visible=0,tagged=0;
 for(int micro=0;micro<2;micro++)for(unsigned flags=0;flags<4;flags++)for(unsigned pattern=0;pattern<6;pattern++)for(unsigned j=0;j<8;j++){
  unsigned options=(flags&1?PC_NO_WARP:0)|(flags&2?PC_NO_AFFINE:0);
  prepare(0,micro);pc_options|=options;project_near(micro,pattern);face(micro,j);draw();visible+=changed_native()!=0;assert(gpu_window_frame(h,rgb,&width,&height)&&width==640&&height==480);memcpy(base,h->vram,sizeof h->vram);
  prepare(1,micro);pc_options|=options;project_near(micro,pattern);face(micro,j);
  PCVertex link=pc_vertex_read(h,packet,readmem(h,packet,4));assert(link.invz==PC_GEOMETRY_MODEL_LINK);tagged++;
  draw();assert(!memcmp(base,h->vram,sizeof h->vram));assert(gpu_window_frame(h,out,&width,&height));assert(!memcmp(rgb,out,640*480*4));cases++;
 }
 printf("%u authenticated model packet headers, %u fix-on/off native + enhanced image comparisons; %u visible baseline cases PASS\n",tagged,cases,visible);assert(visible);
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++){
  setup(PC_WINDOW_3D|(micro?PC_MICRO_OPT:0)|(fix?PC_GEOMETRY_CRACK_FIX:0),0x03e0);retail_quad(20,60,1);retail_quad(62,100,1);unsigned nh=native_gap(0),hh=high_gap(0);printf("room micro=%d fix=%d holes=%u/%u\n",micro,fix,nh,hh);assert(fix?(!nh&&!hh):(nh&&hh));
 }
 gpu_window_release(h);gpu_color_release(h);free(base);free(rgb);free(out);free(h);return 0;
}
