#include "runtime.h"
#include "pc_menu.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static H *h;
static void reset(uint32_t pc,uint32_t flags){memset(h,0,sizeof *h);h->pc=pc;h->limit=UINT64_MAX;pc_options=flags;}
static void block(void){assert(aot_dispatch(h));assert(!h->stopped);}
static void death(uint32_t flags,unsigned expected){reset(0x800266f4,flags);h->r[18]=0x80100000;h->r[7]=0x80101000;writemem(h,0x80100048,1,2);block();assert(readmem(h,0x80100048,2)==0);assert(readmem(h,0x80101000,4)==expected);}
static void pant(unsigned hp,uint32_t flags,uint32_t dest){reset(0x80025c54,flags);h->r[18]=0x80100000;writemem(h,0x80100048,hp,2);block();assert(h->pc==dest);}
static void pain(unsigned hp,uint32_t flags,uint32_t dest){reset(0x800379b0,flags);h->r[16]=0x80100000;writemem(h,0x80100048,hp,2);block();assert(h->pc==dest);}
static void fps(uint32_t flags,uint32_t dest,uint32_t mode_dest){reset(0x80019374,flags);writemem(h,0x8009e944,2,4);block();assert(h->pc==dest);assert(readmem(h,0x8009e944,4)==2);h->pc=0x800291bc;writemem(h,0x8009e774,0,4);block();assert(h->pc==mode_dest);assert(readmem(h,0x8009e774,4)==0);}
static void magazine(uint32_t flags,unsigned expected){reset(0x80026d00,flags);h->r[17]=0x8008968c;writemem(h,0x80156dbc,0,4);writemem(h,0x80089695,5,1);writemem(h,0x80089696,1,1);block();assert(readmem(h,0x80089695,1)==expected);}
static void lookahead(uint32_t flags,unsigned expected){reset(0x80026990,flags);h->r[16]=0x80156d70;h->r[3]=42;writemem(h,0x80156e7c,7,4);block();assert(readmem(h,0x80156e7c,4)==expected);}
static void accel(uint32_t flags,unsigned expected){reset(0x80025114,flags);h->r[3]=300;h->r[5]=0x80156e60;writemem(h,0x80156e14,18,4);block();assert(readmem(h,0x80156e60,4)==expected);assert(readmem(h,0x80156e14,4)==18);}
static void moon(uint32_t flags,unsigned held,unsigned expected){reset(0x80027360,flags);h->r[18]=0x80100000;h->r[19]=held;h->r[2]=0xff00;h->r[3]=16;writemem(h,0x8009e948,0x4000,2);block();assert(readmem(h,0x8010004e,2)==expected);}
static void timeout(unsigned p,unsigned expected){reset(0x8006d664,0);clock_set_percent(h,p);h->r[5]=1;h->r[29]=0x801f0000;block();assert(readmem(h,0x801efff0,4)==expected);}
static void grant(void){reset(0x80025a58,0);for(unsigned i=0;i<32;i++){uint32_t a=0x8008968cu+44*i;writemem(h,a+11,i==16?255:12,1);writemem(h,a+9,2,1);}for(unsigned i=0;i<7;i++)writemem(h,0x80089c0cu+2*i,100+i,2);writemem(h,0x80156e40u,0x80,4);h->give_pending=1;pc_grant_inventory(h);assert(!h->give_pending);for(unsigned i=0;i<32;i++){uint32_t a=0x8008968cu+44*i;assert(readmem(h,a+18,2)==(i>=4&&i<24));assert(readmem(h,a+9,1)==(i>=4&&i<24&&i!=16?12:2));}for(unsigned i=0;i<7;i++)assert(readmem(h,0x800db638u+2*i,2)==100+i);assert(readmem(h,0x80156e40u,4)==0x8f);}
extern void pc_apply_analog_pitch(H*);
extern void pc_apply_analog_move(H*);
static void analog_move(void){
 reset(0x800274b8,PC_ANALOG_MOVE);
 writemem(h,0x80156de8u,320,4);writemem(h,0x80156df0u,(uint32_t)-208,4);writemem(h,0x80156dfcu,128,4);writemem(h,0x80156df4u,384,4);
 pc_move_forward=32767;pc_move_strafe=-32767;pc_move_turn=16384;pc_apply_analog_move(h);
 assert(readmem(h,0x80156e44u,4)==320&&(int32_t)readmem(h,0x80156e5cu,4)==-128&&readmem(h,0x80156e60u,4)==192);
 pc_move_forward=-32767;pc_apply_analog_move(h);assert((int32_t)readmem(h,0x80156e44u,4)==-208);
 h->r[16]=0x1000;pc_move_forward=32767;pc_apply_analog_move(h);assert((int32_t)readmem(h,0x80156e44u,4)==-208);h->r[16]=0;
 writemem(h,0x80156e98u,1,4);pc_apply_analog_move(h);assert((int32_t)readmem(h,0x80156e44u,4)==-208);writemem(h,0x80156e98u,0,4);
 writemem(h,0x8009e8f0u,0x100,2);writemem(h,0x80156e20u,352,4);writemem(h,0x80156e04u,608,4);pc_apply_analog_move(h);assert(readmem(h,0x80156e44u,4)==352);h->r[16]=0x100;pc_apply_analog_move(h);assert(readmem(h,0x80156e44u,4)==608);
 pc_options=0;pc_move_forward=-32767;pc_apply_analog_move(h);assert(readmem(h,0x80156e44u,4)==608);pc_move_forward=pc_move_strafe=pc_move_turn=0;
 assert(controls_axis_normalize(16000,16000)==0);assert(controls_axis_normalize(32767,16000)==32767);assert(controls_axis_normalize(-32768,16000)==-32767);assert(controls_axis_normalize(24384,16000)>16000&&controls_axis_normalize(24384,16000)<17000);
}
static void pitch(void){
 reset(0x80026aec,PC_VERTICAL_LOOK);
 pc_pitch_delta=8;writemem(h,0x80156e7c,10,4);writemem(h,0x80156e78,1,4);pc_apply_analog_pitch(h);
 assert(readmem(h,0x80156e7c,4)==18&&readmem(h,0x80156e78,4)==0);
 pc_pitch_delta=16;writemem(h,0x80156e7c,335,4);pc_apply_analog_pitch(h);assert(readmem(h,0x80156e7c,4)==340);
 pc_pitch_delta=-16;writemem(h,0x80156e7c,(uint32_t)-335,4);pc_apply_analog_pitch(h);assert((int32_t)readmem(h,0x80156e7c,4)==-340);
 pc_options=0;pc_apply_analog_pitch(h);assert((int32_t)readmem(h,0x80156e7c,4)==-340);pc_pitch_delta=0;
 assert(controls_pitch_delta(0,16000)==0);assert(controls_pitch_delta(16000,16000)==0);assert(controls_pitch_delta(16001,16000)==1);assert(controls_pitch_delta(32767,16000)==16);assert(controls_pitch_delta(-32768,16000)==-16);
}
static void aim_gate(uint32_t flags,int analog,uint32_t dest){
 reset(0x800268bc,flags);pc_pitch_delta=analog;h->r[28]=0x80100000;writemem(h,0x80101934,0x80110000,4);block();assert(h->pc==dest);assert(readmem(h,0x80101934,4)==0x80110000);pc_pitch_delta=0;
}
static void center_gate(uint32_t flags,int analog,uint32_t dest){
 reset(0x800269c8,flags);pc_pitch_delta=analog;writemem(h,0x80156e78,1,4);block();assert(h->pc==dest);assert(readmem(h,0x80156e78,4)==1);pc_pitch_delta=0;
}
static void analog_dispatch(void){
 reset(0x800274b8,PC_ANALOG_MOVE);h->r[18]=0x80100000;writemem(h,0x8010001e,100,2);writemem(h,0x80156df4,384,4);pc_move_turn=16384;h->yield_at=1;execute(h,1);assert(!h->stopped&&readmem(h,0x8010001e,2)==112&&h->pc==0x80027574);pc_move_turn=0;
 reset(0x80026aec,PC_VERTICAL_LOOK);pc_pitch_delta=8;writemem(h,0x80156e7c,10,4);h->yield_at=1;execute(h,1);assert(!h->stopped&&h->pc==0x80024340&&readmem(h,0x80156e7c,4)==18);pc_pitch_delta=0;
}
extern int pc_debug_dispatch(H*);
static void debug_shortcut(void){
 reset(0x80029b64,0);h->exec_depth=1;pc_debug_request=PC_DEBUG_AI;
 h->r[23]=1;assert(!pc_debug_dispatch(h));h->r[23]=0;
 h->irq_active=1;assert(!pc_debug_dispatch(h));h->irq_active=0;
 h->ldreg=2;assert(!pc_debug_dispatch(h));h->ldreg=0;
 h->exec_depth=2;assert(!pc_debug_dispatch(h));h->exec_depth=1;
 writemem(h,0x8009e906,1,2);assert(!pc_debug_dispatch(h));writemem(h,0x8009e906,0,2);
 assert(pc_debug_dispatch(h)&&h->pc==0x80029b84&&pc_debug_request==PC_DEBUG_AI);
 block();assert(h->pc==0x80048994&&h->r[31]==0x80029b94&&h->r[23]==1);
 h->pc=0x8004be04;assert(pc_debug_dispatch(h)&&h->pc==0x8004be64&&readmem(h,0x8009e830,4)==1&&!pc_debug_request);
 block();assert(h->pc==0x8004907c&&h->r[31]==0x8004be6c);
 h->pc=0x8004be6c;block();assert(h->pc==0x8004a1d0&&h->r[31]==0x8004be74);
 reset(0x8004be04,0);h->exec_depth=1;pc_debug_request=PC_DEBUG_SCREEN;
 assert(pc_debug_dispatch(h)&&h->pc==0x8004bf5c&&!pc_debug_request);
 assert(readmem(h,0x8009e7ec,4)==1&&readmem(h,0x800ed110,4)==1);
 block();assert(h->pc==0x8004c37c&&h->r[31]==0x8004bf64);
 reset(0x80029b64,0);assert(!pc_debug_dispatch(h));
 Controls c;controls_defaults(&c);PCMenu m={0};menu_toggle(&m);m.page=MENU_DEBUG;m.row=4;menu_nav(&m,&c,MENU_ACCEPT);assert(!m.open&&m.debug_request==PC_DEBUG_AI&&m.debug_queued==PC_DEBUG_AI);
 menu_toggle(&m);m.page=MENU_DEBUG;m.row=4;menu_nav(&m,&c,MENU_ACCEPT);assert(m.open&&m.debug_request==PC_DEBUG_CANCEL&&!m.debug_queued);
 m.row=5;menu_nav(&m,&c,MENU_ACCEPT);assert(!m.open&&m.debug_request==PC_DEBUG_SCREEN);
}
int main(void){h=calloc(1,sizeof *h);assert(h);debug_shortcut();death(0,1);death(PC_CANNOT_DIE,0);pant(10,PC_PANT10,0x80025c6c);pant(11,PC_PANT10,0x80025c7c);pant(11,0,0x80025c6c);pain(12,PC_PAIN13,0x80037afc);pain(13,PC_PAIN13,0x800379c4);pain(13,0,0x80037afc);fps(0,0x80019398,0x8002926c);fps(PC_FPS,0x800193a0,0x800291d0);magazine(0,4);magazine(PC_NO_RELOAD,5);lookahead(0,42);lookahead(PC_NO_LOOKAHEAD,7);moon(0,0x4000,0xff10);moon(PC_MOON_JUMP,0x4000,0xf980);moon(PC_MOON_JUMP,0,0xff10);timeout(100,32768);timeout(200,65536);timeout(800,262144);accel(0,282);accel(PC_NO_TURN_ACCEL,45);grant();pitch();analog_move();analog_dispatch();aim_gate(0,0,0x800268cc);aim_gate(PC_NO_VERTICAL_AIM,0,0x800269c8);aim_gate(PC_NO_AUTO_CENTER,0,0x800268cc);aim_gate(PC_VERTICAL_LOOK,4,0x800269c8);center_gate(0,0,0x800269dc);center_gate(PC_NO_AUTO_CENTER,0,0x80026a44);center_gate(PC_NO_VERTICAL_AIM,0,0x800269dc);center_gate(PC_VERTICAL_LOOK,-4,0x80026a44);free(h);pc_options=0;
 Controls c;controls_defaults(&c);PCMenu m={0};menu_toggle(&m);for(int r=2;r<=5;r++){m.row=r;menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_ENHANCE+r-2);menu_nav(&m,&c,MENU_ACCEPT);assert(m.options);menu_nav(&m,&c,MENU_ACCEPT);assert(!m.options);menu_nav(&m,&c,MENU_BACK);assert(m.page==MENU_ROOT);}m.row=1;menu_nav(&m,&c,MENU_ACCEPT);for(int r=6;r<=8;r++){m.row=r;menu_nav(&m,&c,MENU_ACCEPT);assert(m.options==1u<<(r-6));menu_nav(&m,&c,MENU_ACCEPT);assert(!m.options);}m.row=9;menu_nav(&m,&c,MENU_ACCEPT);assert(m.cheat_pending==1u<<9);m.row=12;menu_nav(&m,&c,MENU_ACCEPT);assert(m.give_pending);m.page=MENU_ENHANCE;m.row=2;menu_nav(&m,&c,MENU_ACCEPT);assert(m.options==PC_VERTICAL_LOOK);menu_nav(&m,&c,MENU_ACCEPT);assert(!m.options);m.row=3;menu_nav(&m,&c,MENU_ACCEPT);assert(m.options==PC_ANALOG_MOVE);menu_nav(&m,&c,MENU_ACCEPT);assert(!m.options);m.page=MENU_PREF;m.row=2;menu_nav(&m,&c,MENU_ACCEPT);assert(m.options==PC_NO_VERTICAL_AIM);m.row=3;menu_nav(&m,&c,MENU_ACCEPT);assert(m.options==(PC_NO_VERTICAL_AIM|PC_NO_AUTO_CENTER));puts("R21 native debug dispatch and cancel; R19 options: independent pitch preferences, stick look clamps, analog movement and native dispatch, one-shot inventory grant, R16 regression, moon-jump held/released velocity, acceleration override and restoration, menu toggles PASS");}
