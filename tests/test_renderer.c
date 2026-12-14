#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "pc_menu.h"
int main(void){
 Controls c,d;controls_defaults(&c);assert(c.saved_renderer==RENDERER_SOFTWARE);
 PCMenu m={.open=1,.page=MENU_VIDEO,.row=4};
 menu_nav(&m,&c,MENU_RIGHT);assert(m.renderer==RENDERER_HARDWARE);
 menu_nav(&m,&c,MENU_LEFT);assert(m.renderer==RENDERER_SOFTWARE);
 menu_nav(&m,&c,MENU_ACCEPT);assert(m.renderer==RENDERER_HARDWARE);
 c.saved_renderer=m.renderer;
 char path[]="/tmp/hybrid-r32-XXXXXX";int fd=mkstemp(path);assert(fd>=0);close(fd);
 assert(controls_save(&c,path)&&controls_load(&d,path)&&d.saved_renderer==RENDERER_HARDWARE);
 FILE*f=fopen(path,"w");assert(f);fputs("renderer 99\n",f);fclose(f);
 assert(controls_load(&d,path)&&d.saved_renderer==RENDERER_SOFTWARE);
 f=fopen(path,"w");assert(f);fputs("clock_percent 125\n",f);fclose(f);
 assert(controls_load(&d,path)&&d.saved_renderer==RENDERER_SOFTWARE);unlink(path);
 m.page=MENU_CONTROLS;m.row=5;menu_nav(&m,&c,MENU_ACCEPT);assert(c.saved_renderer==RENDERER_HARDWARE);
 m.page=MENU_VIDEO;m.row=4;menu_nav(&m,&c,MENU_DOWN);assert(m.row==5);menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_ROOT);
 assert(renderer_gl_candidate("opengl")&&renderer_gl_candidate("opengles2")&&!renderer_gl_candidate("software")&&!renderer_gl_candidate("vulkan"));
 const char*bad[]={NULL,"","llvmpipe (LLVM 15)","SOFTPIPE","Software Rasterizer","Google SwiftShader","GDI Generic","Microsoft Basic Render Driver","lavapipe","swrast"};
 for(unsigned i=0;i<sizeof bad/sizeof *bad;i++)assert(!renderer_gl_candidate_device(bad[i]));
 assert(renderer_gl_candidate_device("NVIDIA GeForce RTX 3060"));assert(renderer_gl_candidate_device("AMD Radeon RX 6800"));assert(renderer_gl_candidate_device("Mesa Intel UHD Graphics"));
 puts("Renderer menu, default, saved settings, invalid/legacy settings, reset preservation and GPU candidate policy PASS");return 0;
}
