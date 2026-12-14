/* Candidate: memory-card directory and header probe; inferred buffer sizes. */
extern int card_available, card_slot, card_missing;
extern char msg_unavailable[], msg_found[], msg_read_error[], msg_bad_header[], msg_present[], msg_check[], msg_valid[], msg_empty[], msg_missing[];
extern void auto_func_800194bc(const char *);
extern void xbuild_80019f84(int,int,int,char *);
extern int auto_func_8001a264(char *,void *,int);
extern void *libapi_firstfile2(char *,void *);
struct CardHeader { unsigned words[32]; };
int auto_func_8001a85c(int require_data) {
 char path[32]; char directory[40]; struct CardHeader header;
 register int tries __asm__("$17")=8; register int i __asm__("$4"); register int *missing __asm__("$18"); const char *msg; register unsigned magic __asm__("$3"); int result; register unsigned base __asm__("$16"); register unsigned p __asm__("$3");
 if(!card_available) { msg=msg_unavailable; goto ret0; }
 xbuild_80019f84(0,0,card_slot,path);
loop:
 --tries; missing=&card_missing; __asm__ volatile("" : "=r"(missing) : "0"(missing)); *missing=0;
 if(libapi_firstfile2(path,directory)==directory) {
   auto_func_800194bc(msg_found);
   result=auto_func_8001a264(path,&header,2); magic=0x59f10000; __asm__ volatile("" : "=r"(magic) : "0"(magic)); if(result!=0) { msg=msg_read_error; goto error; }
   magic|=3; __asm__ volatile("" : "=r"(magic) : "0"(magic)); if(*(volatile unsigned *)&header.words[8]!=magic) { msg=msg_bad_header;
error: auto_func_800194bc(msg); return -1; }
   base=(unsigned)header.words-256; __asm__("" : "=r"(base) : "0"(base)); if(!require_data) { msg=msg_present; goto ret1; }
   auto_func_800194bc(msg_check);
   __asm__ volatile("" : "=r"(base) : "0"(base)); i=0; p=base;
   do { if(*(unsigned *)(p+256)) { msg=msg_valid; goto ret1; } ++i; p+=4; } while(i<8);
   msg=msg_empty; goto ret0;
ret1: auto_func_800194bc(msg); return 1;
 }
 if(tries>=0) goto loop;
 *missing=1; msg=msg_missing;
ret0: auto_func_800194bc(msg); return 0;
}
