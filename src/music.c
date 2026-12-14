#define _POSIX_C_SOURCE 200809L
#include "music.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>

/* Prefer the project music directory; support existing bin/music layouts.
 * Never silently fall back from an invalid or unreadable primary file. */
int music_track_path(const char *root, unsigned track, char *out, size_t cap) {
 if(track<2 || track>6) return 0;
 int n=snprintf(out,cap,"%s/music/%02u-Track%02u.wav",root,track,track);
 if(n<0 || (size_t)n>=cap) return 0;
 struct stat st;
 if(stat(out,&st)==0) return S_ISREG(st.st_mode);
 if(errno!=ENOENT && errno!=ENOTDIR) return 0;
 n=snprintf(out,cap,"%s/bin/music/%02u-Track%02u.wav",root,track,track);
 if(n<0 || (size_t)n>=cap) return 0;
 return stat(out,&st)==0 && S_ISREG(st.st_mode);
}
#include "wav_pcm.h"
/* The validator and playback loader use the same checked PCM parser. */
int music_probe(const char *path,uint64_t *frames){
 FILE*f=fopen(path,"rb");if(!f)return 0;
 uint64_t off=0,bytes=0;int ok=wav_pcm_info(f,&off,&bytes);fclose(f);
 if(ok)*frames=bytes/4;
 return ok;
}
int music_check(const char *root){
 unsigned good=0; char path[PATH_MAX];
 for(unsigned track=2;track<=6;track++){
  uint64_t frames;
  if(!music_track_path(root,track,path,sizeof path)) printf("Track %02u: missing or unavailable\n",track);
  else if(!music_probe(path,&frames)) printf("Track %02u: invalid CD PCM WAV (%s)\n",track,path);
  else {printf("Track %02u: OK, %llu stereo frames (%s)\n",track,(unsigned long long)frames,path);good++;}
 }
 printf("%u/5 Red Book tracks validated.\n",good);
 return good==5?0:2;
}
