typedef unsigned U;typedef unsigned short H;typedef unsigned char B;
typedef struct{U tag; B r,g,b,cmd; H xy[4];} Line;
extern Line *cursor,*limit;extern U *ot;extern H camera_x,camera_y,camera_z;
void gpu_emit_world_line(H *a,H *b,int red,int green,B blue){
 struct{H a[4],b[4],xy1[4],xy2[4];int depth,pad;} f;
 register H *p1 __asm__("$8")=a,*p2 __asm__("$9")=b;
 register U r __asm__("$11")=red,bl __asm__("$10")=blue;
 register U x __asm__("$5"),z __asm__("$4"),y __asm__("$3");
 register U v __asm__("$2");register void *ptr __asm__("$2");
 register Line *p __asm__("$3");register U tag __asm__("$5"),lo __asm__("$6"),hi __asm__("$7");register U *table __asm__("$4");
 __asm__("" : "=r"(p1),"=r"(p2):"0"(p1),"1"(p2)); if(cursor<limit){ __asm__("" : "=r"(r):"0"(r));
 v=p1[0];x=camera_x;z=camera_z;f.a[0]=v-x;v=p1[2];y=camera_y;f.a[2]=v-z;f.a[1]=p1[1]-y;
 f.b[0]=p2[0]-x;f.b[2]=p2[2]-z;v=p2[1]; __asm__("" : "=r"(v):"0"(v)); v-=y; __asm__("" : "=r"(v):"0"(v)); f.b[1]=v;
 ptr=f.b;__asm__ volatile("lwc2 $0,0(%0)\n\tlwc2 $1,4(%0)\n\tnop\n\tnop\n\t.word 0x4a180001"::"r"(ptr):"memory");
 ptr=f.xy2;__asm__ volatile("swc2 $14,0(%0)"::"r"(ptr):"memory");
 ptr=&f.depth;__asm__ volatile("swc2 $19,0(%0)"::"r"(ptr):"memory");
 if(f.depth>=81){
 __asm__ volatile("lwc2 $0,%0\n\tlwc2 $1,%1\n\tnop\n\tnop\n\t.word 0x4a180001"::"m"(f.a[0]),"m"(f.a[2]):"memory");
 ptr=f.xy1;__asm__ volatile("swc2 $14,0(%0)"::"r"(ptr):"memory");
 p=cursor;cursor=p+1;((B*)p)[3]=3;p->cmd=64;p->xy[0]=f.xy1[0];p->xy[1]=f.xy1[1];v=f.xy2[0];lo=0xffffff; __asm__("" : "=r"(v),"=r"(lo):"0"(v),"1"(lo)); p->xy[2]=v;v=f.xy2[1];p->r=r;p->g=green;p->b=bl;table=ot;hi=0xff000000; __asm__("" : "=r"(v),"=r"(table),"=r"(hi):"0"(v),"1"(table),"2"(hi));p->xy[3]=v;tag=p->tag;p->tag=(tag&hi)|(table[32]&lo);table[32]=(table[32]&hi)|((U)p&lo);
 }
 }
}
