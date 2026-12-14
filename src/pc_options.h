#ifndef HYBRID_PC_OPTIONS_H
#define HYBRID_PC_OPTIONS_H
#include <stdint.h>
/* Host options. Default zero preserves retail behavior. */
enum { PC_CANNOT_DIE=1u<<0, PC_RAPID_FIRE=1u<<1, PC_NO_RELOAD=1u<<2,
 PC_FPS=1u<<3, PC_NO_DITHER=1u<<4, PC_NO_LOOKAHEAD=1u<<5,
 PC_PANT10=1u<<6, PC_PAIN13=1u<<7, PC_NO_TURN_ACCEL=1u<<8, PC_MOON_JUMP=1u<<9, PC_NO_VERTICAL_AIM=1u<<10, PC_NO_AUTO_CENTER=1u<<11, PC_VERTICAL_LOOK=1u<<12, PC_ANALOG_MOVE=1u<<13, PC_NO_AFFINE=1u<<14, PC_NO_WARP=1u<<15, PC_MODERN=1u<<16, PC_NO_TARGET_LOCK=1u<<17, PC_FULL_NOCLIP=1u<<18, PC_WINDOW_3D=1u<<19, PC_ALWAYS_RUN=1u<<20, PC_AIR_CONTROL=1u<<21, PC_SWAP_CONFIRM=1u<<22, PC_TRUE_COLOR=1u<<23, PC_ENGLISH=1u<<24, PC_NO_PLAYER_VOICE=1u<<25, PC_VERTICAL_RAY=1u<<26, PC_GEOMETRY_CRACK_FIX=1u<<27, PC_MICRO_OPT=1u<<28, PC_HIDE_INVINCIBLE_DAMAGE=1u<<29 };
#define PC_STRAFE_BACK (UINT32_C(1)<<30)
#define PC_STRAFE_FORWARD (UINT32_C(1)<<31)
#define PC_PERSIST_MASK UINT32_MAX
extern int pc_vertical_autoaim;
extern int pc_no_invincible_pushback;
extern uint32_t pc_voice_mute_mask;
extern int pc_weapon_melee_sound;
#define PC_VOICE_MASK ((UINT32_C(1)<<20)-1)
#define PC_VOICE_DEATH (UINT32_C(1)<<1)
#define PC_VOICE_HEALTH_LOW (UINT32_C(1)<<10)
#define PC_VOICE_PAIN(i) (UINT32_C(1)<<(16+(i)))
/* The global switch is permission, never a force-enable override. The
 * category selection is retained even while all player voice is disabled. */
static inline int pc_voice_category_muted(uint32_t options,uint32_t mask,unsigned category){
 return (options&PC_NO_PLAYER_VOICE)!=0 || (category<20 && (mask&(UINT32_C(1)<<category))!=0);
}


extern uint32_t pc_saved_cheat_mask,pc_saved_cheat_state;
extern uint32_t pc_options;
extern uint32_t pc_extra_cheats;
enum { PCX_REMOVE_POISON=1, PCX_REMOVE_TAINTED=2, PCX_FREEZE_TIMER=4, PCX_INFINITE_MINES=8, PCX_MASK=15 };
enum { GIVE_LEGACY=1, GIVE_CURE=2, GIVE_WEAPON=1, GIVE_KEY=2, GIVE_AMMO=3, GIVE_ITEM=4, GIVE_POWER=5, GIVE_MINE=6, GIVE_HEALTH=7, GIVE_SHIELD=8, GIVE_ALL=255 };
#define GIVE_COMMAND(group,index) (((group)<<8)|(index))
extern int pc_full_vertical_look; /* requested modifier; effective only with True 3D */
extern int pc_true_3d; /* host-only enhanced visibility preference */
enum { PC_RETAIL_PITCH_LIMIT=340, PC_FULL_PITCH_LIMIT=1024 };
static inline int pc_pitch_limit(void){return pc_true_3d&&pc_full_vertical_look?PC_FULL_PITCH_LIMIT:PC_RETAIL_PITCH_LIMIT;}
/* Extended model clipping is part of the optional True 3D path,
 * independent of legacy silhouette repair or the crack-fix setting. */
static inline int pc_full_model_clip(void){return pc_true_3d&&(pc_options&PC_WINDOW_3D);}
static inline int pc_capture_projection(void){return pc_true_3d || (pc_options&(PC_NO_AFFINE|PC_NO_WARP|PC_GEOMETRY_CRACK_FIX));}
/* One-shot native debug menu request, consumed only in native pause/options. */
enum { PC_DEBUG_NONE, PC_DEBUG_AI, PC_DEBUG_SCREEN, PC_DEBUG_CANCEL };
extern unsigned pc_debug_request;
extern int pc_move_forward,pc_move_strafe,pc_move_turn; /* normalized signed stick axes */
extern uint16_t pc_modern_actions;
extern unsigned pc_extra_actions;
enum { PC_QUICK_TURN=1, PC_NEXT_WEAPON=2, PC_PREV_WEAPON=4, PC_MAP_ZOOM_IN=32, PC_MAP_ZOOM_OUT=64, PC_MAP_TOGGLE=128 };
extern int pc_pitch_delta; /* host stick, zero unless active and focused */
#endif
