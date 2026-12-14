/* Candidate: HUD bar with colored fill and black backing quad. */
typedef struct { unsigned tag; unsigned char r,g,b,code; short x0,y0,x1,y1,x2,y2,x3,y3; } Quad;
extern Quad *packet;
extern unsigned *ordering;
extern void auto_func_800448cc(int,int,int,int,int,int,int);
void auto_trap_80049714(int amount,short divisor,int x,int y,unsigned char red,unsigned char green,unsigned char blue) {
 register Quad *p __asm__("$11"); unsigned *ot; int end, left,top,bottom,right;
 auto_func_800448cc((short)x,(short)(y+1),68,7,red,green,blue);
 end=((int)(short)amount*64)/divisor;
 left=x+2; p=packet; __asm__ volatile("" : "=r"(p) : "0"(p)); top=y+3; packet=p+1;
 ((unsigned char *)&p->tag)[3]=5; bottom=y+7; p->code=0x28;
 p->r=red; p->g=green; p->b=blue; ot=ordering;
 p->x0=left; p->y0=top; p->y1=top; p->x2=left; p->y2=bottom; p->y3=bottom;
 end+=2; end=x+end; p->x1=end; p->x3=end;
 right=x+66;
 p->tag=(p->tag&0xff000000)|(ot[32]&0xffffff);
 ot[32]=(ot[32]&0xff000000)|((unsigned)p&0xffffff);
 p=packet; __asm__ volatile("" : "=r"(p) : "0"(p)); packet=p+1;
 ((unsigned char *)&p->tag)[3]=5; p->code=0x28;
 p->x0=left; p->y0=top; p->x1=right; p->y1=top; p->x2=left; p->y2=bottom; p->x3=right; p->y3=bottom;
 p->r=0; p->g=0; p->b=0; ot=ordering;
 p->tag=(p->tag&0xff000000)|(ot[32]&0xffffff);
 ot[32]=(ot[32]&0xff000000)|((unsigned)p&0xffffff);
}
