#ifndef HYBRID_XA_DECODE_H
#define HYBRID_XA_DECODE_H
#include <stdint.h>
/* Original implementation from the published PSX-SPX XA format description.
 * Fixed-point signed floor division without relying on signed right shift. */
static inline int32_t xa_floor_shift(int32_t v,unsigned n){
 int32_t d=1<<n;return v>=0?v/d:-((-v+d-1)/d);
}
static inline int16_t xa_decode_sample(const uint8_t*group,unsigned unit,unsigned i,int bits8,int16_t history[2]){
 static const int k0[4]={0,60,115,98},k1[4]={0,0,-52,-55};
 unsigned hdr=group[4+unit],shift=hdr&15,filter=(hdr>>4)&3;
 if(shift>12)shift=9;
 unsigned raw=group[16+4*i+(bits8?unit:unit/2)];
 if(!bits8)raw=(raw>>((unit&1)*4))&15;
 int32_t sign=bits8?128:8;
 int32_t code=(int32_t)raw;if(code>=sign)code-=2*sign;
 int32_t value=xa_floor_shift(code*(bits8?256:4096),shift)+xa_floor_shift(history[0]*k0[filter]+history[1]*k1[filter]+32,6);
 if(value>32767)value=32767;if(value<-32768)value=-32768;
 history[1]=history[0];history[0]=(int16_t)value;return (int16_t)value;
}
#endif
