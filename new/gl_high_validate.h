#ifndef HYBRID_GL_HIGH_VALIDATE_H
#define HYBRID_GL_HIGH_VALIDATE_H
#include <stddef.h>
#include <stdint.h>
#if defined(__SSE2__) && !defined(GLH_VALIDATE_SCALAR)
#include <emmintrin.h>
#endif
/* Validate the entire readback before committing any CPU-visible pixel.
 * bit 0: explicit UV ambiguity sentinel; bit 1: malformed lane.
 * The native packing contains three 17-bit values in two words, with
 * the last lane occupying all remaining 30 bits (including invalid bits).
 * Full color stores native pairs then two RGB/flag words. */
static inline unsigned glh_validate_words(const uint32_t *o,size_t n,int rgb){
 unsigned flags=0;
 if(n%(rgb?3u:2u))return 2;
#if defined(__SSE2__) && !defined(GLH_VALIDATE_SCALAR)
 if(rgb){
  /* Groups at indices 0,3,6,9 are native words, not flag words.
   * For the second vector native indices 6 only; third vector 9 only. */
  const __m128i a0=_mm_set_epi32(0,-1,-1,0),a1=_mm_set_epi32(-1,0,-1,-1),a2=_mm_set_epi32(-1,-1,0,-1);
  __m128i acc=_mm_setzero_si128();
  while(n>=12){
   __m128i a=_mm_and_si128(_mm_loadu_si128((const __m128i*)o),a0);
   __m128i b=_mm_and_si128(_mm_loadu_si128((const __m128i*)(o+4)),a1);
   __m128i c=_mm_and_si128(_mm_loadu_si128((const __m128i*)(o+8)),a2);
   acc=_mm_or_si128(acc,_mm_or_si128(a,_mm_or_si128(b,c)));o+=12;n-=12;
  }
  uint32_t lanes[4];_mm_storeu_si128((__m128i*)lanes,acc);uint32_t f=lanes[0]|lanes[1]|lanes[2]|lanes[3];
  flags=(!!(f&0x40000000u))|((!!(f&0x3f000000u))<<1);
 }
#if !defined(__clang__)
 else{
  const __m128i mask=_mm_set1_epi32(131071),two=_mm_set1_epi32(3),limit=_mm_set1_epi32(65537);
  __m128i ambiguous=_mm_setzero_si128(),invalid=_mm_setzero_si128();
  while(n>=4){
   __m128i v=_mm_loadu_si128((const __m128i*)o);
   __m128i a=_mm_shuffle_epi32(v,_MM_SHUFFLE(2,0,2,0)),b=_mm_shuffle_epi32(v,_MM_SHUFFLE(3,1,3,1));
   __m128i x=_mm_and_si128(a,mask),y=_mm_or_si128(_mm_srli_epi32(a,17),_mm_slli_epi32(_mm_and_si128(b,two),15)),z=_mm_srli_epi32(b,2);
   ambiguous=_mm_or_si128(ambiguous,_mm_or_si128(_mm_cmpeq_epi32(x,limit),_mm_or_si128(_mm_cmpeq_epi32(y,limit),_mm_cmpeq_epi32(z,limit))));
   invalid=_mm_or_si128(invalid,_mm_or_si128(_mm_cmpgt_epi32(x,limit),_mm_or_si128(_mm_cmpgt_epi32(y,limit),_mm_cmpgt_epi32(z,limit))));o+=4;n-=4;
  }
  flags=(!!_mm_movemask_epi8(ambiguous))|((!!_mm_movemask_epi8(invalid))<<1);
 }
#endif /* Clang already auto-vectorizes the native scalar loop more efficiently. */
#endif
 if(rgb){uint32_t f=0;for(size_t i=0;i<n;i+=3)f|=o[i+1]|o[i+2];flags|=(!!(f&0x40000000u))|((!!(f&0x3f000000u))<<1);}
 else{int a=0,b=0;for(size_t i=0;i<n;i+=2){uint32_t x=o[i]&131071u,y=(o[i]>>17)|((o[i+1]&3u)<<15),z=o[i+1]>>2;
  a|=x==65537u||y==65537u||z==65537u;b|=x>65537u||y>65537u||z>65537u;}flags|=a|(b<<1);}
 return flags;
}
#endif
