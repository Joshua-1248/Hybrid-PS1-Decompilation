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
 int tries=8, i;
 if(!card_available) { auto_func_800194bc(msg_unavailable); return 0; }
 xbuild_80019f84(0,0,card_slot,path);
 do {
   --tries; card_missing=0;
   if(libapi_firstfile2(path,directory)==directory) {
     auto_func_800194bc(msg_found);
     if(auto_func_8001a264(path,&header,2)!=0) { auto_func_800194bc(msg_read_error); return -1; }
     if(header.words[8]!=0x59f10003) { auto_func_800194bc(msg_bad_header); return -1; }
     if(!require_data) { auto_func_800194bc(msg_present); return 1; }
     auto_func_800194bc(msg_check);
     for(i=0;i<8;++i) if(header.words[i]) { auto_func_800194bc(msg_valid); return 1; }
     auto_func_800194bc(msg_empty); return 0;
   }
 } while(tries>=0);
 card_missing=1; auto_func_800194bc(msg_missing); return 0;
}
