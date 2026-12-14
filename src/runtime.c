#include "render_distance.h"
#include "geometry_provenance.h"
#include "geometry_near_clip.h"
#include "geometry_full_room.h"
#include "bootstrap.h"
#include "runtime.h"
#include "pitch_modifier.h"
#include "native_geometry_blocks.h"
#include "runtime_dispatch_guard.h"
#include "runtime_hook_route.h"
#include "audio.h"
#include "pc_options.h"
#include "micro_dispatch.h"
#include "vertical_attacks.h"
#include "vertical_collision.h"
#include "damage_indicators.h"
#include "player_modifiers.h"
#include "player_preferences.h"
#include "movement_modifiers.h"
#include "vertical_autoaim.h"
uint32_t pc_options;
int pc_vertical_autoaim;
int pc_no_invincible_pushback;
uint32_t pc_voice_mute_mask;
int pc_weapon_melee_sound;
int pc_draw_distance=PC_DISTANCE_DEFAULT,pc_fog_distance=PC_DISTANCE_DEFAULT;
static H*crosshair_owner;
static uint64_t crosshair_frame;
void pc_crosshair_reset(void){crosshair_owner=NULL;}
int pc_crosshair_live(H*h){return crosshair_owner==h&&h->vblanks>=crosshair_frame&&h->vblanks-crosshair_frame<=2&&!h->stopped&&!readmem(h,0x8009e906u,2)&&!readmem(h,0x80156eb8u,4);}
uint32_t pc_saved_cheat_mask,pc_saved_cheat_state;
unsigned pc_extra_actions;
uint32_t pc_extra_cheats;
static unsigned pc_last_extra,pc_quick_left,pc_weapon_queue,pc_quick_reset,pc_weapon_hold;
static int pc_weapon_target=-1;
extern const uint32_t cheat_address[11];
unsigned pc_debug_request;
int pc_pitch_delta;
int pc_full_vertical_look;
uint16_t pc_modern_actions;
/* Logical action bits are separate from the original pad scheme. */
uint16_t pc_modern_pad(uint16_t b){
 static const uint16_t mask[16]={0x0100,1,2,0x0800,0x1000,0x2000,0x4000,0x8000,4,8,0,0x10,0x80,0x20,0x40,0};
 uint16_t v=0;for(unsigned i=0;i<16;i++)if(b&(1u<<i))v|=mask[i];return v;
}
static int modern_mask(uint32_t a){switch(a){case 0x8009e908u:return 0x40;case 0x8009e8e0u:return 0x20;case 0x8009e8acu:return 0x10;case 0x8009e948u:return 0x80;case 0x8009e798u:return 1;case 0x8009e8f0u:return 2;case 0x8009e926u:return 0;default:return -1;}}
int pc_move_forward,pc_move_strafe,pc_move_turn;
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <inttypes.h>
#include <limits.h>
#include <errno.h>
#include <openssl/sha.h>
/* Four verified ASCII prompt bytes in the Japanese retail data. No code patch. */
void pc_confirm_prompts(H*h){
 static const uint32_t a[]={0x80014434u,0x8001458au,0x800145e6u,0x8001489bu};
 static const char orig[]={'O','X','O','X'};
 for(unsigned i=0;i<4;i++){uint8_t *p=h->ram+(a[i]&0x1fffffffu);if(*p=='O'||*p=='X')*p=(pc_options&PC_SWAP_CONFIRM)?(orig[i]=='O'?'X':'O'):orig[i];}
}
/* Select verified alternate retail assets without changing the executable file.
 * The caller's CdSearchFile path is a mutable uppercase string. All mappings
 * are the same length or shorter; preserve the optional ISO version suffix. */
extern int cdrom_asset_available(H*,const char*);
static H *language_owner;
static uint32_t language_addr;
static char language_original[64];
static size_t language_length;
static void pc_language_restore(H*h){if(language_owner==h){memcpy(h->ram+language_addr,language_original,language_length);language_owner=NULL;}}
void pc_language_path(H*h){
 if(!(pc_options&PC_ENGLISH)||h->irq_active)return;
 uint32_t a=h->r[5]&0x1fffffffu;if(a>=RAM_SIZE||RAM_SIZE-a<64)return;
 char *p=(char*)h->ram+a;size_t n=0;while(n<64&&p[n])n++;if(n==64)return;
 if(n<4||p[0]!='\\'||language_owner==h)return;
 memcpy(language_original,p,n+1);
 if(!strncasecmp(p,"\\LEV",4)&&n>=19&&p[6]=='\\'&&!strncasecmp(p+7,"ENTERJ",6))p[12]='0';
 if(!strncasecmp(p,"\\ENDGAME\\ENDGAMEJ\\",18)){p[16]='0';if(!strncasecmp(p+18,"ENDJ",4))p[21]='0';}
 if(!strncasecmp(p,"\\ENDGAME\\POSTERJ\\",17))p[15]='0';
 static const struct{const char *old,*new;} map[]={
 {"\\STARTUP\\INTROJ.ENC","\\STARTUP\\INTRO0.ENC"},
 {"\\ENDGAME\\JCREDITS.ENC","\\ENDGAME\\CREDITS.ENC"},
 {"\\ENDGAME\\JFUNCRED.ENC","\\ENDGAME\\FUNCRED.ENC"},
 {"\\ENDGAME\\JCREDITS.TIM","\\ENDGAME\\CREDITS.TIM"},
 {"\\FRONT\\JSELECT.TIM","\\FRONT\\SELECT.TIM"},
 {"\\FRONT\\JASENTER.TIM","\\FRONT\\PASENTER.TIM"},
 {"\\FRONT\\LOADSEL\\JOADLOAD.TIM","\\FRONT\\LOADSEL\\LOADLOAD.TIM"}};
 for(unsigned i=0;i<sizeof map/sizeof *map;i++){
  size_t len=strlen(map[i].old),m=strlen(map[i].new);
  if(n>=len&&!strncasecmp(p,map[i].old,len)&&(p[len]==0||!strcmp(p+len,";1"))){
   memmove(p+m,p+len,n-len+1);memcpy(p,map[i].new,m);break;
  }
 }
 /* The audited European menu MUFs contain the complete JP record set.
  * Use the original file loader with a same-length alias on the actual disc.
  * Leave level MUFs alone: their texture layouts differ. */
 static const char *regional[]={
  "\\FRONT\\OPTIONS.MUF","\\FRONT\\MAINMENU.MUF","\\FRONT\\MADMENU.MUF",
  "\\FRONT\\DPASW.MUF","\\FRONT\\LOADSEL\\LOADING.MUF",
  "\\FRONT\\LOADSEL\\MEMCARD\\MEMCARD.MUF","\\FRONT\\PROPFONT.MUF",
  "\\STARTUP\\PROPFONT.MUF","\\FRONT\\PASENTER.TIM"};
 for(unsigned i=0;i<sizeof regional/sizeof *regional;i++){
  size_t len=strlen(regional[i]);
  if(strncasecmp(p,regional[i],len)||(p[len]&&strcmp(p+len,";1")))continue;
  char alias[64];strcpy(alias,p);char*base=strrchr(alias,'\\');base[1]='E';
  if(cdrom_asset_available(h,alias))memcpy(p,alias,strlen(alias)+1);
  break;
 }
 if(strcmp(p,language_original)){language_owner=h;language_addr=a;language_length=n+1;}
}
/* Both original ENC scrollers select a narrow or Japanese-wide text path
 * before loading the file. Match the mode to the redirected file, not just
 * the path. Restore it when the scroller returns to its original caller. */
