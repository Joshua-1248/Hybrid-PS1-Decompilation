#include "runtime.h"
#include "pc_options.h"
#include "pc_menu.h"
#include "vertical_attacks.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static H*h;
static void put(unsigned a,unsigned v){writemem(h,a,v,4);}
static void init(const char *e){memset(h,0,sizeof *h);assert(load_exe(h,e));h->limit=1000000;h->r[29]=0x801fe000;pc_options=0;pc_true_3d=pc_full_vertical_look=0;pc_extra_cheats=0;}
static void step(void){unsigned before=h->pc;h->yield_at=h->steps+1;execute(h,0);h->yield_at=0;if(h->stopped)fprintf(stderr,"step %08x stopped at %08x: %s\n",before,h->pc,h->reason);assert(!h->stopped);}
static void give(unsigned g,unsigned i){h->give_pending=GIVE_COMMAND(g,i);pc_grant_inventory(h);assert(!h->give_pending);}
static void cheat(const char *e){init(e);put(0x80156ddc,100);writemem(h,0x800ee318,75,2);put(0x8009e764,1);
 for(unsigned i=1;i<=20;i++){give(GIVE_WEAPON,i);unsigned s=i<=16?i+7:i-13;assert(readmem(h,0x8008968c+44*s+18,2)==1);}give(GIVE_WEAPON,GIVE_ALL);
 for(unsigned i=4;i<24;i++)assert(readmem(h,0x8008968c+44*i+18,2)==1);
 for(unsigned i=1;i<=4;i++){put(0x80156e40,0);give(GIVE_KEY,i);unsigned k[]={1,4,2,8};assert(readmem(h,0x80156e40,4)==k[i-1]);}give(GIVE_KEY,GIVE_ALL);assert(readmem(h,0x80156e40,4)==15);
 give(GIVE_AMMO,GIVE_ALL);for(unsigned i=0;i<6;i++)assert(readmem(h,0x800db638+2*i,2)==readmem(h,0x80089c0c+2*i,2));
 writemem(h,0x800db644,0,2);give(GIVE_MINE,1);assert(readmem(h,0x800db644,2)==1);give(GIVE_MINE,GIVE_ALL);assert(readmem(h,0x800db644,2)==15);
 for(unsigned i=0;i<14;i++)writemem(h,0x800dbed2+2*i,1,2);give(GIVE_ITEM,GIVE_ALL);for(unsigned i=0;i<14;i++)assert(readmem(h,0x800dbed2+2*i,2)==0);assert(readmem(h,0x80156dc4,4)==7);assert(readmem(h,0x800db646,2)==3);
 give(GIVE_POWER,6);assert(readmem(h,0x800ee318,2)==60);give(GIVE_POWER,7);assert(readmem(h,0x80156db4,4)==1&&readmem(h,0x80156db8,4)==2100);h->give_pending=GIVE_CURE;pc_grant_inventory(h);assert(!readmem(h,0x80156db4,4)&&!readmem(h,0x80156db8,4));give(GIVE_POWER,GIVE_ALL);assert(readmem(h,0x80156db4,4)==1);
 give(GIVE_HEALTH,GIVE_ALL);assert(readmem(h,0x800ee318,2)==200);writemem(h,0x800ee31a,0,2);give(GIVE_SHIELD,1);assert(readmem(h,0x800ee31a,2)==50);give(GIVE_SHIELD,GIVE_ALL);assert(readmem(h,0x800ee31a,2)==200);
 for(unsigned flags=0;flags<4;flags++){pc_extra_cheats=flags;for(unsigned i=0;i<3;i++){put(0x800ee34c+124*i+4,32);writemem(h,0x800ee34c+124*i+0x1a,41+i,2);}h->pc=0x80024990;h->r[4]=0x800ee2d0;h->r[29]=0x801fe000;h->r[31]=RETURN_PC;step();for(unsigned i=0;i<3;i++)assert(readmem(h,0x800ee34c+124*i+4,4)==32u);}
 for(unsigned freeze=0;freeze<2;freeze++){pc_extra_cheats=freeze?PCX_FREEZE_TIMER:0;put(0x80156ec4,30);put(0x80156ec0,42);put(0x80156ebc,5);h->pc=0x800556cc;step();assert(readmem(h,0x80156ec4,4)==30-!freeze);assert(readmem(h,0x80156ec0,4)==42&&readmem(h,0x80156ebc,4)==5);}
 for(unsigned inf=0;inf<2;inf++){pc_extra_cheats=inf?PCX_INFINITE_MINES:0;writemem(h,0x800db644,5,2);h->pc=0x80026778;h->r[3]=5;h->r[5]=0x800db644;h->r[6]=0x80156e64;h->r[18]=0x800ee2d0;step();assert(readmem(h,0x800db644,2)==5-!inf);assert(readmem(h,0x80156e64,4)==30);}
 puts("inventory, cure, removal, countdown, mine deployment PASS");}
