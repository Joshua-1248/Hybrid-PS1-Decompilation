#include "player_preferences.h"
#include "pc_menu.h"
#include "quicksave.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define INV 0x800ed0e8u
#define PLAYER 0x800ee2d0u
#define QUEUE 0x80105838u
static H *h;
static const char *exe;
static void reset(unsigned options){pc_options=options;pc_saved_cheat_mask=pc_saved_cheat_state=0;memset(h,0,sizeof *h);assert(load_exe(h,exe));h->limit=UINT64_MAX;h->r[28]=0x80100000;}
static void step(void){h->yield_at=h->steps+1;execute(h,0);h->yield_at=0;assert(!h->stopped);}
static void run_to(uint32_t dest){for(unsigned n=0;n<256&&h->pc!=dest;n++)step();assert(h->pc==dest);}
/* Run original Player 2 Triangle check (pad state, cooldown and XOR), then
 * follow native invincibility bit propagation into the player actor flags. */
static void triangle(unsigned forced,unsigned micro,unsigned initial){
 reset(micro?PC_MICRO_OPT:0);writemem(h,INV,initial,4);pc_saved_cheat_mask=forced;pc_saved_cheat_state=forced;
 writemem(h,0x8017621a,0x10,2);writemem(h,h->r[28]+0x1824,UINT32_MAX,4);
 h->pc=0x8002646c;run_to(0x8002655c);unsigned expected=forced?1:!initial;
 assert(readmem(h,INV,4)==expected);assert(!!(readmem(h,PLAYER+4,4)&0x20000000u)==expected);
 assert(readmem(h,0x800ed0f8,4)==1&&readmem(h,0x800ed0fc,4)==1);
 assert(readmem(h,h->r[28]+0x1824,4)==20);
 /* release and press again after original cooldown */
 writemem(h,0x8017621a,0,2);h->pc=0x8002646c;run_to(0x8002655c);assert(readmem(h,INV,4)==expected);
 writemem(h,h->r[28]+0x1824,UINT32_MAX,4);writemem(h,0x8017621a,0x10,2);h->pc=0x8002646c;run_to(0x8002655c);assert(readmem(h,INV,4)==(forced?1:!expected));
 if(forced){
  writemem(h,0x800ee318,1,2);writemem(h,0x8009e764,1,2);writemem(h,PLAYER+0x48,100,2);
  h->pc=0x8003779c;h->r[31]=RETURN_PC;h->r[4]=25;h->r[5]=0;h->r[6]=0;execute(h,0);
  assert(!h->stopped&&h->pc==RETURN_PC&&readmem(h,PLAYER+0x48,2)==100&&readmem(h,QUEUE+8,2)==0);
 }
}
/* Actual native descriptor-selection blocks cover every pain variant, including
 * high pain/low health. The shared scheduler allocates a real queue record
 * with the preference ON, and no record with it OFF. */
