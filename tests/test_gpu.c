#include "runtime.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#define GP0 0x1f801810u
#define GP1 0x1f801814u
#define M 0x1f8010a0u
static void w(H*h,uint32_t a,uint32_t v){writemem(h,a,v,4);assert(!h->stopped);}
static uint32_t r(H*h,uint32_t a){uint32_t v=readmem(h,a,4);assert(!h->stopped);return v;}
static void rect(H*h,uint32_t cmd,uint32_t xy,uint32_t wh){w(h,GP0,cmd);w(h,GP0,xy);w(h,GP0,wh);}
int main(void){H*h=calloc(1,sizeof *h);assert(h);gpu_reset(h);
 assert(r(h,GP1)==0x14802000);w(h,GP1,0x10000007);assert(r(h,GP0)==2);
 w(h,GP1,0x03000000);assert(!(r(h,GP1)&0x800000));w(h,GP1,0x04000002);assert((r(h,GP1)&0x72000000)==0x52000000);
 w(h,GP1,0x08000053);assert((r(h,GP1)&0x007f4000)==0x00270000);
 w(h,GP0,0xe100071f);assert((r(h,GP1)&0x7ff)==0x71f);w(h,GP0,0xe2001234);w(h,GP1,0x10000002);assert(r(h,GP0)==0x1234);
 /* Fill aligns X down, rounds width up, wraps Y and X. */
 rect(h,0x020000ff,0x01ff03ff,0x00020011);assert(h->vram[511*1024+1008]==31&&h->vram[0]==31&&h->vram[16]==0);
 /* Odd-sized CPU upload, wrapping from x=1023 to x=0. */
 rect(h,0xa0000000,0x000403ff,0x00010003);w(h,GP0,0x22221111);w(h,GP0,0xdead3333);assert(h->vram[4*1024+1023]==0x1111&&h->vram[4*1024]==0x2222&&h->vram[4*1024+1]==0x3333&&!h->gpu_transfer);
 rect(h,0xc0000000,0x000403ff,0x00010003);assert(r(h,GP1)&0x08000000);assert(r(h,GP0)==0x22221111);assert(r(h,GP0)==0x3333);assert(!(r(h,GP1)&0x08000000));
 /* Mask check and mask set on CPU copy. */
 w(h,GP0,0xe6000001);rect(h,0xa0000000,0x0007000a,0x00010001);w(h,GP0,0x1234);assert(h->vram[7*1024+10]==0x9234);w(h,GP0,0xe6000002);rect(h,0xa0000000,0x0007000a,0x00010001);w(h,GP0,0x7777);assert(h->vram[7*1024+10]==0x9234);w(h,GP0,0xe6000000);
 /* Reset cancels partial command without erasing VRAM. */
 w(h,GP0,0xa0000000);w(h,GP1,0x01000000);assert(!h->gpu_need);w(h,GP1,0);assert(h->vram[7*1024+10]==0x9234);
 /* DMA2 upload and download; DICR flags and IRQ request. */
 w(h,0x1f8010f0,0x800);w(h,0x1f8010f4,0x00840000);w(h,GP1,0x04000002);w(h,0x160000,0x56781234);rect(h,0xa0000000,0x00090000,0x00010002);w(h,M,0x160000);w(h,M+4,0x00010001);w(h,M+8,0x01000201);assert(h->vram[9*1024]==0x1234&&h->vram[9*1024+1]==0x5678&&!(r(h,M+8)&0x01000000));assert(h->dicr==0x84840000&&h->irq_status==8);
 w(h,GP1,0x04000003);rect(h,0xc0000000,0x00090000,0x00010002);w(h,M,0x160010);w(h,M+4,0x00010001);w(h,M+8,0x01000200);assert(r(h,0x160010)==0x56781234);
 /* DMA6 clears a reverse-linked ordering table with 24-bit terminator. */
 w(h,0x1f8010f0,0x08000800);w(h,0x1f8010f4,0x00c00000);h->irq_status=0;
 w(h,0x1f8010e0,0x8016010c);w(h,0x1f8010e4,4);w(h,0x1f8010e8,0x11000002);
 assert(r(h,0x16010c)==0x160108&&r(h,0x160108)==0x160104&&r(h,0x160104)==0x160100&&r(h,0x160100)==0xffffff);
 assert(r(h,0x1f8010e8)==2&&r(h,0x1f8010e4)==0&&(h->dicr&0xc0000000)==0xc0000000&&h->irq_status==8);
 w(h,0x1f8010e0,4);w(h,0x1f8010e4,3);writemem(h,0x1f8010e8,0x11000002,4);assert(h->stopped&&strstr(h->reason,"DMA6 ordering table bounds"));h->stopped=0;
 /* Linked list carries real commands; unsupported commands stop, not fake completion. */
 w(h,GP1,0x04000002);w(h,0x160020,0x03160040);w(h,0x160024,0x0200ff00);w(h,0x160028,0x000b0020);w(h,0x16002c,0x00010010);w(h,0x160040,0x01ffffff);w(h,0x160044,0xe1000123);w(h,M,0x160020);w(h,M+8,0x01000401);assert(h->vram[11*1024+32]==0x3e0&&(r(h,GP1)&0x7ff)==0x123&&r(h,M)==0xffffff);
 w(h,0x160040,0x01ffffff);w(h,0x160044,0xf0000000);w(h,M,0x160040);writemem(h,M+8,0x01000401,4);assert(h->stopped&&strstr(h->reason,"invalid GP0")&&(h->gpu_dma[2]&0x01000000));
 puts("GPU checks passed: reset, version, display/status, environment, fill/wrap, odd upload/readback, mask bits, abort, DMA2 both directions, DMA IRQ, DMA6 ordering-table clear and bounds, linked lists, invalid command stop");free(h);return 0;}
