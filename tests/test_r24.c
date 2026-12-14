#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include "controls.h"
#include "disc.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
extern void pc_extra_begin(H*),pc_quick_step(H*),pc_language_path(H*),pc_language_menu(H*),pc_confirm_prompts(H*);
static H*h;
static void g0(uint32_t v){writemem(h,0x1f801810,v,4);}
static void g1(uint32_t v){writemem(h,0x1f801814,v,4);}
int main(int argc,char**argv){assert(argc==3);h=calloc(1,sizeof *h);assert(h);assert(load_exe(h,argv[1]));
 pc_options=PC_ENGLISH;pc_language_menu(h);assert(!strcmp((char*)h->ram+0x8abbc,"\\front\\MAINMENU.MUF"));pc_options=0;pc_language_menu(h);assert(!strcmp((char*)h->ram+0x8abbc,"\\front\\JAPMENU.MUF"));
 pc_options=PC_ENGLISH;h->r[5]=0x801ff000;char*p=(char*)h->ram+0x1ff000;strcpy(p,"\\LEV01\\ENTERJ10.ENC;1");pc_language_path(h);assert(!strcmp(p,"\\LEV01\\ENTER010.ENC;1"));h->pc=0x80083d58;h->yield_at=1;h->limit=100;execute(h,0);assert(!strcmp(p,"\\LEV01\\ENTERJ10.ENC;1"));puts("Language path redirection and restoration PASS");
 memset(h,0,sizeof *h);h->pc_modern_scope=1;pc_extra_actions=PC_QUICK_TURN;pc_extra_begin(h);unsigned sum=0;for(int i=0;i<16;i++){pc_quick_step(h);sum+=readmem(h,0x80156e60,4)/16;}assert(sum==2048);puts("Quick Turn: 16 eased updates, exact 180 degrees PASS");
 Controls a,b;controls_defaults(&a);a.saved_options=PC_PERSIST_MASK;a.saved_cheat_mask=2047;a.saved_cheat_state=1234;a.saved_clock=800;a.modern[0][16]=7;a.modern[1][17]=controls_axis_token(6,1);a.modern[1][18]=controls_axis_token(7,1);char cfg[128];snprintf(cfg,sizeof cfg,"/tmp/hybrid-r24-%ld.cfg",(long)getpid());assert(controls_save(&a,cfg)&&controls_load(&b,cfg)&&!memcmp(&a,&b,sizeof a));unlink(cfg);puts("All option bits, cheat mask and Modern extras persist PASS");
 pc_options=PC_TRUE_COLOR;gpu_reset(h);g0(0xe3000000);g0(0xe407ffff);g1(0x03000000);g1(0x07000000|(240u<<10));gpu_color_prepare(h);g0(0x60050301);g0(0);g0(0x00010001);uint32_t*out=calloc(1024*512,4);int w,ht;assert(gpu_frame(h,out,&w,&ht));assert(out[0]==0x010305&&h->vram[0]==0);gpu_color_release(h);free(out);puts("True Color retains 8-bit RGB while native VRAM stays 15-bit PASS");
 Disc d;assert(disc_open(&d,argv[2]));unsigned voice=0,active=0;uint8_t s[2352];for(uint32_t lba=d.meta_sectors;lba<d.track[1].length;lba++){if(!disc_character_voice(&d,lba))continue;voice++;assert(disc_read(&d,lba,s));assert(s[16]==1&&s[17]<16&&s[18]==0x64&&!memcmp(s+16,s+20,4));for(int j=24;j<2072;j++)if(s[j]){active++;break;}}assert(voice&&active);printf("Retail voice XA reconstruction: %u sectors, %u with surviving data PASS\n",voice,active);disc_close(&d);free(h);return 0;}
