typedef unsigned U;
extern unsigned char *cursor __asm__("6288($gp)");
extern U remaining __asm__("6400($gp)");
extern unsigned short model_count __asm__("5994($gp)");
extern unsigned char *models[];
extern U load_file(int,unsigned char *,U);
extern void relocate(unsigned char *);
#define KEEP(x) __asm__ volatile("" : "=r"(x):"0"(x))
U model_pipeline_p37_000(int file){
 register unsigned char *model __asm__("$16");
 register U *sizes __asm__("$17");
 register int i __asm__("$18");
 register U *ids __asm__("$19");
 register int count;
 register U loaded __asm__("$21");
 register unsigned char **table __asm__("$22");
 register unsigned char *start __asm__("$4");
 register U offset __asm__("$3");
 register U ret __asm__("$2");
 int frame; U tmp;
 tmp=load_file(file,cursor,remaining);
 __asm__ volatile("" : "=m"(frame));
 i=0; KEEP(i); loaded=tmp; KEEP(loaded);
 sizes=(U*)cursor; KEEP(sizes); __asm__ volatile("" ::: "memory"); start=cursor;
 KEEP(start);
 count=*sizes++;
 offset=count*4; KEEP(offset); ids=(U*)((U)sizes+offset); KEEP(ids);
 offset=count*8; KEEP(offset); offset+=4; KEEP(offset);
 model=start+offset;
 if(count>0){
  table=models; KEEP(table);
  do{
   register unsigned char *arg __asm__("$4")=model;
   register U id __asm__("$2");
   KEEP(arg); id=*ids++; i++; KEEP(i);
   table[id]=model;
   relocate(arg);
   {register U len __asm__("$3")=*sizes++; KEEP(sizes); model_count++; __asm__ volatile("" ::: "memory"); model+=len;}
  }while(i<count);
 }
 ret=loaded; KEEP(ret);
 {register U rem __asm__("$3")=remaining; register U cur __asm__("$4")=(U)cursor; __asm__ volatile("" : "=r"(rem),"=r"(cur):"0"(rem),"1"(cur)); rem-=ret; cur+=ret; cur+=3; remaining=rem; KEEP(rem); rem=~3U; KEEP(rem); cur&=rem; KEEP(cur); cursor=(unsigned char*)cur;}
 return ret;
}
