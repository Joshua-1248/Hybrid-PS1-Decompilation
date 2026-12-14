#ifndef HYBRID_BOOTSTRAP_H
#define HYBRID_BOOTSTRAP_H
#include "runtime.h"
int boot_load(H*,const char*);
int boot_aot(H*);
int boot_dispatch(H*);
#endif
