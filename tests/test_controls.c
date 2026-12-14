#define _POSIX_C_SOURCE 200809L
#include "controls.h"
#include "pc_menu.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static void analog_hats(void){
 Controls c,d;controls_defaults(&c);
 int16_t axes[6]={12345,-32768,23456,-12345,0,0};
 assert(controls_axis_value(axes,c.analog_axis[0])==32767);
 assert(controls_axis_value(axes,c.analog_axis[1])==12345);
 assert(controls_axis_value(axes,c.analog_axis[2])==23456);
 assert(controls_axis_value(axes,c.analog_axis[3])==-12345);
 assert(controls_axis_value(axes,-1)==0&&controls_axis_value(axes,INT_MIN)==0&&controls_axis_value(axes,-14)==0);
 assert(controls_analog_valid(-13)&&!controls_analog_valid(-14));
 PCMenu m={.open=1,.page=MENU_CONTROLS,.row=4};menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_ANALOG);
 menu_nav(&m,&c,MENU_ACCEPT);assert(m.capture);assert(!menu_bind(&m,&c,CONTROL_PAD,2));assert(!menu_bind(&m,&c,CONTROL_PAD,-14));assert(menu_bind(&m,&c,CONTROL_PAD,-5));assert(c.analog_axis[0]==-5&&controls_axis_value(axes,-5)==-32768);
 m.row=1;menu_nav(&m,&c,MENU_ACCEPT);menu_nav(&m,&c,MENU_CLEAR);assert(c.analog_axis[1]==-1&&!m.capture);m.row=4;menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_CONTROLS);
 m.page=MENU_PAD;m.row=4;menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_PAD,-14));m.row=5;menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_PAD,-15));
 m.page=MENU_PAD2;m.row=6;menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_PAD,-20));
 uint8_t hats[4]={3,4,0,0};assert((controls_sample_hats(&c,NULL,0,0,NULL,0,hats)&0x70)==0x30);
 Controls second=c;memcpy(second.binding[1],c.pad2,sizeof c.pad2);assert((controls_sample_hats(&second,NULL,0,0,NULL,0,hats)&0x70)==0x40);
 assert(!controls_sample_hats(&c,NULL,0,0,NULL,0,NULL));assert(controls_valid(CONTROL_PAD,-29)&&controls_valid(CONTROL_PAD,-30)&&!controls_valid(CONTROL_PAD,-50));
 char path[128];snprintf(path,sizeof path,"/tmp/hybrid-r20-%ld.cfg",(long)getpid());assert(controls_save(&c,path)&&controls_load(&d,path));assert(!memcmp(&c,&d,sizeof c));
 FILE*f=fopen(path,"w");assert(f);fputs("analog_axis 0 -2147483648\nanalog_axis 1 -14\nanalog_axis 9 -2\nbind2 6 -20\n",f);fclose(f);assert(controls_load(&d,path));assert(d.analog_axis[0]==-4&&d.analog_axis[1]==-3&&d.pad2[6]==-20);unlink(path);
 puts("R20: analog defaults, axis inversion, capture/clear, independent POV bindings, diagonal hats, persistence and malformed input PASS");
}
int main(void){analog_hats();Controls c,d;controls_defaults(&c);assert(c.saved_renderer==RENDERER_HARDWARE&&c.saved_options==(PC_WINDOW_3D|PC_TRUE_COLOR));uint8_t k[512]={0};int16_t ax[6]={0};assert(!controls_sample(&c,k,512,0,ax,0));k[81]=1;assert(controls_sample(&c,k,512,0,ax,0)==0x40);k[81]=0;assert(controls_sample(&c,k,512,1,ax,0)==0x4000);ax[4]=20000;assert(controls_sample(&c,k,512,0,ax,0)==0x100);ax[4]=0;assert(!controls_valid(1,INT_MIN));assert(!controls_valid(1,INT_MAX));PCMenu m={0};menu_toggle(&m);menu_nav(&m,&c,MENU_ACCEPT);menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_KEY);menu_nav(&m,&c,MENU_ACCEPT);assert(m.capture);menu_nav(&m,&c,MENU_BACK);assert(!m.capture&&c.binding[0][0]==42);menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_KEY,5));assert(c.binding[0][0]==5);menu_nav(&m,&c,MENU_CLEAR);assert(c.binding[0][0]==-1);menu_nav(&m,&c,MENU_BACK);menu_nav(&m,&c,MENU_DOWN);menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_PAD);menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_PAD,-2));ax[0]=-25000;assert(controls_sample(&c,k,512,0,ax,0)&1);ax[0]=25000;assert(!(controls_sample(&c,k,512,0,ax,0)&1));m.row=17;m.devices=3;assert(c.joystick==-1);menu_nav(&m,&c,MENU_RIGHT);assert(c.joystick==0);menu_nav(&m,&c,MENU_RIGHT);assert(c.joystick==1);menu_nav(&m,&c,MENU_LEFT);menu_nav(&m,&c,MENU_LEFT);menu_nav(&m,&c,MENU_LEFT);assert(c.joystick==-2);menu_nav(&m,&c,MENU_LEFT);assert(c.joystick==-2);menu_nav(&m,&c,MENU_BACK);m.row=3;menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_PAD2);m.row=17;menu_nav(&m,&c,MENU_RIGHT);menu_nav(&m,&c,MENU_RIGHT);assert(c.joystick2==0&&c.joystick==-2);m.row=0;menu_nav(&m,&c,MENU_ACCEPT);assert(menu_bind(&m,&c,CONTROL_PAD,15));assert(c.pad2[0]==15&&c.binding[1][0]==-2);m.row=16;menu_nav(&m,&c,MENU_RIGHT);assert(c.deadzone2==17000&&c.deadzone==16000);Controls second=c;memcpy(second.binding[1],c.pad2,sizeof c.pad2);second.deadzone=c.deadzone2;assert(controls_sample(&second,NULL,0,1u<<15,NULL,0)&1);assert(!(controls_sample(&c,NULL,0,1u<<15,NULL,0)&1));ax[4]=16500;assert(controls_sample(&c,NULL,0,0,ax,0)&0x100);assert(!(controls_sample(&second,NULL,0,0,ax,0)&0x100));ax[4]=0;menu_toggle(&m);menu_toggle(&m);menu_nav(&m,&c,MENU_DOWN);menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_CHEATS);menu_nav(&m,&c,MENU_ACCEPT);assert(m.cheat_state==1&&m.cheat_pending==1);menu_nav(&m,&c,MENU_ACCEPT);assert(!m.cheat_state&&!m.cheat_pending);m.row=5;menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_DEBUG);menu_nav(&m,&c,MENU_ACCEPT);assert(m.cheat_pending==(1u<<5));menu_nav(&m,&c,MENU_BACK);assert(m.page==MENU_CHEATS);char path[128];snprintf(path,sizeof path,"/tmp/hybrid-controls-%ld.cfg",(long)getpid());c.saved_options=PC_FPS|PC_NO_DITHER|PC_PANT10|PC_ANALOG_MOVE|PC_VERTICAL_LOOK|PC_NO_VERTICAL_AIM|PC_NO_AUTO_CENTER;c.saved_clock=325;c.saved_renderer=RENDERER_SOFTWARE;assert(controls_save(&c,path));assert(controls_load(&d,path));assert(!memcmp(&c,&d,sizeof c));FILE *f=fopen(path,"w");assert(f);fprintf(f,"options %u\nclock_percent 333\n",(unsigned)(PC_FPS|PC_CANNOT_DIE|PC_RAPID_FIRE));fclose(f);assert(controls_load(&d,path)&&d.saved_options==(PC_FPS|PC_CANNOT_DIE|PC_RAPID_FIRE)&&d.saved_clock==100);unlink(path);puts("Controls: default keys/buttons/triggers, signed axes, range rejection, hierarchical menu, capture/cancel/unbind, settings roundtrip PASS");return 0;}
