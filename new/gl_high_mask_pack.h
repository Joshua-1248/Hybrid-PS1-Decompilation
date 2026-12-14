#ifndef HYBRID_GL_HIGH_MASK_PACK_H
#define HYBRID_GL_HIGH_MASK_PACK_H
/* Exact mask bitset: unaligned starts and tails are scalar, full words
 * use SSE2 on supported targets. Caller zeroes the buffer. */
#if defined(__SSE2__)
#include <emmintrin.h>
#endif
static inline void glh_pack_mask(uint32_t*dst,size_t bit,const uint16_t*src,size_t n){
 while(n&&(bit&31)){dst[bit>>5]|=(uint32_t)(*src++>>15)<<(bit&31);bit++;n--;}
 while(n>=32){
  uint32_t word=0;
#if defined(__SSE2__)
  __m128i a=_mm_srai_epi16(_mm_loadu_si128((const __m128i*)(src)),15);
  __m128i b=_mm_srai_epi16(_mm_loadu_si128((const __m128i*)(src+8)),15);
  __m128i c=_mm_srai_epi16(_mm_loadu_si128((const __m128i*)(src+16)),15);
  __m128i d=_mm_srai_epi16(_mm_loadu_si128((const __m128i*)(src+24)),15);
  word=(uint32_t)_mm_movemask_epi8(_mm_packs_epi16(a,b))|((uint32_t)_mm_movemask_epi8(_mm_packs_epi16(c,d))<<16);
#else
  for(unsigned k=0;k<32;k++)word|=(uint32_t)(src[k]>>15)<<k;
#endif
  dst[bit>>5]|=word;src+=32;bit+=32;n-=32;
 }
 while(n){dst[bit>>5]|=(uint32_t)(*src++>>15)<<(bit&31);bit++;n--;}
}
#endif
