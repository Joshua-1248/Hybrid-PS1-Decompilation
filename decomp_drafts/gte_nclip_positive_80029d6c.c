/* JP 5.877 0x80029d6c..0x80029da4, 56 bytes, unpromoted semantic draft.
 * Test the sign of the GTE NCLIP result for three packed screen vertices.
 * Preserve the observed scratch stack store; no claim of matching C or
 * instruction-level timing. Keep the original AOT dispatch untouched. */
#include "runtime.h"
uint32_t gte_nclip_positive_draft(H*h,uint32_t a,uint32_t b,uint32_t c){
 gte_write(h,12,0,a);
 gte_write(h,14,0,c);
 gte_write(h,13,0,b);
 gte_cmd(h,0x01400006u);
 uint32_t mac=gte_read(h,24,0);
 writemem(h,h->r[29]-8,mac,4);
 return (int32_t)mac>0;
}
