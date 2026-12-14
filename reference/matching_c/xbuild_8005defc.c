typedef struct { short x,pad,y,pad2; } Point;
#define NCLIP(out,a,b,c) __asm__ volatile("mtc2 %1,$12\n\tmtc2 %3,$14\n\tmtc2 %2,$13\n\tnop\n\tnop\n\t.word 0x4b400006\n\tswc2 $24,%0" : "=m"(out):"r"(a),"r"(b),"r"(c))
#define EDGE(i,j) do { \
 register unsigned y0 __asm__("$4")=v[i].y; register unsigned y1 __asm__("$5")=v[j].y; \
 register unsigned x0 __asm__("$3")=(unsigned short)v[i].x; register unsigned x1 __asm__("$2")=(unsigned short)v[j].x; \
 __asm__ volatile("" : "=r"(y0),"=r"(y1),"=r"(x0),"=r"(x1):"0"(y0),"1"(y1),"2"(x0),"3"(x1)); \
 y0 <<= 16; y1 <<= 16; \
 __asm__ volatile("" : "=r"(y0),"=r"(y1):"0"(y0),"1"(y1)); \
 x0 |= (unsigned)y0; x1 |= (unsigned)y1; \
 NCLIP(result,x0,x1,point); }while(0)
int xbuild_8005defc(unsigned arg,Point *ptr){
 register unsigned point __asm__("$7")=arg; register Point *v __asm__("$6")=ptr;
 int result; register int ret __asm__("$2");
 __asm__ volatile("" : "=r"(point),"=r"(v):"0"(point),"1"(v));
EDGE(0,1); if(result>0)return 0; EDGE(2,0); if(result>0)return 0; EDGE(3,2); if(result>0)return 0; EDGE(1,3); ret=result<=0; __asm__ volatile("" : "=r"(ret):"0"(ret)); return ret;
}
