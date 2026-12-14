#ifndef HYBRID_RUNTIME_HOOK_ROUTE_H
#define HYBRID_RUNTIME_HOOK_ROUTE_H
#include "runtime.h"
/* R130: exact original PC hook sites. Pending text-mode restoration is
 * checked separately by execute. No guest instruction or device work skipped.
 * Keep tests/test_r130_routes.py in sync with changes to runtime hooks. */
static inline int runtime_hook_entry(uint32_t pc){
 static const uint32_t bits[3264]={
  [0]=0x00000002u,
  [6]=0x00020000u,
  [101]=0x00080000u,
  [137]=0x00800000u,
  [228]=0x00000020u,
  [249]=0x00400000u,
  [275]=0x41000000u,
  [278]=0x00000002u,
  [282]=0x08000000u,
  [291]=0x00000004u,
  [301]=0x00020000u,
  [302]=0x04004000u,
  [303]=0x20000000u,
  [374]=0x00080000u,
  [379]=0x02000000u,
  [547]=0x00000100u,
  [671]=0x00400000u,
  [1473]=0x00000002u,
  [1929]=0x80000000u,
  [1936]=0x04000000u,
  [2061]=0x00020000u,
  [2111]=0x00000010u,
  [2124]=0x00000080u,
  [2127]=0x00000800u,
  [2130]=0x44000000u,
  [2132]=0x00000200u,
  [2150]=0x00000010u,
  [2160]=0x00000001u,
  [2161]=0x01000000u,
  [2164]=0x20000000u,
  [2220]=0x00400000u,
  [2410]=0x02000000u,
  [2433]=0x00000002u,
  [2517]=0x00000001u,
  [3008]=0x40000000u,
  [3013]=0x00400000u,
  [3258]=0x00001000u,
  [3263]=0x00400000u,
 };
 uint32_t off=pc-0x8001dd80u;
 return !(off&3u)&&off<0x66000u&&((bits[off>>7]>>(off>>2&31u))&1u);
}
#endif
