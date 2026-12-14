/* Project two signed world-plane endpoints and emit a flat LINE_F2 packet.
 * The asymmetric endpoint acceptance test is intentional: it reproduces retail.
 * Inline instructions are GTE hardware operations; empty asm constraints retain
 * historical compiler scheduling and register allocation. */
typedef unsigned U; typedef unsigned short H; typedef unsigned char B;
typedef struct {U tag;B r,g,b,cmd;H xy[4];} Line;
extern Line *cursor; extern U *ot; extern U count;
void gpu_project_emit_line_f2(int x,int z,int shift,short *a,short *b,B red,B green,B blue){
 struct {int a[4],b[4];H in[4];} f;
 register int X __asm__("$4")=(short)x,Z __asm__("$5"),S __asm__("$6");
 register short *p2 __asm__("$8");
 register U r __asm__("$9"),g __asm__("$10"),bl __asm__("$11");
 register int v __asm__("$2"); register H *ptr __asm__("$3"); register int *out __asm__("$2");
 register Line *p __asm__("$4");register U tag __asm__("$5"),hi __asm__("$7"),lo __asm__("$8");register U *table __asm__("$6");register int y __asm__("$3");

 __asm__("" : "=r"(X):"0"(X)); S=(short)shift; __asm__("" : "=r"(S):"0"(S)); Z=(short)z; __asm__("" : "=r"(Z):"0"(Z));
 v=a[0];__asm__ volatile("" : "=r"(v):"0"(v):"memory"); p2=b;r=red;g=green;bl=blue;__asm__("" : "=r"(v),"=r"(p2),"=r"(r),"=r"(g),"=r"(bl):"0"(v),"1"(p2),"2"(r),"3"(g),"4"(bl));
 f.in[0]=(v-X)>>S;v=a[2];__asm__ volatile("" : "=r"(v):"0"(v):"memory");ptr=f.in;__asm__("" : "=r"(v),"=r"(ptr):"0"(v),"1"(ptr));f.in[2]=(v-Z)>>S;
 __asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tnop\n\tnop\n\t.word 0x4a486012"::"r"(ptr):"memory");
 f.in[0]=(p2[0]-X)>>S;f.in[2]=(p2[2]-Z)>>S;
 __asm__ volatile("swc2 $25,%0\n\tswc2 $26,%1\n\tswc2 $27,%2":"=m"(f.a[0]),"=m"(f.a[1]),"=m"(f.a[2]));
 __asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tnop\n\tnop\n\t.word 0x4a486012"::"r"(ptr):"memory");
 out=f.b;__asm__ volatile("swc2 $25,0(%0)\n\tswc2 $26,4(%0)\n\tswc2 $27,8(%0)"::"r"(out):"memory");
 v=((volatile int*)f.a)[0];if(v<0){__asm__ volatile("" ::: "memory");v=-v;}
 if(v>=160 || (U)(((volatile int*)f.a)[2]+89)>=239){register int second __asm__("$3")=((volatile int*)f.b)[0];v=second;if(second<0){__asm__ volatile("" ::: "memory");v=-v;}if(v>=160)return;v=second<150;__asm__("" : "=r"(v):"0"(v));if(!v || ((volatile int*)f.b)[2]<-89)return;}
 p=cursor;__asm__ volatile("" : "=r"(p):"0"(p):"memory");lo=0xff0000;__asm__("" : "=r"(p),"=r"(lo):"0"(p),"1"(lo));cursor=p+1;((B*)p)[3]=3;p->cmd=64;
 v=((volatile int*)f.a)[0];y=150;p->xy[0]=v+160;__asm__ volatile("":::"memory");v=((volatile int*)f.a)[2];lo|=65535;p->xy[1]=y-v;__asm__ volatile("":::"memory");v=((volatile int*)f.b)[0];tag=p->tag;p->xy[2]=v+160;__asm__ volatile("":::"memory");v=((volatile int*)f.b)[2];hi=0xff000000;p->r=r;p->g=g;p->b=bl;table=ot;y-=v;p->xy[3]=y;
 p->tag=(tag&hi)|(table[29]&lo); count++;table[29]=(table[29]&hi)|((U)p&lo);
}
