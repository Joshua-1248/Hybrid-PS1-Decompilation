#ifndef HYBRID_CROSSHAIR_H
#define HYBRID_CROSSHAIR_H
#include <stdint.h>
/* Original Smart Sight textured reticle (sprite 676), not its target box.
 * Read owner-supplied native VRAM; no retail texture is embedded.
 * Host presentation only: does not touch native VRAM or pickup state. */
typedef struct {int enabled;int value[5];} CrosshairSettings;
enum { CROSS_RED,CROSS_GREEN,CROSS_BLUE,CROSS_TRANSPARENCY,CROSS_SIZE };
static inline int cross_min(int i){return i==CROSS_SIZE?50:0;}
static inline int cross_max(int i){return i==CROSS_SIZE?300:i==CROSS_TRANSPARENCY?100:255;}
static inline int cross_step(int i){return i==CROSS_SIZE?10:1;}
static inline int cross_clamp(int i,int v){return v<cross_min(i)?cross_min(i):v>cross_max(i)?cross_max(i):v;}
static inline CrosshairSettings cross_defaults(void){return (CrosshairSettings){0,{64,255,0,0,100}};}
static inline uint32_t cross_blend(uint32_t old,const CrosshairSettings*c){
 unsigned a=(unsigned)(100-cross_clamp(CROSS_TRANSPARENCY,c->value[3])),out=old&0xff000000u;
 for(int i=0;i<3;i++){unsigned s=(unsigned)(16-i*8);unsigned v=(unsigned)cross_clamp(i,c->value[i]);out|=(((old>>s&255u)*(100-a)+v*a+50)/100)<<s;}return out;
}
enum { CROSS_SPRITE_W=32,CROSS_SPRITE_H=24,CROSS_SPRITE_RAM=0x105260 };
typedef struct {int ready;uint8_t mask[CROSS_SPRITE_W*CROSS_SPRITE_H];} CrosshairSprite;
static inline unsigned cross_u16(const uint8_t*p){return p[0]|((unsigned)p[1]<<8);}
/* Original sprite descriptor fields read by 8002EDA0..8002EEB8.
 * Native code forces the texture page to 4-bit CLUT mode. Its texture
 * coordinates are byte-sized. The retail reticle uses index 0 for its
 * background; all other indices get the user-selected host tint. This
 * does not depend on the pickup activating its special animated CLUT. */
static inline int cross_capture(CrosshairSprite*s,const uint8_t*entry,const uint16_t*vram){
 s->ready=0;
 if(!entry||!vram||cross_u16(entry+14)!=CROSS_SPRITE_W||cross_u16(entry+16)!=CROSS_SPRITE_H)return 0;
 unsigned page=cross_u16(entry+8),u=entry[10],v=entry[12];
 unsigned px=(page&15)*64,py=(page&16)?256:0,count=0;
 for(unsigned y=0;y<CROSS_SPRITE_H;y++)for(unsigned x=0;x<CROSS_SPRITE_W;x++){
  unsigned uu=(u+x)&255,vv=(v+y)&255;
  unsigned word=vram[((py+vv)&511)*1024+((px+uu/4)&1023)];
  unsigned index=(word>>((uu&3)*4))&15;
  unsigned visible=index!=0;
  s->mask[y*CROSS_SPRITE_W+x]=(uint8_t)visible;count+=visible;
 }
 /* Missing or unrelated fully filled texture: do not draw a substitute. */
 s->ready=count>0&&count<CROSS_SPRITE_W*CROSS_SPRITE_H;
 return s->ready;
}
static inline void cross_draw_at(uint32_t*p,int w,int h,int cx,int cy,int scale_h,const CrosshairSettings*c,const CrosshairSprite*s){
 if(!p||w<=0||h<=0||scale_h<=0||!s||!s->ready||!c->enabled||c->value[3]>=100)return;
 int size=cross_clamp(CROSS_SIZE,c->value[4]);
 int rw=(int)(((int64_t)CROSS_SPRITE_W*scale_h*size+12000)/24000),rh=(int)(((int64_t)CROSS_SPRITE_H*scale_h*size+12000)/24000);
 if(rw<1)rw=1;
 if(rh<1)rh=1;
 /* Native sprite starts one pixel right of x-width/2. Anchor its center
  * texel (15,12) at the aim point with nearest-neighbor scaling. */
 int x0=cx-(15*rw+CROSS_SPRITE_W-1)/CROSS_SPRITE_W,y0=cy-(12*rh+CROSS_SPRITE_H-1)/CROSS_SPRITE_H;
 for(int y=0;y<rh;y++)for(int x=0;x<rw;x++)if(x+x0>=0&&x+x0<w&&y+y0>=0&&y+y0<h&&s->mask[(y*CROSS_SPRITE_H/rh)*CROSS_SPRITE_W+x*CROSS_SPRITE_W/rw])
  p[(y+y0)*w+x+x0]=cross_blend(p[(y+y0)*w+x+x0],c);
}
static inline void cross_draw(uint32_t*p,int w,int h,const CrosshairSettings*c,const CrosshairSprite*s){cross_draw_at(p,w,h,w/2,h/2,h,c,s);}
#endif
