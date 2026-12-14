typedef unsigned U; typedef struct {short x,pad,y,pad2;} Point;
extern short vertex_count __asm__("5340($gp)"); extern U vertices[];
#define KEEP(a) __asm__ volatile("":"=r"(a):"0"(a))
#define KEEP2(a,b) __asm__ volatile("":"=r"(a),"=r"(b):"0"(a),"1"(b))
#define CLIP(a,b,c) __asm__ volatile("mtc2 %1,$12\n\tmtc2 %3,$14\n\tmtc2 %2,$13\n\tnop\n\tnop\n\t.word 0x4b400006\n\tswc2 $24,%0":"=m"(scratch[0]):"r"(a),"r"(b),"r"(c))
#define SIGN(a) do {if(a>=0)goto pos##a; a=-1;goto end##a;pos##a: if(a!=0)a=1;end##a: KEEP(a);}while(0)
int auto_func_8001fda4(Point *p,int i0,int i1,int edge){
 int scratch[4];
 register int index __asm__("$8"),next __asm__("$9");
 register Point *pa __asm__("$5"),*pb __asm__("$4");
 register U v __asm__("$2"),w __asm__("$3"),a __asm__("$5"),b __asm__("$10");
 register int c0 __asm__("$8"),c1 __asm__("$6"),c2 __asm__("$4"),c3 __asm__("$3");
 register volatile U *table __asm__("$3");
 __asm__ volatile("":"=m"(scratch));
 v=(U)edge<<16;KEEP(v);index=(int)v>>16;KEEP(index);next=index+1;KEEP(next);
 pa=p+(short)i0;KEEP(pa);pb=p+(short)i1;KEEP(pb);
 v=pa->y;a=(unsigned short)pa->x;w=pb->y;__asm__ volatile("":"=r"(v),"=r"(a),"=r"(w):"0"(v),"1"(a),"2"(w));v<<=16;a|=v;KEEP(a);w<<=16;KEEP(w);v=(unsigned short)pb->x;
 {register int max __asm__("$4")=vertex_count;KEEP2(v,max);b=v|w;if(next==max)next=0;}
 v=index*4;KEEP(v);table=vertices;KEEP(table);v=*(volatile U*)((U)vertices+v);CLIP(a,b,v);
 {register U *vp __asm__("$2")=(U*)(next*4);KEEP(vp);vp=(U*)((U)vp+(U)table);KEEP(vp);c0=scratch[0];v=*vp;CLIP(a,b,v);}c1=scratch[0];
 SIGN(c0);SIGN(c1);
 v=(U)edge<<16; if(c0 && c1 && c0==c1)goto zero; {
  register volatile U *tab __asm__("$4")=vertices;register volatile U *v0 __asm__("$2"),*v1 __asm__("$3");register U e0 __asm__("$11"),e1 __asm__("$12");
  KEEP(tab);v0=(U*)((int)v>>14);KEEP(v0);KEEP(tab);v0=(U*)((U)v0+(U)tab);KEEP(v0);v1=(U*)(next*4);KEEP(v1);KEEP(tab);v1=(U*)((U)v1+(U)tab);KEEP(v1);e0=*v0;e1=*v1;CLIP(e0,e1,a);c2=scratch[0];v=*v0;w=*v1;CLIP(v,w,b);c3=scratch[0];SIGN(c2);if(c3>=0)goto pc3;c3=-1;goto ec3;pc3:if(c3!=0)c3=1;ec3:;
  v=c0|c1|c2|c3;if(v && (!c2 || !c3 || c2!=c3))return 1;
 }zero: return 0;
}
