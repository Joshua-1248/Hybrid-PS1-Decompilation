/* UNPROMOTED reconstruction of JP 5.877 split_8003207c (192 bytes).
 * The original builds a black flat quad (GP0 28h) in the primitive pool
 * and inserts it into ordering table slot 32. This host-side semantic
 * draft uses the existing GTE and RAM interfaces; it is NOT a verified
 * historical compiler match and is NOT linked into the game dispatch.
 * Original register temporaries, load delay slots and device timing are
 * outside the draft's contract. The original input comprises four 8-byte
 * GTE vectors (packed XY, then Z/pad). The return value is the final
 * OT word as observed in v0, not a claim about the original C signature.
 */
#include "runtime.h"
uint32_t room_emit_black_quad_draft(H *h, uint32_t vertices){
    for(unsigned i=0;i<6;i++)gte_write(h,i,0,readmem(h,vertices+4*i,4));
    gte_cmd(h,0x00280030u); /* RTPT */
    uint32_t p=readmem(h,0x8009e888u,4);
    writemem(h,0x8009e888u,p+24,4);
    writemem(h,p+3,5,1); /* five GP0 words following DMA header */
    writemem(h,p+4,0,4);
    writemem(h,p+7,0x28,1);
    for(unsigned i=0;i<3;i++)pc_store_sxy(h,p+8+4*i,12+i);
    gte_write(h,0,0,readmem(h,vertices+24,4));
    gte_write(h,1,0,readmem(h,vertices+28,4));
    gte_cmd(h,0x00180001u); /* RTPS */
    pc_store_sxy(h,p+20,14);
    uint32_t slot=readmem(h,0x8009e78cu,4)+0x80;
    uint32_t link=(readmem(h,p,4)&0xff000000u)|(readmem(h,slot,4)&0xffffffu);
    /* Preserve existing PC provenance tracking on the original SW site. */
    h->at=0x80032120u;
    writemem(h,p,link,4);
    uint32_t result=(readmem(h,slot,4)&0xff000000u)|(p&0xffffffu);
    h->at=0x80032138u;
    writemem(h,slot,result,4);
    return result;
}
