/* Exhaust the production palette proof index without requiring a GL context. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
static uint16_t pixels[VRAM_WORDS], reference[VRAM_WORDS];
static void all_palettes(void){
 for(unsigned y=0;y<512;y++)for(unsigned x=0;x<1024;x+=16){
  assert(!rg_clut_diff(pixels,x,y,16));assert(!rg_clut_diff(pixels,x,y,256));
 }
}
int main(void){
 shadow=reference;rg.px=pixels;rg.texture_scope=rg.narrow_texture=rg.clut_cache=1;
 glr_dma_begin();assert(rg.texture_active);assert(sizeof rg.clut_bits==8192);
 all_palettes();uint64_t c=rg.texture_compared_bytes,s=rg.texture_skipped_bytes;
 assert(c==512u*64u*(16u+256u)*2u&&!s);
 all_palettes();assert(rg.texture_compared_bytes==c&&rg.texture_skipped_bytes==c);
 /* Write past the end of a 4-bit palette but inside the corresponding
  * wrapped 8-bit palette. Their proofs must not alias after invalidation. */
 pixels[511*1024+8]=0x7fff;glr_native_write(8,511,8,511);
 assert(!rg_clut_diff(pixels,1008,511,16));assert(rg_clut_diff(pixels,1008,511,256));
 assert(rg_clut_diff(pixels,1008,511,256));
 uint64_t before=rg.texture_compared_bytes;assert(!rg_clut_diff(pixels,1008,495,256));assert(rg.texture_compared_bytes==before);
 /* A whole-band invalidation must clear unrelated stale bits on first insertion. */
 assert(!rg_clut_diff(pixels,32,511,16));pixels[510*1024+64]=0x1234;
 glr_native_write(64,510,64,510);assert(!rg_clut_diff(pixels,32,511,16));assert(rg_clut_diff(pixels,64,510,16));
 /* Invalid coordinates within a valid row use plain comparison, not an aliased proof. */
 before=rg.texture_compared_bytes;assert(!rg_clut_diff(pixels,33,511,16));assert(!rg_clut_diff(pixels,33,511,16));assert(rg.texture_compared_bytes==before+64);
 memcpy(reference,pixels,sizeof pixels);glr_native_invalidate();before=rg.texture_compared_bytes;all_palettes();assert(rg.texture_compared_bytes==before+c);
 /* A subsequent DMA begins with no proofs even for unchanged data. */
 glr_dma_end();glr_dma_begin();before=rg.texture_compared_bytes;all_palettes();assert(rg.texture_compared_bytes==before+c);
 /* Cache opt-out must not skip any palette comparisons. */
 rg.clut_cache=0;before=rg.texture_compared_bytes;all_palettes();assert(rg.texture_compared_bytes==before+c);
 printf("R171 exhaustive 65536 palette keys, width separation, wrap, band invalidation, DMA reset, opt-out and unaligned fallback PASS; map=%zu bytes\n",sizeof rg.clut_bits);return 0;
}
