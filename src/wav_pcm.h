#ifndef HYBRID_WAV_PCM_H
#define HYBRID_WAV_PCM_H
#include <stdio.h>
#include <stdint.h>
#include <string.h>
/* Accept canonical PCM WAV and the precise fmt18/RIFF-minus-two writer
 * anomaly in the owner-supplied retail music. All data must physically exist.
 * In the anomaly, the final data chunk must end exactly at EOF. */
static inline uint16_t wav_le16(const uint8_t *p){return (uint16_t)(p[0]|(uint16_t)p[1]<<8);}
static inline uint32_t wav_le32(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static inline int wav_pcm_info(FILE*f,uint64_t*offset,uint64_t*bytes){
 uint8_t b[18];int fmt=0,data=0,fmt18=0;
 if(fseek(f,0,SEEK_END))return 0;
 long length=ftell(f);
 if(length<12||fseek(f,0,SEEK_SET)||fread(b,1,12,f)!=12||memcmp(b,"RIFF",4)||memcmp(b+8,"WAVE",4))return 0;
 uint64_t end=(uint64_t)wav_le32(b+4)+8;
 if(end<12||end>(uint64_t)length)return 0;
 for(uint64_t pos=12;pos<end;){
  if(end-pos<8||fseek(f,(long)pos,SEEK_SET)||fread(b,1,8,f)!=8)return 0;
  uint32_t len=wav_le32(b+4);uint64_t next=pos+8+(uint64_t)len+(len&1u);
  int isdata=!memcmp(b,"data",4);
  if(next>end){
   if(!isdata||!fmt18||data||next!=end+2||next!=(uint64_t)length)return 0;
   end=next;
  }
  if(!memcmp(b,"fmt ",4)){
   if(fmt||len<16||fread(b,1,16,f)!=16||wav_le16(b)!=1||wav_le16(b+2)!=2||wav_le32(b+4)!=44100||wav_le32(b+8)!=176400||wav_le16(b+12)!=4||wav_le16(b+14)!=16)return 0;
   if(len==18){if(fread(b+16,1,2,f)!=2)return 0;fmt18=wav_le16(b+16)==0;}
   fmt=1;
  }else if(isdata){if(data||!len||len%4)return 0;*offset=pos+8;*bytes=len;data=1;}
  pos=next;
 }
 return fmt&&data;
}
#endif
