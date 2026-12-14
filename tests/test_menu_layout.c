/* Exercise all menu rows and capture states, including long device labels. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/pc_menu.c"
static char device[256];
static const char *long_binding(int d,int v){(void)d;(void)v;return "Extraordinarily long keyboard or joystick button identification with a long unbroken identifier ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890";}
static uint32_t image[MENU_W*MENU_H],expected[MENU_W*MENU_H];
static void check(PCMenu *m,Controls *c){
 const uint32_t bg=0x284b4a,white=0xf1f5f7;
 menu_draw(m,c,image,long_binding,device,0);
 MenuRow r;row_content(m,c,m->row,&r,long_binding,device);
 int start=-1,end=-1;
 for(int y=80;y<ROW_LIMIT;y++)if(image[y*MENU_W+16]==bg){if(start<0)start=y;end=y;}
 assert(start>=80&&end-start+1==r.height-1&&end<ROW_LIMIT);
 memset(expected,0,sizeof expected);
 int cols=(*r.value?VALUE_X-LABEL_X-16:RIGHT_X-LABEL_X)/8;
 wrap(expected,LABEL_X,start+3,r.label,cols,white);
 if(*r.value)wrap(expected,VALUE_X,start+3,r.value,(RIGHT_X-VALUE_X)/8,white);
 for(int y=start;y<=end;y++)for(int x=16;x<624;x++)
   assert(image[y*MENU_W+x]==(expected[y*MENU_W+x]?white:bg));
 for(int y=80;y<ROW_LIMIT;y++)for(int x=624;x<MENU_W;x++)assert(image[y*MENU_W+x]==0x101820);
 assert(image[431*MENU_W+16]==0x101820);
}
int main(void){Controls c;controls_defaults(&c);PCMenu m={.open=1,.clock_percent=800};
 for(int i=0;i<255;i++)device[i]=(i%19==18)?' ':('A'+i%26);
 device[255]=0;memcpy(m.device2,device,sizeof device);
 int checked=0;
 for(int p=MENU_ROOT;p<=MENU_MISC;p++)for(int row=0;(m.page=p,row<rows(&m));row++)for(int cap=0;cap<2;cap++){
   m.page=p;m.row=row;m.capture=cap;check(&m,&c);checked++;
 }
 m.options=PC_MODERN;for(int p=MENU_KEY;p<=MENU_MOUSE;p++)for(int row=0;(m.page=p,row<rows(&m));row++)for(int cap=0;cap<2;cap++){m.page=p;m.row=row;m.capture=cap;check(&m,&c);checked++;}
 for(int row=0;(m.page=MENU_ANALOG,row<rows(&m));row++)for(int cap=0;cap<2;cap++){m.row=row;m.capture=cap;check(&m,&c);checked++;}
 m.page=MENU_PAD;m.row=17;m.capture=0;menu_draw(&m,&c,image,long_binding,device,0);
 const char *out=getenv("HYBRID_MENU_TEST_PPM");if(out){FILE*f=fopen(out,"wb");assert(f);fprintf(f,"P6\n640 480\n255\n");for(int i=0;i<MENU_W*MENU_H;i++){fputc(image[i]>>16,f);fputc(image[i]>>8,f);fputc(image[i],f);}fclose(f);}
 printf("%d menu layouts verified: selected text fully visible, no footer/column overlap, 255-character device names and long bindings\n",checked);return 0;
}
