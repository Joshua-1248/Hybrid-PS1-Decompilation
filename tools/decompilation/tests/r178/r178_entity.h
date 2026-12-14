#ifndef R178_ENTITY_H
#define R178_ENTITY_H
#include <stdint.h>
#include "runtime.h"
/* Host-side semantic drafts. Guest addresses and unconfirmed field names remain explicit.
 * External call boundary: callback is responsible for the named callee's effects. */
typedef uint32_t (*R178Call)(H*,void*,uint32_t,uint32_t,uint32_t);
#define ECD_BASE 0x800ee2d0u
#define ROOM_BASE 0x801575a0u
#define ECD_COUNT 234u
#define ROOM_COUNT 1024u
#define ECD_STRIDE 124u
#define ROOM_STRIDE 104u
#define R8(a) readmem(h,(a),1)
#define R16(a) readmem(h,(a),2)
#define R32(a) readmem(h,(a),4)
#define W16(a,v) writemem(h,(a),(v),2)
#define W32(a,v) writemem(h,(a),(v),4)
static inline uint32_t sx16(uint32_t x){return ((x&65535u)^32768u)-32768u;}
static inline uint32_t asr(uint32_t x,unsigned n){return (x>>n)|((0u-(x>>31))<<(32-n));}
static inline int slt(uint32_t a,uint32_t b){return (a^0x80000000u)<(b^0x80000000u);}
static inline uint32_t ecd(unsigned i){return ECD_BASE+i*ECD_STRIDE;}
static inline uint32_t room(uint32_t i){return ROOM_BASE+i*ROOM_STRIDE;}
void r178_rebuild_rooms(H*,uint32_t,R178Call,void*);
void r178_update_room_flags(H*,R178Call,void*);
uint32_t r178_test_movement(H*,uint32_t,uint32_t,R178Call,void*);
void r178_build_draw_chains(H*,uint32_t,uint32_t,R178Call,void*);
#endif
