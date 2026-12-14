/* One triangle is within the GPU size limit, its partner is oversized.
 * The ordinary half must not independently use different enhanced coordinates
 * or UVs when only it has full metadata. Compare complete frame pixels. */
#define main previous_main
#include "test_r87_quad_consistency.c"
#undef main
static void oversized_quad(int mask,int type,int flip,int axis){
 const uint32_t a=0x160020;uint32_t p=a+4;int x[]={110,166,114,163},y[]={70,75,134,126};
 if(axis){y[flip?0:3]=800;}else{x[flip?0:3]=-970;}
 unsigned shaded=type&1,semi=(type>>1)&1,op=(shaded?0x3c:0x2c)|(semi?2:0),count=shaded?12:9;
 for(int i=0;i<4;i++){
  if(!i||shaded){w(p,(i?0:op<<24)|0x808080);p+=4;}
  uint32_t raw=xy(x[i],y[i]);if(mask&(1<<i)){h->gte_data[12]=raw;h->pc_sxy[0]=(PCVertex){x[i]+.8,y[i]-.7,1.0/(1024+i*1024/3.0),raw};pc_store_sxy(h,p,12);}else w(p,raw);p+=4;
  w(p,(i==1?0x10au<<16:0)|(i&1?80:0)|(i&2?80<<8:0));p+=4;
 }
 h->at=0x80032d9c;w(a,(count<<24)|0xffffff);h->at=0;w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
int main(void){h=calloc(1,sizeof*h);frame=malloc(640*480*4);baseline=malloc(640*480*4);vr=malloc(sizeof h->vram);assert(h&&frame&&baseline&&vr);unsigned n=0,bad=0;
 for(int fix=0;fix<2;fix++)for(int hi=0;hi<2;hi++)for(int effect=1;effect<4;effect++)for(int type=0;type<4;type++)for(int flip=0;flip<2;flip++)for(int axis=0;axis<2;axis++){
  unsigned opt=(fix?PC_GEOMETRY_CRACK_FIX:0)|(hi?PC_WINDOW_3D:0)|(effect&1?PC_NO_WARP:0)|(effect&2?PC_NO_AFFINE:0);int width,height;
  setup(opt);oversized_quad(0,type,flip,axis);memcpy(vr,h->vram,sizeof h->vram);if(hi)assert(gpu_window_frame(h,baseline,&width,&height));
  for(int mask=1;mask<15;mask++){setup(opt);oversized_quad(mask,type,flip,axis);int diff=memcmp(vr,h->vram,sizeof h->vram)!=0;if(hi){assert(gpu_window_frame(h,frame,&width,&height));diff|=memcmp(frame,baseline,640*480*4)!=0;}bad+=diff;n++;}
 }
 printf("%u partial-tag oversized quad cases: %u inconsistent images\n",n,bad);
#ifdef BASELINE
 assert(bad);
#else
 assert(!bad);
#endif
 gpu_window_release(h);gpu_color_release(h);free(h);free(vr);free(frame);free(baseline);return 0;}
