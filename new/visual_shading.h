#ifndef HYBRID_VISUAL_SHADING_H
#define HYBRID_VISUAL_SHADING_H
/* R47 host-only shared 15-bit / 24-bit foreground shading. Native dither
 * is applied BEFORE clamping; full color is undithered. Destination mask,
 * STP and PS1 blending remain independent at the two color precisions.
 * A transparent texel is rejected by the caller. No guest memory writes. */
typedef struct {uint16_t p;uint32_t rgb;int semi;} VisualForeground;
static inline VisualForeground visual_foreground(const Mode*m,int x,int y,int r,int g,int b,uint16_t t,unsigned mask){
 int cr,cg,cb;unsigned bit=m->textured?t&0x8000u:0;
 if(m->textured&&m->raw){cr=t&31;cg=(t>>5)&31;cb=(t>>10)&31;r=(cr<<3)|(cr>>2);g=(cg<<3)|(cg>>2);b=(cb<<3)|(cb>>2);}
 else{
  if(m->textured){r=((t&31)*r)>>4;g=(((t>>5)&31)*g)>>4;b=(((t>>10)&31)*b)>>4;}
  int d=m->dither?dither_tab[y&3][x&3]:0;
  if(d){cr=clamp255(r+d)>>3;cg=clamp255(g+d)>>3;cb=clamp255(b+d)>>3;
   r=clamp255(r);g=clamp255(g);b=clamp255(b);}
  else{r=clamp255(r);g=clamp255(g);b=clamp255(b);cr=r>>3;cg=g>>3;cb=b>>3;}
 }
 return (VisualForeground){(uint16_t)(cr|(cg<<5)|(cb<<10)|((mask&1)?0x8000u:bit)),(uint32_t)r<<16|(uint32_t)g<<8|(uint32_t)b,m->semi&&(!m->textured||bit!=0)};
}
static inline int visual_blend(int fg,int bg,unsigned mode,int max){
 int v;switch(mode){case 0:v=(bg+fg)>>1;break;case 1:v=bg+fg;break;case 2:v=bg-fg;break;default:v=bg+fg/4;break;}return v<0?0:v>max?max:v;
}
static inline void visual_store(VisualForeground f,unsigned mode,unsigned mask,uint16_t*dst,uint32_t*rgb){
 if((mask&2)&&(*dst&0x8000))return;
 if(f.semi){
  unsigned d=*dst,p=f.p;
  f.p=(uint16_t)((p&0x8000u)|visual_blend(p&31,d&31,mode,31)|(visual_blend((p>>5)&31,(d>>5)&31,mode,31)<<5)|(visual_blend((p>>10)&31,(d>>10)&31,mode,31)<<10));
  if(rgb){uint32_t c=f.rgb,b=*rgb;f.rgb=(uint32_t)visual_blend((c>>16)&255,(b>>16)&255,mode,255)<<16|(uint32_t)visual_blend((c>>8)&255,(b>>8)&255,mode,255)<<8|(uint32_t)visual_blend(c&255,b&255,mode,255);}
 }
 *dst=f.p;if(rgb)*rgb=f.rgb;
}
#endif
