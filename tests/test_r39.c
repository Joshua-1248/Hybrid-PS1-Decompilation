#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_menu.h"
#include "movement_modifiers.h"
#include "vertical_autoaim.h"
#include "micro_ops.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
extern void pc_apply_analog_move(H*);
static H*h;
static void put(uint32_t a,uint32_t v){writemem(h,a,v,4);}
static int32_t raw(uint32_t a){int32_t v;memcpy(&v,h->ram+(a&0x1fffffffu),4);return v;}
static int magnitude(int v){return v<0?-v:v;}
static int movement(int mode,unsigned pad,uint32_t opt,int player){
 pc_options=0;h->at=0;put(0x80156e44,0);put(0x80156e5c,0);put(0x80156e58,0);put(0x80156e60,0);
 for(int m=0;m<3;m++)for(int j=0;j<7;j++)put(0x80156de8+m*28+j*4,(uint32_t)(int32_t)(int16_t)readmem(h,0x80096a1c+56*player+8+14*m+2*j,2));
 writemem(h,0x8009e8f0,mode?2:0,2);pc_options=opt;
 for(int i=0;i<150;i++){h->pc=0x80024f94;h->r[4]=pad|(mode==1?2:0);h->r[31]=RETURN_PC;h->ldreg=0;h->stopped=0;h->limit=UINT64_MAX;execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC);}
 return magnitude(raw((pad&12)?0x80156e5c:0x80156e44));
}
int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h&&load_exe(h,argv[1]));
 unsigned cases=0;
 for(int player=0;player<4;player++)for(int mode=0;mode<3;mode++)for(int micro=0;micro<2;micro++){
  uint32_t flag=micro?PC_MICRO_OPT:0;int f=movement(mode,0x1000,flag,player),b=movement(mode,0x4000,flag,player);int f1=movement(mode,4,flag|PC_STRAFE_FORWARD,player),f2=movement(mode,8,flag|PC_STRAFE_FORWARD,player),b1=movement(mode,4,flag|PC_STRAFE_BACK,player),b2=movement(mode,8,flag|PC_STRAFE_BACK,player);
  printf("player %d mode %d micro %d f %d strafe %d/%d b %d strafe %d/%d\n",player,mode,micro,f,f1,f2,b,b1,b2);assert(f==f1&&f==f2&&b==b1&&b==b2);cases+=4;
 }
 printf("%u actual native terminal speed comparisons\n",cases);
 pc_options=0;h->at=0;
 for(int m=0;m<3;m++){uint32_t base=0x80156de8+m*28;put(base,240+64*m);put(base+8,(uint32_t)(-128-32*m));put(base+4,8);put(base+20,96);h->at=0x800251c4;pc_options=PC_STRAFE_BACK;assert(readmem(h,base+20,4)==128u+32*m&&micro_read(h,base+20,4)==128u+32*m);pc_options=PC_STRAFE_FORWARD;assert(readmem(h,base+20,4)==240u+64*m);h->at=0;assert(readmem(h,base+20,4)==96);pc_options=0;}
 for(int m=0;m<3;m++)for(int sign=-1;sign<=1;sign+=2){writemem(h,0x8009e8f0,m?2:0,2);h->r[16]=m==1?2:0;put(0x80156e98,0);pc_move_strafe=sign*32767;pc_options=PC_ANALOG_MOVE|PC_STRAFE_BACK;pc_apply_analog_move(h);assert(raw(0x80156e5c)==sign*(128+32*m));pc_options=PC_ANALOG_MOVE|PC_STRAFE_FORWARD;pc_apply_analog_move(h);assert(raw(0x80156e5c)==sign*(240+64*m));}
 pc_options=0;pc_move_strafe=0;Controls c,d;controls_defaults(&c);assert(!c.crosshair.enabled&&!c.vertical_autoaim);PCMenu menu={.open=1,.page=MENU_MODIFIERS,.row=5};menu_nav(&menu,&c,MENU_ACCEPT);assert(menu.options==PC_STRAFE_BACK);menu.row=6;menu_nav(&menu,&c,MENU_ACCEPT);assert(menu.options==PC_STRAFE_FORWARD);menu_nav(&menu,&c,MENU_ACCEPT);assert(!menu.options);menu.page=MENU_PREF;menu.row=8;menu_nav(&menu,&c,MENU_ACCEPT);assert(c.vertical_autoaim);menu.row=9;menu_nav(&menu,&c,MENU_ACCEPT);assert(menu.page==MENU_CROSSHAIR);menu_nav(&menu,&c,MENU_ACCEPT);assert(c.crosshair.enabled);for(int i=1;i<6;i++){menu.row=i;for(int j=0;j<400;j++)menu_nav(&menu,&c,MENU_RIGHT);assert(c.crosshair.value[i-1]==cross_max(i-1));for(int j=0;j<400;j++)menu_nav(&menu,&c,MENU_LEFT);assert(c.crosshair.value[i-1]==cross_min(i-1));}menu_nav(&menu,&c,MENU_BACK);assert(menu.page==MENU_PREF&&menu.row==9);c.crosshair=(CrosshairSettings){1,{12,34,56,50,170}};c.saved_options=PC_STRAFE_FORWARD;char path[]="/tmp/hybrid-r39-XXXXXX";int fd=mkstemp(path);assert(fd>=0);close(fd);assert(controls_save(&c,path)&&controls_load(&d,path));assert(!memcmp(&c.crosshair,&d.crosshair,sizeof c.crosshair)&&d.vertical_autoaim&&d.saved_options==PC_STRAFE_FORWARD);unlink(path);
 uint32_t *pixels=calloc(320*240,sizeof(uint32_t));assert(pixels);CrosshairSprite sprite={.ready=1};sprite.mask[12*32+15]=1;cross_draw(pixels,320,240,&c.crosshair,&sprite);assert(pixels[120*320+160]==0x06111c);unsigned count=0;for(int i=0;i<320*240;i++)if(pixels[i]){assert(pixels[i]==0x06111c);count++;}assert(count>0);c.crosshair.value[3]=100;memset(pixels,0,320*240*4);cross_draw(pixels,320,240,&c.crosshair,&sprite);for(int i=0;i<320*240;i++)assert(!pixels[i]);free(pixels);
 /* Hook-level positive/negative slope, miss, pellet and NPC cases. */
 const uint32_t sp=0x801f0000,ptr=sp+0x200;h->r[29]=sp;h->ldreg=0;h->irq_active=0;h->at=0;pc_vertical_autoaim=1;h->pc=0x8006039c;h->r[31]=0x80060bd4;put(sp+0x10,ptr);put(sp+0x18,0x800ee2d0);put(sp+0x1c,100);put(sp+0x24,0);assert(!pc_shot_autoaim(h)&&raw(sp+0x1c)==1&&raw(sp+0x24)==1&&raw(ptr)==0);
 for(int sign=-1;sign<=1;sign+=2){h->pc=0x800606e8;put(sp+0xf8,0x800ee2d0);put(sp+0xdc,0x80060bd4);put(sp+0xf0,ptr);put(sp+0x104,1);h->r[17]=0x800ee34c;h->lo=(uint32_t)(sign*12345);assert(pc_shot_autoaim(h)&&h->pc==0x800606f8&&raw(ptr)==sign*12345&&!h->r[17]&&!raw(sp+0x104));}
 h->pc=0x800606f8;put(sp+0x104,1);assert(!pc_shot_autoaim(h)&&!raw(sp+0x104));h->pc=0x8006039c;h->r[31]=0x80060db0;put(ptr,4321);assert(!pc_shot_autoaim(h)&&raw(ptr)==4321);h->r[31]=0x80060bd4;put(sp+0x18,0x800ee34c);assert(!pc_shot_autoaim(h)&&raw(ptr)==4321);/* Native forward-ray endpoint, not just the hook's slope value. */
 for(int sign=-1;sign<=1;sign+=2)for(unsigned yaw=0;yaw<=1024;yaw+=1024){
  h->pc=0x800606e8;h->stopped=0;h->ldreg=0;h->r[29]=sp;h->r[17]=0x800ee34c;h->lo=(uint32_t)(sign*16384);put(sp+0xf8,0x800ee2d0);put(sp+0xdc,0x80060bd4);put(sp+0xf0,ptr);put(sp+0x104,1);put(sp+0x100,400);put(sp+0x80,100);put(sp+0x88,200);put(sp+0x90,300);put(sp+0x98,yaw);
  for(int k=0;k<12&&h->pc!=0x8005e444;k++){h->yield_at=h->steps+1;execute(h,0);}h->yield_at=0;
  assert(h->pc==0x8005e444&&!h->stopped&&h->r[6]==(yaw?500:100)&&h->r[7]==(yaw?200:600)&&raw(sp+0x14)==300+sign*100&&!raw(sp+0x40));
 }
 h->pc=0x8006052c;h->ldreg=0;h->r[17]=0;put(sp+0x104,1);assert(pc_shot_autoaim(h)&&h->pc==0x800606f8);pc_vertical_autoaim=0;
 puts("four original forward collision-ray endpoint cases PASS");
 puts("analog/digital hooks, menu sliders, persistence, overlay alpha/size, hitscan slope and NPC isolation PASS");free(h);
}
