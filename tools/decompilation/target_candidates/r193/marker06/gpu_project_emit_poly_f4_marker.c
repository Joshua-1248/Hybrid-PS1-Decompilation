typedef unsigned U; typedef unsigned short H; typedef unsigned char B;
typedef struct { U tag,color; H xy[8]; } Packet;
extern Packet *cursor; extern U *ot;
void gpu_project_emit_poly_f4_marker(short x,short z,U *color) {
 struct { H in[4]; H out[4]; } f;
 register H *pout __asm__("$2");
 register U a __asm__("$12"),b __asm__("$13"),c __asm__("$14");
 register int sx __asm__("$2");
 register Packet *p __asm__("$3");
 register U *table __asm__("$4");
 register U hi __asm__("$6"),lo __asm__("$7");
 register U tag __asm__("$5");
 register U y __asm__("$4");
 volatile H *r; register U v __asm__("$2");
 f.in[0]=x;f.in[2]=z;
 __asm__ volatile("lwc2 $0,%0\n\tlwc2 $1,%1\n\tnop\n\tnop\n\t.word 0x4a486012" ::"m"(f.in[0]),"m"(f.in[2]):"memory");
 pout=f.out; __asm__ volatile(".word 0x480c4800\n\t.word 0x480d5000\n\t.word 0x480e5800" :"=r"(a),"=r"(b),"=r"(c):"r"(pout));
 __asm__ volatile("sh %1,0(%0)\n\tsh %2,2(%0)\n\tsh %3,4(%0)" ::"r"(pout),"r"(a),"r"(b),"r"(c):"memory");
 r=f.out; sx=*(volatile short*)&f.out[0];if(sx<0)sx=-sx;
 if(sx<160 && (H)(r[2]+89)<239) {
  y=150;__asm__("" : "=r"(y):"0"(y));p=cursor;cursor=p+1;((B*)p)[3]=5;((B*)p)[7]=40;
v=r[0]+160;__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[0]=v;__asm__ volatile("" ::: "memory");v=y-r[2];__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[1]=v;__asm__ volatile("" ::: "memory");v=r[0]+162;__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[2]=v;__asm__ volatile("" ::: "memory");v=y-r[2];__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[3]=v;__asm__ volatile("" ::: "memory");
v=r[0]+160;__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[4]=v;__asm__ volatile("" ::: "memory");y=152;v=y-r[2];__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[5]=v;__asm__ volatile("" ::: "memory");v=r[0]+162;__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[6]=v;__asm__ volatile("" ::: "memory");v=y-r[2];__asm__("" : "=r"(v):"0"(v));((volatile Packet*)p)->xy[7]=v;__asm__ volatile("" ::: "memory");
p->color=*color;tag=p->tag;lo=0xffffff;table=ot;hi=0xff000000;
  p->tag=(tag&hi)|(table[29]&lo);table[29]=(table[29]&hi)|((U)p&lo);
 }
}
