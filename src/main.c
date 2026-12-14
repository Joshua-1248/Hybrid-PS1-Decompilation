#define _POSIX_C_SOURCE 200809L
#include "bootstrap.h"
#include "runtime.h"
#include "gpu_window.h"
#include "music.h"
#include "controls.h"
void bios_set_root(const char*);
int frontend_play(H*,int,int);

#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <unistd.h>
#include <limits.h>
#include <sys/stat.h>
#include <errno.h>
#include <dirent.h>
#include <strings.h>
void machine_set_exe(const char*);

/* Packaged executables live in bin/; development builds in build/<compiler>/.
 * Locate game/ beside the project root, independently of the working directory. */
static int project_root(char *out, size_t cap) {
 char path[PATH_MAX];
 ssize_t n=readlink("/proc/self/exe",path,sizeof path-1);
 if(n<0 || (size_t)n>=sizeof path-1) return 0;
 path[n]='\0';
 char *last=strrchr(path,'/'); if(!last) return 0; *last='\0';
 last=strrchr(path,'/');
 if(last && !strcmp(last+1,"bin")) *last='\0';
 else if(last) {
  *last='\0';
  char *parent=strrchr(path,'/');
  if(parent && !strcmp(parent+1,"build")) *parent='\0';
  else *last='/';
 }
 int len=snprintf(out,cap,"%s",path);
 return len>=0 && (size_t)len<cap;
}
static int default_exe(char *out,size_t cap){
 char root[PATH_MAX]; if(!project_root(root,sizeof root))return 0;
 /* Existing user layout takes precedence. Never hide an invalid file by
  * falling back to another copy. Canonical disc paths precede flat paths. */
 static const char *paths[]={"bin/game/STARTUP/P69.EXE", "game/STARTUP/P69.EXE", "bin/game/P69.EXE", "game/P69.EXE"};
 for(size_t i=0;i<sizeof paths/sizeof paths[0];i++){
  int n=snprintf(out,cap,"%s/%s",root,paths[i]);
  if(n<0 || (size_t)n>=cap) return 0;
  struct stat st;
  if(lstat(out,&st)==0 || (errno!=ENOENT && errno!=ENOTDIR))return 1;
 }
 int n=snprintf(out,cap,"%s/%s",root,paths[0]);
 return n>=0 && (size_t)n<cap;
}
/* Case-insensitive lookup of dir/name under base. */
static int has_entry(const char *base,const char *name,char *out,size_t cap){
 DIR *d=opendir(base);if(!d)return 0;struct dirent *e;int ok=0;
 while((e=readdir(d)))if(!strcasecmp(e->d_name,name)){ok=snprintf(out,cap,"%s/%s",base,e->d_name)<(int)cap;break;}
 closedir(d);return ok;
}
/* Warn early when only the executable was copied: the game then loops on
 * its own "CD file open error" retry and the screen stays black. */