static H *text_mode_owner;
static uint32_t text_mode_return,text_mode_saved,text_mode_sp;
void pc_language_text_mode(H*h){
 if(h->irq_active||h->ldreg)return;
 if(text_mode_owner==h && h->pc==text_mode_return && h->r[29]==text_mode_sp){
  writemem(h,0x8009e738u,text_mode_saved,4);text_mode_owner=NULL;
 }
 if(!(pc_options&PC_ENGLISH)||text_mode_owner==h)return;
 if(h->pc!=0x8005a27cu&&h->pc!=0x8005a5e8u)return;
 uint32_t a=h->r[5]&0x1fffffffu;
 if(a>=RAM_SIZE||RAM_SIZE-a<64)return;
 const char *p=(const char*)h->ram+a;size_t n=0;while(n<64&&p[n])n++;
 if(n==64||n<4||strncasecmp(p+n-4,".ENC",4))return;
 text_mode_saved=readmem(h,0x8009e738u,4);text_mode_owner=h;
 text_mode_return=h->r[31];text_mode_sp=h->r[29];
 writemem(h,0x8009e738u,0,4);
}
void pc_language_menu(H*h){
 char *p=(char*)h->ram+0x8abbc;
 const char *jp="\\front\\JAPMENU.MUF",*en="\\front\\MAINMENU.MUF";
 if(!memcmp(p,jp,strlen(jp)+1)||!memcmp(p,en,strlen(en)+1)){
  strcpy(p,(pc_options&PC_ENGLISH)?en:jp);
 }
}
void stop(H*h,const char*why,uint32_t val){if(!h->stopped){h->stopped=1;snprintf(h->reason,sizeof h->reason,"%s: %08" PRIx32 " (at %08" PRIx32 ")",why,val,h->at);}}
uint8_t *ram_ptr(H*h,uint32_t a,size_t n){uint32_t p=a&0x1fffffffu; if(p>=0x1f800000u&&p<0x1f800400u&&n<=0x1f800400u-p&&(a==p||a==(p|0x80000000u)))return h->scratchpad+(p-0x1f800000u); if((a<0x200000u||(a>=0x80000000u&&a<0x80200000u)||(a>=0xa0000000u&&a<0xa0200000u))&&p<=RAM_SIZE&&n<=RAM_SIZE-p)return h->ram+p; stop(h,"unimplemented memory/device address",a);return NULL;}
/* Ordinary RAM and scratchpad are disjoint from every platform device.
 * Preserve the exact retail alias set (scratchpad has no KSEG1 alias).
 * Other widths/addresses still follow the original device/diagnostic path. */
static inline uint8_t *ordinary_mem(H*h,uint32_t a,unsigned n){
 if(n!=1&&n!=2&&n!=4)return NULL;
 uint32_t region=a&0xffe00000u;
 if(region==0||region==0x80000000u||region==0xa0000000u){
  uint32_t off=a&0x1fffffu;
  if(off<=RAM_SIZE-n)return h->ram+off;
 }
 uint32_t p=a&0x1fffffffu;
 if(p>=0x1f800000u&&p<=0x1f800400u-n&&(a==p||a==(p|0x80000000u)))return h->scratchpad+(p-0x1f800000u);
 return NULL;
}
static inline uint32_t load_le(const uint8_t*p,unsigned n){
 if(n==4)return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);
 if(n==2)return (uint32_t)p[0]|((uint32_t)p[1]<<8);
 if(n==1)return p[0];
 uint32_t v=0;for(unsigned i=0;i<n;i++)v|=(uint32_t)p[i]<<(8*i);return v;
}
static inline void store_le(uint8_t*p,uint32_t v,unsigned n){
 if(n==4){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);p[2]=(uint8_t)(v>>16);p[3]=(uint8_t)(v>>24);return;}
 if(n==2){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);return;}
 if(n==1){p[0]=(uint8_t)v;return;}
 for(unsigned i=0;i<n;i++)p[i]=(uint8_t)(v>>(8*i));
}
/* The native forward/backward acceleration starts at 16/0 respectively,
 * then adds its preset increment until the cap is reached or crossed.
 * Match that actual steady speed, not just the nominal cap. Limit the last
 * strafe acceleration increment to avoid a different rounding overshoot. */
