#ifndef HYBRID_GL_HIGH_DEPENDENCIES_H
#define HYBRID_GL_HIGH_DEPENDENCIES_H
#include <stdint.h>
#include <string.h>
/* Caller has passed high_eligible: bounded, positive-area vertices, 8-bit
 * attributes, valid texture page and CLUT. Affine covered weights are
 * nonnegative and sum to one. Check both reciprocal representations against
 * the actual shader grid before relying on this property. One extra texel
 * either side conservatively covers rounding (the shader has < 0.001 error).
 * Texture-window remapping of bit 3 cannot change a 16-row band; remap the
 * remaining bits exactly. Perspective and uncertain data retain the full page.
 * CPU VRAM remains authoritative; this only narrows read dependencies. */
static inline uint32_t glh_texture_bands(const int32_t *p,int narrow){
 unsigned base=(unsigned)p[12]/16;
 uint32_t full=(UINT32_C(0xffff)|((p[12]&15)?UINT32_C(0x10000):0))<<base,mask=full;
 if(narrow&&!p[39]&&!(p[12]&15)){
  int vs=p[49]?1:2;
  int64_t dx=(int64_t)vs*(p[6]-p[4]),dy=(int64_t)vs*(p[7]-p[5]);
  int64_t ex=(int64_t)vs*(p[8]-p[4]),ey=(int64_t)vs*(p[9]-p[5]);
  int64_t area=dx*ey-dy*ex;
  uint64_t bits=(uint32_t)p[36]|((uint64_t)(uint32_t)p[37]<<32);
  double inv;float inv32;memcpy(&inv,&bits,8);memcpy(&inv32,p+38,4);
  if(area>0&&inv==1.0/(double)area&&inv32==(float)inv){
   int lo=p[23],hi=lo;
   for(int i=28;i<=33;i+=5){if(p[i]<lo)lo=p[i];if(p[i]>hi)hi=p[i];}
   if(lo>0)lo--;
   if(hi<255)hi++;
   unsigned ym=((unsigned)p[17]>>5)&31,yo=((unsigned)p[17]>>15)&31;
   unsigned bm=ym>>1,bo=(yo&ym)>>1;mask=0;
   for(unsigned b=(unsigned)lo/16;b<=(unsigned)hi/16;b++)mask|=UINT32_C(1)<<(base+((b&~bm)|bo));
  }
 }
 if(p[13]<2)mask|=UINT32_C(1)<<((unsigned)p[16]/16);
 return mask;
}
#endif
