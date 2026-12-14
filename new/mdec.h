#ifndef HYBRID_MDEC_H
#define HYBRID_MDEC_H
#include "runtime.h"
int mdec_read(H*,uint32_t,uint32_t*);
int mdec_write(H*,uint32_t,uint32_t);
void mdec_service(H*);
int mdec_valid(const MdecState*);
#endif
