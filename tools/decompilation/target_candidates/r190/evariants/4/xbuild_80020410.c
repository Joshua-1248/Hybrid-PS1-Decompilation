typedef struct { short x,pad,y,pad2; } Point;
extern short edge_limit(Point *,int,void *);
#define NCLIP(out,a,b,c) __asm__ volatile("mtc2 %0,$12\n\tmtc2 %2,$14\n\tmtc2 %1,$13\n\tnop\n\tnop\n\t.word 0x4b400006" :: "r"(a),"r"(b),"r"(c):"memory")
#define EDGE(i,j) do { \
 register unsigned y0 __asm__("$4")=v[i].y; register unsigned y1 __asm__("$5")=v[j].y; \
 register unsigned x0 __asm__("$3")=(unsigned short)v[i].x; register unsigned x1 __asm__("$2")=(unsigned short)v[j].x; \
 __asm__ volatile("" : "=r"(y0),"=r"(y1),"=r"(x0),"=r"(x1):"0"(y0),"1"(y1),"2"(x0),"3"(x1)); \
 y0 <<= 16; y1 <<= 16; \
 __asm__ volatile("" : "=r"(y0),"=r"(y1):"0"(y0),"1"(y1)); \
 x0 |= (unsigned)y0; x1 |= (unsigned)y1; \
 NCLIP(res,x0,x1,point); }while(0)
#define STORE() __asm__ volatile("swc2 $24,0(%1)":"=m"(result):"r"(res):"memory")
int xbuild_80020410(unsigned arg,Point *ptr,void *context){
 register unsigned point __asm__("$19")=arg; register Point *v __asm__("$16")=ptr;
 register void *ctx __asm__("$18")=context; int result; register int *res __asm__("$17");
 register int limit __asm__("$6"); register int raw __asm__("$2"); register int ret __asm__("$2");

 raw=edge_limit(v,0,context); __asm__ volatile("" : "=r"(point),"=r"(v),"=r"(ctx):"0"(point),"1"(v),"2"(ctx)); __asm__ volatile("" : "=r"(raw):"0"(raw)); raw=(int)((unsigned)raw<<16); __asm__ volatile("" : "=r"(raw):"0"(raw)); limit=raw>>16; __asm__ volatile("" : "=r"(limit):"0"(limit)); EDGE(0,1); res=&result; STORE(); ret=result>limit; __asm__ volatile("" : "=r"(ret):"0"(ret)); if(ret)return 0;
 raw=edge_limit(v,3,ctx); __asm__ volatile("" : "=r"(raw):"0"(raw)); raw=(int)((unsigned)raw<<16); __asm__ volatile("" : "=r"(raw):"0"(raw)); limit=raw>>16; __asm__ volatile("" : "=r"(limit):"0"(limit)); EDGE(2,0); STORE(); ret=result>limit; __asm__ volatile("" : "=r"(ret):"0"(ret)); if(ret)return 0;
 raw=edge_limit(v,2,ctx); __asm__ volatile("" : "=r"(raw):"0"(raw)); raw=(int)((unsigned)raw<<16); __asm__ volatile("" : "=r"(raw):"0"(raw)); limit=raw>>16; __asm__ volatile("" : "=r"(limit):"0"(limit)); EDGE(3,2); STORE(); ret=result>limit; __asm__ volatile("" : "=r"(ret):"0"(ret)); if(ret)return 0;
 raw=edge_limit(v,1,ctx); __asm__ volatile("" : "=r"(raw):"0"(raw)); raw=(int)((unsigned)raw<<16); __asm__ volatile("" : "=r"(raw):"0"(raw)); limit=raw>>16; __asm__ volatile("" : "=r"(limit):"0"(limit)); EDGE(1,3); STORE(); ret=result>limit; __asm__ volatile("" : "=r"(ret):"0"(ret)); return !ret;
}
