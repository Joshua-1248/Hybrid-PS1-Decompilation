/* Integration test, uses owner-supplied original retail files. Run from any directory:
 * test_retail_input P69.EXE PROJECT_ROOT (PROJECT_ROOT/bin/game/...)
 * Reaches original input callback after boot, drives host input and tests the
 * actual game-processed halfword at 0x80176218. No guest state injection. */
#include "runtime.h"
#include "pad.h"
#include <assert.h>
#include <stdlib.h>
#include <inttypes.h>
extern void bios_set_root(const char*);
int main(int argc,char**argv){if(argc!=3)return 2;H*h=calloc(1,sizeof *h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);assert(load_exe(h,argv[1]));h->timing_active=1;h->limit=UINT64_MAX;
 const uint16_t buttons[]={0,PAD_DOWN,0,PAD_CROSS,0};const uint16_t expected[]={0,0x4000,0,0x0040,0};
 for(unsigned i=0;i<5;i++){pad_host_set(0,1,buttons[i]);h->yield_at=i==0?1500000000ull:h->steps+282199ull*20;execute(h,1);uint32_t raw=readmem(h,0x800db5e8,4);uint32_t actual=readmem(h,0x80176218,2);printf("step=%"PRIu64" Timer2 callbacks=%"PRIu64" host=%04x raw=%08x guest=%04x expected=%04x\n",h->steps,h->timer2_callbacks,buttons[i],raw,actual,expected[i]);fflush(stdout);if(h->stopped||!h->timer2_callbacks||actual!=expected[i]){fprintf(stderr,"Input integration failed: %s\n",h->reason);free(h);return 1;}}
 puts("Retail input callback: held directional/face button and release PASS");free(h);return 0;}
