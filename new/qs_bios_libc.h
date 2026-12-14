#include "quicksave.h"
int qs_libc(QS*q,H*h){(void)h;return qs_field(q,&rand_seed,sizeof rand_seed)&&qs_field(q,&heap_base,sizeof heap_base)&&qs_field(q,&heap_size,sizeof heap_size);}
