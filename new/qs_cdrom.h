#include "quicksave.h"
#include <openssl/sha.h>
typedef struct {uint32_t present,synthesized,tracks,lead_out;uint32_t toc[DISC_MAX_TRACKS+1][4];unsigned char meta_sha[32];} QDisc;
static QDisc qs_disc_id(const Disc*d){QDisc id={0};id.present=d->present;id.synthesized=d->synthesized;id.tracks=d->track_count;id.lead_out=d->lead_out;for(int i=1;i<=d->track_count&&i<=DISC_MAX_TRACKS;i++){id.toc[i][0]=d->track[i].audio;id.toc[i][1]=d->track[i].missing;id.toc[i][2]=d->track[i].start;id.toc[i][3]=d->track[i].length;}if(d->meta)SHA256(d->meta,(size_t)d->meta_sectors*2048,id.meta_sha);return id;}
void qs_cd_cleanup(QS*q){Cdrom*c=q->cd_stage;if(c){disc_close(&c->disc);free(c);q->cd_stage=NULL;}}
int qs_cd(QS*q,H*h){
 Cdrom*c=h->cd_state;uint32_t exists=c!=NULL;const void*p=qs_block(q,&exists,sizeof exists);if(!q->ok)return 0;if(q->mode)memcpy(&exists,p,sizeof exists);if(exists>1)return 0;
 if(!exists){if(q->mode==2)cdrom_free(h);return 1;}
 if(!q->mode){QDisc id=qs_disc_id(&c->disc);return qs_block(q,&id,sizeof id)&&qs_block(q,&c->opened,sizeof *c-(size_t)((char*)&c->opened-(char*)c))&&q->ok;}
 QDisc id; p=qs_block(q,NULL,sizeof id);if(!p)return 0;memcpy(&id,p,sizeof id);size_t n=sizeof(Cdrom)-offsetof(Cdrom,opened);p=qs_block(q,NULL,n);if(!p)return 0;
 if(q->mode==1){Cdrom *stage=calloc(1,sizeof *stage);if(!stage)return 0;q->cd_stage=stage;memcpy(&stage->opened,p,n);if(stage->opened&&id.present){
  if(c&&c->opened&&c->disc.present){QDisc current=qs_disc_id(&c->disc);if(!memcmp(&id,&current,sizeof id)){q->reuse_cd=1;return 1;}}
  if(!disc_open(&stage->disc,g_root))return 0;
 }QDisc actual=qs_disc_id(&stage->disc);if(memcmp(&id,&actual,sizeof id))return 0;}
 else {if(q->reuse_cd){Cdrom *stage=q->cd_stage;stage->disc=c->disc;memset(&c->disc,0,sizeof c->disc);}cdrom_free(h);h->cd_state=q->cd_stage;q->cd_stage=NULL;}return 1;
}
