#define _POSIX_C_SOURCE 200809L
#include "pc_menu.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
int main(void){
 Controls c,d;controls_defaults(&c);assert(!c.skip_intro);
 PCMenu m={.open=1,.page=MENU_ROOT,.row=7};menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_MISC&&m.row==0);
 menu_nav(&m,&c,MENU_ACCEPT);assert(c.skip_intro&&m.dirty);
 menu_nav(&m,&c,MENU_LEFT);assert(!c.skip_intro);menu_nav(&m,&c,MENU_RIGHT);assert(c.skip_intro);
 menu_nav(&m,&c,MENU_CLEAR);assert(!c.skip_intro);menu_nav(&m,&c,MENU_ACCEPT);assert(c.skip_intro);
 menu_nav(&m,&c,MENU_UP);assert(m.row==1);menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_ROOT&&m.row==7);
 menu_nav(&m,&c,MENU_ACCEPT);menu_nav(&m,&c,MENU_BACK);assert(m.page==MENU_ROOT&&m.row==7);
 m.page=MENU_CONTROLS;m.row=5;menu_nav(&m,&c,MENU_ACCEPT);assert(c.skip_intro); /* reset bindings only */
 char path[]="/tmp/hybrid-r93-XXXXXX",cfg[4096];int fd=mkstemp(path);assert(fd>=0);close(fd);
 assert(!setenv("HYBRID_CONTROLS_CONFIG",path,1));controls_config_path(cfg,sizeof cfg);assert(!strcmp(cfg,path));
 assert(controls_save(&c,cfg)&&controls_load(&d,cfg)&&d.skip_intro==1);
 c.skip_intro=0;assert(controls_save(&c,cfg)&&controls_load(&d,cfg)&&!d.skip_intro);
 FILE*f=fopen(cfg,"w");assert(f);fputs("renderer 0\n",f);fclose(f);assert(controls_load(&d,cfg)&&!d.skip_intro);
 f=fopen(cfg,"w");assert(f);fputs("skip_intro 2\nskip_intro -1\n",f);fclose(f);assert(controls_load(&d,cfg)&&!d.skip_intro);
 unlink(cfg);puts("Skip Intro: default, navigation, toggling, binding reset, persistence, legacy and invalid config PASS");return 0;
}