static uint32_t pc_strafe_value(H*h,uint32_t a){
 int isstep=a==0x80156e00u||a==0x80156e1cu||a==0x80156e38u;
 uint32_t capaddr=pc_strafe_source(isstep?a-4:a,pc_options);
 uint32_t stepaddr=pc_strafe_source(isstep?a:a+4,pc_options);
 uint32_t cap=pc_strafe_magnitude(readmem(h,capaddr,4)),step=pc_strafe_magnitude(readmem(h,stepaddr,4));
 if(cap>32767||step>32767||!step)return pc_strafe_magnitude(readmem(h,pc_strafe_source(a,pc_options),4));
 unsigned seed=(pc_options&PC_STRAFE_FORWARD)?16:0;
 unsigned target=(a==0x80156e34u||a==0x80156e38u)?cap:cap>seed?seed+((cap-seed+step-1)/step)*step:seed;
 if(!isstep)return target;
 unsigned current=pc_strafe_magnitude(readmem(h,0x80156e5cu,4));
 unsigned gap=current>target?current-target:target-current;
 return gap<step?gap:step;
}
uint32_t readmem(H*h,uint32_t a,unsigned n){if(pc_hide_damage_access(h,a,n)||pc_block_damage_pushback(h,a,n))return 0;if(a&(n-1)){stop(h,"unaligned read",a);return 0;}if(n==2&&a==0x8009e8f0u&&h->at==0x80024f98u&&(pc_options&PC_ALWAYS_RUN)&&!h->irq_active)return 2;
 if(n==4&&(pc_options&(PC_STRAFE_BACK|PC_STRAFE_FORWARD))&&!h->irq_active&&pc_strafe_read(a,h->at,pc_options))return pc_strafe_value(h,a);
 if(n==2&&(pc_options&PC_MODERN)&&h->pc_modern_scope&&!h->irq_active&&(h->at>=0x80024500u&&h->at<0x80029b64u)){int m=modern_mask(a);if(m>=0)return (uint32_t)m;}uint8_t*p=ordinary_mem(h,a,n);if(p)return load_le(p,n);uint32_t v=0;if(platform_read(h,a,n,&v))return v;p=ram_ptr(h,a,n);return p?load_le(p,n):0;}
#include "geometry_model_tags.h"
#include "geometry_ecd_tags.h"
#include "geometry_model_cull.h"
void writemem(H*h,uint32_t a,uint32_t v,unsigned n){if(h->stopped)return;if(pc_hide_damage_access(h,a,n)||pc_block_damage_pushback(h,a,n))v=0;if(n==4&&h->at>=0x8006c2a4u&&h->at<=0x8006c32cu&&pc_saved_cheat_mask){for(unsigned i=0;i<11;i++)if(a==cheat_address[i]&&(pc_saved_cheat_mask&(1u<<i)))v=(pc_saved_cheat_state>>i)&1u;}v=pc_invincibility_write(h,a,v,n);if(a&(n-1)){stop(h,"unaligned write",a);return;}uint8_t*p=ordinary_mem(h,a,n);if(!p){if(platform_write(h,a,n,v))return;p=ram_ptr(h,a,n);}if(p&&!h->boot_phase&&code_overlap(a&0x1fffffffu,n)){stop(h,"write to immutable AOT code",a);return;}if(p){pc_vertex_invalidate(h,a,n);store_le(p,v,n);pc_geometry_note_link(h,a,v,n);pc_model_note_copy(h,a,v,n);pc_ecd_note_copy(h,a,v,n);pc_billboard_note_link(h,a,v,n);if(h->at==0x800325dcu&&a==h->r[4])pc_near_flat_link(h,a,v,n);if(h->at==0x80032120u&&a==h->r[5])pc_near_direct_flat_link(h,a,v,n);}}

