typedef unsigned U; typedef unsigned char B; typedef unsigned short H;
typedef struct { U tag; B r,g,b,code; H x0,y0,x1,y1; } Line;
extern Line *cursor; extern U *ot;
#define K(x) __asm__ volatile("":"=r"(x):"0"(x))
#define K2(x,y) __asm__ volatile("":"=r"(x),"=r"(y):"0"(x),"1"(y))
#define M() __asm__ volatile("" ::: "memory")
void auto_func_800448cc(int x,int y,int w,int h,int r,int g,int b) {
 register U lo __asm__("$9")=0xff0000,hi __asm__("$10"); register U length __asm__("$13")=3,code __asm__("$12")=64;
 register int left __asm__("$11")=x,top __asm__("$14")=y,right __asm__("$4"),bottom __asm__("$5");
 register U red __asm__("$15"),green __asm__("$16"),blue __asm__("$17");
 register Line *p __asm__("$24"); register U *table1 __asm__("$3"),*table2 __asm__("$6");register U tag1 __asm__("$8"),tag2 __asm__("$3"),q1 __asm__("$6"),q2 __asm__("$3"),v __asm__("$2");
 lo=0xffffff;K(lo);K(length);K(code);K(left);M();p=cursor;K(p);M();red=*(volatile B*)&r;K(red);K(top);green=*(volatile B*)&g;K(green);right=x+w;K(right);blue=*(volatile B*)&b;K(blue);
 cursor=p+1;((B*)p)[3]=length;tag1=p->tag;K(tag1);hi=0xff000000;K(hi);p->code=code;p->r=red;p->g=green;p->b=blue;
 table1=ot;K(table1);q1=(U)p&lo;K(q1);p->x0=left;p->y0=top;p->x1=right;p->y1=top;M();v=table1[32];tag1&=hi;v&=lo;tag1|=v;p->tag=tag1;v=table1[32];p=cursor;K(p);v&=hi;v|=q1;table1[32]=v;M();
 cursor=p+1;((B*)p)[3]=length;tag2=p->tag;p->code=code;p->r=red;p->g=green;p->b=blue;table2=ot;K(table2);bottom=y+h;K(bottom);p->x0=left;p->y0=bottom;p->x1=right;p->y1=bottom;M();v=table2[32];tag2&=hi;v&=lo;tag2|=v;p->tag=tag2;q2=(U)p&lo;K(q2);v=table2[32];p=cursor;K(p);v&=hi;v|=q2;table2[32]=v;M();
 cursor=p+1;((B*)p)[3]=length;tag2=p->tag;p->code=code;p->r=red;p->g=green;p->b=blue;table2=ot;p->x0=left;p->y0=top;p->x1=left;p->y1=bottom;M();v=table2[32];tag2&=hi;v&=lo;tag2|=v;p->tag=tag2;q2=(U)p&lo;K(q2);v=table2[32];p=cursor;K(p);v&=hi;v|=q2;table2[32]=v;M();
 cursor=p+1;((B*)p)[3]=length;tag2=p->tag;p->code=code;p->r=red;p->g=green;p->b=blue;table2=ot;p->x0=right;p->y0=top;p->x1=right;p->y1=bottom;M();v=table2[32];tag2&=hi;v&=lo;tag2|=v;p->tag=tag2;v=table2[32];K(v);lo=(U)p&lo;K(lo);v&=hi;v|=lo;table2[32]=v;
}
