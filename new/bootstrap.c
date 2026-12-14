#include "bootstrap.h"
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
/* Standalone JP startup program. Its RAM map differs from P69.EXE. */
int boot_load(H*h,const char*path){
 static const unsigned char expected[32]={0xb9,0x09,0xe1,0xb1,0xed,0xf5,0x08,0x00,0xa5,0xd0,0xf7,0xe1,0x17,0xd8,0x5f,0x44,0xf3,0x4a,0x2b,0xe6,0xb4,0x5f,0xc8,0xae,0xbe,0xc4,0x1e,0x3d,0x67,0x2f,0xa6,0xa6};
 FILE*f=fopen(path,"rb");if(!f)return 0;unsigned char*b=malloc(0x2b800),hash[32];if(!b){fclose(f);return 0;}int ok=fread(b,1,0x2b800,f)==0x2b800&&fgetc(f)==EOF&&!ferror(f);fclose(f);if(ok){SHA256(b,0x2b800,hash);ok=!memcmp(hash,expected,32);}if(ok){memset(h->ram,0,sizeof h->ram);memcpy(h->ram+0x1b0000,b+2048,0x2b000);h->pc=0x801b3d98;h->r[29]=0x801ffff0;h->boot_phase=1;h->irq_enabled=1;h->cop0_status=1;h->dpcr=0x07654321u;gpu_reset(h);h->pad_clear=1;for(unsigned i=0;i<4;i++)h->rcnt_clear[i]=1;}free(b);return ok;
}
int boot_dispatch(H*h){
 if(h->pc==ENTRY){
  static const unsigned char expected[32]={0x64,0x52,0x66,0x64,0xd3,0xca,0x70,0xf9,0x62,0x7e,0xac,0xf2,0xba,0xcd,0xbf,0xdd,0xb5,0xb1,0x17,0x06,0xcf,0xfb,0xe7,0x9c,0x64,0x8f,0xd8,0xc9,0x18,0x88,0xcb,0x77};
  unsigned char hash[32];SHA256(h->ram+0x10000,0xca800,hash);
  if(memcmp(hash,expected,32)){fprintf(stderr,"Bootstrap main payload hash: ");for(unsigned i=0;i<32;i++)fprintf(stderr,"%02x",hash[i]);fputc('\n',stderr);stop(h,"bootstrap main executable mismatch",h->pc);return 1;}
  fprintf(stderr,"Authenticated retail startup handoff to P69.EXE; MDEC blocks=%llu\n",(unsigned long long)h->mdec.blocks);h->boot_phase=0;pc_confirm_prompts(h);return 1;
 }

 /* Startup's Psy-Q critical section wrappers, identical syscall contract. */
 if(h->pc==0x801b4188u||h->pc==0x801b4198u){h->at=h->pc;if(h->ldreg){stop(h,"pending load across boot syscall",h->pc);return 1;}int enable=h->pc==0x801b4198u;h->r[4]=enable?2:1;if(!enable)h->r[2]=h->irq_enabled;h->irq_enabled=enable;h->cop0_status=(h->cop0_status&~1u)|enable;h->pc=h->r[31];h->steps+=4;return 1;}
 /* Same ROM-only patch adapters as P69's relocated Psy-Q library. */
 switch(h->pc){
 case 0x801b5208u:case 0x801b520cu:
  h->r[1]=0x801e0000u;writemem(h,0x801d81c0u,h->r[31],4);h->gte_patch_active=1;h->irq_enabled=1;h->cop0_status|=1;h->r[4]=2;break;
 case 0x801b4328u:h->irq_enabled=1;h->cop0_status|=1;break;
 case 0x801b41f0u:writemem(h,0x801d8198u,0xc00u,4);writemem(h,0x801d819cu,0xc10u,4);writemem(h,0x801d8190u,h->r[31],4);h->irq_enabled=0;h->cop0_status&=~1u;break;
 case 0x801b4290u:writemem(h,0x801d81a0u,h->r[31],4);writemem(h,0x801d81a4u,0xc20u,4);h->r[2]=0xc20u;h->irq_enabled=1;h->cop0_status|=1;break;
 default:return boot_aot(h);
 }
 if(h->ldreg){stop(h,"pending load across bootstrap ROM patch",h->pc);return 1;}h->pc=h->r[31];h->steps+=4;h->platform_calls++;return 1;
}
