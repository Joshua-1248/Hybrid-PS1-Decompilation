typedef unsigned U;
typedef unsigned char B;
typedef struct { U tag, color, xy[4]; } Packet;
extern Packet *cursor;
extern U *ot;
void split_8003207c(U *verts) {
 register U *v __asm__("$4")=verts;
 register Packet *p __asm__("$5");
 register U *table __asm__("$4");
 register U lo __asm__("$6");
 register U hi __asm__("$7");
 register U *last __asm__("$2");
 __asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tlwc2 $2,8(%0)\n\tlwc2 $3,12(%0)\n\tlwc2 $4,16(%0)\n\tlwc2 $5,20(%0)\n\tnop\n\tnop\n\t.word 0x4a280030" :: "r"(v):"memory");
 p=cursor; cursor=p+1; ((B*)p)[3]=5; p->color=0; ((B*)p)[7]=40;
 __asm__ volatile("swc2 $12,8(%0)\n\tswc2 $13,12(%0)\n\tswc2 $14,16(%0)" ::"r"(p):"memory");
 v+=6;
 __asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tnop\n\tnop\n\t.word 0x4a180001" ::"r"(v):"memory");
 last=&p->xy[3];
 __asm__ volatile("swc2 $14,0(%0)" :: "r"(last):"memory","$6","$7");
 lo=0xffffff; hi=0xff000000;
 __asm__ volatile("" : "=r"(lo),"=r"(hi):"0"(lo),"1"(hi));
 table=ot;
 __asm__ volatile("" : "=r"(table):"0"(table));
 p->tag=(p->tag&hi)|(table[32]&lo);
 table[32]=(table[32]&hi)|((U)p&lo);
}