static void menus(void){Controls c;controls_defaults(&c);assert(c.extra_cheats==0);PCMenu m={0};m.open=1;m.page=MENU_MODIFIERS;m.row=9;menu_nav(&m,&c,MENU_ACCEPT);assert(c.extra_cheats==1);m.row=10;menu_nav(&m,&c,MENU_ACCEPT);assert(c.extra_cheats==3);m.page=MENU_CHEATS;m.row=15;menu_nav(&m,&c,MENU_ACCEPT);m.row=17;menu_nav(&m,&c,MENU_ACCEPT);assert(c.extra_cheats==15);m.row=16;menu_nav(&m,&c,MENU_ACCEPT);assert(m.give_pending==GIVE_CURE);m.give_pending=0;m.row=18;menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_GIVE_ROOT);const int n[]={20,4,6,18,10,1,5,1};for(unsigned i=0;i<8;i++){m.row=i;menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_GIVE_WEAPONS+i);menu_nav(&m,&c,MENU_ACCEPT);assert(m.give_pending==GIVE_COMMAND(i+1,1));m.give_pending=0;m.row=n[i];menu_nav(&m,&c,MENU_ACCEPT);assert(m.give_pending==GIVE_COMMAND(i+1,GIVE_ALL));m.give_pending=0;menu_nav(&m,&c,MENU_BACK);assert(m.page==MENU_GIVE_ROOT);}assert(controls_save(&c,"/tmp/hybrid-r139-settings-test.cfg"));Controls d;assert(controls_load(&d,"/tmp/hybrid-r139-settings-test.cfg"));assert(d.extra_cheats==15);remove("/tmp/hybrid-r139-settings-test.cfg");puts("menu subpages, All commands, configuration PASS");}
static void attack(const char*e,int pitch,int melee){init(e);pc_true_3d=pc_full_vertical_look=1;pc_options=PC_VERTICAL_RAY;uint32_t sp=h->r[29];put(0x80156e7c,pitch);int range=melee?256:4000;if(melee){h->pc=0x800633d8;put(sp+0x60,0x800ee2d0);put(sp+0xd4,0x800247c0);put(sp+0x68,1024);put(sp+0x78,100);put(sp+0x80,200);put(sp+0x88,300);h->r[23]=range;}else{h->pc=0x80061090;put(sp+0x78,0x800ee2d0);put(sp+0x10c,0x8002475c);put(sp+0x80,1024);put(sp+0x90,200);put(sp+0x98,300);put(sp+0xa0,range);h->r[30]=100;}
 step();assert(h->pc==0x8005e444);int32_t d[3];pc_attack_full_delta(h,1024,range,d);assert(h->r[6]==100u+(unsigned)d[0]&&h->r[7]==200u+(unsigned)d[2]);assert(readmem(h,sp+0x14,4)==300u+(unsigned)d[1]);
 if(!melee){h->pc=0x80061660;h->r[2]=0x800ee34c;put(sp+0x88,16);writemem(h,0x800ee34c+0x50,512,2);step();assert(readmem(h,0x800ee34c+0x44,2)==1000);if(abs(pitch)==1024){assert(readmem(h,0x800ee34c+0x50,2)==0);assert((int16_t)readmem(h,0x800ee34c+0x4e,2)==(pitch>0?512:-512));}}}
static void vertical_collision(const char*exe,int down,int entity,int reaches,int projectile){
 init(exe);pc_options=PC_VERTICAL_RAY;pc_true_3d=pc_full_vertical_look=1;put(0x80156e7c,down?1024:-1024);
 uint32_t sp=h->r[29],room=0x801575a0,e=0x800ee34c,point=sp+0x60,surface=sp+0x70,ri=sp+0x74,target=sp+0x78;
 h->r[28]=0x80100000;put(h->r[28]+0x1924,1);writemem(h,room+0x20,300,2);writemem(h,room+0x22,100,2);put(room+0x60,entity?e:0);
 put(e+4,16);writemem(h,e+0x12,0,2);writemem(h,e+0x14,50,2);writemem(h,e+0x16,60,2);writemem(h,e+0x18,down?270:160,2);writemem(h,e+0x56,20,2);writemem(h,e+0x1c,15,2);put(e+0x20,0);
 h->r[4]=h->r[6]=50;h->r[5]=h->r[7]=60;put(sp+0x10,200);int end=200+(down?1:-1)*(reaches?200:10);put(sp+0x14,end);put(sp+0x18,0);put(sp+0x1c,0x800ee2d0);put(sp+0x28,!projectile);put(sp+0x30,16);put(sp+0x34,surface);put(sp+0x38,ri);put(sp+0x3c,point);put(sp+0x44,target);
 h->pc=0x8005e444;h->r[31]=projectile?0x80061580:0x8006356c;step();int expected=reaches?(entity&&!projectile?2:1):0;assert(h->r[2]==(unsigned)expected);int hit=expected==2?(down?250:160):expected==1?(down?300:100):end;assert((int16_t)readmem(h,point+2,2)==hit);assert(readmem(h,target,4)==(expected==2?e:0));
 if(expected==2){h->pc=0x8005fd10;h->r[31]=0x800635d0;h->r[4]=50;h->r[5]=60;h->r[6]=200;put(sp+0x14,e);put(sp+0x18,point);put(sp+0x1c,ri);step();assert((int16_t)readmem(h,point+2,2)==(down?258:152));}
 if(projectile&&reaches){put(sp+0x78,0x800ee2d0);put(sp+0x10c,0x8002475c);h->pc=0x80061580;h->r[30]=50;put(sp+0x98,200);put(sp+0x90,60);writemem(h,sp+0x48,50,2);writemem(h,sp+0x4a,down?300:100,2);writemem(h,sp+0x4c,60,2);step();assert(readmem(h,sp+0xa0,4)==100);}
}
int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof *h);assert(h);cheat(argv[1]);menus();for(int p=-1024;p<=1024;p+=256)for(int m=0;m<2;m++)attack(argv[1],p,m);puts("18 full-angle projectile/melee endpoint cases and nine projectile initialization cases PASS");for(int d=0;d<2;d++)for(int a=0;a<2;a++)for(int r=0;r<2;r++)for(int p=0;p<2;p++)vertical_collision(argv[1],d,a,r,p);puts("16 exact vertical surface/actor/no-hit tests and impact refinement PASS");free(h);}
