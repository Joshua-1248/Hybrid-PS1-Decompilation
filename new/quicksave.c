#define _POSIX_C_SOURCE 200809L
#include "quicksave.h"
#include "gpu_window.h"
#include "player_preferences.h"
#include "mdec.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openssl/sha.h>
#include <errno.h>
#define QS_MAX (256u*1024u*1024u)
/* Size prefixes prevent mismatched module ABIs from being silently accepted. */
const void *qs_block(QS*q,const void *p,size_t n){
 if(!q->ok||n>QS_MAX||q->pos>QS_MAX-n||q->pos+n>QS_MAX-8){q->ok=0;return NULL;}
 uint64_t len=n;
 if(!q->mode){size_t end=q->pos+8+n;if(end>q->cap){size_t cap=q->cap?q->cap:65536;while(cap<end)cap*=2;void *r=realloc(q->data,cap);if(!r){q->ok=0;return NULL;}q->data=r;q->cap=cap;}memcpy(q->data+q->pos,&len,8);if(n)memcpy(q->data+q->pos+8,p,n);q->pos=end;q->size=end;return p;}
 if(q->pos>q->size||q->size-q->pos<8||q->size-q->pos-8<n){q->ok=0;return NULL;}memcpy(&len,q->data+q->pos,8);if(len!=n){q->ok=0;return NULL;}const void *r=q->data+q->pos+8;q->pos+=8+n;return r;
}
int qs_field(QS*q,void*p,size_t n){const void*r=qs_block(q,p,n);if(q->ok&&q->mode==2&&n)memcpy(p,r,n);return q->ok;}
static int sections(QS*q,H*h,const char**failed){
 #define SECTION(fn,name) do{if(!fn(q,h)||!q->ok){if(failed)*failed=name;return 0;}}while(0)
 SECTION(qs_runtime,"runtime");SECTION(qs_bios,"BIOS");SECTION(qs_libc,"libc");SECTION(qs_pad,"controller");SECTION(qs_audio,"audio");SECTION(qs_cd,"disc layout or CD state");SECTION(qs_gpu,"GPU state");
 #undef SECTION
 return 1;
}
static void cleanup(QS*q){qs_cd_cleanup(q);free(q->high_stage);free(q->rgb_stage);free(q->color_stage);free(q->data);}
typedef struct {char magic[16];uint64_t size;unsigned char sha[32];} Header;
static const char signature[16]="HYBRID-QS-R30-1";
static int result(char *msg,size_t cap,const char *s,int ok){if(msg&&cap)snprintf(msg,cap,"%s",s);return ok;}
int quicksave_write(H*h,const char*path,char*msg,size_t cap){
 if(h->stopped||h->exec_depth||h->irq_active||h->reset_request||h->pc==RETURN_PC)return result(msg,cap,"Quicksave unavailable at this execution boundary",0);
 gpu_native_sync(h);
 QS q={.ok=1};H *copy=malloc(sizeof *copy);if(!copy)return result(msg,cap,"Quicksave: out of memory",0);
 *copy=*h;copy->cd_state=NULL;copy->yield_at=0;copy->limit=UINT64_MAX;
 int ok=qs_field(&q,copy,sizeof *copy)&&sections(&q,h,NULL);free(copy);
 if(!ok){cleanup(&q);return result(msg,cap,"Quicksave: snapshot failed",0);}
 Header hdr={0};memcpy(hdr.magic,signature,16);hdr.size=q.size;SHA256(q.data,q.size,hdr.sha);
 char tmp[4096];int n=snprintf(tmp,sizeof tmp,"%s.tmp.XXXXXX",path);int fd=n>0&&n<(int)sizeof tmp?mkstemp(tmp):-1;
 FILE *f=fd>=0?fdopen(fd,"wb"):NULL;if(!f&&fd>=0){close(fd);unlink(tmp);}
 ok=f&&fwrite(&hdr,1,sizeof hdr,f)==sizeof hdr&&fwrite(q.data,1,q.size,f)==q.size&&fflush(f)==0&&fsync(fd)==0;
 if(f&&fclose(f)!=0)ok=0;
 if(ok)ok=rename(tmp,path)==0;
 if(!ok&&fd>=0)unlink(tmp);
 cleanup(&q);
 return result(msg,cap,ok?"Quicksave saved":"Quicksave: cannot write file",ok);
}
int quicksave_load(H*h,const char*path,char*msg,size_t cap){
 if(h->exec_depth)return result(msg,cap,"Quickload: unsafe execution boundary",0);
 FILE*f=fopen(path,"rb");if(!f)return result(msg,cap,"Quickload: no readable quicksave",0);
 Header hdr;QS q={.ok=1,.mode=1};int ok=fread(&hdr,1,sizeof hdr,f)==sizeof hdr&&!memcmp(hdr.magic,signature,16)&&hdr.size>=offsetof(H,boot_phase)+8&&hdr.size<=QS_MAX;
 if(ok){q.size=(size_t)hdr.size;q.data=malloc(q.size);ok=q.data&&fread(q.data,1,q.size,f)==q.size&&fgetc(f)==EOF&&!ferror(f);}
 fclose(f);unsigned char hash[32];if(ok){SHA256(q.data,q.size,hash);ok=!memcmp(hash,hdr.sha,32);}
 if(!ok){cleanup(&q);return result(msg,cap,"Quickload: incompatible or damaged save",0);}
 uint64_t hn=0;if(q.size>=8)memcpy(&hn,q.data,8);size_t old_size=offsetof(H,boot_phase);if(hn!=sizeof(H)&&hn!=old_size){cleanup(&q);return result(msg,cap,"Quickload: incompatible machine size",0);} H*copy=calloc(1,sizeof *copy);const void*p=qs_block(&q,NULL,(size_t)hn);if(!copy||!p){free(copy);cleanup(&q);return result(msg,cap,"Quickload: cannot stage state",0);}memcpy(copy,p,(size_t)hn);
 const char*failed="guest execution state";
 ok=mdec_valid(&copy->mdec)&&copy->boot_phase<=1&&!copy->cd_state&&!copy->exec_depth&&!copy->irq_active&&!copy->stopped&&!copy->reset_request&&copy->pc!=RETURN_PC&&copy->clock_percent<=800;
 if(ok){failed="snapshot length";ok=sections(&q,h,&failed)&&q.pos==q.size;}
 if(!ok){free(copy);cleanup(&q);if(msg&&cap)snprintf(msg,cap,"Quickload: incompatible %s",failed);return 0;}
 /* All allocation, file I/O and length validation completed. No host side
  * resources are replaced until the complete state has passed preflight. */
 gpu_snapshot_reset(h);
 void*old_cd=h->cd_state;*h=*copy;h->cd_state=old_cd;free(copy);q.mode=2;q.pos=0;qs_block(&q,NULL,(size_t)hn);sections(&q,h,NULL);cleanup(&q);pc_enforce_invincibility(h);
 return result(msg,cap,"Quickload restored",1);
}
