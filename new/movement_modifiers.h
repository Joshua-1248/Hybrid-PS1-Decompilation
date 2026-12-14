#ifndef HYBRID_MOVEMENT_MODIFIERS_H
#define HYBRID_MOVEMENT_MODIFIERS_H
#include "pc_options.h"
/* Retail JP 5.877: three movement presets, each with distinct signed
 * forward/backward/strafe caps. Only the player movement reads are changed. */
static inline uint32_t pc_strafe_source(uint32_t a,uint32_t options){
 if(a==0x80156e00u||a==0x80156e1cu||a==0x80156e38u)return (options&(PC_STRAFE_BACK|PC_STRAFE_FORWARD))?a-20u:a;
 if(a!=0x80156dfcu&&a!=0x80156e18u&&a!=0x80156e34u)return a;
 return (options&PC_STRAFE_FORWARD)?a-20u:(options&PC_STRAFE_BACK)?a-12u:a;
}
static inline int pc_strafe_read(uint32_t a,uint32_t pc,uint32_t options){
 return pc>=0x80024f94u&&pc<0x80025a58u&&pc_strafe_source(a,options)!=a;
}
static inline uint32_t pc_strafe_magnitude(uint32_t v){return (int32_t)v<0?0u-v:v;}
#endif