static void check_assets(const char *root){
 char p[PATH_MAX],q[PATH_MAX],r[PATH_MAX];
 static const char *cue_dirs[]={"bin/disc","bin","disc","."};
 for(size_t i=0;i<4;i++){if(snprintf(p,sizeof p,"%s/%s",root,cue_dirs[i])>=(int)sizeof p)continue;DIR*d=opendir(p);if(!d)continue;struct dirent*e;while((e=readdir(d))){size_t n=strlen(e->d_name);if(n>4&&!strcasecmp(e->d_name+n-4,".cue")){closedir(d);return;}}closedir(d);}
 static const char *game_dirs[]={"bin/game","game"};
 for(size_t i=0;i<2;i++){if(snprintf(p,sizeof p,"%s/%s",root,game_dirs[i])>=(int)sizeof p)continue;
  if(has_entry(p,"STARTUP",q,sizeof q)&&has_entry(q,"FONT.MUF",r,sizeof r))return;}
 fprintf(stderr,"WARNING: the original disc files were not found (bin/game/STARTUP/FONT.MUF is missing).\n"
  "Copy the WHOLE disc (all folders: DEMOS, ENDGAME, FRONT, GUNS, LEV00-LEV09, LEV99, MODELS, SFX, STARTUP)\n"
  "into bin/game/, or put a BIN/CUE image in bin/disc/. Without them the game keeps retrying and shows nothing.\n");
}
static uint32_t num(const char*s){return (uint32_t)strtoul(s,0,0);}
static void usage(const char *name) {
 fprintf(stderr,"Hybrid PC R173\n"
  "Usage: %s                      play in a window when a display is available, otherwise boot headless\n"
  "       %s play [scale] [aot]   windowed real-time play (SDL2), scale 1-8 (default 3)\n"
  "       %s boot [budget] [aot] [--frame FILE.ppm] [--vram FILE.ppm]   headless boot for a step budget\n"
  "       %s call ADDRESS A0 A1 A2 A3 [aot]\n"
  "       %s P69.EXE play|boot|call ...\n"
  "       %s music-check\n"
  "Default executable: bin/game/STARTUP/P69.EXE (or game/STARTUP/P69.EXE); Red Book audio: music/ (or bin/music/).\n"
  "Keys: arrows=D-pad Z=Cross X=Circle A=Square S=Triangle Q=L1 W=R1 1=L2 2=R2 Enter=Start Backspace=Select Tab=fast Esc=quit\n",
  name,name,name,name,name,name);
}
static int write_vram(H *h,const char *file){
 gpu_native_sync(h);
 FILE *f=fopen(file,"wb");if(!f){fprintf(stderr,"Cannot write %s\n",file);return 0;}
 fprintf(f,"P6\n1024 512\n255\n");
 for(int i=0;i<1024*512;i++){uint16_t p=h->vram[i];unsigned char c[3]={(unsigned char)((p&31)<<3),(unsigned char)(((p>>5)&31)<<3),(unsigned char)(((p>>10)&31)<<3)};fwrite(c,1,3,f);}
 fclose(f);fprintf(stderr,"VRAM written: %s\n",file);return 1;
}
static int write_ppm(H *h,const char *file){
 static uint32_t px[640*480];int w,ht;gpu_frame(h,px,&w,&ht);
 FILE *f=fopen(file,"wb");if(!f){fprintf(stderr,"Cannot write %s\n",file);return 0;}
 fprintf(f,"P6\n%d %d\n255\n",w,ht);
 for(int i=0;i<w*ht;i++){unsigned char c[3]={(unsigned char)(px[i]>>16),(unsigned char)(px[i]>>8),(unsigned char)px[i]};fwrite(c,1,3,f);}
 fclose(f);fprintf(stderr,"Frame written: %s (%dx%d)\n",file,w,ht);return 1;
}
int main(int argc,char**argv){
 char exe[PATH_MAX]; const char *path,*mode; int first=2; const char *frame_file=NULL,*vram_file=NULL;
 for(int i=1;i<argc;){if((!strcmp(argv[i],"--frame")||!strcmp(argv[i],"--vram"))&&i+1<argc){if(argv[i][2]=='f')frame_file=argv[i+1];else vram_file=argv[i+1];for(int j=i;j+2<=argc;j++)argv[j]=argv[j+2];argc-=2;}else i++;}
 if(argc>1 && (!strcmp(argv[1],"--help")||!strcmp(argv[1],"-h"))){usage(argv[0]);return 0;}
 if(argc==2 && !strcmp(argv[1],"music-check")){
  char root[PATH_MAX]; if(!project_root(root,sizeof root)){fprintf(stderr,"Cannot locate project music/ directory.\n");return 2;}
  return music_check(root);
 }
 int have_display=(getenv("DISPLAY")&&*getenv("DISPLAY"))||(getenv("WAYLAND_DISPLAY")&&*getenv("WAYLAND_DISPLAY"));
 if(argc==1 || !strcmp(argv[1],"boot") || !strcmp(argv[1],"call") || !strcmp(argv[1],"play")) {
  if(!default_exe(exe,sizeof exe)){fprintf(stderr,"Cannot locate project game/ directory. Supply P69.EXE explicitly.\n");return 2;}
  path=exe; mode=argc==1?(have_display?"play":"boot"):argv[1];
 } else {
  if(argc<3){usage(argv[0]);return 2;}
  path=argv[1];mode=argv[2];first=3;
 }
 int call=!strcmp(mode,"call"),play=!strcmp(mode,"play");
 if((!call && !play && strcmp(mode,"boot")) || (call && argc<first+5)){usage(argv[0]);return 2;}
 {char root[PATH_MAX]; if(project_root(root,sizeof root)){ cdrom_set_root(root); bios_set_root(root); if(!call)check_assets(root);} }
 machine_set_exe(path);
 H*h=calloc(1,sizeof *h);
 if(!h||!load_exe(h,path)){fprintf(stderr,"Cannot load JP 5.877 executable: %s\nPlace original disc files in bin/game/ (or project-root game/), preserving their directory structure.\n",path);free(h);return 2;}
 if(!call){
  const char*boot=getenv("HYBRID_BOOTSTRAP_EXE");char startup[PATH_MAX],root[PATH_MAX],dir[PATH_MAX];
  const char*skip=getenv("HYBRID_SKIP_STARTUP");
  /* Menu setting is a host preference, sampled before boot selection. Keep
   * explicit diagnostic bootstrap overrides in headless mode unchanged. */
  Controls controls;controls_defaults(&controls);
  if(play){char cfg[4096];controls_config_path(cfg,sizeof cfg);controls_load(&controls,cfg);}
  if(play&&controls.skip_intro){boot=NULL;fprintf(stderr,"Skip Intro: direct P69.EXE boot; scrolling text retained.\n");}

  if((!boot||!*boot)&&play&&!controls.skip_intro&&(!skip||strcmp(skip,"1"))&&project_root(root,sizeof root)){
   static const char*dirs[]={"bin/game","game"};
   for(size_t i=0;i<2;i++){if(snprintf(dir,sizeof dir,"%s/%s",root,dirs[i])>=(int)sizeof dir)continue;if(has_entry(dir,"SLPS_011.02",startup,sizeof startup)){boot=startup;break;}}
   if(!boot||!*boot)fprintf(stderr,"Startup FMVs unavailable: supply the Japanese SLPS_011.02 at the disc root (or HYBRID_BOOTSTRAP_EXE). Booting P69.EXE directly.\n");
  }
  if(boot&&*boot&&!boot_load(h,boot)){fprintf(stderr,"Cannot authenticate Japanese bootstrap: %s\n",boot);free(h);return 2;}
 }
 h->limit=call?1000000:50000000;int use_c=1;
 if(call){h->pc=num(argv[first]);for(int j=0;j<4;j++)h->r[4+j]=num(argv[first+1+j]);h->r[28]=0x8009d054;h->r[31]=RETURN_PC;if(argc>first+5&&!strcmp(argv[first+5],"aot"))use_c=0;}
 else if(play){h->timing_active=1;int scale=3;for(int i=first;i<argc;i++){if(!strcmp(argv[i],"aot"))use_c=0;else scale=atoi(argv[i]);}
  int r=frontend_play(h,use_c,scale);if(frame_file)write_ppm(h,frame_file);if(vram_file)write_vram(h,vram_file);free(h);return r;}
 else {h->timing_active=1;if(argc>first)h->limit=strtoull(argv[first],0,0);if(argc>first+1&&!strcmp(argv[first+1],"aot"))use_c=0;}
 execute(h,use_c);if(frame_file&&!call)write_ppm(h,frame_file);if(vram_file&&!call)write_vram(h,vram_file);if(!call)fprintf(stderr,"Video timing: vblanks=%"PRIu64" IRQ deliveries=%"PRIu64" timer1=%u\n",h->vblanks,h->irq_deliveries,h->timer_count[1]);if(h->stopped)fprintf(stderr,"Hybrid PC R173: development stop: %s\n",h->reason);printf("{\"pc\":\"%08x\",\"v0\":%u,\"sp\":%u,\"gp\":%u,\"steps\":%"PRIu64",\"native_c_calls\":%"PRIu64",\"aot_blocks\":%"PRIu64",\"platform_calls\":%"PRIu64",\"c_to_aot_calls\":%"PRIu64",\"stopped\":%s,\"reason\":\"%s\"}\n",h->pc,h->r[2],h->r[29],h->r[28],h->steps,h->c_calls,h->aot_blocks,h->platform_calls,h->c_to_aot_calls,h->stopped?"true":"false",h->reason);fflush(stdout);int ret=h->stopped?1:0;free(h);return ret;}
