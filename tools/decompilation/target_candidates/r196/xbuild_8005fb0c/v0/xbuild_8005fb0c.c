typedef unsigned U;
typedef struct {short x,pad,y,pad2;} Point;
typedef struct {Point p[4]; char pad[16];short neighbor[4];char rest[48];} Quad;
extern Quad quad_table[];
#define K(x) __asm__ volatile("":"=r"(x):"0"(x))
#define K2(x,y) __asm__ volatile("":"=r"(x),"=r"(y):"0"(x),"1"(y))
#define K3(x,y,z) __asm__ volatile("":"=r"(x),"=r"(y),"=r"(z):"0"(x),"1"(y),"2"(z))
void xbuild_8005fb0c(int x,int y,int *room,int *edge) {
 int scratch;
 register int yy __asm__("$14")=y;
 register int *ep __asm__("$12")=edge;
 register int *rp __asm__("$13")=room;
 register int e __asm__("$5");
 register int old __asm__("$11");
 register Quad *q __asm__("$10");
 register int i __asm__("$9"),j __asm__("$8");
 register U a __asm__("$3"),b __asm__("$2"),c __asm__("$4");
 register U hi1 __asm__("$5"),hi2 __asm__("$6");
 K2(yy,ep); e=*ep; K2(e,rp);
 if(e>=4)return;
 old=*rp; K(old); q=&quad_table[old];K(q);
 if(q->neighbor[e]==-1)return;
 switch(e){case 0:i=0;j=1;break;case 1:i=1;j=3;break;case 2:i=3;j=2;break;case 3:i=2;j=0;break;default:return;}
 {register Point *p __asm__("$3")=&q->p[i],*r __asm__("$2")=&q->p[j];K2(p,r); c=(unsigned short)x | ((U)yy<<16);K(c);hi1=p->y;hi2=r->y; a=(unsigned short)p->x;b=(unsigned short)r->x;K2(a,b); a|=hi1<<16;b|=hi2<<16;}
 __asm__ volatile("mtc2 %1,$12\n\tmtc2 %3,$14\n\tmtc2 %2,$13\n\tnop\n\tnop\n\t.word 0x4b400006\n\tswc2 $24,%0":"=m"(scratch):"r"(a),"r"(b),"r"(c));
 if(scratch>0){register int n __asm__("$4")=q->neighbor[*ep];register Quad *next __asm__("$3")=&quad_table[n];register int k __asm__("$5")=0;K(next);*rp=n;for(;k<4;k++){if(next->neighbor[k]==old){*ep=k;return;}}}
}
