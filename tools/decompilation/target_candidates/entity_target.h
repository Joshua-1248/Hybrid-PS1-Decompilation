#ifndef R179_ENTITY_TARGET_H
#define R179_ENTITY_TARGET_H
/* Shared C89 bodies for the original PS1 ABI and the R178 host oracle.
 * Names, types and fixed addresses are hypotheses unless established by retail.
 * Never count these as exact C until separately compiled and byte compared. */
#ifdef R179_HOST
#include "r178_entity.h"
#define ENV H*h,uint32_t gp,R178Call call,void*ctx
#define ENVARG(a) H*h,uint32_t a,uint32_t gp,R178Call call,void*ctx
#define ENVARG2(a,b) H*h,uint32_t a,uint32_t b,R178Call call,void*ctx
#define ENVNOGP H*h,R178Call call,void*ctx
#define RET_FN r178_rebuild_rooms
#define FLAG_FN r178_update_room_flags
#define MOVE_FN r178_test_movement
#define DRAW_FN r179_host_draw_chains
#define CALL2(fn,addr,a,b) call(h,ctx,addr,a,b)
#define CALL1(fn,addr,a) call(h,ctx,addr,a,0)
#define FREE_GET() R32(gp+0x1574u)
#define FREE_SET(v) W32(gp+0x1574u,v)
#define ANGLE_GET() R16(gp+0x1768u)
#define SHADE_SET(v) W16(gp+0x17a0u,v)
#else
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
#define ECD_BASE 0x800ee2d0u
#define ROOM_BASE 0x801575a0u
#define ECD_COUNT 234u
#define ROOM_COUNT 1024u
#define ECD_STRIDE 124u
#define ROOM_STRIDE 104u
#define R8(a) (*(volatile uint8_t*)(a))
#define R16(a) (*(volatile uint16_t*)(a))
#define R32(a) (*(volatile uint32_t*)(a))
#define W16(a,v) (R16(a)=(uint16_t)(v))
#define W32(a,v) (R32(a)=(uint32_t)(v))
static __inline__ uint32_t sx16(uint32_t x){return ((x&65535u)^32768u)-32768u;}
static __inline__ uint32_t asr(uint32_t x,unsigned n){return (x>>n)|((0u-(x>>31))<<(32-n));}
static __inline__ int slt(uint32_t a,uint32_t b){return (a^0x80000000u)<(b^0x80000000u);}
static __inline__ uint32_t ecd(unsigned i){return ECD_BASE+i*ECD_STRIDE;}
static __inline__ uint32_t room(uint32_t i){return ROOM_BASE+i*ROOM_STRIDE;}
#define ENV void
#define ENVARG(a) uint32_t a
#define ENVARG2(a,b) uint32_t a,uint32_t b
#define ENVNOGP void
#define RET_FN split_80033dd0
#define FLAG_FN split_800354c0
#define MOVE_FN auto_func_80023818
#define DRAW_FN split_8003372c
#define CALL2(fn,addr,a,b) fn(a,b)
#define CALL1(fn,addr,a) fn(a)
/* Entry trampoline sets GP to 0x8009d054; the address map fixes these symbols. */
extern volatile uint32_t entity_free_count;
extern volatile uint16_t draw_angle;
extern volatile uint16_t draw_shade;
#define FREE_GET() entity_free_count
#define FREE_SET(v) (entity_free_count=(v))
#define ANGLE_GET() draw_angle
#define SHADE_SET(v) (draw_shade=(uint16_t)(v))
extern uint32_t room_lookup(uint32_t,uint32_t);
extern uint32_t entity_initialize(uint32_t);
extern uint32_t entity_free(uint32_t);
extern uint32_t room_order(uint32_t);
extern uint32_t room_activate(uint32_t,uint32_t);
extern uint32_t distance_2d(uint32_t,uint32_t);
extern uint32_t collision_check(uint32_t);
extern uint32_t ecd_draw_room(uint32_t,uint32_t);
extern uint32_t secondary_draw_room(uint32_t,uint32_t);
#endif
#endif
