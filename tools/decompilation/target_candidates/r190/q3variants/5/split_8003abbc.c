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
 register int i __asm__("$4")=0;
 register int vx __asm__("$3")=point->x;
 register int vy __asm__("$2")=point->y;
 register int px __asm__("$11"); register int py __asm__("$7");
 register unsigned packed __asm__("$10");
 int scratch[5];
 #define result scratch[0]
 __asm__ volatile("" : "=m"(scratch));
 HOLD2(v,i); HOLD2(vx,vy); px=vx; py=vy; HOLD2(px,py); packed=(unsigned short)vx|((unsigned)vy<<16);
 do {
  register int temp __asm__("$2")=i+1; register int next __asm__("$9");
  register short j __asm__("$6");
  register unsigned x0 __asm__("$3"); register unsigned x1 __asm__("$2");
  register short *a __asm__("$3"); register short *b __asm__("$2");
  register unsigned ya __asm__("$4"),yb __asm__("$5");
  __asm__ volatile("":"=r"(temp):"0"(temp)); next=temp; __asm__ volatile("":"=r"(next):"0"(next));
  a=(short *)((unsigned)((int)(short)i*2)+(unsigned)v); temp <<=16; __asm__ volatile("":"=r"(temp):"0"(temp)); j=temp>>16; b=(short *)((unsigned)((int)j*2)+(unsigned)v);
  HOLD2(a,b); ya=a[12]; yb=b[12]; x0=(unsigned short)a[8]; x1=(unsigned short)b[8];
  __asm__ volatile("":"=r"(ya),"=r"(yb),"=r"(x0),"=r"(x1):"0"(ya),"1"(yb),"2"(x0),"3"(x1));
  ya<<=16; yb<<=16; HOLD2(ya,yb); x0|=ya; x1|=yb;
  EDGE(x0,x1,packed); {register int more __asm__("$2")=j<3; if(result>=0){register int zero __asm__("$2")=0; __asm__ volatile("":"=r"(zero):"0"(zero)); return zero;} __asm__ volatile("":"=r"(more):"0"(more)); if(!more)break;i=next;}
 }while(1);
 {
 register unsigned p __asm__("$4");
 register unsigned y0 __asm__("$5"),y1 __asm__("$6");
 register unsigned x0 __asm__("$3"),x1 __asm__("$2");
 p=(unsigned short)px; py=(unsigned)py<<16; HOLD2(p,py); p|=py; __asm__ volatile("":"=r"(p):"0"(p)); y0=v->y[3];y1=v->y[0];x0=(unsigned short)v->x[3];x1=(unsigned short)v->x[0]; __asm__ volatile("":"=r"(p),"=r"(y0),"=r"(y1),"=r"(x0),"=r"(x1):"0"(p),"1"(y0),"2"(y1),"3"(x0),"4"(x1));
 y0<<=16;y1<<=16;HOLD2(y0,y1);x0|=y0;x1|=y1; EDGE(x0,x1,p);
 }
 return result<0;
}
