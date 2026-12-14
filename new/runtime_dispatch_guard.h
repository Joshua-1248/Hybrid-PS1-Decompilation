#ifndef HYBRID_RUNTIME_DISPATCH_GUARD_H
#define HYBRID_RUNTIME_DISPATCH_GUARD_H
#include "runtime.h"
/* R129: exact entry set of platform_dispatch in src/platform.c. No range
 * approximation: all other PCs return 0 without touching machine state. */
static inline int platform_service_entry(uint32_t pc){
 switch(pc){
 case 0x8006edc8u: case 0x8006edccu:
 case 0x8006d414u: case 0x8006d2dcu: case 0x8006d37cu:
 case 0xc00u: case 0xc10u: case 0xc20u:
 case 0x8006c990u: case 0x8006c9a0u:
 case 0xa0u: case 0xb0u: case 0xc0u: return 1;
 default: return 0;
 }
}
/* No side effects in timing_irq prior to these guards. Do not skip timing_sync. */
static inline int timing_irq_ready(const H*h){
 return !h->stopped&&!h->irq_active&&h->irq_enabled&&!h->ldreg&&(h->irq_status&h->irq_mask);
}
#endif