void pc_vertex_invalidate(H*h,uint32_t a,size_t n){
 if(!n)return;
 /* Large host memcpy/memset must also invalidate overlapping tags. */
 uint32_t p=(a&0x1fffffffu)&~3u;
 if(n>=PC_VERTEX_TAGS*4u){
  /* Do not flush unrelated live polygons on BIOS bulk copies/clears.
   * Physical byte overlap includes partial words and KSEG aliases.
   * Scan the bounded table instead of probing every word in a large range. */
  uint64_t start=a&0x1fffffffu,end=start+n;
  for(unsigned i=0;i<PC_VERTEX_TAGS;i++){
   PCVertexTag*t=&h->pc_vertex_tags[i];
   if(t->v.invz&&(uint64_t)t->addr+4>start&&t->addr<end)t->v.invz=0;
  }
  return;
 }
 size_t words=(n+(a&3u)+3)/4;
 for(size_t i=0;i<words;i++,p+=4)vertex_erase(h,p);
}
void pc_store_sxy(H*h,uint32_t a,unsigned reg){
 uint32_t raw=gte_read(h,reg,0);writemem(h,a,raw,4);
 /* Every new original model projection begins here, even if the option
  * was disabled for the previous model. Clear unused tail vertices. */
 if(h->at==0x8002a558u&&a==0x1f800020u&&reg==12&&!h->stopped)
  pc_vertex_invalidate(h,a,0x3e0u);
 if(h->stopped||!pc_capture_projection())return;
 uint32_t p=a&0x1fffffffu;
 if(p>=RAM_SIZE&&!pc_model_scratch_store(h,a,reg))return;
 if(h->at==0x800320f4u&&pc_near_direct_flat_capture(h,a,reg))return;
 PCVertex v=h->pc_sxy[reg==15?2:reg-12];
 if((v.invz<=0&&v.invz!=PC_GEOMETRY_SATURATED&&!(pc_model_scratch_store(h,a,reg)&&pc_model_near_tag(v.invz)))||v.word!=raw)return;
 vertex_put(h,p,v);
}
PCVertex pc_vertex_read(H*h,uint32_t a,uint32_t raw){
 PCVertex zero={0};if(!pc_capture_projection())return zero;
 uint32_t p=a&0x1fffffffu;if(p>=RAM_SIZE&&!pc_model_scratch_address(a))return zero;
 PCVertex v=vertex_get(h,p,raw);
 if(v.invz<0&&!(pc_options&PC_GEOMETRY_CRACK_FIX)&&!(pc_full_model_clip()&&pc_model_near_tag(v.invz))&&!(pc_true_3d&&(v.invz==PC_GEOMETRY_LINK||v.invz==PC_GEOMETRY_MODEL_LINK||v.invz==PC_GEOMETRY_FULL_ROOM_LINK||v.invz==PC_GEOMETRY_BILLBOARD_LINK||(v.invz>=PC_GEOMETRY_NEAR_Z_BASE-65535&&v.invz<=PC_GEOMETRY_NEAR_Z_BASE+65535))))return zero;
 return v;
}
void tick(H*h,unsigned d,uint32_t v,unsigned l,uint32_t lv){if(h->stopped)return; if(h->ldreg&&h->ldreg!=d)h->r[h->ldreg]=h->ldval;if(d)h->r[d]=pc_distance_register(h,d,v);h->ldreg=l;h->ldval=lv;h->steps++;}
void md(H*h,uint32_t a,uint32_t b,int sign,int div){if(div){if(!b){h->lo=sign&&((int32_t)a<0)?1:UINT32_MAX;h->hi=a;}else if(sign){int32_t x=(int32_t)a,y=(int32_t)b;/* R130: use host 32-bit division, but preserve the defined original overflow result. */if(x==INT32_MIN&&y==-1){h->lo=0x80000000u;h->hi=0;}else{h->lo=(uint32_t)(x/y);h->hi=(uint32_t)(x%y);}}else{h->lo=a/b;h->hi=a%b;}}else{uint64_t z=sign?(uint64_t)((int64_t)(int32_t)a*(int64_t)(int32_t)b):(uint64_t)a*b;h->lo=(uint32_t)z;h->hi=(uint32_t)(z>>32);}T();}
uint32_t merge_load(H*h,uint32_t a,uint32_t v,unsigned r,int left){uint32_t m=readmem(h,a&~3u,4),s=(a&3)*8;if(h->ldreg==r)v=h->ldval;if(left){unsigned k=24-s;return (v&~(UINT32_MAX<<k))|(m<<k);}return (v&~(UINT32_MAX>>s))|(m>>s);}
void merge_store(H*h,uint32_t a,uint32_t v,int left){uint32_t m=readmem(h,a&~3u,4),s=(a&3)*8;if(left){unsigned k=24-s;m=(m&~(UINT32_MAX>>k))|(v>>k);}else m=(m&~(UINT32_MAX<<s))|(v<<s);writemem(h,a&~3u,m,4);}
int load_exe(H*h,const char*path){
 static const unsigned char expected[32]={0x96,0x8f,0x3e,0xd5,0x61,0x72,0x8c,0x42,0x12,0xb4,0x4a,0x35,0x93,0xfc,0xf4,0xd5,0x33,0x1f,0x98,0x58,0xa6,0xa4,0x82,0xe7,0x8b,0xa8,0x58,0x1b,0xb5,0xb3,0x24,0x01};
 FILE*f=fopen(path,"rb");
 if(!f){fprintf(stderr,"Cannot open executable: %s: %s\n",path,strerror(errno));return 0;}
 uint8_t*image=malloc(0xcb000);
 if(!image){fclose(f);fprintf(stderr,"Cannot allocate executable buffer.\n");return 0;}
 uint8_t digest[32];size_t count=fread(image,1,0xcb000,f);int extra=fgetc(f),ok=0;
 if(ferror(f))fprintf(stderr,"Executable read failed: %s\n",path);
 else if(count!=0xcb000 || extra!=EOF)fprintf(stderr,"Executable size mismatch: expected 831488 bytes, read %zu%s.\n",count,extra!=EOF?" (additional bytes present)":"");
 else {
  SHA256(image,0xcb000,digest);ok=!memcmp(digest,expected,32);
  if(!ok){fprintf(stderr,"SHA-256 verification failed for %s\nExpected: ",path);
   for(size_t i=0;i<32;i++)fprintf(stderr,"%02x",expected[i]);
   fprintf(stderr,"\nActual:   ");for(size_t i=0;i<32;i++)fprintf(stderr,"%02x",digest[i]);fputc('\n',stderr);
  }
 }
 fclose(f);if(ok){memcpy(h->ram+0x10000,image+2048,0xca800);h->pc=ENTRY;h->r[29]=0x801ffff0;h->irq_enabled=1;h->cop0_status=1;h->dpcr=0x07654321u;gpu_reset(h);h->pad_clear=1;for(unsigned i=0;i<4;i++)h->rcnt_clear[i]=1;pc_confirm_prompts(h);}
 free(image);return ok;
}
/* yield_at: the real-time frontend returns control between basic blocks (pc
 * is exact there) at the outermost level only, so nested C-to-AOT calls
 * always run to completion. */
/* Native weapon_unlock_slot sets ownership at +0x12 and initializes a new
 * magazine from signed capacity +0x0b. Grant only player weapon slots 4..23;
 * leave character-specific melee slots and enemy attack definitions unchanged.
 * The original ammo and key routines confirm the seven caps and four key bits. */
#include "inventory_cheats.h"
void pc_grant_inventory(H*h){
 if(h->give_pending!=GIVE_LEGACY){pc_give_select(h,h->give_pending);h->give_pending=0;return;}
 for(unsigned i=4;i<24;i++){
  uint32_t a=0x8008968cu+44u*i;
  int cap=(int8_t)readmem(h,a+11,1);
  writemem(h,a+18,1,2);
  if(cap>0)writemem(h,a+9,(uint32_t)cap,1);
 }
 for(unsigned i=0;i<7;i++)writemem(h,0x800db638u+2*i,readmem(h,0x80089c0cu+2*i,2),2);
 writemem(h,0x80156e40u,readmem(h,0x80156e40u,4)|15u,4);
 h->give_pending=0;
}
/* The host options pause guest execution. In an authenticated live gameplay
 * frame, the same one-shot grant used by the player update is safe to apply
 * without requiring the player to close the menu after each selection. */
int pc_grant_inventory_if_live(H*h){
 if(!h->give_pending||h->boot_phase||!pc_crosshair_live(h))return 0;
 pc_grant_inventory(h);return 1;
}
/* Native manual look stores the pitch at 80156e7c, disables tracking at
 * 80156e78, and clamps to [-340,340]. This hook is at the join of the
 * native automatic/manual pitch paths, before the original camera call. */