static const uint32_t paths[]={0x800379ec,0x80037a18,0x80037a90,0x80037afc};
static void voice(unsigned variant,unsigned mute,unsigned micro){
 reset((mute?PC_NO_PLAYER_VOICE:0)|(micro?PC_MICRO_OPT:0));
 h->pc=paths[variant];h->r[5]=2;h->r[16]=PLAYER;h->r[17]=20;h->r[18]=0;h->r[19]=0;
 /* The original scheduler's group 2 concurrency limit is two in retail data. */
 writemem(h,PLAYER+0x48,variant==3?(uint16_t)-5:80,2);
 /* reserve a caller frame below stack top, as in the original damage function */
 h->r[29]-=64;writemem(h,h->r[29]+0x38,RETURN_PC,4);
 run_to(0x800692e4);assert(h->r[31]==0x80037b34&&h->r[4]==0x8009d31c+8*variant&&h->r[5]==2);
 h->yield_at=0;execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC);
 assert(readmem(h,QUEUE+8,2)==(mute?0:(variant==3?0x47:0x43)));
 assert(readmem(h,0x800f5432,1)==(mute?0:1));
 assert(readmem(h,PLAYER+0x48,2)==(variant==3?0:80));
 assert(readmem(h,0x80156eb8,4)>0);
}
static void xa_death(unsigned bank,unsigned mute,unsigned micro){
 reset((mute?PC_NO_PLAYER_VOICE:0)|(micro?PC_MICRO_OPT:0));
 writemem(h,0x8009e8ce,bank,2);h->r[18]=PLAYER;h->r[7]=0x80156eb8;h->r[5]=1;
 h->pc=0x8002667c;step();assert(h->pc==0x80069e04&&h->r[31]==0x800266a4&&h->r[4]==bank&&h->r[5]==1&&h->r[6]==1);
 step();assert(h->pc==(mute?0x80026700u:0x80069e2cu));assert(readmem(h,0x80156eb8,4)==2);
}
static void full_damage(unsigned damage,unsigned mute,unsigned micro){
 reset((mute?PC_NO_PLAYER_VOICE:0)|(micro?PC_MICRO_OPT:0));
 writemem(h,0x800ee318,1,2);writemem(h,0x8009e764,1,2);writemem(h,PLAYER+0x48,100,2);
 h->pc=0x8003779c;h->r[31]=RETURN_PC;h->r[4]=damage;h->r[5]=0;h->r[6]=0;
 execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC);
 assert(readmem(h,PLAYER+0x48,2)==(damage>100?0:100-damage));assert(readmem(h,0x80156eb8,4)>0);
 assert((readmem(h,QUEUE+8,2)!=0)==!mute);
}
static void unrelated(void){
 reset(PC_NO_PLAYER_VOICE);h->pc=0x800692e4;h->r[31]=RETURN_PC;h->r[4]=0x8009d31c;h->r[5]=2;h->r[6]=3;h->r[29]-=64;writemem(h,h->r[29]+0x20,256,4);writemem(h,h->r[29]+0x24,256,4);execute(h,0);assert(!h->stopped&&readmem(h,QUEUE+8,2)==0x43); /* shared descriptor, unrelated caller */
 reset(PC_NO_PLAYER_VOICE);h->pc=0x800692e4;h->r[31]=RETURN_PC;h->r[4]=0x8009d35c;h->r[5]=0;h->r[6]=3;h->r[29]-=64;writemem(h,h->r[29]+0x20,256,4);writemem(h,h->r[29]+0x24,256,4);execute(h,0);assert(!h->stopped&&readmem(h,QUEUE+8,2)==0x43); /* other sound */
}
static void persistence(void){
 reset(0);char path[128],msg[256];snprintf(path,sizeof path,"/tmp/hybrid-r72-%ld.qs",(long)getpid());assert(quicksave_write(h,path,msg,sizeof msg));
 Controls c;controls_defaults(&c);PCMenu pref={.open=1,.page=MENU_PREF,.row=6};menu_nav(&pref,&c,MENU_ACCEPT);assert(pref.page==MENU_VOICE);menu_nav(&pref,&c,MENU_ACCEPT);assert(pref.options&PC_NO_PLAYER_VOICE);menu_nav(&pref,&c,MENU_ACCEPT);assert(!(pref.options&PC_NO_PLAYER_VOICE));PCMenu m={.open=1,.page=MENU_CHEATS,.row=0};menu_nav(&m,&c,MENU_ACCEPT);assert(m.cheat_pending==1&&m.cheat_state==1);
 pc_saved_cheat_mask=pc_saved_cheat_state=1;pc_enforce_invincibility(h);assert(readmem(h,INV,4)==1);assert(quicksave_load(h,path,msg,sizeof msg));assert(readmem(h,INV,4)==1);unlink(path);
 writemem(h,0xa00ed0e8,0,4);assert(readmem(h,INV,4)==1);writemem(h,0x000ed0e8,0,4);assert(readmem(h,INV,4)==1);
 menu_nav(&m,&c,MENU_ACCEPT);assert(!m.cheat_state);pc_saved_cheat_state=0;writemem(h,INV,0,4);assert(!readmem(h,INV,4));
 h->boot_phase=1;pc_saved_cheat_state=1;writemem(h,INV,0,4);pc_enforce_invincibility(h);assert(!readmem(h,INV,4));
}
int main(int argc,char**argv){assert(argc==2);exe=argv[1];h=calloc(1,sizeof *h);assert(h);for(unsigned m=0;m<2;m++){for(unsigned v=0;v<4;v++)for(unsigned q=0;q<2;q++){voice(v,q,m);xa_death(v,q,m);full_damage((unsigned[]){5,20,40,150}[v],q,m);}for(unsigned f=0;f<2;f++)for(unsigned i=0;i<2;i++)triangle(f,m,i);}unrelated();persistence();puts("16 native damage-sound scheduling cases, 16 XA death request cases, 16 complete native damage calls; 8 native Triangle sequences with release and repeat; unrelated effects, both menu toggles, actual damage immunity after Triangle and Quickload persistence PASS");free(h);}
