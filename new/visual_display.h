#ifndef HYBRID_VISUAL_DISPLAY_H
#define HYBRID_VISUAL_DISPLAY_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#if defined(__SSE2__)
#include <emmintrin.h>
#endif
/* Exact PS1 BGR555 -> XRGB8888, ignoring mask bit. No overreads. */
static inline uint32_t visual_rgb15(uint16_t p){unsigned r=p&31,g=(p>>5)&31,b=(p>>10)&31;return ((r<<3|r>>2)<<16)|((g<<3|g>>2)<<8)|(b<<3|b>>2);}
#if defined(__SSE2__)
static inline __m128i visual_rgb15_four(__m128i p){
 const __m128i m=_mm_set1_epi32(31);
 __m128i r=_mm_and_si128(p,m),g=_mm_and_si128(_mm_srli_epi32(p,5),m),b=_mm_and_si128(_mm_srli_epi32(p,10),m);
 r=_mm_or_si128(_mm_slli_epi32(r,3),_mm_srli_epi32(r,2));
 g=_mm_or_si128(_mm_slli_epi32(g,3),_mm_srli_epi32(g,2));
 b=_mm_or_si128(_mm_slli_epi32(b,3),_mm_srli_epi32(b,2));
 return _mm_or_si128(_mm_or_si128(_mm_slli_epi32(r,16),_mm_slli_epi32(g,8)),b);
}
#endif
static inline void visual_convert15(uint32_t*out,const uint16_t*src,size_t n){
#if defined(__SSE2__)
 const __m128i zero=_mm_setzero_si128();
 while(n>=8){__m128i v=_mm_loadu_si128((const __m128i*)src);_mm_storeu_si128((__m128i*)out,visual_rgb15_four(_mm_unpacklo_epi16(v,zero)));_mm_storeu_si128((__m128i*)(out+4),visual_rgb15_four(_mm_unpackhi_epi16(v,zero)));src+=8;out+=8;n-=8;}
#endif
 while(n--)*out++=visual_rgb15(*src++);
}
/* Caller guarantees n<=width and start<width. Keep both wrapped spans. */
static inline void visual_display_row(uint32_t*out,const uint16_t*src,const uint32_t*rgb,size_t start,size_t n,size_t width){
 size_t first=width-start;if(first>n)first=n;
 if(rgb){memcpy(out,rgb+start,first*4);if(first<n)memcpy(out+first,rgb,(n-first)*4);}
 else{visual_convert15(out,src+start,first);if(first<n)visual_convert15(out+first,src,n-first);}
}
#endif
