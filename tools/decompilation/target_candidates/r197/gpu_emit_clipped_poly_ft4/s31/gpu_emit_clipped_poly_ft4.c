typedef unsigned U; typedef unsigned short H; typedef unsigned char B;
typedef struct { short x,y; } Point;
typedef struct { U tag; B r,g,b,code; struct { H x,y; B u,v; H page; } v[4]; } Packet;
extern Packet *cursor; extern U *ot; extern B red __asm__("6136($gp)"), green, blue;
#define K(x) __asm__ volatile("":"=r"(x):"0"(x))
#define K2(x,y) __asm__ volatile("":"=r"(x),"=r"(y):"0"(x),"1"(y))
#define M() __asm__ volatile("" ::: "memory")
void gpu_emit_clipped_poly_ft4(H *tex, Point *p0, Point *p1, Point *p2, Point *p3) {
 register int z __asm__("$2"); register Packet *p __asm__("$3"); register U lo __asm__("$6"),hi __asm__("$7"); register U *table __asm__("$4"); register U v __asm__("$2"),tag __asm__("$5");
 z=p0->x;
 if(z<0) {if(p1->x<0 && p2->x<0 && p3->x<0)return;} else if(z>=320 && p1->x>=320 && p2->x>=320 && p3->x>=320)return;
 z=p0->y;
 if(z<0) {if(p1->y<0 && p2->y<0 && p3->y<0)return;} else if(z>=240 && p1->y>=240 && p2->y>=240 && p3->y>=240)return;
 p=cursor;cursor=p+1;((B*)p)[3]=9;p->code=46;
 p->v[0].x=(H)p0->x;M();p->v[0].y=(H)p0->y;M();p->v[1].x=(H)p1->x;M();p->v[1].y=(H)p1->y;M();p->v[2].x=(H)p2->x;M();p->v[2].y=(H)p2->y;M();p->v[3].x=(H)p3->x;M();p->v[3].y=(H)p3->y;M();
 p->r=red;M();p->g=green;M();v=blue;__asm__ volatile("" : : "r"(v));lo=0xff0000;p->b=v;M();
 v=*tex++;p->v[1].page=v;M();v=*tex++;p->v[0].page=v;M();v=*(B*)tex++;p->v[2].u=v;p->v[0].u=v;M();v=*(B*)tex++;p->v[3].u=v;p->v[1].u=v;M();v=*(B*)tex;__asm__ volatile("" : : "r"(v));lo|=0xffff;p->v[1].v=v;p->v[0].v=v;M();v=*(B*)(tex+1);__asm__ volatile("" : : "r"(v));hi=0xff000000;p->v[3].v=v;p->v[2].v=v;M();
 table=ot;tag=p->tag;p->tag=(tag&hi)|(table[32]&lo);table[32]=(table[32]&hi)|((U)p&lo);
}
