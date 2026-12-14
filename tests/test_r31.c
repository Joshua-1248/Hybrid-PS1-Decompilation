#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_options.h"
#include "pc_menu.h"
#include "damage_indicators.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static const uint32_t base=0x80156eacu, inv=0x800ed0e8u;
static uint32_t raw(H*h,uint32_t a){uint32_t v;memcpy(&v,h->ram+(a&0x1fffffffu),4);return v;}
static void put(H*h,uint32_t a,uint32_t v){writemem(h,a,v,4);}
int main(int argc,char**argv){assert(argc==2);H*h=calloc(1,sizeof *h);assert(h&&load_exe(h,argv[1]));
 /* Native branch sequences which set left/middle/right indicators. */
 const uint32_t sites[]={0x80038384u,0x800383a0u,0x800383bcu,0x800383d8u,0x800383e0u,0x80061f28u,0x80061f44u,0x80061f60u,0x80061f7cu,0x80061f8cu};
 const unsigned bits[]={5,4,2,4,1,5,4,2,1,5};unsigned cases=0;
 for(unsigned opt=0;opt<2;opt++)for(unsigned god=0;god<2;god++)for(unsigned fast=0;fast<2;fast++)for(unsigned i=0;i<sizeof sites/sizeof *sites;i++){
  pc_options=0;put(h,inv,god);for(int j=0;j<3;j++)put(h,base+4*j,0);put(h,base+12,77);
  pc_options=(opt?PC_HIDE_INVINCIBLE_DAMAGE:0)|(fast?PC_MICRO_OPT:0);h->pc=sites[i];h->r[2]=40;h->ldreg=0;h->stopped=0;h->limit=UINT64_MAX;h->yield_at=h->steps+1;execute(h,0);assert(!h->stopped);
  for(int j=0;j<3;j++)assert(raw(h,base+4*j)==((!opt||!god)&&(bits[i]&(1u<<j))?40:0));assert(raw(h,base+12)==77&&raw(h,inv)==god);cases++;
 }
 /* Existing counters clear on next execution boundary, but only when both
  * conditions hold. Verify reads cannot reveal stale counters meanwhile. */
 pc_options=0;put(h,inv,1);for(int i=0;i<3;i++)put(h,base+i*4,23);pc_options=PC_HIDE_INVINCIBLE_DAMAGE;
 for(int i=0;i<3;i++)assert(readmem(h,base+i*4,4)==0&&raw(h,base+i*4)==23);pc_clear_damage_indicators(h);for(int i=0;i<3;i++)assert(raw(h,base+i*4)==0);
 put(h,inv,0);put(h,base,40);assert(readmem(h,base,4)==40);pc_clear_damage_indicators(h);assert(raw(h,base)==40);
 pc_options=0;put(h,inv,1);put(h,base,40);assert(readmem(h,base,4)==40);pc_clear_damage_indicators(h);assert(raw(h,base)==40);
 /* Exercise optimized memory helpers directly, even if damage activation
  * blocks are not selected in the current optimized block list. */
 pc_options=PC_HIDE_INVINCIBLE_DAMAGE|PC_MICRO_OPT;extern void test_micro_indicator(H*);test_micro_indicator(h);
 Controls c,d;controls_defaults(&c);PCMenu m={.open=1,.page=MENU_MODIFIERS,.row=4};menu_nav(&m,&c,MENU_ACCEPT);assert(m.options==PC_HIDE_INVINCIBLE_DAMAGE);c.saved_options=m.options;
 char path[]="/tmp/hybrid-r31-config-XXXXXX";int fd=mkstemp(path);assert(fd>=0);close(fd);assert(controls_save(&c,path)&&controls_load(&d,path)&&d.saved_options==c.saved_options);unlink(path);menu_nav(&m,&c,MENU_ACCEPT);assert(!m.options);
 printf("%u native activation block cases; both conditions, existing counter clear, optimized memory path, adjacent counter preservation, saved modifier PASS\n",cases);free(h);}
#include "micro_ops.h"
void test_micro_indicator(H*h){for(int i=0;i<3;i++){micro_write(h,base+i*4,40,4);assert(!raw(h,base+i*4)&&!micro_read(h,base+i*4,4));}micro_write(h,inv,0,4);micro_write(h,base,40,4);assert(micro_read(h,base,4)==40);}
