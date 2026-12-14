#ifndef HYBRID_GL_HIGH_COLOR_PAIRS_H
#define HYBRID_GL_HIGH_COLOR_PAIRS_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
/* GL full-color packed groups: one native word followed by two RGB words.
 * Native word is assembled explicitly, independent of host endianness.
 * No writes for skipped lanes; an odd final pixel never touches its neighbor. */
static inline void glh_pack_color(uint32_t *o,const uint16_t*p,const uint32_t*c,size_t n){
 while(n>=2){o[0]=(uint32_t)p[0]|((uint32_t)p[1]<<16);memcpy(o+1,c,8);o+=3;p+=2;c+=2;n-=2;}
 if(n){o[0]=p[0];o[1]=c[0];o[2]=0;}
}
static inline void glh_commit_color(uint16_t*p,uint32_t*c,const uint32_t*o,size_t n){
 while(n>=2){
  if(!((o[1]|o[2])&0x80000000u)){
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
   memcpy(p,o,4);
#else
   p[0]=(uint16_t)o[0];p[1]=(uint16_t)(o[0]>>16);
#endif
   memcpy(c,o+1,8);
  }else{if(!(o[1]&0x80000000u)){p[0]=(uint16_t)o[0];c[0]=o[1];}if(!(o[2]&0x80000000u)){p[1]=(uint16_t)(o[0]>>16);c[1]=o[2];}}
  o+=3;p+=2;c+=2;n-=2;
 }
 if(n&&!(o[1]&0x80000000u)){p[0]=(uint16_t)o[0];c[0]=o[1];}
}
#endif
