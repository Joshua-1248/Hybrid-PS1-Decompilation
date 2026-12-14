#ifndef HYBRID_MICRO_DISPATCH_H
#define HYBRID_MICRO_DISPATCH_H
#include "runtime.h"
/* Replacement blocks are opt-in. Unknown entries fall back to original AOT. */
int micro_dispatch(H *h);
#endif
