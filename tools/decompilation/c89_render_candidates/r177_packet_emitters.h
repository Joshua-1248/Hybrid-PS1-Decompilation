#ifndef R177_PACKET_EMITTERS_H
#define R177_PACKET_EMITTERS_H
/* Semantic candidates. No original compiler match claimed. */
#include <stdint.h>
#ifdef R177_HOST
#include "runtime.h"
#define CTX H *h,
#define PASS h,
#define R8(a) readmem(h,(a),1)
#define R16(a) readmem(h,(a),2)
#define R32(a) readmem(h,(a),4)
#define W8(a,v) writemem(h,(a),(v),1)
#define W16(a,v) writemem(h,(a),(v),2)
#define W32(a,v) writemem(h,(a),(v),4)
#else
#define CTX
#define PASS
#define R8(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define R16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define R32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define W8(a,v) (R8(a)=(uint8_t)(v))
#define W16(a,v) (R16(a)=(uint16_t)(v))
#define W32(a,v) (R32(a)=(uint32_t)(v))
#endif
#define PACKET_CURSOR 0x8009e888u
#define DRAW_CONTEXT 0x8009e78cu
static inline uint32_t allocate_packet(CTX uint32_t words,uint32_t opcode){
 uint32_t p=R32(PACKET_CURSOR); W32(PACKET_CURSOR,p+4u*(words+1u));
 W8(p+3,words); W8(p+7,opcode);return p;
}
static inline void link_packet(CTX uint32_t p,uint32_t slot){
 uint32_t ot=R32(DRAW_CONTEXT)+slot;
 W32(p,(R32(p)&0xff000000u)|(R32(ot)&0xffffffu));
 W32(ot,(R32(ot)&0xff000000u)|(p&0xffffffu));
}
static inline void xy(CTX uint32_t p,uint32_t x,uint32_t y){W16(p,x);W16(p+2,y);}
static inline void uv(CTX uint32_t p,uint32_t u,uint32_t v){W8(p,u);W8(p+1,v);}
static inline void rgb(CTX uint32_t p,uint32_t r,uint32_t g,uint32_t b){W8(p+4,r);W8(p+5,g);W8(p+6,b);}
static inline void line(CTX uint32_t x0,uint32_t y0,uint32_t x1,uint32_t y1,uint32_t r,uint32_t g,uint32_t b){
 uint32_t p=allocate_packet(PASS 3,0x40);rgb(PASS p,r,g,b);xy(PASS p+8,x0,y0);xy(PASS p+12,x1,y1);link_packet(PASS p,128);
}
static inline void quad_uv(CTX uint32_t p,uint32_t u,uint32_t v,uint32_t u1,uint32_t v1){
 uv(PASS p+12,u,v);uv(PASS p+20,u1,v);uv(PASS p+28,u,v1);uv(PASS p+36,u1,v1);
}
static inline uint32_t abs_bits(uint32_t x){return x&0x80000000u?0u-x:x;}
/* Defined unsigned implementation of MIPS arithmetic shift right by one. */
static inline uint32_t asr1(uint32_t x){return (x>>1)|(x&0x80000000u);}
static inline uint32_t sign16(uint32_t x){x&=0xffffu;return (x^0x8000u)-0x8000u;}
static inline uint32_t sign8(uint32_t x){x&=0xffu;return (x^0x80u)-0x80u;}
#endif