int pc_manual_pitch(H*h){
 int p=(pc_options&PC_MODERN)&&h->pc_modern_scope?16*(!!(pc_modern_actions&(1u<<15))-!!(pc_modern_actions&(1u<<10))):0;
 return p?p:((pc_options&PC_VERTICAL_LOOK)?pc_pitch_delta:0);
}
void pc_clamp_player_pitch(H*h){
 if(h->boot_phase)return;
 int32_t old=(int32_t)readmem(h,0x80156e7cu,4), limit=pc_pitch_limit();
 int32_t v=old<-limit?-limit:old>limit?limit:old;
 if(v!=old)writemem(h,0x80156e7cu,(uint32_t)v,4);
}
void pc_apply_analog_pitch(H*h){
 int delta=pc_manual_pitch(h);if(!delta)return;
 int32_t old=(int32_t)readmem(h,0x80156e7cu,4);
 int64_t v=(int64_t)old+delta;
 int limit=pc_pitch_limit();
 if(v<-limit)v=-limit;
 if(v>limit)v=limit;
 writemem(h,0x80156e7cu,(uint32_t)v,4);
 writemem(h,0x80156e78u,0,4);
}
/* Analog velocity targets feed the existing yaw/strafe/forward vector
 * integration at 800274b8. Native per-character walking/running caps are
 * loaded at 8006b6c4..8006b79c. Digital movement takes priority per axis.
 * Do not replace the native locked-airborne input mode. */
static int32_t analog_scaled(H*h,uint32_t cap,int axis){
 int64_t max=(int32_t)readmem(h,cap,4);
 if(max<0)max=-max; /* backward cap is stored negative */
 if(max>32767)max=32767;
 return (int32_t)((int64_t)max*axis/32767);
}
void pc_apply_analog_move(H*h){
 if(!(pc_options&PC_ANALOG_MOVE)||!(pc_move_forward||pc_move_strafe||pc_move_turn)||(!(pc_options&PC_AIR_CONTROL)&&readmem(h,0x80156e98u,4)))return;
 uint32_t input=h->r[16];
 uint32_t runmask=readmem(h,0x8009e8f0u,2);
 unsigned mode=(pc_options&PC_ALWAYS_RUN)?1:!runmask?0:(input&runmask)?1:2;
 static const uint32_t caps[3][4]={{0x80156de8u,0x80156df0u,0x80156dfcu,0x80156df4u},{0x80156e04u,0x80156e0cu,0x80156e18u,0x80156e10u},{0x80156e20u,0x80156e28u,0x80156e34u,0x80156e2cu}};
 if(pc_move_forward&&!(input&0x5000u))writemem(h,0x80156e44u,(uint32_t)analog_scaled(h,caps[mode][pc_move_forward<0],pc_move_forward),4);
 if(pc_move_strafe&&!(input&0x000cu))writemem(h,0x80156e5cu,(uint32_t)analog_scaled(h,pc_strafe_source(caps[mode][2],pc_options),pc_move_strafe),4);
 if(pc_move_turn&&!(input&0xa000u))writemem(h,0x80156e60u,(uint32_t)analog_scaled(h,caps[mode][3],pc_move_turn),4);
}
void pc_extra_begin(H*h){
 if(!h->pc_modern_scope){pc_last_extra=pc_quick_left=pc_weapon_queue=pc_quick_reset=pc_weapon_hold=0;pc_weapon_target=-1;return;}
 unsigned pressed=pc_extra_actions&~pc_last_extra;pc_last_extra=pc_extra_actions;
 pc_modern_map(h,pressed);
 if((pressed&PC_QUICK_TURN)&&!pc_quick_left)pc_quick_left=16;
 if(pressed&(PC_NEXT_WEAPON|PC_PREV_WEAPON))pc_weapon_queue=pressed&(PC_NEXT_WEAPON|PC_PREV_WEAPON);
}
/* Native weapon menu: 6d80 visibility/countdown, 6f04 highlighted slot,
 * 6dbc equipped slot, 6d74 pending switch, 6d78 switch animation state.
 * Use the same 24-slot ownership predicate as weapon_cycle_owned_slot,
 * but bound the search so an empty inventory cannot loop forever. */
static int pc_owned_weapon(H*h,int slot){return slot>=0&&slot<24&&readmem(h,0x8008968cu+44u*(unsigned)slot+18,2)!=0;}
static int pc_cycle_weapon(H*h,int slot,int dir){
 if(slot<0||slot>=24)return -1;
 for(int i=0;i<24;i++){slot=(slot+dir+24)%24;if(pc_owned_weapon(h,slot))return slot;}
 return -1;
}
void pc_weapon_input(H*h){
 if(!h->pc_modern_scope)return;
 int held=!!(pc_modern_actions&(1u<<11));
 int current=(int32_t)readmem(h,0x80156dbcu,4),pending=(int32_t)readmem(h,0x80156d74u,4);
 int dir=pc_weapon_queue==PC_NEXT_WEAPON?1:pc_weapon_queue==PC_PREV_WEAPON?-1:0;
 pc_weapon_queue=0;
 if(held){
  if(!pc_weapon_hold){pc_weapon_target=-1;writemem(h,0x80156f04u,(uint32_t)current,4);}
  pc_weapon_hold=1;
  int preview=(int32_t)readmem(h,0x80156f04u,4);
  int target=dir?pc_cycle_weapon(h,preview,dir):-1;
  if(target>=0)writemem(h,0x80156f04u,(uint32_t)target,4);
  writemem(h,0x80156d80u,8,4);
  /* Original menu must remain open, but turning is not weapon browsing. */
  h->r[19]=(h->r[19]&~0xa000u)|0x10u;
  return;
 }
 if(pc_weapon_hold){
  pc_weapon_hold=0;pc_weapon_target=(int32_t)readmem(h,0x80156f04u,4);
  writemem(h,0x80156d80u,0,4); /* close immediately on release */
  h->r[19]&=~0x10u;
 }
 if(dir){int base=pc_weapon_target>=0?pc_weapon_target:pending>=0?pending:current;
  int target=pc_cycle_weapon(h,base,dir);if(target>=0)pc_weapon_target=target;
 }
 if(pc_weapon_target>=0){
  if(!pc_owned_weapon(h,pc_weapon_target))pc_weapon_target=-1;
  else if(pending<0&&!readmem(h,0x80156d78u,4)){
   if(pc_weapon_target!=current)writemem(h,0x80156d74u,(uint32_t)pc_weapon_target,4);
   pc_weapon_target=-1;
  }
 }
}
void pc_quick_step(H*h){if(!h->pc_modern_scope||!pc_quick_left)return;static const unsigned steps[16]={16,32,64,96,144,192,224,256,256,224,192,144,96,64,32,16};unsigned step=steps[16-pc_quick_left];pc_quick_left--;pc_quick_reset=!pc_quick_left;writemem(h,0x80156e60u,step*16,4);}
/* The real gameplay pause branch is entered only after its native blocking
 * state test and release latch. Options has established its stack frame,
 * menu buffers and registers before the native selection dispatch.
 * Reuse the original call/return paths; never call from an interrupt. */
