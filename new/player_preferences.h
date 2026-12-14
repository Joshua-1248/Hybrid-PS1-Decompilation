#ifndef HYBRID_PLAYER_PREFERENCES_H
#define HYBRID_PLAYER_PREFERENCES_H
#include "runtime.h"
#include "pc_options.h"
/* JP 5.877 player damage routine 8003779c: all four character-specific
 * SFX descriptors (programs 0..3) converge on JAL 80037b2c.  The same
 * scheduler is used by unrelated effects, so only this caller is filtered.
 * The existing XA character request filter remains independent. */
static inline int pc_mute_player_damage_voice(const H *h){
 return !h->irq_active&&!h->ldreg&&
 h->pc==0x800692e4u&&h->r[31]==0x80037b34u&&h->r[5]==2u&&
 h->r[4]>=0x8009d31cu&&h->r[4]<=0x8009d334u&&
 !((h->r[4]-0x8009d31cu)&7u)&&
 pc_voice_category_muted(pc_options,pc_voice_mute_mask,16u+(h->r[4]-0x8009d31cu)/8u);
}
/* An explicit enabled PC menu setting takes precedence over native toggles.
 * When not forced ON, the original pad-2 debug behavior remains available. */
static inline int pc_invincibility_forced(const H *h){
 return !h->boot_phase&&(pc_saved_cheat_mask&pc_saved_cheat_state&1u);
}
static inline uint32_t pc_invincibility_write(const H*h,uint32_t a,uint32_t v,unsigned n){
 if(n==4&&(a==0x800ed0e8u||a==0xa00ed0e8u||a==0x000ed0e8u)&&pc_invincibility_forced(h))return 1;
 return v;
}
static inline void pc_enforce_invincibility(H*h){
 if(!h->stopped&&pc_invincibility_forced(h)&&readmem(h,0x800ed0e8u,4)!=1u)
  writemem(h,0x800ed0e8u,1,4);
}
#endif
