#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
/* Shared corner is clamped at 1023 but really at 1500. Only the first
 * triangle is oversized in the original packet. At (270,165), the true
 * diagonal lies to the right: triangle 0 must show green, not triangle 1's
 * red texture. The four corner words come from real GTE projections. */
static void draw_sat(int tagged,int semi,int texmode,int shade){
 const uint32_t a=0x80160020;uint32_t p=a+4;
 const int x[]={-300,1500,100,200},y[]={10,10,190,190};
 memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);
 gte_write(h,0,1,4096);gte_write(h,2,1,4096);gte_write(h,4,1,4096);gte_write(h,26,1,256);
 for(int i=0;i<4;i++){
  if(!i||shade){w(p,(i?0:((shade?0x3c:0x2c)|(semi?2:0))<<24)|0x808080);p+=4;}
  gte_write(h,0,0,xy(x[i]*2,y[i]*2));gte_write(h,1,0,512);gte_cmd(h,0x80001);
  if(tagged||i!=3)pc_store_sxy(h,p,14);else w(p,h->gte_data[14]);p+=4;
  w(p,(i==1?0x10au<<16:0)|(i==3?100:0));p+=4;
 }
 h->at=0x80032d9c;w(a,((shade?12:9)<<24)|0xffffff);h->at=0;
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,a);w(0x1f8010a8,0x01000401);
}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned bad=0,cases=0;
 for(int hi=0;hi<2;hi++)for(int color=0;color<2;color++)for(int options=0;options<4;options++)for(int shade=0;shade<2;shade++)for(int semi=0;semi<2;semi++){
  unsigned opt=PC_GEOMETRY_CRACK_FIX|(hi?PC_WINDOW_3D:0)|(color?PC_TRUE_COLOR:0)|(options&1?PC_NO_WARP:0)|(options&2?PC_NO_AFFINE:0);
  setup(opt,0x001f);for(int y=0;y<128;y++)h->vram[y*1024+640]=0x03e0;
  draw_sat(1,semi,0,shade);uint16_t pix=h->vram[165*1024+270];int diff=pix!=0x03e0;
  if(hi){assert(gpu_window_frame(h,out,&width,&height));diff|=(out[330*640+540]&0x00ff00u)==0;}
  bad+=diff;cases++;
  if(diff)printf("hi=%d color=%d options=%d shade=%d semi=%d pixel=%04x\n",hi,color,options,shade,semi,pix);
 }
 printf("%u shared saturation quad cases: %u wrong-side pixels\n",cases,bad);
#ifdef BASELINE
 assert(bad);
#else
 assert(!bad);
#endif
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}