int pc_debug_dispatch(H*h){
 if(!pc_debug_request||pc_debug_request>PC_DEBUG_SCREEN||h->irq_active||h->ldreg||h->exec_depth!=1)return 0;
 if(h->pc==0x80029b64u && h->r[23]==0 && !readmem(h,0x8009e906u,2)){
  h->pc=0x80029b84u;return 1;
 }
 if(h->pc==0x8004be04u){
  unsigned req=pc_debug_request;pc_debug_request=PC_DEBUG_NONE;
  h->r[23]=1; /* same latch as native selection at 8004be44 */
  if(req==PC_DEBUG_AI){writemem(h,0x8009e830u,1,4);h->pc=0x8004be64u;}
  else {writemem(h,0x8009e7ecu,1,4);writemem(h,0x800ed110u,1,4);h->pc=0x8004bf5cu;}
  return 1;
 }
 return 0;
}
/* Native player hitscan wrappers supply a Q16 vertical slope pointer at
 * caller SP+10, the shooter at +18, and target-acquisition flag at +24.
 * Reuse the original no-target ray and damage path. Never affect NPC shots.
 * Pitch is the original camera X rotation in 4096 units per revolution. */
static int player_ray_return(uint32_t a){return a==0x80060bd4u||a==0x80060d38u||a==0x80060db0u||a==0x80060e30u;}
static int ray_stack(uint32_t a,unsigned n){return !(a&3)&&a>=0x80010000u&&a<=0x80200000u-n;}
static int pc_vertical_ray(H*h){
 if(!pc_attack_manual_enabled()||h->irq_active||h->ldreg)return 0;
 uint32_t sp=h->r[29];
 if(h->pc==0x8006039cu&&player_ray_return(h->r[31])&&ray_stack(sp,0x30)&&readmem(h,sp+0x18,4)==0x800ee2d0u){
  uint32_t ptr=readmem(h,sp+0x10,4);if(!ray_stack(ptr,4))return 0;
  writemem(h,ptr,(uint32_t)pc_attack_slope(h),4);
  writemem(h,sp+0x24,0,4);
 }else if(h->pc==0x8006052cu&&ray_stack(sp,0x110)&&player_ray_return(readmem(h,sp+0xdc,4))&&readmem(h,sp+0xf8,4)==0x800ee2d0u&&!readmem(h,sp+0x104,4)){
  h->r[17]=0;h->pc=0x800606f8u;return 1;
 }
 return 0;
}
/* This is the original no-target endpoint, immediately before the native
 * collision call. Keep actor, damage, range and collision routine intact. */
