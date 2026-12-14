typedef unsigned U;
typedef unsigned short H;
extern U cursor,limit;
extern H camera_x,camera_y,camera_z;
extern char fmt[];
extern int sprintf(char *,const char *,...);
extern void auto_func_80027c28(char *,int,int);
void world_debug_label_render(H *point,int val) {
 struct { H v[4]; short xy[2]; int pad; char text[16]; int depth; int tail; } f;
 register int value __asm__("$6")=val;
 register U v __asm__("$2");
 register U w __asm__("$3");
 register void *ptr __asm__("$2");
 register char *buf __asm__("$16");
 v=cursor; w=limit; __asm__ volatile("" : "=r"(value):"0"(value));
 if(v<w){
  f.v[0]=point[0]-camera_x;
  f.v[2]=point[2]-camera_z;
  v=point[1]; w=camera_y; __asm__ volatile("" : "=r"(v),"=r"(w):"0"(v),"1"(w)); f.v[1]=v-w; __asm__ volatile("" ::: "memory");
  ptr=f.v; __asm__ volatile("" : "=r"(ptr):"0"(ptr)); __asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tnop\n\tnop\n\t.word 0x4a180001" :: "r"(ptr):"memory");
  ptr=f.xy; __asm__ volatile("swc2 $14,0(%0)" ::"r"(ptr):"memory");
  ptr=&f.depth; __asm__ volatile("swc2 $19,0(%0)" ::"r"(ptr):"memory");
  if(f.depth>=81){ buf=f.text; sprintf(buf,fmt,value);auto_func_80027c28(buf,f.xy[0],f.xy[1]); }
 }
}
