typedef unsigned U; typedef unsigned short H; typedef unsigned char B;
typedef struct {U tag;B r,g,b,cmd;H xy[4];} Line;
extern Line *cursor; extern U *ot; extern U count;
void gpu_project_emit_line_f2(short x,short z,short shift,short *a,short *b,B red,B green,B blue){
 struct {int a[4],b[4];H in[4];} f;
 register int X __asm__("$4")=x,Z __asm__("$5")=z,S __asm__("$6")=shift;
 register short *p2 __asm__("$8")=b;
 register U r __asm__("$9")=red,g __asm__("$10")=green,bl __asm__("$11")=blue;
 register int v __asm__("$2"); register H *ptr __asm__("$3"); register int *out __asm__("$2");
 register Line *p __asm__("$4");register U tag __asm__("$5"),hi __asm__("$7"),lo __asm__("$8");register U *table __asm__("$6");register int y __asm__("$3");
 volatile int *q=f.a,*s=f.b;
 __asm__("" : "=r"(X),"=r"(S),"=r"(Z):"0"(X),"1"(S),"2"(Z));
 v=a[0];__asm__("" : "=r"(v),"=r"(p2),"=r"(r),"=r"(g),"=r"(bl):"0"(v),"1"(p2),"2"(r),"3"(g),"4"(bl));
 f.in[0]=(v-X)>>S;v=a[2];ptr=f.in;__asm__("" : "=r"(v),"=r"(ptr):"0"(v),"1"(ptr));f.in[2]=(v-Z)>>S;
 __asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tnop\n\tnop\n\t.word 0x4a486012"::"r"(ptr):"memory");
 f.in[0]=(p2[0]-X)>>S;f.in[2]=(p2[2]-Z)>>S;
 __asm__ volatile("swc2 $25,%0\n\tswc2 $26,%1\n\tswc2 $27,%2":"=m"(f.a[0]),"=m"(f.a[1]),"=m"(f.a[2]));
 __asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tnop\n\tnop\n\t.word 0x4a486012"::"r"(ptr):"memory");
 out=f.b;__asm__ volatile("swc2 $25,0(%0)\n\tswc2 $26,4(%0)\n\tswc2 $27,8(%0)"::"r"(out):"memory");
 v=q[0];if(v<0)v=-v;
 if(v>=160 || (U)(q[2]+89)>=239){register int second __asm__("$3")=s[0];__asm__("" : "=r"(second):"0"(second));v=second;if(v<0)v=-v;if(v>=160 || second>=150 || s[2]<-89)return;}
 p=cursor;lo=0xff0000;__asm__("" : "=r"(p),"=r"(lo):"0"(p),"1"(lo));cursor=p+1;((B*)p)[3]=3;p->cmd=64;
 v=q[0];y=150;p->xy[0]=v+160;__asm__ volatile("":::"memory");v=q[2];lo|=65535;p->xy[1]=y-v;__asm__ volatile("":::"memory");v=s[0];tag=p->tag;p->xy[2]=v+160;__asm__ volatile("":::"memory");v=s[2];hi=0xff000000;p->r=r;p->g=g;p->b=bl;table=ot;y-=v;p->xy[3]=y;
 p->tag=(tag&hi)|(table[29]&lo); count++;table[29]=(table[29]&hi)|((U)p&lo);
}