static void pc_full_ray_endpoint(H*h){
 /* 800607a0 loads s0 immediately before this entry. Preserve that
  * pending load; the original first instruction retires it. The endpoint
  * replacement touches only a1 and the two stack coordinates. */
 if(!pc_attack_full_enabled()||h->irq_active||(h->ldreg&&h->ldreg!=16))return;
 uint32_t sp=h->r[29];
 if(!ray_stack(sp,0x110)||!player_ray_return(readmem(h,sp+0xdc,4))||readmem(h,sp+0xf8,4)!=0x800ee2d0u||readmem(h,sp+0x104,4))return;
 int32_t range=(int32_t)readmem(h,sp+0x100,4);if(range<=0||range>32767)return;
 int32_t d[3];pc_attack_full_delta(h,readmem(h,sp+0x98,4),range,d);
 writemem(h,sp+0x68,readmem(h,sp+0x80,4)+(uint32_t)d[0],4);
 writemem(h,sp+0x6c,readmem(h,sp+0x88,4)+(uint32_t)d[2],4);
 h->r[5]=readmem(h,sp+0x90,4)+(uint32_t)d[1];
}
/* Scope replacement to the original player weapon call sites, not shared SFX. */
extern int audio_melee_available(H*,unsigned);
extern void audio_stage_melee(H*,int);
static int pc_melee_bank(H*h,uint32_t sp){
 uint32_t caller=readmem(h,sp+0x30,4),slot;
 if(caller==0x800245a4u)slot=readmem(h,0x80156dbcu,4);
 else if(caller==0x8002476cu||caller==0x80024904u)slot=readmem(h,sp+0x24,4);
 else return -1;
 return slot<4?(int)slot:-1;
}
static void pc_melee_dispatch(H*h){
 if(h->irq_active||h->ldreg)return;
 if(h->pc==0x8007bdf8u&&pc_weapon_melee_sound&&h->r[4]==8&&h->r[31]==0x80068464u&&(h->r[6]==7||h->r[6]==9)){
  int bank=pc_melee_bank(h,h->r[29]);
  if(bank>=0&&audio_melee_available(h,(unsigned)bank))h->r[6]=7;
 }
 if(h->pc==0x8007c058u&&h->r[19]==8){
  int bank=-1;
  if(pc_weapon_melee_sound&&h->r[23]==7&&readmem(h,h->r[29]+0x3c,4)==0x80068464u)bank=pc_melee_bank(h,h->r[29]+0x40);
  audio_stage_melee(h,bank);
 }
}
void execute(H*h,int use_c){if(!h->exec_depth&&!h->boot_phase){pc_enforce_invincibility(h);pc_clear_damage_indicators(h);pc_clear_damage_pushback(h);}h->exec_depth++;while(!h->stopped&&h->pc!=RETURN_PC){if(h->yield_at&&h->exec_depth==1&&h->steps>=h->yield_at)break;if(h->steps>=h->limit){stop(h,"instruction budget",h->pc);break;}if(h->timing_active){timing_sync(h);if(timing_irq_ready(h)&&timing_irq(h))continue;}if(platform_service_entry(h->pc)&&platform_dispatch(h))continue;if(h->boot_phase){if(!boot_dispatch(h)){stop(h,"unimplemented bootstrap block",h->pc);break;}h->aot_blocks++;continue;}if(pc_freeze_countdown_hook(h))continue;if(runtime_hook_entry(h->pc)||text_mode_owner==h){if(pc_extra_cheats&&pc_extra_cheat_hook(h))continue;if(pc_vertical_collision(h)||pc_vertical_actor_point(h)||pc_vertical_projectile_launch(h)||pc_vertical_projectile_sweep(h))continue;if(h->pc==0x800607a4u)pc_full_ray_endpoint(h);if(!h->irq_active&&h->pc==0x800298ccu){crosshair_owner=h;crosshair_frame=h->vblanks;}/* Manual projectile/melee rays must remain active with hitscan auto-aim. */if(pc_attack_manual_enabled()&&pc_vertical_other_attacks(h))continue;if(pc_vertical_autoaim&&!pc_attack_full_enabled()){if(pc_shot_autoaim(h))continue;}else if(pc_attack_manual_enabled()&&pc_vertical_ray(h))continue;if(text_mode_owner==h||((pc_options&PC_ENGLISH)&&(h->pc==0x8005a27cu||h->pc==0x8005a5e8u)))pc_language_text_mode(h);if(h->pc==0x80083ab0u)pc_language_path(h);if(h->pc==0x80083d58u)pc_language_restore(h);if(h->pc==0x8007bdf8u||h->pc==0x8007c058u)pc_melee_dispatch(h);if(pc_mute_player_damage_voice(h)){h->r[2]=0;h->pc=h->r[31];continue;}if(h->pc==0x80069e04u&&!h->irq_active&&!h->ldreg){int mute=h->r[4]<4&&pc_voice_category_muted(pc_options,pc_voice_mute_mask,h->r[5]);audio_audit_guest_voice(0,h->r[4],h->r[5],h->r[6],h->r[31],h->steps,mute);if(mute){h->pc=h->r[31];continue;}}if(h->pc==0x8001dd84u&&!h->ldreg){int mute=h->r[4]<4&&pc_voice_category_muted(pc_options,pc_voice_mute_mask,h->r[5]);if(!h->irq_active&&mute&&(h->r[31]==0x80069e34u||h->r[31]==0x80069f08u)){h->pc=0x80069f14u;continue;}audio_audit_guest_voice(1,h->r[4],h->r[5],h->r[6],h->r[31],h->steps,0);}if(pc_debug_request&&pc_debug_dispatch(h))continue;if(!h->irq_active&&h->pc==0x8006c800u)h->pc_modern_scope=0;if(!h->irq_active&&h->pc==0x80025a58u&&h->r[31]==0x8006c800u){h->pc_modern_scope=!!(pc_options&PC_MODERN)&&!readmem(h,0x8009e906u,2);if(h->pc_modern_scope)h->r[4]=(uint32_t)(int32_t)(int16_t)(pc_modern_pad(pc_modern_actions)&~0x100u);pc_extra_begin(h);}if(h->give_pending&&h->pc==0x80025a58u&&!h->irq_active&&h->r[31]==0x8006c800u&&!readmem(h,0x8009e906u,2))pc_grant_inventory(h);if(h->kill_pending&&!h->irq_active&&!h->ldreg&&h->pc==0x80025a58u&&h->r[31]==0x8006c800u&&!readmem(h,0x8009e906u,2))pc_kill_enemies(h);if((pc_options&PC_NO_TARGET_LOCK)&&!h->irq_active&&h->pc==0x80026884u&&!h->ldreg)h->r[2]=0;if((pc_options&PC_FULL_NOCLIP)&&pc_full_noclip(h))continue;if(h->pc==0x80026aecu&&!h->irq_active)pc_apply_analog_pitch(h);if(!h->irq_active&&h->pc==0x80027444u&&(pc_options&PC_AIR_CONTROL)&&readmem(h,0x80156e98u,4)){h->pc=0x8002749cu;continue;}if(!h->irq_active&&h->pc==0x80024f94u&&(pc_options&PC_ALWAYS_RUN))h->r[4]|=2;
 if(h->pc==0x80026f08u&&!h->irq_active&&h->pc_modern_scope&&!h->ldreg)pc_weapon_input(h);
 if(pc_quick_reset&&!h->irq_active&&(h->pc==0x800274e8u||h->pc==0x80027574u)){writemem(h,0x80156e60u,0,4);pc_quick_reset=0;}if(h->pc==0x800274b8u&&!h->irq_active){pc_apply_analog_move(h);pc_quick_step(h);}if(pc_near_room_recover(h))continue;}if(pc_true_3d&&pc_full_room_route(h))continue;if(use_c&&(!h->ldreg?native_dispatch(h):(((h->pc==0x80030374u&&h->ldreg==2)||(h->pc==0x800304bcu&&h->ldreg==6)||(h->pc==0x80031580u&&h->ldreg==2)||(h->pc==0x8003179cu&&h->ldreg==3))&&native_geometry_block(h)))){h->c_calls++;continue;}if(!((pc_options&PC_MICRO_OPT)&&micro_dispatch(h))&&!aot_dispatch(h)){stop(h,"unimplemented external target / block entry",h->pc);break;}if(h->at==0x8002a728u)pc_model_recover_culled(h);if(h->at==0x8002bc0cu)pc_billboard_recover(h);h->aot_blocks++;}h->exec_depth--;}

/* O32 call adapter used by native C bodies. R1 supports up to four register arguments.
 * Guest callee-saved registers remain the callee's responsibility. */
uint32_t call_aot4(H*h,uint32_t addr,uint32_t a,uint32_t b,uint32_t c,uint32_t d){
 uint32_t pc=h->pc,ra=h->r[31],sp=h->r[29];if(h->stopped||h->ldreg){stop(h,"invalid C-to-AOT boundary",addr);return 0;}
 h->r[4]=a;h->r[5]=b;h->r[6]=c;h->r[7]=d;h->r[29]=sp-32;h->r[31]=RETURN_PC;h->pc=addr;h->c_to_aot_calls++;
 execute(h,0);uint32_t result=h->r[2];if(!h->stopped){if(h->r[29]!=sp-32){stop(h,"callee corrupted stack",addr);return 0;}h->r[29]=sp;h->r[31]=ra;h->pc=pc;}return result;
}

