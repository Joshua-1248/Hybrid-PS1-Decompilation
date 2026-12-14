/* Four ordered edges; zero-area edges reject the point. */
typedef struct { unsigned char unused[16]; short x[4],y[4]; } Quad;
typedef struct { unsigned char unused[20]; short x,y; } PointRecord;
#define HOLD2(a,b) __asm__ volatile("":"=r"(a),"=r"(b):"0"(a),"1"(b))
#define EDGE(a,b,p) __asm__ volatile("mtc2 %1,$12\n\tmtc2 %3,$14\n\tmtc2 %2,$13\n\tnop\n\tnop\n\t.word 0x4b400006\n\tswc2 $24,%0":"=m"(result):"r"(a),"r"(b),"r"(p))
#define PACKS(A,B) do { \
 register unsigned ya __asm__("$4")=(A); register unsigned yb __asm__("$5")=(B); \
 HOLD2(ya,yb); ya<<=16; yb<<=16; HOLD2(ya,yb); x0|=ya; x1|=yb; }while(0)
int split_8003abbc(Quad *q,PointRecord *point){
 register Quad *v __asm__("$8")=q;
 register short i __asm__("$4")=0;
 register int px __asm__("$11")=point->x;
 register int py __asm__("$7")=point->y;
 register unsigned packed __asm__("$10");
 int scratch[5];
 #define result scratch[0]
 __asm__ volatile("" : "=m"(scratch));
 HOLD2(v,i); HOLD2(px,py); packed=(unsigned short)px|((unsigned)py<<16);
 do {
  register int next __asm__("$9")=i+1;
  register short j __asm__("$6");
  register unsigned x0 __asm__("$3"); register unsigned x1 __asm__("$2");
  register short *a __asm__("$3")=(short*)v+i; register short *b __asm__("$2");
  register unsigned ya __asm__("$4"),yb __asm__("$5");
  __asm__ volatile("":"=r"(next):"0"(next));
  j=(short)next; b=(short*)v+j;
  HOLD2(a,b); ya=a[12]; yb=b[12]; x0=(unsigned short)a[8]; x1=(unsigned short)b[8];
  __asm__ volatile("":"=r"(ya),"=r"(yb),"=r"(x0),"=r"(x1):"0"(ya),"1"(yb),"2"(x0),"3"(x1));
  ya<<=16; yb<<=16; HOLD2(ya,yb); x0|=ya; x1|=yb;
  EDGE(x0,x1,packed); if(result>=0)return 0; i=next;
 }while(i<3);
 {
 register unsigned p __asm__("$4")=(unsigned short)px|((unsigned)py<<16);
 register unsigned y0 __asm__("$5")=v->y[3],y1 __asm__("$6")=v->y[0];
 register unsigned x0 __asm__("$3")=(unsigned short)v->x[3],x1 __asm__("$2")=(unsigned short)v->x[0];
 __asm__ volatile("":"=r"(p),"=r"(y0),"=r"(y1),"=r"(x0),"=r"(x1):"0"(p),"1"(y0),"2"(y1),"3"(x0),"4"(x1));
 y0<<=16;y1<<=16;HOLD2(y0,y1);x0|=y0;x1|=y1; EDGE(x0,x1,p);
 }
 return result<0;
}
