/* Verify actual menu, guest, and XA filter paths with selective settings.
 * Raw CUE test media are generated locally from synthetic XA sectors. */
#define _POSIX_C_SOURCE 200809L
#include "../src/cdrom.c"
#include "../src/audio.c"
#include "../src/pc_menu.c"
#include <assert.h>
#include <sys/stat.h>
#include <unistd.h>
static const char *const names[]={"AKIKO","ALIEN","BRAD","GEORGE","MISC"};
static const char *binding_name(int a,int b){(void)a;(void)b;return "binding";}
static void menu_test(void){
 Controls c,d; controls_defaults(&c); PCMenu m={.open=1,.page=MENU_PREF,.row=6}; MenuRow r;
 menu_nav(&m,&c,MENU_LEFT);row_content(&m,&c,6,&r,binding_name,"");assert(m.options&PC_NO_PLAYER_VOICE);assert(!strcmp(r.value,"Off >"));
 menu_nav(&m,&c,MENU_RIGHT);row_content(&m,&c,6,&r,binding_name,"");assert(!(m.options&PC_NO_PLAYER_VOICE));assert(!strcmp(r.value,"On >"));
 menu_nav(&m,&c,MENU_ACCEPT); assert(m.page==MENU_VOICE&&m.row==0);
 row_content(&m,&c,0,&r,binding_name,"");assert(!strcmp(r.label,"Player Voice")&&!strcmp(r.value,"On"));
 /* Permit only Start Level and moderate damage; disable all other categories. */
 c.voice_mute_mask=PC_VOICE_MASK; m.row=1;menu_nav(&m,&c,MENU_ACCEPT);m.row=9;menu_nav(&m,&c,MENU_RIGHT);
 assert(!(c.voice_mute_mask&1));menu_nav(&m,&c,MENU_BACK);m.row=4;menu_nav(&m,&c,MENU_RIGHT);
 uint32_t chosen=PC_VOICE_MASK&~(1u|PC_VOICE_PAIN(1));assert(c.voice_mute_mask==chosen);
 for(int i=0;i<5;i++){m.row=0;menu_nav(&m,&c,MENU_LEFT);assert(m.options&PC_NO_PLAYER_VOICE);assert(c.voice_mute_mask==chosen);
  for(unsigned k=0;k<20;k++)assert(pc_voice_category_muted(m.options,c.voice_mute_mask,k));
  menu_nav(&m,&c,MENU_RIGHT);assert(!(m.options&PC_NO_PLAYER_VOICE));assert(c.voice_mute_mask==chosen);
  for(unsigned k=0;k<20;k++)assert(pc_voice_category_muted(m.options,c.voice_mute_mask,k)==(k!=0&&k!=17));
 }
 m.row=0;menu_nav(&m,&c,MENU_ACCEPT);m.row=2;menu_nav(&m,&c,MENU_RIGHT);chosen&=~PC_VOICE_HEALTH_LOW;
 assert(c.voice_mute_mask==chosen);c.saved_options=m.options;
 char path[128];snprintf(path,sizeof path,"/tmp/hybrid-r77-%ld.cfg",(long)getpid());assert(controls_save(&c,path));assert(controls_load(&d,path));unlink(path);
 assert(d.saved_options&PC_NO_PLAYER_VOICE);assert(d.voice_mute_mask==chosen);m.options=d.saved_options; m.row=0;menu_nav(&m,&d,MENU_ACCEPT);
 assert(!(m.options&PC_NO_PLAYER_VOICE)&&d.voice_mute_mask==chosen);
 for(unsigned k=0;k<20;k++)assert(pc_voice_category_muted(m.options,d.voice_mute_mask,k)==!!(chosen&(1u<<k)));
 for(uint32_t mask=0;mask<=PC_VOICE_MASK;mask++)for(unsigned k=0;k<20;k++){
  assert(pc_voice_category_muted(0,mask,k)==!!(mask&(1u<<k)));assert(pc_voice_category_muted(PC_NO_PLAYER_VOICE,mask,k));
 }
 puts("Player Voice menu, mixed selections, edits while Off, persistence, all 2^20 masks x 20 categories x 2 global states PASS");
}
static void media_test(const char *root,int raw){
 H *h=calloc(1,sizeof *h);assert(h);Cdrom *cd=state(h);assert(disc_open(&cd->disc,root));assert(cd->disc.synthesized==!raw);
 cd->opened=1;cd->reading=1;cd->mode=MODE_XA|MODE_FILTER;cd->filter_file=1;
 unsigned seen=0,checks=0;uint32_t previous=0;
 for(uint32_t lba=0;lba<cd->disc.track[1].length;lba++){
  uint8_t s[2352];assert(disc_read(&cd->disc,lba,s));if(s[15]!=2||(s[18]&0x24)!=0x24)continue;
  unsigned k=s[17];assert(k<16);int is_voice=seen<64;assert(disc_character_voice(&cd->disc,lba)==is_voice);seen++;
  cd->filter_channel=k;cd->lba=lba+1;memcpy(cd->last_header,s+12,8);
  for(unsigned mode=0;mode<4;mode++){
   audio_reset();pc_options=mode==2?PC_NO_PLAYER_VOICE:0;pc_voice_mute_mask=mode==1?1u<<k:mode==3?1u<<((k+1)%16):0;
   assert(xa_audio_sector(cd,s));unsigned expected=!(is_voice&&(mode==1||mode==2));assert(!!(S.cd_write-S.cd_read)==expected);checks++;
  }
  if(is_voice){
   audio_reset();pc_options=0;pc_voice_mute_mask=0;assert(xa_audio_sector(cd,s));assert(S.cd_write>S.cd_read);
   pc_voice_mute_mask=1u<<((k+1)%16);cdrom_apply_voice_preferences(h);assert(S.cd_write>S.cd_read);
   pc_voice_mute_mask=1u<<k;cdrom_apply_voice_preferences(h);assert(S.cd_write==S.cd_read);
   assert(xa_audio_sector(cd,s));assert(S.cd_write==S.cd_read);
   previous=lba;
  }else{audio_reset();pc_options=PC_NO_PLAYER_VOICE;pc_voice_mute_mask=PC_VOICE_MASK;assert(xa_audio_sector(cd,s));uint32_t queued=S.cd_write-S.cd_read;assert(queued);cdrom_apply_voice_preferences(h);assert(S.cd_write-S.cd_read==queued);}
 }
 assert(seen==80&&previous);audio_reset();pc_options=PC_NO_PLAYER_VOICE;pc_voice_mute_mask=PC_VOICE_MASK;
 cd->reading=0;cd->playing=1;uint8_t pcm[2352]={0};audio_cdda_sector(pcm);cdrom_apply_voice_preferences(h);assert(S.cd_write-S.cd_read==588);
 printf("%s media: %u actual XA sector gate cases; selective buffer flush; unrelated XA/CDDA PASS\n",raw?"Raw BIN/CUE":"Extracted",checks);
 cdrom_free(h);free(h);
}
static void fixtures(void){
 char a[]="/tmp/hybrid-r77-extract-XXXXXX",b[]="/tmp/hybrid-r77-raw-XXXXXX",p[512];assert(mkdtemp(a)&&mkdtemp(b));
 snprintf(p,sizeof p,"%s/game",a);assert(!mkdir(p,0700));snprintf(p,sizeof p,"%s/game/GUNS",a);assert(!mkdir(p,0700));
 uint8_t xa[2048]={0};for(unsigned i=0;i<16;i++)memset(xa+i*128+16,0x77,112);
 for(unsigned i=0;i<5;i++){snprintf(p,sizeof p,"%s/game/GUNS/%s.XA",a,names[i]);FILE*f=fopen(p,"wb");assert(f);for(int k=0;k<16;k++)assert(fwrite(xa,1,sizeof xa,f)==sizeof xa);assert(!fclose(f));}
 Disc d;assert(disc_open(&d,a));snprintf(p,sizeof p,"%s/disc.bin",b);FILE*f=fopen(p,"wb");assert(f);
 for(uint32_t i=0;i<d.track[1].length;i++){uint8_t s[2352];assert(disc_read(&d,i,s));assert(fwrite(s,1,sizeof s,f)==sizeof s);}assert(!fclose(f));disc_close(&d);
 snprintf(p,sizeof p,"%s/disc.cue",b);f=fopen(p,"w");assert(f);fputs("FILE \"disc.bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n",f);assert(!fclose(f));
 media_test(a,0);media_test(b,1);
 for(unsigned i=0;i<5;i++){snprintf(p,sizeof p,"%s/game/GUNS/%s.XA",a,names[i]);unlink(p);}snprintf(p,sizeof p,"%s/game/GUNS",a);rmdir(p);snprintf(p,sizeof p,"%s/game",a);rmdir(p);rmdir(a);
 snprintf(p,sizeof p,"%s/disc.bin",b);unlink(p);snprintf(p,sizeof p,"%s/disc.cue",b);unlink(p);rmdir(b);
}
static void inflight(const char*exe){
 H*h=calloc(1,sizeof *h);assert(h&&load_exe(h,exe));h->limit=UINT64_MAX;pc_options=0;
 for(unsigned ch=0;ch<16;ch++){
  h->pc=0x80069e04u;h->ldreg=0;h->r[29]=0x801fe000;h->r[31]=RETURN_PC;h->r[4]=0;h->r[5]=ch;h->r[6]=1;pc_voice_mute_mask=0;
  h->yield_at=h->steps+1;execute(h,0);assert(!h->stopped&&h->pc==0x80069e2c);
  pc_voice_mute_mask=1u<<ch;h->yield_at=0;uint64_t dispatched=audit.guest_voice_dispatches[0];execute(h,0);
  assert(!h->stopped&&h->pc==RETURN_PC&&h->r[29]==0x801fe000&&audit.guest_voice_dispatches[0]==dispatched);
 }
 pc_voice_mute_mask=0;free(h);puts("16 in-flight original native dialogue requests rechecked before dispatch PASS");
}
int main(int argc,char**argv){assert(argc==2);menu_test();fixtures();inflight(argv[1]);return 0;}