/* Native O32 helper, preserving the interrupted caller's CPU context. */
static uint32_t pc_native_call(H*h,uint32_t addr,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e){
 uint32_t saved[32],hi=h->hi,lo=h->lo,at=h->at,ldreg=h->ldreg,ldval=h->ldval;
 memcpy(saved,h->r,sizeof saved);
 writemem(h,h->r[29]-16,e,4);
 uint32_t v=call_aot4(h,addr,a,b,c,d);
 if(!h->stopped){memcpy(h->r,saved,sizeof saved);h->hi=hi;h->lo=lo;h->at=at;h->ldreg=ldreg;h->ldval=ldval;}
 return v;
}
/* The native point-in-sector predicate tests clockwise edges 0,1,3,2.
 * Widen the cross products to avoid overflow at the signed coordinate limits.
 * Reject degenerate or unused entries, which otherwise accept void points. */
static int pc_noclip_contains(H*h,int sec,int x,int z){
 static const unsigned order[4]={0,1,3,2};
 uint32_t a=0x801575a0u+104u*(unsigned)sec;
 int xx[4],zz[4];int64_t area=0;
 for(unsigned i=0;i<4;i++){
  xx[i]=(int16_t)readmem(h,a+8u*order[i],2);
  zz[i]=(int16_t)readmem(h,a+8u*order[i]+4,2);
 }
 for(unsigned i=0;i<4;i++){
  unsigned j=(i+1)&3;
  int64_t cross=(int64_t)(xx[j]-xx[i])*(z-zz[i])-(int64_t)(zz[j]-zz[i])*(x-xx[i]);
  if(cross>0)return 0;
  area+=(int64_t)xx[i]*zz[j]-(int64_t)zz[i]*xx[j];
 }
 return area<0;
}
/* Keep native spatial-index precedence when it returns a real containing
 * sector. If it misses, inspect every loaded sector, including disconnected
 * ones, with no requirement for a portal or a populated grid cell. */
static int pc_noclip_find_sector(H*h,int x,int z,int old,int n){
 int sec=(int32_t)pc_native_call(h,0x80064090u,(uint32_t)x,(uint32_t)z,0,0,0);
 if(h->stopped)return -1;
 if(sec>=0&&sec<n&&pc_noclip_contains(h,sec,x,z))return sec;
 if(pc_noclip_contains(h,old,x,z))return old;
 for(int i=0;i<n&&!h->stopped;i++)if(pc_noclip_contains(h,i,x,z))return i;
 return -1;
}
/* Bypass player horizontal collision even outside all map sectors. Retain
 * the last real sector for native rendering and actor-list indexing, and
 * run native sector transitions when the player reenters the mesh. */
int pc_full_noclip(H*h){
 if(h->r[4]!=0x800ee2d0u||h->irq_active||h->ldreg||h->exec_depth!=1)return 0;
 int horizontal=h->pc==0x8002225cu&&h->r[31]==0x80027720u;
 int vertical=h->pc==0x8002104cu&&h->r[31]==0x8002773cu;
 if(!horizontal&&!vertical)return 0;
 uint32_t a=h->r[4];int old=(int16_t)readmem(h,a+0x12,2),n=(int32_t)readmem(h,0x8009e978u,4);
 if(old<0||n<=0||old>=n||n>2048)return 0;
 if(vertical){
  /* Use the original vertical bounds routine with the current/retained
   * sector alone. Nearby actor collision could undo the horizontal move. */
  h->r[5]=(uint32_t)old;h->r[6]=0;h->r[7]=0;h->pc=0x800209ccu;return 1;
 }
 int x=(int16_t)readmem(h,a+0x14,2),z=(int16_t)readmem(h,a+0x16,2);
 if(x!=(int16_t)readmem(h,a+0x3a,2)||z!=(int16_t)readmem(h,a+0x3e,2)||!pc_noclip_contains(h,old,x,z)){
  int sec=pc_noclip_find_sector(h,x,z,old,n);
  if(h->stopped)return 1;
  if(sec>=0&&sec<n)writemem(h,a+0x12,(uint32_t)sec,2);
 }
 h->r[2]=0;h->pc=h->r[31];return 1;
}
/* The retail pool has 234 slots including the player. The confirmed hostile
 * templates are 50 and 92..103. A native death transition requires health < 0,
 * not <= 0. Do not use the ordinary shot-target eligibility flags here: a
 * dormant or temporarily protected enemy can still be alive. */
int pc_enemy_candidate(H*h,uint32_t a){
 if(a<0x800ee34cu||a>=0x800ee34cu+233u*124u||(a-0x800ee34cu)%124u)return 0;
 uint32_t flags=readmem(h,a+4,4),type=readmem(h,a+0x1a,2);
 return flags!=0&&(type==50||(type>=92&&type<=103))&&(int16_t)readmem(h,a+0x48,2)>=0;
}
void pc_kill_enemies(H*h){
 h->kill_pending=0;
 const uint32_t eligibility=0x20000018u;
 for(unsigned i=0;i<233&&!h->stopped;i++){
  uint32_t a=0x800ee34cu+124u*i;
  if(!pc_enemy_candidate(h,a))continue;
  uint32_t flags=readmem(h,a+4,4),type=readmem(h,a+0x1a,2);
  /* Bypass only the native damage entry gates for this one-shot command.
   * Restore their original bits afterwards, preserving other native effects.
   * Do not remove an actor or rewrite its script/animation pointers. */
  writemem(h,a+4,(flags|0x18u)&~0x20000000u,4);
  for(unsigned attempt=0;attempt<2&&!h->stopped;attempt++){
   int hp=(int16_t)readmem(h,a+0x48,2);
   if(hp<0)break;
   writemem(h,a+0x4a,0,2);
   pc_native_call(h,0x80038544u,readmem(h,0x800ee2eeu,2),a,4,(uint32_t)(hp<32767?hp+1:32767),0x800ee2d0u);
  }
  if(!h->stopped&&readmem(h,a+4,4)&&readmem(h,a+0x1a,2)==type){
   uint32_t now=readmem(h,a+4,4);
   writemem(h,a+4,(now&~eligibility)|(flags&eligibility),4);
  }
 }
}

#include "qs_runtime.h"
