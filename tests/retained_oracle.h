/* Test only. Address offsets are obtained from the exact retained ELF. */
#include <dlfcn.h>
#include <link.h>
#include <assert.h>
#include "oracle_offsets.h"
extern uintptr_t oracle_base;
static void oracle_open(const char *path){void *p=dlopen(path,RTLD_NOW|RTLD_LOCAL);if(!p){fprintf(stderr,"dlopen: %s\n",dlerror());abort();}struct link_map *m=NULL;assert(!dlinfo(p,RTLD_DI_LINKMAP,&m)&&m);oracle_base=m->l_addr;}
#define OFN(name,type) ((type)(oracle_base+OFF_##name))
#define pc_options (*((uint32_t*)(oracle_base+OFF_pc_options)))
