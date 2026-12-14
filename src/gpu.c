/* PS1 GPU: command processing, software rasterizer, VRAM transfers, DMA2
 * and display-area output.
 *
 * Implemented from PSX-SPX "Graphics Processing Unit (GPU)":
 *  - GP0 packets: fill, polygons (flat/Gouraud, textured/untextured,
 *    triangles/quads, opaque/semi-transparent, raw/modulated), lines and
 *    polylines, rectangles (variable, 1x1, 8x8, 16x16), VRAM-to-VRAM copy,
 *    CPU-to-VRAM and VRAM-to-CPU transfers, environment E1h-E6h, IRQ 1Fh;
 *  - 4/8/15-bit textures with CLUTs, texture window, texture flip for
 *    rectangles, the four semi-transparency equations, the 4x4 dither
 *    matrix, mask-bit set/check, drawing area clip and drawing offset, and
 *    the >=1024x512 vertex-distance cull;
 *  - GP1 reset, display control, DMA direction, display area/range/mode and
 *    the GPU info queries.
 *
 * Rasterization uses per-triangle fixed-point (16.16) attribute gradients
 * and the top-left fill rule, as the hardware does; sub-pixel rounding may
 * differ from hardware in single pixels. Commands complete instantly: there
 * is no FIFO or drawing-time model.
 */
#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include "visual_rows.h"
#include "visual_display.h"
#include "raster_audit.h"
#include "gl_surface.h"
static RasterAudit raster_audit;
static int raster_audit_enabled;
void gpu_raster_audit_start(int enable){memset(&raster_audit,0,sizeof raster_audit);raster_audit_enabled=!!enable;}
RasterAudit gpu_raster_audit_get(void){return raster_audit;}

#define GP0 0x1f801810u
#define GP1 0x1f801814u
#define DMA2 0x1f8010a0u

/* Packet buffer (persistent between GP0 writes). gpu_words counts the words
 * received; gpu_need is the packet size (nonzero while a packet is open). */
/* Host-only raster surface. Native VRAM remains authoritative for guest
 * reads and texture/CLUT lookups. Polygon coverage is independently
 * sampled at a finer grid, not reconstructed from the native framebuffer. */
static struct {H*owner;uint16_t*px;uint32_t*rgb;int sx,sy,w,ht,tw,th;int suppress;} high;
/* Full-color host shadow. Native 15-bit VRAM remains authoritative for all
 * guest reads, mask checks and texture fetches. The shadow preserves 8-bit
 * shading and compositing rather than stretching already-quantized colors. */
static void nr_flush(H*h);
static H *color_owner;
static uint32_t *color_px;
static uint32_t rgb15(uint16_t p){unsigned r=p&31,g=(p>>5)&31,b=(p>>10)&31;return ((r<<3|r>>2)<<16)|((g<<3|g>>2)<<8)|(b<<3|b>>2);}
static int full_active(H*h){return color_owner==h&&color_px&&(pc_options&PC_TRUE_COLOR);}
void gpu_color_release(H*h){if(color_owner==h){nr_flush(h);free(color_px);color_px=NULL;color_owner=NULL;}}
void gpu_color_prepare(H*h){
 if(!(pc_options&PC_TRUE_COLOR)){gpu_color_release(h);return;}
 if(full_active(h))return;
 nr_flush(h);free(color_px);color_px=malloc(1024u*512u*4u);color_owner=color_px?h:NULL;
 if(color_px)visual_convert15(color_px,h->vram,1024u*512u);
}
static int high_active(H*h){return high.owner==h&&high.px&&(pc_options&PC_WINDOW_3D);}
void gpu_window_release(H*h){if(high.owner==h){nr_flush(h);glr_discard();free(high.px);free(high.rgb);memset(&high,0,sizeof high);}}
static void high_mirror(H*h,unsigned i,uint16_t v){
 if(!high_active(h)||high.suppress)return;
 if(glr_pixel(i,v,high.rgb?(full_active(h)?color_px[i]:rgb15(v)):0,0,0,0))return;
 int x=(i&1023)*high.sx,y=(i>>10)*high.sy;
 size_t start=(size_t)y*high.w+x;
 for(int k=0;k<high.sx;k++)high.px[start+k]=v;
 for(int j=1;j<high.sy;j++)memcpy(high.px+start+(size_t)j*high.w,high.px+start,(size_t)high.sx*2);
 if(high.rgb){uint32_t c=full_active(h)?color_px[i]:rgb15(v);for(int k=0;k<high.sx;k++)high.rgb[start+k]=c;for(int j=1;j<high.sy;j++)memcpy(high.rgb+start+(size_t)j*high.w,high.rgb+start,(size_t)high.sx*4);}

}
static void native_pixel(H*h,unsigned i,uint16_t v){h->vram[i]=v;if(full_active(h))color_px[i]=rgb15(v);high_mirror(h,i,v);}
static uint32_t pkt[16];
static PCVertex pkt_vertex[16];
static int polyline; /* open polyline: vertices keep coming until 5xxx5xxx */
static uint32_t pl_prev_xy, pl_prev_col, pl_next_col;
static unsigned pl_count; /* vertices received */
static unsigned pl_phase; /* 0: expecting a colour word (Gouraud), 1: a vertex */

static void abort_packet(H *h)
{
    h->gpu_words = h->gpu_need = h->gpu_transfer = h->gpu_pos = 0;
    polyline = 0;
}

void gpu_reset(H *h)
{
    gpu_window_release(h);gpu_color_release(h);
    abort_packet(h);
    h->gpu_status = 0x14802000;
    h->gpu_read = 0;
    memset(h->gpu_env, 0, sizeof h->gpu_env);
    h->gpu_display[0] = 0;
    h->gpu_display[1] = 0xc60200;
    h->gpu_display[2] = 0x3fc10;
    h->gpu_display[3] = 0;
}

static uint32_t status(H *h)
{
    uint32_t s = h->gpu_status & ~0x9e000000u;
    s |= 0x14000000u; /* ready for command and DMA block: instant consumption */
    if (h->gpu_transfer == 2)
        s |= 0x08000000u;
    unsigned d = (s >> 29) & 3;
    if (d == 1 || d == 2 || (d == 3 && (s & 0x08000000)))
        s |= 0x02000000;
    /* Bit 31: drawing odd lines in interlace mode / current scanline parity,
     * always 0 during vertical blank. */
    if (h->video_line < 240)
        s |= (uint32_t)(h->video_line & 1) << 31;
    return s;
}

/* ------------------------------------------------------------------ */
/* Drawing state                                                      */

typedef struct {
    int x, y;      /* screen position after drawing offset */
    int r, g, b;   /* 8-bit colour */
    int u, v;      /* texture coordinate */
    PCVertex projected;
    int raw_safe; /* signed, unsaturated original SXY packet coordinates */
    unsigned quad_corner; /* 1..4 only on ordinary coherent GP0 quads */
    int32_t fu, fv; /* Q16.16 UVs for camera-space clipped vertices */
} Vtx;

typedef struct {
    int textured, raw, semi, gouraud, dither, world, near_recovered, model;
    int quad_coherent, quad_tags, true3d, room3d;
    unsigned tpx, tpy, tmode, smode; /* texture page base, colour mode, semi mode */
    unsigned clutx, cluty;
} Mode;

int pc_true_3d;
static inline double vertex_u(const Mode*m,const Vtx*v){return m->room3d?v->fu/65536.0:v->u;}
static inline double vertex_v(const Mode*m,const Vtx*v){return m->room3d?v->fv/65536.0:v->v;}

static const int dither_tab[4][4] = {
    {-4, 0, -3, 1}, {2, -2, 3, -1}, {-3, 1, -4, 0}, {3, -1, 2, -2}};

static int sext11(uint32_t v) { return (int)((int32_t)(v << 21) >> 21); }
static int off_x(H *h) { return sext11(h->gpu_env[4]); }
static int off_y(H *h) { return sext11(h->gpu_env[4] >> 11); }
static int clip_x0(H *h) { return (int)(h->gpu_env[2] & 1023); }
static int clip_y0(H *h) { return (int)((h->gpu_env[2] >> 10) & 511); }
static int clip_x1(H *h) { return (int)(h->gpu_env[3] & 1023); }
static int clip_y1(H *h) { return (int)((h->gpu_env[3] >> 10) & 511); }

static void set_texpage(H *h, uint32_t tp, Mode *m)
{
    (void)h;
    m->tpx = (tp & 15) * 64;
    m->tpy = ((tp >> 4) & 1) * 256;
    m->smode = (tp >> 5) & 3;
    m->tmode = (tp >> 7) & 3;
}

/* Textured polygon texpage attribute updates GPUSTAT bits 0-8 and the
 * texture-disable bit, like GP0(E1h). */
static void poly_texpage(H *h, uint32_t tp)
{
    h->gpu_env[0] = (h->gpu_env[0] & ~0x9ffu) | (tp & 0x1ff) | ((tp >> 11 & 1) << 11);
    h->gpu_status = (h->gpu_status & ~0x81ffu) | (tp & 0x1ff) | ((tp & 0x800) << 4);
}

static uint16_t fetch_texel(H *h, const Mode *m, int u, int v)
{
    uint32_t tw = h->gpu_env[1];
    unsigned mx = (tw & 31) * 8, my = ((tw >> 5) & 31) * 8;
    unsigned ox = ((tw >> 10) & 31) * 8, oy = ((tw >> 15) & 31) * 8;
    unsigned uu = (((unsigned)u & 255) & ~mx) | (ox & mx);
    unsigned vv = (((unsigned)v & 255) & ~my) | (oy & my);
    unsigned row = ((m->tpy + vv) & 511) * 1024;
    switch (m->tmode) {
    case 0: {
        uint16_t w = h->vram[row + ((m->tpx + uu / 4) & 1023)];
        unsigned idx = (w >> ((uu & 3) * 4)) & 15;
        return h->vram[(m->cluty & 511) * 1024 + ((m->clutx + idx) & 1023)];
    }
    case 1: {
        uint16_t w = h->vram[row + ((m->tpx + uu / 2) & 1023)];
        unsigned idx = (w >> ((uu & 1) * 8)) & 255;
        return h->vram[(m->cluty & 511) * 1024 + ((m->clutx + idx) & 1023)];
    }
    default:
        return h->vram[row + ((m->tpx + uu) & 1023)];
    }
}

static int clamp255(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

/* Shade and store one pixel. r,g,b are 8-bit vertex/interpolated colours. */
static inline uint16_t shade_value_tex(H *h, const Mode *m, int x, int y, int r, int g, int b, uint16_t t,uint16_t dst)
{
    if ((h->gpu_env[5] & 2) && (dst & 0x8000))
        return dst;
    int cr, cg, cb;
    int semi = m->semi;
    uint16_t mbit = 0;
    if (m->textured) {
        if (t == 0)
            return dst; /* fully transparent texel */
        mbit = t & 0x8000;
        if (!mbit)
            semi = 0; /* semi-transparency only on texels with bit 15 */
        int tr = t & 31, tg = (t >> 5) & 31, tb = (t >> 10) & 31;
        if (m->raw) {
            cr = tr; cg = tg; cb = tb;
        } else {
            int r8 = (tr * r) >> 4, g8 = (tg * g) >> 4, b8 = (tb * b) >> 4;
            if (m->dither) {
                int d = dither_tab[y & 3][x & 3];
                r8 += d; g8 += d; b8 += d;
            }
            cr = clamp255(r8) >> 3; cg = clamp255(g8) >> 3; cb = clamp255(b8) >> 3;
        }
    } else {
        if (m->dither) {
            int d = dither_tab[y & 3][x & 3];
            r += d; g += d; b += d;
        }
        cr = clamp255(r) >> 3; cg = clamp255(g) >> 3; cb = clamp255(b) >> 3;
    }
    if (semi) {
        int br = dst & 31, bg = (dst >> 5) & 31, bb = (dst >> 10) & 31;
        switch (m->smode) {
        case 0: cr = (br + cr) >> 1; cg = (bg + cg) >> 1; cb = (bb + cb) >> 1; break;
        case 1: cr += br; cg += bg; cb += bb; break;
        case 2: cr = br - cr; cg = bg - cg; cb = bb - cb; break;
        case 3: cr = br + cr / 4; cg = bg + cg / 4; cb = bb + cb / 4; break;
        }
        cr = cr < 0 ? 0 : cr > 31 ? 31 : cr;
        cg = cg < 0 ? 0 : cg > 31 ? 31 : cg;
        cb = cb < 0 ? 0 : cb > 31 ? 31 : cb;
    }
    if (h->gpu_env[5] & 1)
        mbit = 0x8000;
    return (uint16_t)(cr | (cg << 5) | (cb << 10)) | mbit;
}
static inline uint32_t shade_full_tex(H*h,const Mode*m,int r,int g,int b,uint16_t t,uint16_t dst,uint32_t rgb){
 if((h->gpu_env[5]&2)&&(dst&0x8000))return rgb;
 int semi=m->semi;
 if(m->textured){if(!t)return rgb;semi=semi&&!!(t&0x8000);if(m->raw){uint32_t c=rgb15(t);r=c>>16;g=(c>>8)&255;b=c&255;}else{r=clamp255(((t&31)*r)>>4);g=clamp255((((t>>5)&31)*g)>>4);b=clamp255((((t>>10)&31)*b)>>4);}}
 if(semi){int dr=(rgb>>16)&255,dg=(rgb>>8)&255,db=rgb&255;switch(m->smode){case 0:r=(dr+r)>>1;g=(dg+g)>>1;b=(db+b)>>1;break;case 1:r+=dr;g+=dg;b+=db;break;case 2:r=dr-r;g=dg-g;b=db-b;break;case 3:r=dr+r/4;g=dg+g/4;b=db+b/4;break;}}
 return ((uint32_t)clamp255(r)<<16)|((uint32_t)clamp255(g)<<8)|clamp255(b);
}
static uint16_t shade_value(H*h,const Mode*m,int x,int y,int r,int g,int b,int u,int v,uint16_t dst){
 return shade_value_tex(h,m,x,y,r,g,b,m->textured?fetch_texel(h,m,u,v):0,dst);
}
#include "visual_shading.h"
/* Sample once for both outputs. Neither shading operation writes native VRAM. */
static inline void shade_pair(H*h,const Mode*m,int x,int y,int r,int g,int b,int u,int v,uint16_t*dst,uint32_t*rgb){
 if(!rgb){*dst=shade_value(h,m,x,y,r,g,b,u,v,*dst);return;}
 if((h->gpu_env[5]&2)&&(*dst&0x8000))return;
 uint16_t t=m->textured?fetch_texel(h,m,u,v):0;
 if(m->textured&&!t)return;
 VisualForeground f=visual_foreground(m,x,y,r,g,b,t,h->gpu_env[5]);
 visual_store(f,m->smode,h->gpu_env[5],dst,rgb);
}
static void shade(H*h,const Mode*m,int x,int y,int r,int g,int b,int u,int v){
 unsigned i=(unsigned)y*1024+x;
 shade_pair(h,m,x,y,r,g,b,u,v,&h->vram[i],full_active(h)?&color_px[i]:NULL);
 if(high_active(h)&&!high.suppress){
  /* The native write above may alias the source texture. Sample AFTER it,
   * exactly as before, but only once for this enhanced pixel block. No
   * enhanced write modifies native texture memory. */
  uint16_t t=m->textured?fetch_texel(h,m,u,v):0;
  if(m->textured&&!t)return;
  unsigned mask=h->gpu_env[5];
  VisualForeground f=visual_foreground(m,x,y,r,g,b,t,mask);
  if(glr_pixel(i,f.p,f.rgb,f.semi,m->smode,mask))return;
  size_t start=(size_t)y*high.sy*high.w+x*high.sx;
  if(!f.semi&&!(mask&2)){
   for(int k=0;k<high.sx;k++)high.px[start+k]=f.p;
   for(int j=1;j<high.sy;j++)memcpy(high.px+start+(size_t)j*high.w,high.px+start,(size_t)high.sx*2);
   if(high.rgb){for(int k=0;k<high.sx;k++)high.rgb[start+k]=f.rgb;for(int j=1;j<high.sy;j++)memcpy(high.rgb+start+(size_t)j*high.w,high.rgb+start,(size_t)high.sx*4);}
   return;
  }
  for(int j=0;j<high.sy;j++)for(int k=0;k<high.sx;k++){
   size_t pos=start+(size_t)j*high.w+k;
   visual_store(f,m->smode,mask,&high.px[pos],high.rgb?&high.rgb[pos]:NULL);
  }
 }
}

static int64_t edge(const Vtx *a, const Vtx *b, int px, int py)
{
    return (int64_t)(b->x - a->x) * (py - a->y) - (int64_t)(b->y - a->y) * (px - a->x);
}
static int top_left(const Vtx *a, const Vtx *b)
{
    int dy = b->y - a->y, dx = b->x - a->x;
    return dy < 0 || (dy == 0 && dx > 0);
}

/* Gradient of attribute a over the triangle, 16.16 fixed point. */
static void grad(const Vtx *v0, const Vtx *v1, const Vtx *v2, int64_t area, int a0, int a1, int a2, int64_t *dx, int64_t *dy)
{
    int64_t n_x = (int64_t)(a1 - a0) * (v2->y - v0->y) - (int64_t)(a2 - a0) * (v1->y - v0->y);
    int64_t n_y = (int64_t)(a2 - a0) * (v1->x - v0->x) - (int64_t)(a1 - a0) * (v2->x - v0->x);
    *dx = (n_x * 65536) / area;
    *dy = (n_y * 65536) / area;
}

/* Tagged triangles can use subpixel screen geometry and reciprocal-depth
 * UV interpolation independently. Original VRAM/texture/CLUT/ordering and
 * mask/semi-transparency behavior remain the authority. */
/* Conservative edge coverage for projected geometry and original room/model
 * packet writers. Clamp extrapolated attributes to the triangle so the seam
 * does not sample unrelated texture coordinates. Never extend blended texels. */
static int64_t seam_bias(int64_t dx,int64_t dy,int sx,int sy,int radius){
 return radius*(llabs(dx)*sy+llabs(dy)*sx);
}
static void seam_weights(double w[3]){
 double sum=0;for(int i=0;i<3;i++){if(w[i]<0)w[i]=0;sum+=w[i];}
 if(sum>0)for(int i=0;i<3;i++)w[i]/=sum;
}
#include "geometry_cracks.h"
#include "raster_span.h"
/* R113 native GPU run: keep ordered replay descriptors until the CPU-visible
 * DMA boundary. Reject self-texturing and flush on cross-polygon texture
 * dependencies; all ordinary CPU paths continue to see current VRAM. */
#define NR_REPLAY_LIMIT 8192u
static struct {
 H *owner;unsigned n,limit;int enabled,high_ok,replay,persist,blit;
 int x0,y0,x1,y1;
 struct {Mode m;Vtx v[3];uint32_t env[6],options;int kind,w,ht,flipx,flipy;} job[NR_REPLAY_LIMIT];
} nr;
static void native_triangle(H*,const Mode*,Vtx,Vtx,Vtx,GLPrimitive*);
static void line(H*,const Mode*,Vtx,Vtx);
static void rect_pixels(H*,const Mode*,Vtx,int,int,int,int);
static void nr_replay_fill(H*h,Vtx v,int w,int ht){
 uint16_t c=(v.r>>3)|((v.g>>3)<<5)|((v.b>>3)<<10);uint32_t rgb=(uint32_t)v.r<<16|(uint32_t)v.g<<8|v.b;
 for(int y=v.y;y<v.y+ht;y++){visual_fill16(h->vram+y*1024+v.x,w,c);if(full_active(h))visual_fill32(color_px+y*1024+v.x,w,rgb);}
}
/* Native copy oracle also serves the ordered transaction replay. */
static void native_copy_rows(H*h,unsigned sx,unsigned sy,unsigned dx,unsigned dy,unsigned w,unsigned ht,unsigned mask){
 uint16_t row[1024];uint32_t rgbrow[1024];int full=full_active(h);
 for(unsigned y=0;y<ht;y++){size_t sr=((sy+y)&511)*1024,dr=((dy+y)&511)*1024;
  visual_read_row(h->vram+sr,full?color_px+sr:NULL,sx,w,1024,row,rgbrow);
  visual_write_row(h->vram+dr,full?color_px+dr:NULL,dx,w,1024,row,rgbrow,mask);}
}
static struct {int pending;GLHighPrimitive job;int64_t bias[3];int seam,rejected;} pair_high;
static int nr_high_flush(H*h);
static void nr_flush(H*h){
 if(!nr.n||nr.owner!=h)return;
 unsigned n=nr.n;nr.n=0;
 if(!glr_native_run_finish(h->vram,color_px)){
  glr_native_run_cancel();nr.enabled=0;nr.replay=1;
  uint32_t env[6],options=pc_options;memcpy(env,h->gpu_env,sizeof env);int suppress=high.suppress;high.suppress=1;uint64_t precise=h->pc_precise_triangles,affine=h->pc_affine_triangles;
  for(unsigned i=0;i<n;i++){memcpy(h->gpu_env,nr.job[i].env,sizeof env);pc_options=nr.job[i].options;Vtx*v=nr.job[i].v;if(nr.job[i].kind==1)line(h,&nr.job[i].m,v[0],v[1]);else if(nr.job[i].kind==4)native_copy_rows(h,v[0].x,v[0].y,v[1].x,v[1].y,nr.job[i].w,nr.job[i].ht,h->gpu_env[5]&3);else if(nr.job[i].kind==3)nr_replay_fill(h,v[0],nr.job[i].w,nr.job[i].ht);else if(nr.job[i].kind==2)rect_pixels(h,&nr.job[i].m,v[0],nr.job[i].w,nr.job[i].ht,nr.job[i].flipx,nr.job[i].flipy);else native_triangle(h,&nr.job[i].m,v[0],v[1],v[2],NULL);}
  high.suppress=suppress;memcpy(h->gpu_env,env,sizeof env);pc_options=options;h->pc_precise_triangles=precise;h->pc_affine_triangles=affine;nr.replay=0;
 }
 glr_native_invalidate();
}
static int nr_overlap(int x0,int y0,int x1,int y1,unsigned x,unsigned y,unsigned w,unsigned ht){
 if(y1<(int)y||y0>=(int)(y+ht))return 0;
 return (x1>=(int)x&&x0<(int)(x+w))||(x+w>1024&&x0<(int)(x+w-1024));
}
void gpu_native_sync(H*h){nr_flush(h);}
void gpu_snapshot_reset(H*h){nr_flush(h);gpu_window_release(h);gpu_color_release(h);glr_snapshot_reset();nr.owner=NULL;nr.enabled=nr.persist=nr.high_ok=nr.replay=0;}
void gpu_native_crosshair_sync(H*h,const uint8_t*entry){
 if(!nr.n||nr.owner!=h||!entry||cross_u16(entry+14)!=CROSS_SPRITE_W||cross_u16(entry+16)!=CROSS_SPRITE_H)return;
 unsigned page=cross_u16(entry+8),x=(page&15)*64,y=(page&16)?256:0;
 if(nr_overlap(nr.x0,nr.y0,nr.x1,nr.y1,x,y,64,256))nr_flush(h);
}
static int nr_source(const Mode*m,int x0,int y0,int x1,int y1){
 if(!m->textured)return 0;
 unsigned width=m->tmode==0?64:m->tmode==1?128:256;
 return nr_overlap(x0,y0,x1,y1,m->tpx,m->tpy,width,256)||(m->tmode<2&&nr_overlap(x0,y0,x1,y1,m->clutx,m->cluty,m->tmode==0?16:256,1));
}
static int nr_try(H*h,const Mode*m,const Vtx*v,const int64_t*x,const int64_t*y,double inv,int persp,int minx,int miny,int maxx,int maxy,const int64_t bias[3],int seam,int rejected,int fixed,const int64_t gx[5],const int64_t gy[5]){
 if(!nr.enabled||nr.owner!=h||!nr.high_ok||nr.replay||!full_active(h)||!glr_active()||minx>maxx||miny>maxy||nr_source(m,minx,miny,maxx,maxy))return 0;
 GLHighPrimitive j={0};int32_t*p=j.p;
 p[0]=minx;p[1]=miny;p[2]=maxx-minx+1;p[3]=maxy-miny+1;
 for(int i=0;i<3;i++){if(x[i]<INT32_MIN||x[i]>INT32_MAX||y[i]<INT32_MIN||y[i]>INT32_MAX)return 0;p[4+2*i]=x[i];p[5+2*i]=y[i];p[19+5*i]=v[i].r;p[20+5*i]=v[i].g;p[21+5*i]=v[i].b;p[22+5*i]=m->room3d?v[i].fu:v[i].u;p[23+5*i]=m->room3d?v[i].fv:v[i].v;}
 p[10]=GLH_COLOR|(m->room3d&&m->textured?GLH_FRACTIONAL_UV:0)|(m->textured?GLP_TEXTURED:0)|(m->raw?GLP_RAW:0)|(m->semi?GLP_SEMI:0)|(m->gouraud?GLP_GOURAUD:0)|(m->dither?GLP_DITHER:0);
 p[11]=m->tpx;p[12]=m->tpy;p[13]=m->tmode;p[14]=m->smode;p[15]=m->clutx;p[16]=m->cluty;p[17]=h->gpu_env[1];p[18]=h->gpu_env[5]&3;p[34]=p[35]=1;p[49]=256;
 uint64_t bits;memcpy(&bits,&inv,8);p[36]=(uint32_t)bits;p[37]=(uint32_t)(bits>>32);float f=inv;memcpy(p+38,&f,4);p[39]=persp;
 if(persp)for(int i=0;i<3;i++){double z=v[i].projected.invz;if(!(z>=1.0/65536.0&&z<=4096.0))return 0;memcpy(&bits,&z,8);p[40+2*i]=(uint32_t)bits;p[41+2*i]=(uint32_t)(bits>>32);f=z;memcpy(p+46+i,&f,4);}
 int32_t attrs[11]={fixed};if(fixed)for(int i=0;i<5;i++){if(gx[i]<INT32_MIN||gx[i]>INT32_MAX||gy[i]<INT32_MIN||gy[i]>INT32_MAX)return 0;attrs[1+i]=gx[i];attrs[6+i]=gy[i];}
 if(nr.n>=nr.limit)nr_flush(h);if(!nr.enabled)return 0;
 int paired=pair_high.pending&&glr_native_pair_draw(h->vram,color_px,&j,bias,seam,rejected,attrs,&pair_high.job,pair_high.bias,pair_high.seam,pair_high.rejected);
 if(paired)pair_high.pending=0;
 else if((pair_high.pending&&!nr_high_flush(h))||!glr_native_run_draw(h->vram,color_px,&j,bias,seam,rejected,attrs)){nr_flush(h);return 0;}
 unsigned i=nr.n++;nr.job[i].kind=0;nr.job[i].m=*m;memcpy(nr.job[i].v,v,3*sizeof *v);memcpy(nr.job[i].env,h->gpu_env,sizeof h->gpu_env);nr.job[i].options=pc_options;
 if(!i){nr.x0=minx;nr.y0=miny;nr.x1=maxx;nr.y1=maxy;}else{if(minx<nr.x0)nr.x0=minx;if(miny<nr.y0)nr.y0=miny;if(maxx>nr.x1)nr.x1=maxx;if(maxy>nr.y1)nr.y1=maxy;}
 return 1;
}
/* R114: rectangle and line packets share the same ordered native replay
 * list as triangles. Full-page conservative source overlap rejection also
 * protects the enhanced sprite's post-native-write texture sampling. */
static int nr_try_blit(H*h,const Mode*m,Vtx a,Vtx b,int kind,int w,int ht,int flipx,int flipy){
 if(!nr.enabled||!nr.blit||nr.owner!=h||nr.replay||!full_active(h)||!glr_active()||!high_active(h)||high.suppress)return 0;
 int minx,miny,maxx,maxy,dx=b.x-a.x,dy=b.y-a.y,n=0;
 if(kind==1){if(abs(dx)>=1024||abs(dy)>=512)return 1;n=abs(dx)>abs(dy)?abs(dx):abs(dy);minx=a.x<b.x?a.x:b.x;maxx=a.x>b.x?a.x:b.x;miny=a.y<b.y?a.y:b.y;maxy=a.y>b.y?a.y:b.y;}
 else{minx=a.x;miny=a.y;maxx=a.x+w-1;maxy=a.y+ht-1;}
 if(minx<clip_x0(h))minx=clip_x0(h);if(miny<clip_y0(h))miny=clip_y0(h);if(maxx>clip_x1(h))maxx=clip_x1(h);if(maxy>clip_y1(h))maxy=clip_y1(h);if(minx>maxx||miny>maxy)return 1;
 if(nr_source(m,minx,miny,maxx,maxy))return 0;
 if(nr.n&&nr_source(m,nr.x0,nr.y0,nr.x1,nr.y1))nr_flush(h);
 if(nr.n>=nr.limit)nr_flush(h);if(!nr.enabled)return 0;
 int32_t p[39]={minx,miny,maxx-minx+1,maxy-miny+1,kind==1,a.x,a.y,kind==1?dx:(flipx?-1:1),kind==1?dy:(flipy?-1:1),n};
 p[10]=GLH_COLOR|(m->textured?GLP_TEXTURED:0)|(m->raw?GLP_RAW:0)|(m->semi?GLP_SEMI:0)|(m->gouraud?GLP_GOURAUD:0)|(m->dither?GLP_DITHER:0);
 p[11]=m->tpx;p[12]=m->tpy;p[13]=m->tmode;p[14]=m->smode;p[15]=m->clutx;p[16]=m->cluty;p[17]=h->gpu_env[1];p[18]=h->gpu_env[5]&3;p[19]=a.r;p[20]=a.g;p[21]=a.b;p[22]=a.u;p[23]=a.v;p[24]=b.r;p[25]=b.g;p[26]=b.b;
 if(!glr_native_run_blit(h->vram,color_px,p)){nr_flush(h);return 0;}
 unsigned i=nr.n++;nr.job[i].kind=kind;nr.job[i].m=*m;nr.job[i].v[0]=a;nr.job[i].v[1]=b;nr.job[i].w=w;nr.job[i].ht=ht;nr.job[i].flipx=flipx;nr.job[i].flipy=flipy;memcpy(nr.job[i].env,h->gpu_env,sizeof h->gpu_env);nr.job[i].options=pc_options;
 if(!i){nr.x0=minx;nr.y0=miny;nr.x1=maxx;nr.y1=maxy;}else{if(minx<nr.x0)nr.x0=minx;if(miny<nr.y0)nr.y0=miny;if(maxx>nr.x1)nr.x1=maxx;if(maxy>nr.y1)nr.y1=maxy;}
 glr_native_write(minx,miny,maxx,maxy);return 1;
}
/* R133: a wrapping GP0(02) fill partitions into disjoint non-wrapping
 * pieces on both grids. Each successful piece has its own replay entry.
 * If a later dispatch fails, flushing followed by the original whole fill
 * is safe: GP0(02) is an unconditional idempotent overwrite. */
static int nr_fill_piece(H*h,unsigned x,unsigned y,unsigned w,unsigned ht,uint32_t col){
 if(nr.n>=nr.limit)nr_flush(h);
 if(!nr.enabled)return 0;
 Vtx v={0};v.x=x;v.y=y;v.r=col&255;v.g=(col>>8)&255;v.b=(col>>16)&255;
 int32_t p[39]={x,y,w,ht};p[10]=GLH_COLOR;p[19]=v.r;p[20]=v.g;p[21]=v.b;p[27]=1;
 if(!glr_native_run_blit(h->vram,color_px,p)){nr_flush(h);return 0;}
 unsigned i=nr.n++;nr.job[i].kind=3;nr.job[i].v[0]=v;nr.job[i].w=w;nr.job[i].ht=ht;memcpy(nr.job[i].env,h->gpu_env,sizeof h->gpu_env);nr.job[i].options=pc_options;
 int x1=x+w-1,y1=y+ht-1;
 if(!i){nr.x0=x;nr.y0=y;nr.x1=x1;nr.y1=y1;}else{if((int)x<nr.x0)nr.x0=x;if((int)y<nr.y0)nr.y0=y;if(x1>nr.x1)nr.x1=x1;if(y1>nr.y1)nr.y1=y1;}
 glr_native_write(x,y,x1,y1);return 1;
}
static int nr_try_fill(H*h,unsigned x,unsigned y,unsigned w,unsigned ht,uint32_t col){
 if(!nr.enabled||!nr.blit||nr.owner!=h||nr.replay||!full_active(h)||!glr_active()||!high_active(h)||high.suppress)return 0;
 const char*opt=getenv("HYBRID_GL_NATIVE_FILL");if(opt&&!strcmp(opt,"0"))return 0;
 if(!w||!ht)return 1;
 unsigned a=visual_first(x,w,1024),b=visual_first(y,ht,512);
 if(!nr_fill_piece(h,x,y,a,b,col))return 0;
 if(w>a&&!nr_fill_piece(h,0,y,w-a,b,col))return 0;
 if(ht>b&&!nr_fill_piece(h,x,0,a,ht-b,col))return 0;
 if(w>a&&ht>b&&!nr_fill_piece(h,0,0,w-a,ht-b,col))return 0;
 return 1;
}
/* R134: wrapping and overlapping transfers stay resident. The ordered
 * copy kernel snapshots one row at a time, matching native_copy_rows. */
static int nr_try_copy(H*h,unsigned sx,unsigned sy,unsigned dx,unsigned dy,unsigned w,unsigned ht){
 if(!nr.enabled||!nr.blit||nr.owner!=h||nr.replay||!full_active(h)||!glr_active()||!high_active(h)||high.suppress)return 0;
 const char*opt=getenv("HYBRID_GL_NATIVE_COPY");if(opt&&!strcmp(opt,"0"))return 0;
 if(nr.n>=nr.limit)nr_flush(h);if(!nr.enabled)return 0;
 int32_t p[39]={dx,dy,w,ht,0,sx,sy};p[10]=GLH_COLOR;p[18]=h->gpu_env[5]&3;p[27]=2;
 if(!glr_native_run_blit(h->vram,color_px,p)){nr_flush(h);return 0;}
 unsigned i=nr.n++;nr.job[i].kind=4;nr.job[i].v[0]=(Vtx){.x=sx,.y=sy};nr.job[i].v[1]=(Vtx){.x=dx,.y=dy};nr.job[i].w=w;nr.job[i].ht=ht;memcpy(nr.job[i].env,h->gpu_env,sizeof h->gpu_env);nr.job[i].options=pc_options;
 int x0=dx,y0=dy,x1=dx+w-1,y1=dy+ht-1;
 if(x1>=1024){x0=0;x1=1023;}if(y1>=512){y0=0;y1=511;}
 if(!i){nr.x0=x0;nr.y0=y0;nr.x1=x1;nr.y1=y1;}else{if(x0<nr.x0)nr.x0=x0;if(y0<nr.y0)nr.y0=y0;if(x1>nr.x1)nr.x1=x1;if(y1>nr.y1)nr.y1=y1;}
 glr_native_write(x0,y0,x1,y1);return 1;
}
static int precise_triangle(H*h,const Mode*m,Vtx a,Vtx b,Vtx c){
 int tags=crack_tag_count(a,b,c),seam,warp,persp;
 crack_policy(m,tags,&seam,&warp,&persp);
 if(m->room3d){seam=0;warp=1;persp=m->textured;}
 if(!warp&&!persp&&!seam)return 0;
 Vtx v[3]={a,b,c};int64_t x[3],y[3];
 for(int i=0;i<3;i++){
  x[i]=crack_vertex_warp(warp,v[i])?(int64_t)((v[i].projected.x+off_x(h))*256.0):(int64_t)v[i].x*256;
  y[i]=crack_vertex_warp(warp,v[i])?(int64_t)((v[i].projected.y+off_y(h))*256.0):(int64_t)v[i].y*256;
 }
 int64_t area=(x[1]-x[0])*(y[2]-y[0])-(y[1]-y[0])*(x[2]-x[0]);
 if(!area)return 1;
 if(area<0){Vtx t=v[1];v[1]=v[2];v[2]=t;int64_t q=x[1];x[1]=x[2];x[2]=q;q=y[1];y[1]=y[2];y[2]=q;area=-area;}
 int minx=v[0].x,maxx=v[0].x,miny=v[0].y,maxy=v[0].y;
 for(int i=1;i<3;i++){if(v[i].x<minx)minx=v[i].x;if(v[i].x>maxx)maxx=v[i].x;if(v[i].y<miny)miny=v[i].y;if(v[i].y>maxy)maxy=v[i].y;}
 if(warp||seam){int margin=m->world?4:2;minx-=margin;miny-=margin;maxx+=margin;maxy+=margin;}
 if(minx<clip_x0(h))minx=clip_x0(h);
 if(miny<clip_y0(h))miny=clip_y0(h);
 if(maxx>clip_x1(h))maxx=clip_x1(h);
 if(maxy>clip_y1(h))maxy=clip_y1(h);
 glr_native_write(minx,miny,maxx,maxy);
 if(warp)h->pc_precise_triangles++;
 if(persp)h->pc_affine_triangles++;
 if(minx>maxx||miny>maxy)return 1;
 double inv_area=1.0/(double)area;
 int64_t bias[3],ex[3],ey[3];for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;ey[i]=y[k]-y[j];ex[i]=x[k]-x[j];bias[i]=(ey[i]<0||(ey[i]==0&&ex[i]>0))?0:-1;if(seam&&!crack_shared_diagonal(m,v[j],v[k]))bias[i]+=seam_bias(ex[i],ey[i],1,1,crack_radius(m)); }
 /* Preserve the original fixed-point attribute interpolation inside newly
  * eligible triangles unless another enhancement explicitly changes it. */
 int fixed=seam&&(m->world||m->semi)&&!warp&&!persp;
 int rejected_semi=m->semi&&(m->near_recovered||crack_oversized(a,b,c));
 int64_t gx[5]={0},gy[5]={0};
 int val[3][5];for(int i=0;i<3;i++){val[i][0]=v[i].r;val[i][1]=v[i].g;val[i][2]=v[i].b;val[i][3]=v[i].u;val[i][4]=v[i].v;}
 if(fixed)for(int i=0;i<5;i++)if(i<3?m->gouraud:m->textured)grad(v,v+1,v+2,area/65536,val[0][i],val[1][i],val[2][i],gx+i,gy+i);
 if(nr_try(h,m,v,x,y,inv_area,persp,minx,miny,maxx,maxy,bias,seam,rejected_semi,fixed?2:0,gx,gy))return 1;
 nr_high_flush(h);nr_flush(h);
 if(raster_audit_enabled&&minx<=maxx&&miny<=maxy){raster_audit.precise_loops++;raster_audit.precise_box_pixels+=(uint64_t)(maxx-minx+1)*(maxy-miny+1);if(high.suppress)raster_audit.enhanced_mirror_loops++;}
 const int64_t step[3]={-ey[0]*256,-ey[1]*256,-ey[2]*256};
 /* R112: the native mirror does not need the general enhanced pixel writer.
  * Resolve invariant surface ownership/mask state once per triangle. Keep
  * exact texture feedback order and reuse the shared foreground equations. */
 const int mirror=high.suppress&&full_active(h)&&glr_active();
 const unsigned mask=h->gpu_env[5];
 const int solid=mirror&&!m->textured&&!m->gouraud&&!m->semi&&!m->dither&&!(mask&2);
 const VisualForeground fill=solid?visual_foreground(m,0,0,v[0].r,v[0].g,v[0].b,0,mask):(VisualForeground){0};
 for(int py=miny;py<=maxy;py++){
  int64_t e[3];for(int i=0;i<3;i++){int j=(i+1)%3;e[i]=ex[i]*(py*256-y[j])-ey[i]*(minx*256-x[j]);}
  int first,last;if(!raster_span(e,bias,step,maxx-minx+1,&first,&last))continue;
  if(solid){size_t pos=(size_t)py*1024+minx+first;visual_fill16(h->vram+pos,last-first+1,fill.p);visual_fill32(color_px+pos,last-first+1,fill.rgb);continue;}
  for(int i=0;i<3;i++)e[i]+=step[i]*first;
  for(int px=minx+first;px<=minx+last;px++,e[0]+=step[0],e[1]+=step[1],e[2]+=step[2]){
  double w[3]={e[0]*inv_area,e[1]*inv_area,e[2]*inv_area};
  if(seam&&(e[0]<0||e[1]<0||e[2]<0))seam_weights(w);
  int r=v[0].r,g=v[0].g,b=v[0].b,u=0,t=0;
  if(m->gouraud){r=clamp255((int)(w[0]*v[0].r+w[1]*v[1].r+w[2]*v[2].r+0.5));g=clamp255((int)(w[0]*v[0].g+w[1]*v[1].g+w[2]*v[2].g+0.5));b=clamp255((int)(w[0]*v[0].b+w[1]*v[1].b+w[2]*v[2].b+0.5));}
  if(m->textured){if(persp){double q=0;for(int i=0;i<3;i++){w[i]*=v[i].projected.invz;q+=w[i];}if(q<=0)continue;double invq=1.0/q;for(int i=0;i<3;i++)w[i]*=invq;}
   u=clamp255((int)(w[0]*vertex_u(m,v)+w[1]*vertex_u(m,v+1)+w[2]*vertex_u(m,v+2)+0.5));t=clamp255((int)(w[0]*vertex_v(m,v)+w[1]*vertex_v(m,v+1)+w[2]*vertex_v(m,v+2)+0.5));}
  int fringe=seam&&crack_fringe(e,ex,ey);
  if(fixed&&!fringe){int q[5];for(int i=0;i<5;i++)q[i]=clamp255((int)(((int64_t)val[0][i]*65536+gx[i]*(px-v[0].x)+gy[i]*(py-v[0].y)+0x8000)>>16));
   if(m->gouraud){r=q[0];g=q[1];b=q[2];}if(m->textured){u=q[3];t=q[4];}}
  /* A semi-enabled GP0 textured polygon is opaque at non-STP texels.
   * Only those texels may extend outside its original coverage. */
  if(mirror){
   unsigned pos=(unsigned)py*1024+px;
   if((mask&2)&&(h->vram[pos]&0x8000))continue;
   uint16_t tex=m->textured?fetch_texel(h,m,u,t):0;
   if(m->textured&&(!tex||((fringe||rejected_semi)&&m->semi&&(tex&0x8000))))continue;
   VisualForeground f=visual_foreground(m,px,py,r,g,b,tex,mask);
   visual_store(f,m->smode,mask,&h->vram[pos],&color_px[pos]);
  }else{
   if((fringe||rejected_semi)&&m->semi&&(fetch_texel(h,m,u,t)&0x8000))continue;
   shade(h,m,px,py,r,g,b,u,t);
  }
  }
 }
 return 1;
}
/* The native GPU remains serial. Only independent high-resolution scanlines
 * of one triangle run in parallel. The main thread waits before ANY native
 * VRAM write or following GP0 packet, preserving texture feedback/order. */
typedef struct {
 H*h; Mode mode; Vtx v[3]; int64_t x[3],y[3],bias[3],dx[3],dy[3],step[3];
 double inv_area; int px0,count,y0,y1,persp,seam,rejected_semi,depth_test;
} HighJob;
static void high_rows(const HighJob*job,int lane,int lanes){
 H*h=job->h;const Mode*m=&job->mode;const Vtx*v=job->v;
 const int64_t *x=job->x,*y=job->y,*bias=job->bias,*dx=job->dx,*dy=job->dy,*step=job->step;
 const double inv_area=job->inv_area;const int px0=job->px0,count=job->count,persp=job->persp,seam=job->seam;
 for(int py=job->y0+lane;py<job->y1;py+=lanes){
  int64_t e[3]={0};int first=0,last=count-1;
  /* A triangle's intersection with one raster row is a single span.
   * Solve each exact integer edge inequality once per row, retaining
   * the original top-left bias, then shade only covered pixels. */
  for(int i=0;i<3;i++){int j=(i+1)%3;e[i]=dx[i]*(py*256+128-y[j])-dy[i]*(px0*256+128-x[j]);}
  if(!raster_span(e,bias,step,count,&first,&last))continue;
  for(int i=0;i<3;i++)e[i]+=step[i]*first;
  size_t pos=(size_t)py*high.w+px0+first;
  int dithery=m->dither?py/high.sy:0;
  /* Constant unmasked opaque spans do not need barycentric interpolation. */
  if(!m->gouraud&&!m->textured&&!m->semi&&!m->dither&&!(h->gpu_env[5]&2)){
   uint16_t p=shade_value_tex(h,m,0,0,v[0].r,v[0].g,v[0].b,0,0);
   uint32_t rgb=high.rgb?shade_full_tex(h,m,v[0].r,v[0].g,v[0].b,0,0,0):0;
   for(int i=first;i<=last;i++,pos++){high.px[pos]=p;if(high.rgb)high.rgb[pos]=rgb;}
   continue;
  }
  int ditherx=(px0+first)/high.sx, ditherleft=high.sx-(px0+first)%high.sx;
  /* Adjacent high-resolution samples often resolve to exactly the same
   * native texel, 8-bit lighting and dither. Reuse the computed color,
   * NOT coverage or UVs. Never cache destination-dependent operations. */
  const int cacheable=!m->semi,mask_check=!!(h->gpu_env[5]&2);
  uint64_t previous=UINT64_MAX;uint16_t cached15=0;uint32_t cached24=0;int visible=0;
  for(int px=px0+first;px<=px0+last;px++,pos++,e[0]+=step[0],e[1]+=step[1],e[2]+=step[2]){
   const int samplex=ditherx;
   if(--ditherleft==0){ditherleft=high.sx;ditherx++;}
   if(mask_check&&(high.px[pos]&0x8000))continue;
   double w[3]={e[0]*inv_area,e[1]*inv_area,e[2]*inv_area};
  if(seam&&(e[0]<0||e[1]<0||e[2]<0))seam_weights(w);
   int r=v[0].r,g=v[0].g,b=v[0].b,u=0,t=0;
   if(m->gouraud){r=clamp255((int)(w[0]*v[0].r+w[1]*v[1].r+w[2]*v[2].r+0.5));g=clamp255((int)(w[0]*v[0].g+w[1]*v[1].g+w[2]*v[2].g+0.5));b=clamp255((int)(w[0]*v[0].b+w[1]*v[1].b+w[2]*v[2].b+0.5));}
   if(m->textured){if(persp){double q=0;for(int i=0;i<3;i++){w[i]*=v[i].projected.invz;q+=w[i];}if(q<=0)continue;double invq=1.0/q;for(int i=0;i<3;i++)w[i]*=invq;}u=clamp255((int)(w[0]*vertex_u(m,v)+w[1]*vertex_u(m,v+1)+w[2]*vertex_u(m,v+2)+0.5));t=clamp255((int)(w[0]*vertex_v(m,v)+w[1]*vertex_v(m,v+1)+w[2]*vertex_v(m,v+2)+0.5));}
   if(m->semi&&(job->rejected_semi||(seam&&crack_fringe(e,dx,dy)))&&(fetch_texel(h,m,u,t)&0x8000))continue;
   if(cacheable){
    uint64_t key=(uint64_t)(unsigned)r|((uint64_t)(unsigned)g<<8)|((uint64_t)(unsigned)b<<16)|((uint64_t)(unsigned)u<<24)|((uint64_t)(unsigned)t<<32)|((uint64_t)(m->dither?(samplex&3):0)<<40);
    if(key!=previous){
     previous=key;uint16_t tex=m->textured?fetch_texel(h,m,u,t):0;visible=!m->textured||tex;
     if(visible){if(high.rgb){VisualForeground f=visual_foreground(m,samplex,dithery,r,g,b,tex,h->gpu_env[5]);cached15=f.p;cached24=f.rgb;}else cached15=shade_value_tex(h,m,samplex,dithery,r,g,b,tex,0);}
    }
    if(visible){high.px[pos]=cached15;if(high.rgb)high.rgb[pos]=cached24;}
   }else shade_pair(h,m,samplex,dithery,r,g,b,u,t,&high.px[pos],high.rgb?&high.rgb[pos]:NULL);
  }
 }
}
#define HIGH_MAX_LANES 8
static struct {
 pthread_mutex_t lock;pthread_cond_t start,done;pthread_t threads[HIGH_MAX_LANES-1];
 unsigned epoch;int lanes,pending,quit;const HighJob*job;
} high_pool={.lock=PTHREAD_MUTEX_INITIALIZER,.start=PTHREAD_COND_INITIALIZER,.done=PTHREAD_COND_INITIALIZER};
static void*high_worker(void*arg){
 int lane=(int)(intptr_t)arg;unsigned seen=0;
 pthread_mutex_lock(&high_pool.lock);
 for(;;){
  while(!high_pool.quit&&high_pool.epoch==seen)pthread_cond_wait(&high_pool.start,&high_pool.lock);
  if(high_pool.quit)break;
  seen=high_pool.epoch;const HighJob*job=high_pool.job;int lanes=high_pool.lanes;
  pthread_mutex_unlock(&high_pool.lock);high_rows(job,lane,lanes);pthread_mutex_lock(&high_pool.lock);
  if(--high_pool.pending==0)pthread_cond_signal(&high_pool.done);
 }
 pthread_mutex_unlock(&high_pool.lock);return NULL;
}
static void high_shutdown(void){
 pthread_mutex_lock(&high_pool.lock);high_pool.quit=1;pthread_cond_broadcast(&high_pool.start);pthread_mutex_unlock(&high_pool.lock);
 for(int i=1;i<high_pool.lanes;i++)pthread_join(high_pool.threads[i-1],NULL);
}
static void high_init(void){
 long cpus=sysconf(_SC_NPROCESSORS_ONLN);int lanes=cpus>4?4:cpus>0?(int)cpus:1;
 const char*env=getenv("HYBRID_RASTER_THREADS");if(env){char*end;long n=strtol(env,&end,10);if(*env&&!*end&&n>=1&&n<=HIGH_MAX_LANES)lanes=(int)n;}
 high_pool.lanes=1;
 for(int i=1;i<lanes;i++){if(pthread_create(&high_pool.threads[i-1],NULL,high_worker,(void*)(intptr_t)i))break;high_pool.lanes++;}
 atexit(high_shutdown);
}
static void high_dispatch(const HighJob*job){
 glr_cpu_write(job->y0,job->y1-job->y0);
 if(raster_audit_enabled){raster_audit.enhanced_loops++;raster_audit.enhanced_box_pixels+=(uint64_t)job->count*(job->y1-job->y0);}
 /* Avoid thread wakeups for small primitives. Use bounding-box area as
  * a cheap upper bound; work remains exactly the same at every setting. */
 if((int64_t)job->count*(job->y1-job->y0)<45000||job->y1-job->y0<16){high_rows(job,0,1);return;}
 if(!high_pool.lanes)high_init();
 if(high_pool.lanes==1){high_rows(job,0,1);return;}
 pthread_mutex_lock(&high_pool.lock);high_pool.job=job;high_pool.pending=high_pool.lanes-1;high_pool.epoch++;
 pthread_cond_broadcast(&high_pool.start);pthread_mutex_unlock(&high_pool.lock);
 high_rows(job,0,high_pool.lanes);
 pthread_mutex_lock(&high_pool.lock);while(high_pool.pending)pthread_cond_wait(&high_pool.done,&high_pool.lock);pthread_mutex_unlock(&high_pool.lock);
}
/* Higher-resolution pass for every polygon, including untagged primitives.
 * Subpixel correction and perspective UVs remain independent toggles. */
#include "gl_high_bridge.h"
static int high_triangle_job(H*h,const Mode*m,Vtx a,Vtx b,Vtx c,HighJob*out,int*warped){
 if(!high_active(h))return 0;
 Vtx v[3]={a,b,c};int64_t x[3],y[3];
 int tags=crack_tag_count(a,b,c),seam,warp,persp;
 crack_policy(m,tags,&seam,&warp,&persp);
 if(m->room3d){seam=0;warp=1;persp=m->textured;}
 int depth_test=m->true3d&&tags==3&&(!m->quad_coherent||m->quad_tags==4)&&(!m->semi||((m->room3d||m->model)&&m->textured))&&!(h->gpu_env[5]&3);
 for(int i=0;i<3&&depth_test;i++)if(!v[i].raw_safe||!(v[i].projected.invz>=1.0/65536.0&&v[i].projected.invz<=4096.0))depth_test=0;
 if(depth_test){warp=1;persp=m->textured;}
 for(int i=0;i<3;i++){
  x[i]=(int64_t)((crack_vertex_warp(warp,v[i])?v[i].projected.x+off_x(h):v[i].x)*high.sx*256.0);
  y[i]=(int64_t)((crack_vertex_warp(warp,v[i])?v[i].projected.y+off_y(h):v[i].y)*high.sy*256.0);
 }
 int64_t area=(x[1]-x[0])*(y[2]-y[0])-(y[1]-y[0])*(x[2]-x[0]);if(!area)return 0;
 if(area<0){Vtx t=v[1];v[1]=v[2];v[2]=t;int64_t q=x[1];x[1]=x[2];x[2]=q;q=y[1];y[1]=y[2];y[2]=q;area=-area;}
 int minx=v[0].x,maxx=v[0].x,miny=v[0].y,maxy=v[0].y;
 for(int i=1;i<3;i++){if(v[i].x<minx)minx=v[i].x;if(v[i].x>maxx)maxx=v[i].x;if(v[i].y<miny)miny=v[i].y;if(v[i].y>maxy)maxy=v[i].y;}
 if(warp||seam){int margin=m->world?4:2;minx-=margin;miny-=margin;maxx+=margin;maxy+=margin;}
 if(minx<clip_x0(h))minx=clip_x0(h);
 if(miny<clip_y0(h))miny=clip_y0(h);
 if(maxx>clip_x1(h))maxx=clip_x1(h);
 if(maxy>clip_y1(h))maxy=clip_y1(h);
 int64_t bias[3],dx[3],dy[3];for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;dx[i]=x[k]-x[j];dy[i]=y[k]-y[j];bias[i]=(dy[i]<0||(dy[i]==0&&dx[i]>0))?0:-1;if(seam&&!crack_shared_diagonal(m,v[j],v[k]))bias[i]+=seam_bias(dx[i],dy[i],high.sx,high.sy,crack_radius(m)); }
 double inv_area=1.0/(double)area;
 if(minx>maxx||miny>maxy)return 0;
 const int px0=minx*high.sx, count=(maxx+1)*high.sx-px0;
 const int64_t step[3]={-dy[0]*256,-dy[1]*256,-dy[2]*256};
 HighJob job={.h=h,.mode=*m,.inv_area=inv_area,.px0=px0,.count=count,.y0=miny*high.sy,.y1=(maxy+1)*high.sy,.persp=persp,.seam=seam,.depth_test=depth_test,.rejected_semi=m->semi&&(m->near_recovered||crack_oversized(a,b,c))};
 memcpy(job.v,v,sizeof v);memcpy(job.x,x,sizeof x);memcpy(job.y,y,sizeof y);memcpy(job.bias,bias,sizeof bias);memcpy(job.dx,dx,sizeof dx);memcpy(job.dy,dy,sizeof dy);memcpy(job.step,step,sizeof step);
 *out=job;*warped=warp;return 1;
}
static HighJob pending_high_job;
static int nr_high_flush(H*h){
 if(!pair_high.pending||nr.replay)return 1;pair_high.pending=0;
 if(glr_draw(h->vram,&pair_high.job,pair_high.bias,pair_high.seam,pair_high.rejected))return 1;
 high_dispatch(&pending_high_job);return 0;
}
static int high_triangle(H*h,const Mode*m,Vtx a,Vtx b,Vtx c){
 HighJob job;int warp;if(!high_triangle_job(h,m,a,b,c,&job,&warp))return 0;
 GLHighPrimitive glh;
 if(glr_active()){if(high_gl_prepare_mode(&job,warp,&glh,1)){
  if(job.depth_test){if(glr_depth_draw(h->vram,&glh,job.bias,job.seam,job.rejected_semi))return 1;glr_depth_boundary();}
  else glr_depth_boundary();
  if(nr.enabled&&nr.owner==h&&full_active(h)&&glr_pair_candidate(&glh,job.seam,job.rejected_semi)){pair_high.pending=1;pair_high.job=glh;memcpy(pair_high.bias,job.bias,sizeof job.bias);pair_high.seam=job.seam;pair_high.rejected=job.rejected_semi;pending_high_job=job;return 1;}
  if(glr_draw(h->vram,&glh,job.bias,job.seam,job.rejected_semi))return 1;
 }glr_depth_boundary();high_dispatch(&job);return 0;}
 int glh_result=high_gl_prepare(&job,warp,&glh)?glh_try(h->vram,&glh,high.px,high.rgb,high.w):0;
 if(glh_result==1)return 0;
 high_dispatch(&job);
 if(glh_result==2)glh_verify(&glh,high.px,high.rgb,high.w);return 0;
}

#include "gl_gpu_bridge.h"
static void native_triangle(H *h, const Mode *m, Vtx a, Vtx b, Vtx c, GLPrimitive *probe)
{
    /* Cull primitives whose vertex distances exceed 1023 x 511. */
    int xs[3] = {a.x, b.x, c.x}, ys[3] = {a.y, b.y, c.y};
    for (int i = 0; i < 3; i++)
        for (int j = i + 1; j < 3; j++) {
            int dx = xs[i] - xs[j], dy = ys[i] - ys[j];
            if ((dx >= 1024 || dx <= -1024 || dy >= 512 || dy <= -512)&&!crack_large_triangle(m,a,b,c))
                return;
        }
    if(!probe&&precise_triangle(h,m,a,b,c))return;
     int64_t area = edge(&a, &b, c.x, c.y);
    if (area == 0)
        return;
    if (area < 0) {
        Vtx t = b;
        b = c;
        c = t;
        area = -area;
    }
    int minx = a.x, maxx = a.x, miny = a.y, maxy = a.y;
    for (int i = 0; i < 3; i++) {
        if (xs[i] < minx) minx = xs[i];
        if (xs[i] > maxx) maxx = xs[i];
        if (ys[i] < miny) miny = ys[i];
        if (ys[i] > maxy) maxy = ys[i];
    }
    if (minx < clip_x0(h)) minx = clip_x0(h);
    if (miny < clip_y0(h)) miny = clip_y0(h);
    if (maxx > clip_x1(h)) maxx = clip_x1(h);
    if (maxy > clip_y1(h)) maxy = clip_y1(h);
    if (minx > maxx || miny > maxy)
        return;
    int64_t drx = 0, dry = 0, dgx = 0, dgy = 0, dbx = 0, dby = 0, dux = 0, duy = 0, dvx = 0, dvy = 0;
    if (m->gouraud) {
        grad(&a, &b, &c, area, a.r, b.r, c.r, &drx, &dry);
        grad(&a, &b, &c, area, a.g, b.g, c.g, &dgx, &dgy);
        grad(&a, &b, &c, area, a.b, b.b, c.b, &dbx, &dby);
    }
    if (m->textured) {
        grad(&a, &b, &c, area, a.u, b.u, c.u, &dux, &duy);
        grad(&a, &b, &c, area, a.v, b.v, c.v, &dvx, &dvy);
    }
    /* R33 host compute hook. The original CPU loop is the first-use oracle. */
    GLPrimitive gl_job;
    const int64_t gl_dx[5]={drx,dgx,dbx,dux,dvx},gl_dy[5]={dry,dgy,dby,duy,dvy};
    int eligible=native_gl_prepare(h,m,a,b,c,minx,miny,maxx,maxy,gl_dx,gl_dy,&gl_job);
    if(probe){if(eligible)*probe=gl_job;return;}
    if(nr.enabled&&nr.high_ok){
     Vtx v[3]={a,b,c};int64_t x[3]={(int64_t)a.x*256,(int64_t)b.x*256,(int64_t)c.x*256},y[3]={(int64_t)a.y*256,(int64_t)b.y*256,(int64_t)c.y*256};
     int64_t biases[3]={0};if(nr_try(h,m,v,x,y,1.0/((double)area*65536.0),0,minx,miny,maxx,maxy,biases,0,0,1,gl_dx,gl_dy)){glr_native_write(minx,miny,maxx,maxy);return;}
    }
    nr_high_flush(h);nr_flush(h);
    int gl_result=eligible?glp_try(h->vram,&gl_job):0;
    if(!probe)glr_native_write(minx,miny,maxx,maxy);
    if(gl_result==1)return;
    if(raster_audit_enabled){raster_audit.native_loops++;raster_audit.native_box_pixels+=(uint64_t)(maxx-minx+1)*(maxy-miny+1);if(high.suppress)raster_audit.enhanced_mirror_loops++;}
    /* Flat, untextured, opaque, unmasked, undithered: constant pixel
     * (stored +1 so that 0 means "no fast path"). */
    uint32_t flat_c = 0;
    const int flat_full=full_active(h);
    if (!m->gouraud && !m->textured && !m->semi && !m->dither && !(h->gpu_env[5] & 2))
        flat_c = 1u + (uint32_t)((a.r >> 3) | ((a.g >> 3) << 5) | ((a.b >> 3) << 10) | ((h->gpu_env[5] & 1) ? 0x8000 : 0));
    int b01 = top_left(&a, &b) ? 0 : -1, b12 = top_left(&b, &c) ? 0 : -1, b20 = top_left(&c, &a) ? 0 : -1;
    const int64_t step[3]={-(int64_t)(b.y-a.y),-(int64_t)(c.y-b.y),-(int64_t)(a.y-c.y)},bias[3]={b01,b12,b20};
    for (int y = miny; y <= maxy; y++) {
        const int64_t e[3]={edge(&a,&b,minx,y),edge(&b,&c,minx,y),edge(&c,&a,minx,y)};
        int first,last;if(!raster_span(e,bias,step,maxx-minx+1,&first,&last))continue;
        if(flat_c&&(high.suppress||!high_active(h))){size_t pos=(size_t)y*1024+minx+first;visual_fill16(h->vram+pos,last-first+1,(uint16_t)(flat_c-1));if(flat_full)visual_fill32(color_px+pos,last-first+1,(uint32_t)a.r<<16|(uint32_t)a.g<<8|(uint32_t)a.b);continue;}
        for (int x = minx+first; x <= minx+last; x++) {
            if (flat_c) {
                unsigned i=(unsigned)y*1024+x;
                if(flat_full){h->vram[i]=(uint16_t)(flat_c-1);color_px[i]=(uint32_t)a.r<<16|(uint32_t)a.g<<8|(uint32_t)a.b;high_mirror(h,i,h->vram[i]);}
                else native_pixel(h,i,(uint16_t)(flat_c-1));
                continue;
            }
            int dx = x - a.x, dy = y - a.y;
            int r = a.r, g = a.g, bl = a.b, u = 0, v = 0;
            if (m->gouraud) {
                r = clamp255((int)((((int64_t)a.r << 16) + drx * dx + dry * dy + 0x8000) >> 16));
                g = clamp255((int)((((int64_t)a.g << 16) + dgx * dx + dgy * dy + 0x8000) >> 16));
                bl = clamp255((int)((((int64_t)a.b << 16) + dbx * dx + dby * dy + 0x8000) >> 16));
            }
            if (m->textured) {
                u = (int)((((int64_t)a.u << 16) + dux * dx + duy * dy + 0x8000) >> 16);
                v = (int)((((int64_t)a.v << 16) + dvx * dx + dvy * dy + 0x8000) >> 16);
                u = u < 0 ? 0 : u > 255 ? 255 : u;
                v = v < 0 ? 0 : v > 255 ? 255 : v;
            }
            shade(h, m, x, y, r, g, bl, u, v);
        }
    }
    if(gl_result==2)glp_verify(h->vram,&gl_job);
}

static void triangle(H*h,const Mode*m,Vtx a,Vtx b,Vtx c){
 if(nr.n&&nr_source(m,nr.x0,nr.y0,nr.x1,nr.y1))nr_flush(h);nr.high_ok=0;
 Vtx restored[3]={a,b,c};
 if(crack_restore_saturation(h,m,restored)){a=restored[0];b=restored[1];c=restored[2];}
 if(high_active(h)){
  int xs[3]={a.x,b.x,c.x},ys[3]={a.y,b.y,c.y};int valid=1;
  for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(abs(xs[i]-xs[j])>=1024||abs(ys[i]-ys[j])>=512)valid=0;
  if(valid||crack_large_triangle(m,a,b,c))nr.high_ok=high_triangle(h,m,a,b,c);
  high.suppress=1;
 }
 native_triangle(h,m,a,b,c,NULL);nr_high_flush(h);high.suppress=0;nr.high_ok=0;
}
#include "gl_dma_batch.h"
static void line(H *h, const Mode *m, Vtx a, Vtx b)
{
    int dx = b.x - a.x, dy = b.y - a.y;
    if (dx >= 1024 || dx <= -1024 || dy >= 512 || dy <= -512)
        return;
    int n = (dx < 0 ? -dx : dx) > (dy < 0 ? -dy : dy) ? (dx < 0 ? -dx : dx) : (dy < 0 ? -dy : dy);
    for (int i = 0; i <= n; i++) {
        int x, y, r = a.r, g = a.g, bl = a.b;
        if (n) {
            x = a.x + (int)(((int64_t)dx * i * 2 + (dx >= 0 ? n : -n)) / (2 * n));
            y = a.y + (int)(((int64_t)dy * i * 2 + (dy >= 0 ? n : -n)) / (2 * n));
            if (m->gouraud) {
                r = a.r + (b.r - a.r) * i / n;
                g = a.g + (b.g - a.g) * i / n;
                bl = a.b + (b.b - a.b) * i / n;
            }
        } else {
            x = a.x;
            y = a.y;
        }
        if (x < clip_x0(h) || x > clip_x1(h) || y < clip_y0(h) || y > clip_y1(h))
            continue;
        shade(h, m, x, y, r, g, bl, 0, 0);
    }
}

static Vtx vtx(H *h, uint32_t xy, uint32_t col)
{
    Vtx v={0};
    int sx=sext11(xy),sy=sext11(xy >> 16);
    v.x = sx + off_x(h);
    v.y = sy + off_y(h);
    v.raw_safe=(int16_t)xy==sx && (int16_t)(xy>>16)==sy &&
               sx>-1024 && sx<1023 && sy>-1024 && sy<1023;
    v.r = (int)(col & 255);
    v.g = (int)((col >> 8) & 255);
    v.b = (int)((col >> 16) & 255);
    v.u = v.v = 0;
    return v;
}

static int dither_on(H *h) { return !(pc_options & PC_NO_DITHER) && ((h->gpu_env[0] >> 9) & 1); }

#include "gl_high_pair_bridge.h"
#include "gl_high_dma_pair.h"
#include "geometry_near_raster.h"
static void draw_polygon(H *h)
{
    uint32_t op = pkt[0] >> 24;
    int gouraud = (op >> 4) & 1, quad = (op >> 3) & 1, tex = (op >> 2) & 1;
    Mode m = {0};
    m.textured = tex;
    m.true3d=pc_true_3d&&glr_active()&&!h->boot_phase&&!h->irq_active&&(pkt_vertex[0].invz==PC_GEOMETRY_LINK||pkt_vertex[0].invz==PC_GEOMETRY_MODEL_LINK);
    m.world = pkt_vertex[0].invz==PC_GEOMETRY_LINK && !!(pc_options&PC_GEOMETRY_CRACK_FIX);
    m.model = pkt_vertex[0].invz==PC_GEOMETRY_MODEL_LINK && ((pc_options&PC_GEOMETRY_CRACK_FIX)||pc_full_model_clip());
    m.raw = tex && (op & 1);
    m.semi = (op >> 1) & 1;
    m.gouraud = gouraud;
    set_texpage(h, h->gpu_env[0], &m);
    int nv = quad ? 4 : 3;
    Vtx v[4];
    unsigned p = 1;
    uint32_t col = pkt[0] & 0xffffff;
    for (int i = 0; i < nv; i++) {
        if (gouraud && i > 0)
            col = pkt[p++] & 0xffffff;
        uint32_t xy = pkt[p++];
        v[i] = vtx(h, xy, col);
        v[i].projected=pkt_vertex[p-1];
        if (tex) {
            uint32_t uv = pkt[p++];
            v[i].u = (int)(uv & 255);
            v[i].v = (int)((uv >> 8) & 255);
            if (i == 0) {
                m.clutx = ((uv >> 16) & 0x3f) * 16;
                m.cluty = (uv >> 22) & 0x1ff;
            } else if (i == 1) {
                uint32_t tp = uv >> 16;
                poly_texpage(h, tp);
                set_texpage(h, tp, &m);
            }
        }
    }
    if (m.raw && tex)
        m.gouraud = 0;
    m.dither = dither_on(h) && (m.gouraud || (tex && !m.raw));
    if(quad&&(op==0x3e||op==0x28)&&pkt_vertex[0].invz==PC_GEOMETRY_FULL_ROOM_LINK){gl_dma_flush(h);high_dma_pair_flush(h);full_room_polygon(h,&m,v);return;}
    if(quad&&(op==0x3e||op==0x28)&&pkt_vertex[0].invz==PC_GEOMETRY_NEAR_LINK){gl_dma_flush(h);high_dma_pair_flush(h);near_polygon(h,&m,v,pkt_vertex[0]);return;}
    if(quad&&tex&&pc_full_model_clip()&&pkt_vertex[0].invz==PC_GEOMETRY_BILLBOARD_LINK){
        NearVertex q[4];int valid=1;
        for(int i=0;i<4;i++){
            PCVertex p=v[i].projected;double z,x,y;
            if(p.invz>0&&p.invz<=1){z=1/p.invz;x=p.x*z;y=p.y*z;}
            else if(p.invz>=PC_GEOMETRY_NEAR_Z_BASE-65535&&p.invz<=PC_GEOMETRY_NEAR_Z_BASE+1){z=p.invz-PC_GEOMETRY_NEAR_Z_BASE;x=p.x;y=p.y;}
            else {valid=0;break;}
            if(!(z>=-65535&&z<=65535&&x>=-1e11&&x<=1e11&&y>=-1e11&&y<=1e11)){valid=0;break;}
            q[i]=(NearVertex){x,y,z,v[i].r,v[i].g,v[i].b,v[i].u,v[i].v};
        }
        if(valid){gl_dma_flush(h);high_dma_pair_flush(h);m.room3d=1;m.world=1;m.true3d=glr_active();full_room_quad(h,&m,q);return;}
    }
    if(near_model_polygon(h,&m,v,nv))return;
    /* New model packets retain the original silhouette. Reject recovery-only
     * projection tags, while preserving valid precision/perspective data. */
    if(m.model)for(int i=0;i<nv;i++)if(v[i].projected.invz<0)v[i].projected.invz=0;
    if(quad){if(m.true3d)for(int i=0;i<4;i++)if(!v[i].raw_safe||!(v[i].projected.invz>=1.0/65536.0&&v[i].projected.invz<=4096.0))m.true3d=0;crack_quad_policy(&m,v);}
    /* R152: normal authenticated textured models and clipped model faces
     * share the same per-texel depth policy. STP texels blend without
     * writing depth; opaque texels must not lose occlusion at the near plane. */
    if(!m.true3d||(m.semi&&!(m.model&&m.textured))||(h->gpu_env[5]&3))glr_depth_boundary();
    if(quad){
        unsigned repaired=crack_restore_quad_saturation(h,&m,v);
        if(repaired){
            gl_dma_flush(h);high_dma_pair_flush(h);
            /* Both halves use the same restored shared edge. Exclude STP
             * pixels on changed halves, including a half formerly within
             * the native GPU size limit. */
            Mode a=m,b=m;a.near_recovered=!!(repaired&7);b.near_recovered=!!(repaired&14);
            triangle(h,&a,v[0],v[1],v[2]);triangle(h,&b,v[1],v[2],v[3]);return;
        }
    }
    /* R35/R36 host-only transaction: probe native triangles without drawing.
     * Only a synchronous DMA2 scope permits cross-packet deferral. */
    if((quad||gl_dma.owner==h)&&glp_available()&&!high_active(h)&&!full_active(h)&&
       !(pc_options&(PC_NO_WARP|PC_NO_AFFINE))&&
       (!(pc_options&PC_GEOMETRY_CRACK_FIX)||m.model)){
        GLPrimitive jobs[2]={0};
        native_triangle(h,&m,v[0],v[1],v[2],&jobs[0]);
        if(quad)native_triangle(h,&m,v[1],v[2],v[3],&jobs[1]);
        if(gl_dma_queue(h,&m,v,quad,jobs))return;
        gl_dma_flush(h);
        if(quad&&glp_try_pair(h->vram,jobs)==1)return;
    }
    gl_dma_flush(h);
    if(glr_active()){triangle(h,&m,v[0],v[1],v[2]);if(quad)triangle(h,&m,v[1],v[2],v[3]);return;}
    if(high_dma_pair_queue(h,&m,v,quad))return;
    high_dma_pair_flush(h);
    if(quad&&high_try_quad(h,&m,v))return;
    triangle(h, &m, v[0], v[1], v[2]);
    if (quad)
        triangle(h, &m, v[1], v[2], v[3]);
}

static void rect_pixels(H*h,const Mode*m,Vtx v,int w,int ht,int flipx,int flipy){
    for (int y = 0; y < ht; y++) {
        int py = v.y + y;
        if (py < clip_y0(h) || py > clip_y1(h))
            continue;
        for (int x = 0; x < w; x++) {
            int px = v.x + x;
            if (px < clip_x0(h) || px > clip_x1(h))
                continue;
            int u = flipx ? v.u - x : v.u + x, vv = flipy ? v.v - y : v.v + y;
            shade(h, m, px, py, v.r, v.g, v.b, u & 255, vv & 255);
        }
    }
}

static void draw_rect(H *h)
{
    uint32_t op = pkt[0] >> 24;
    unsigned size = (op >> 3) & 3;
    int tex = (op >> 2) & 1;
    Mode m = {0};
    m.textured = tex;
    m.raw = tex && (op & 1);
    m.semi = (op >> 1) & 1;
    set_texpage(h, h->gpu_env[0], &m);
    unsigned p = 1;
    Vtx v = vtx(h, pkt[p++], pkt[0]);
    int u0 = 0, v0 = 0;
    if (tex) {
        uint32_t uv = pkt[p++];
        u0 = (int)(uv & 255);
        v0 = (int)((uv >> 8) & 255);
        m.clutx = ((uv >> 16) & 0x3f) * 16;
        m.cluty = (uv >> 22) & 0x1ff;
    }
    int w, ht;
    if (size == 0) {
        uint32_t wh = pkt[p++];
        w = (int)(wh & 0x3ff);
        ht = (int)((wh >> 16) & 0x1ff);
    } else {
        w = ht = size == 1 ? 1 : size == 2 ? 8 : 16;
    }
    int flipx = (h->gpu_env[0] >> 12) & 1, flipy = (h->gpu_env[0] >> 13) & 1;
    v.u=u0;v.v=v0;
    if(nr_try_blit(h,&m,v,(Vtx){0},2,w,ht,flipx,flipy))return;
    nr_flush(h);glr_native_invalidate();
    if (!tex && !m.semi && !(h->gpu_env[5] & 2)) {
        /* Opaque untextured rectangle: fill native and enhanced rows
         * directly instead of mirroring each native pixel separately. */
        int x0 = v.x < clip_x0(h) ? clip_x0(h) : v.x, x1 = v.x + w - 1 > clip_x1(h) ? clip_x1(h) : v.x + w - 1;
        int y0 = v.y < clip_y0(h) ? clip_y0(h) : v.y, y1 = v.y + ht - 1 > clip_y1(h) ? clip_y1(h) : v.y + ht - 1;
        if(x0>x1||y0>y1)return;
        uint16_t c = (uint16_t)((v.r >> 3) | ((v.g >> 3) << 5) | ((v.b >> 3) << 10) | ((h->gpu_env[5] & 1) ? 0x8000 : 0));
        uint32_t rgb=(uint32_t)v.r<<16|(uint32_t)v.g<<8|(uint32_t)v.b;
        int full=full_active(h);
        for (int y = y0; y <= y1; y++){
            for (int x = x0; x <= x1; x++)h->vram[y*1024+x]=c;
            if(full)for(int x=x0;x<=x1;x++)color_px[y*1024+x]=rgb;
        }
        if(high_active(h)){
            if(glr_fill(x0,y0,x1-x0+1,y1-y0+1,c,rgb))return;
            glr_cpu_write(y0*high.sy,(y1-y0+1)*high.sy);
            int start=x0*high.sx,n=(x1-x0+1)*high.sx;
            size_t row=(size_t)y0*high.sy*high.w+start;
            for(int i=0;i<n;i++)high.px[row+i]=c;
            if(high.rgb)for(int i=0;i<n;i++)high.rgb[row+i]=rgb;
            for(int y=y0*high.sy+1;y<(y1+1)*high.sy;y++){
                size_t dest=(size_t)y*high.w+start;
                memcpy(high.px+dest,high.px+row,(size_t)n*2);
                if(high.rgb)memcpy(high.rgb+dest,high.rgb+row,(size_t)n*4);
            }
        }
        return;
    }
    rect_pixels(h,&m,v,w,ht,flipx,flipy);
}

static void draw_line_packet(H *h)
{
    uint32_t op = pkt[0] >> 24;
    Mode m = {0};
    m.semi = (op >> 1) & 1;
    m.gouraud = (op >> 4) & 1;
    m.dither = dither_on(h) && m.gouraud;
    set_texpage(h, h->gpu_env[0], &m);
    uint32_t c0 = pkt[0] & 0xffffff, c1 = c0;
    unsigned p = 1;
    uint32_t xy0 = pkt[p++];
    if (m.gouraud)
        c1 = pkt[p++] & 0xffffff;
    uint32_t xy1 = pkt[p++];
    Vtx a=vtx(h,xy0,c0),b=vtx(h,xy1,c1);
    if(nr_try_blit(h,&m,a,b,1,0,0,0,0))return;
    nr_flush(h);glr_native_invalidate();line(h,&m,a,b);
}

static void vram_copy(H *h)
{
    unsigned sx = pkt[1] & 1023, sy = (pkt[1] >> 16) & 511;
    unsigned dx = pkt[2] & 1023, dy = (pkt[2] >> 16) & 511;
    unsigned w = ((pkt[3] - 1) & 1023) + 1, ht = (((pkt[3] >> 16) - 1) & 511) + 1;
    unsigned mask=h->gpu_env[5]&3;
    if(high_active(h)&&!glr_copy(sx,sy,dx,dy,w,ht,mask)){
      /* CPU fallback retains original staged-row and ascending-row semantics. */
      glr_cpu_write(0,high.ht);
      static uint16_t fine[8192];static uint32_t rgbfine[8192];
      unsigned width=high.w,count=w*high.sx,from=sx*high.sx,to=dx*high.sx;
      for(unsigned y=0;y<ht;y++)for(int j=0;j<high.sy;j++){
       size_t sr=(size_t)(((sy+y)&511)*high.sy+j)*width,dr=(size_t)(((dy+y)&511)*high.sy+j)*width;
       visual_read_row(high.px+sr,high.rgb?high.rgb+sr:NULL,from,count,width,fine,rgbfine);
       visual_write_row(high.px+dr,high.rgb?high.rgb+dr:NULL,to,count,width,fine,rgbfine,mask);
      }
    }
    native_copy_rows(h,sx,sy,dx,dy,w,ht,mask);
}

/* ------------------------------------------------------------------ */
/* GP0                                                                */

static unsigned pixel_index(H *h)
{
    unsigned p = h->gpu_pos;
    return (((h->gpu_y + p / h->gpu_w) & 511) * 1024) + ((h->gpu_x + p % h->gpu_w) & 1023);
}
static void putpixel(H *h, unsigned i, uint16_t v)
{
    if ((h->gpu_env[5] & 2) && (h->vram[i] & 0x8000))
        return;
    native_pixel(h,i,v | ((h->gpu_env[5] & 1) ? 0x8000 : 0));
}
static uint32_t data_read(H *h)
{
    if (h->gpu_transfer != 2)
        return h->gpu_read;
    uint32_t v = 0;
    for (unsigned i = 0; i < 2; i++) {
        v |= (uint32_t)h->vram[pixel_index(h)] << (i * 16);
        if (++h->gpu_pos == h->gpu_w * h->gpu_h) {
            h->gpu_transfer = 0;
            break;
        }
    }
    return h->gpu_read = v;
}

static unsigned packet_size(uint32_t op)
{
    if (op == 0x02) return 3;
    if (op >= 0x20 && op <= 0x3f) {
        unsigned nv = (op & 8) ? 4 : 3, tex = (op >> 2) & 1, g = (op >> 4) & 1;
        return 1 + nv * (1 + tex) + (g ? nv - 1 : 0);
    }
    if (op >= 0x40 && op <= 0x5f)
        return (op & 0x10) ? 4 : 3;
    if (op >= 0x60 && op <= 0x7f)
        return 2 + ((op >> 2) & 1) + (((op >> 3) & 3) == 0);
    if (op >= 0x80 && op <= 0x9f) return 4;
    if (op >= 0xa0 && op <= 0xdf) return 3;
    return 1;
}

static void polyline_word(H *h, uint32_t v)
{
    uint32_t op = pkt[0] >> 24;
    int g = (op >> 4) & 1;
    if (pl_count >= 2 && (v & 0xf000f000u) == 0x50005000u) {
        polyline = 0;
        h->gpu_need = h->gpu_words = 0;
        return;
    }
    if (g && pl_phase == 0) { /* colour of the next vertex */
        pl_next_col = v & 0xffffff;
        pl_phase = 1;
        return;
    }
    uint32_t col = g ? pl_next_col : (pkt[0] & 0xffffff);
    if (pl_count > 0) {
        Mode m = {0};
        m.semi = (op >> 1) & 1;
        m.gouraud = g;
        m.dither = dither_on(h) && g;
        set_texpage(h, h->gpu_env[0], &m);
        Vtx a=vtx(h,pl_prev_xy,pl_prev_col),b=vtx(h,v,col);
        if(!nr_try_blit(h,&m,a,b,1,0,0,0,0)){nr_flush(h);glr_native_invalidate();line(h,&m,a,b);}
    }
    pl_prev_xy = v;
    pl_prev_col = col;
    pl_count++;
    pl_phase = g ? 0 : 1;
}

static void gp0(H *h, uint32_t v, PCVertex projected)
{
    if (h->gpu_transfer == 1) {
        nr_flush(h);glr_native_invalidate();
        for (unsigned i = 0; i < 2; i++) {
            putpixel(h, pixel_index(h), (uint16_t)(v >> (i * 16)));
            if (++h->gpu_pos == h->gpu_w * h->gpu_h) {
                h->gpu_transfer = 0;
                break;
            }
        }
        return;
    }
    if (h->gpu_transfer == 2) {
        stop(h, "GP0 write during VRAM read", v);
        return;
    }
    if (polyline) {
        polyline_word(h, v);
        return;
    }
    if (!h->gpu_need) {
        unsigned op = v >> 24;
        if (op == 0x00 || op == 0x01 || (op >= 0x03 && op <= 0x1e) || op == 0xe0 || (op >= 0xe7 && op <= 0xef))
            return; /* NOP / clear cache */
        /* R56: non-polygon packets drain the enhanced DMA pair. */
        if(!(op>=0x20&&op<=0x3f)){
            /* Room draw-mode/texture/clip commands do not write pixels.
             * Keep the enhanced room depth epoch across these state changes. */
            if(!(pc_true_3d&&op>=0xe1&&op<=0xe5))glr_depth_boundary();
            high_dma_pair_flush(h);
        }
        /* Environment-only packets may pass queued draws; each replay
         * retains its original environment. All other nonpolygons drain. */
        if (!(op>=0x20&&op<=0x3f)&&!(op>=0xe1&&op<=0xe6))gl_dma_flush(h);
        if (op == 0x1f) { /* interrupt request */
            if (!(h->gpu_status & (1u << 24))) {
                h->gpu_status |= 1u << 24;
                h->irq_status |= 2;
            }
            return;
        }
        if (op >= 0xe1 && op <= 0xe6) {
            static const uint32_t masks[6] = {0x3fff, 0xfffff, 0xfffff, 0xfffff, 0x3fffff, 3};
            h->gpu_env[op - 0xe1] = v & masks[op - 0xe1];
            if (op == 0xe1)
                h->gpu_status = (h->gpu_status & ~0x87ffu) | (v & 0x7ff) | ((v & 0x800) << 4);
            if (op == 0xe6)
                h->gpu_status = (h->gpu_status & ~0x1800u) | ((v & 3) << 11);
            return;
        }
        if (op >= 0xf0) {
            stop(h, "invalid GP0 command", v);
            return;
        }
        if (op >= 0x40 && op <= 0x5f && (op & 8)) {
            pkt[0] = v;
            polyline = 1;
            h->gpu_need = 1; /* packet open until the terminator */
            pl_count = 0;
            pl_next_col = v & 0xffffff;
            pl_phase = 1;
            return;
        }
        h->gpu_need = packet_size(op);
        h->gpu_words = 0;
    }
    pkt_vertex[h->gpu_words]=projected;
    pkt[h->gpu_words++] = v;
    if (h->gpu_words < 3)
        h->gpu_cmd[h->gpu_words - 1] = v;
    if (h->gpu_words < h->gpu_need)
        return;
    unsigned op = pkt[0] >> 24;
    h->gpu_need = h->gpu_words = 0;
    if(op==2){unsigned x=(pkt[1]&1023)&~15u,y=(pkt[1]>>16)&511,w=((pkt[2]&1023)+15)&~15u,ht=(pkt[2]>>16)&511;
      if(nr_try_fill(h,x,y,w,ht,pkt[0]))return;
    }
    if(op>=0x80&&op<=0x9f){unsigned sx=pkt[1]&1023,sy=(pkt[1]>>16)&511,dx=pkt[2]&1023,dy=(pkt[2]>>16)&511,w=((pkt[3]-1)&1023)+1,ht=(((pkt[3]>>16)-1)&511)+1;
      if(nr_try_copy(h,sx,sy,dx,dy,w,ht))return;
    }
    if(!(op>=0x20&&op<=0x3f)&&!(op>=0x40&&op<=0x7f)){
      /* A complete, unmasked fill can supersede the entire pending native
       * destination. No readback is needed for pixels never observed. */
      if(op==2&&nr.persist&&nr.n&&nr.owner==h){unsigned x=(pkt[1]&1023)&~15u,y=(pkt[1]>>16)&511,w=((pkt[2]&1023)+15)&~15u,ht=(pkt[2]>>16)&511;
       if(x+w<=1024&&y+ht<=512&&nr.x0>=(int)x&&nr.x1<(int)(x+w)&&nr.y0>=(int)y&&nr.y1<(int)(y+ht)){nr.n=0;glr_native_run_drop();}
      }
      nr_flush(h);glr_native_invalidate();}
    if (op == 0x02) {
        uint32_t xy = pkt[1], wh = pkt[2];
        unsigned x = (xy & 1023) & ~15u, y = (xy >> 16) & 511;
        unsigned w = ((wh & 1023) + 15) & ~15u, ht = (wh >> 16) & 511;
        uint32_t c = pkt[0];
        uint16_t rgb = (uint16_t)(((c >> 3) & 31) | ((c >> 6) & 0x3e0) | ((c >> 9) & 0x7c00));
        /* Fill ignores drawing mask, wraps both axes, and preserves the
         * command's unquantized RGB. Previously full color mirrored twice. */
        uint32_t wide=((c&255)<<16)|(c&0xff00)|((c>>16)&255);
        int full=full_active(h),enhanced=high_active(h)&&!high.suppress;
        unsigned first=visual_first(x,w,1024);
        if(enhanced&&glr_fill(x,y,w,ht,rgb,full?wide:rgb15(rgb)))enhanced=0;
        if(enhanced)glr_cpu_write(0,high.ht);
        for(unsigned j=0;j<ht;j++){
            unsigned yrow=(y+j)&511,row=yrow*1024;
            visual_fill16(h->vram+row+x,first,rgb);visual_fill16(h->vram+row,w-first,rgb);
            if(full){visual_fill32(color_px+row+x,first,wide);visual_fill32(color_px+row,w-first,wide);}
            if(enhanced){
                size_t r=(size_t)yrow*high.sy*high.w;unsigned col=x*high.sx,a=first*high.sx,b=(w-first)*high.sx;
                visual_fill16(high.px+r+col,a,rgb);visual_fill16(high.px+r,b,rgb);
                if(high.rgb){uint32_t value=full?wide:rgb15(rgb);visual_fill32(high.rgb+r+col,a,value);visual_fill32(high.rgb+r,b,value);}
                for(int k=1;k<high.sy;k++){
                    size_t d=r+(size_t)k*high.w;
                    memcpy(high.px+d+col,high.px+r+col,a*2);memcpy(high.px+d,high.px+r,b*2);
                    if(high.rgb){memcpy(high.rgb+d+col,high.rgb+r+col,a*4);memcpy(high.rgb+d,high.rgb+r,b*4);}
                }
            }
        }
        return;
    }
    if (op >= 0x20 && op <= 0x3f) {
        draw_polygon(h);
        return;
    }
    if (op >= 0x40 && op <= 0x5f) {
        draw_line_packet(h);
        return;
    }
    if (op >= 0x60 && op <= 0x7f) {
        draw_rect(h);
        return;
    }
    if (op >= 0x80 && op <= 0x9f) {
        vram_copy(h);
        return;
    }
    /* A0h CPU->VRAM, C0h VRAM->CPU */
    uint32_t xy = pkt[1], wh = pkt[2];
    h->gpu_x = xy & 1023;
    h->gpu_y = (xy >> 16) & 511;
    h->gpu_pos = 0;
    h->gpu_w = ((wh - 1) & 1023) + 1;
    h->gpu_h = (((wh >> 16) - 1) & 511) + 1;
    h->gpu_transfer = op < 0xc0 ? 1 : 2;
}

static void gp1(H *h, uint32_t v)
{
    unsigned op = (v >> 24) & 0x3f;
    switch (op) {
    case 0: gpu_reset(h); break;
    case 1: abort_packet(h); break;
    case 2: h->gpu_status &= ~(1u << 24); break;
    case 3: h->gpu_status = (h->gpu_status & ~(1u << 23)) | ((v & 1) << 23); break;
    case 4: h->gpu_status = (h->gpu_status & ~(3u << 29)) | ((v & 3) << 29); break;
    case 5: case 6: case 7: h->gpu_display[op - 5] = v & 0xffffff; break;
    case 8:
        h->gpu_display[3] = v & 255;
        h->gpu_status = (h->gpu_status & ~0x007f4000u) | ((v & 0x3f) << 17) | ((v & 0x40) << 10) | ((v & 0x80) << 7);
        break;
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
    case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f:
        switch (v & 15) {
        case 2: h->gpu_read = h->gpu_env[1]; break;
        case 3: h->gpu_read = h->gpu_env[2]; break;
        case 4: h->gpu_read = h->gpu_env[3]; break;
        case 5: h->gpu_read = h->gpu_env[4]; break;
        case 7: h->gpu_read = 2; break;
        case 8: h->gpu_read = 0; break;
        default: break; /* other indices keep the previous value */
        }
        break;
    case 9: break; /* texture-disable permission */
    default:
        stop(h, "unimplemented GP1 command", v);
        break;
    }
}

int gpu_read_port(H *h, uint32_t p, uint32_t *out)
{
    if (p == GP0) { if(h->gpu_transfer==2)nr_flush(h);*out = data_read(h); return 1; }
    if (p == GP1) { *out = status(h); return 1; }
    if (p >= DMA2 && p <= DMA2 + 8) { *out = h->gpu_dma[(p - DMA2) / 4]; return 1; }
    return 0;
}

/* DMA start is accepted only for implemented modes. No fake completion. */
static void dma_start(H *h)
{
    uint32_t ch = h->gpu_dma[2];
    if (!(ch & 0x01000000))
        return;
    if (!(h->dpcr & 0x800)) {
        stop(h, "DMA2 start while disabled", ch);
        return;
    }
    unsigned sync = (ch >> 9) & 3, dir = ch & 1;
    uint32_t a = h->gpu_dma[0] & 0xffffff;
    unsigned d = (h->gpu_status >> 29) & 3;
    if ((ch & 0x102) || (dir ? d != 2 : d != 3)) {
        stop(h, "unimplemented DMA2 transfer mode", ch);
        return;
    }
    if (sync == 2 && dir) { /* linked list: high byte count, low 24 bits next */
        unsigned nodes = 0, words = 0;
        for (;;) {
            if (a >= RAM_SIZE || (a & 3) || ++nodes > RAM_SIZE / 4) {
                stop(h, "invalid DMA2 linked list", a);
                return;
            }
            uint32_t header = readmem(h, a, 4);
            unsigned n = header >> 24;
            if (n > (RAM_SIZE - a - 4) / 4 || words + n > RAM_SIZE / 4) {
                stop(h, "DMA2 linked-list bounds", a);
                return;
            }
            words += n;
            PCVertex link=pc_vertex_read(h,a,header);
            for (unsigned i = 0; i < n && !h->stopped; i++){
                uint32_t addr=a+4+4*i,w=readmem(h,addr,4);PCVertex tag=pc_vertex_read(h,addr,w);
                /* Only a complete standalone polygon may inherit the
                 * authenticated original ordering-table link marker. */
                if(!i&&!h->gpu_need&&(link.invz==PC_GEOMETRY_LINK||link.invz==PC_GEOMETRY_NEAR_LINK||link.invz==PC_GEOMETRY_MODEL_LINK||link.invz==PC_GEOMETRY_FULL_ROOM_LINK||link.invz==PC_GEOMETRY_BILLBOARD_LINK)&&(w>>24)>=0x20&&(w>>24)<=0x3f&&packet_size(w>>24)==n)tag=link;
                gp0(h,w,tag);
            }
            if (h->stopped)
                return;
            a = header & 0xffffff;
            if (a & 0x800000)
                break;
        }
    } else if (sync == 1) {
        uint64_t count = (uint64_t)(h->gpu_dma[1] & 65535) * (h->gpu_dma[1] >> 16);
        if (!count || count > RAM_SIZE / 4 || a >= RAM_SIZE || count * 4 > RAM_SIZE - a) {
            stop(h, "unsupported DMA2 transfer range", a);
            return;
        }
        for (uint64_t i = 0; i < count && !h->stopped; i++, a += 4) {
            if (dir)
                {uint32_t w=readmem(h,a,4);gp0(h,w,pc_vertex_read(h,a,w));}
            else {
                if (h->gpu_transfer != 2) {
                    stop(h, "DMA2 read without VRAM data", a);
                    break;
                }
                writemem(h, a, data_read(h), 4);
            }
        }
    } else {
        stop(h, "unimplemented DMA2 transfer mode", ch);
        return;
    }
    gl_dma_flush(h);
    high_dma_pair_flush(h);
    if (h->stopped)
        return;
    h->gpu_dma[0] = a;
    if (sync == 1)
        h->gpu_dma[1] &= 0xffff;
    h->gpu_dma[2] &= ~0x11000000u;
    uint32_t old = h->dicr;
    if (old & (1u << 18))
        h->dicr |= 1u << 26;
    if ((h->dicr & 0x8000) || ((h->dicr & 0x800000) && ((h->dicr >> 24) & (h->dicr >> 16) & 127)))
        h->dicr |= 0x80000000u;
    if (!(old >> 31) && (h->dicr >> 31))
        h->irq_status |= 8;
}

int gpu_write_port(H *h, uint32_t p, uint32_t v)
{
    if (p == GP0) { gp0(h, v,(PCVertex){0}); return 1; }
    if (p == GP1) { glr_depth_boundary();gp1(h, v); return 1; }
    if (p >= DMA2 && p <= DMA2 + 8) {
        unsigned i = (p - DMA2) / 4;
        h->gpu_dma[i] = i == 0 ? v & 0xffffff : v;
        if (i == 2) {
            if((v&1)&&glp_available())gl_dma.owner=h;
            glr_dma_begin();
            const char*opt=getenv("HYBRID_GL_NATIVE_RUN");int persist=!opt||!*opt||!strcmp(opt,"2");int enable=(persist||(opt&&!strcmp(opt,"1")))&&glr_active()&&(v&1);
            if(nr.n&&nr.owner!=h)nr_flush(nr.owner);if((v&0x01000000u)&&(!enable||!persist))nr_flush(h);
            nr.owner=h;nr.enabled=enable;nr.persist=persist&&enable;nr.high_ok=0;
            const char*short_run=getenv("HYBRID_GL_NATIVE_SHORT_RUN");nr.limit=nr.persist?((short_run&&!strcmp(short_run,"1"))?4096u:NR_REPLAY_LIMIT):128u;
            const char *blitopt=getenv("HYBRID_GL_NATIVE_2D");nr.blit=nr.persist&&(!blitopt||strcmp(blitopt,"0"));
            dma_start(h);
            if(((v&0x01000000u)&&!nr.persist)||h->stopped)nr_flush(h);nr.enabled=0;
            glr_dma_end();
            gl_dma_flush(h); /* also on early error/stop */
            high_dma_pair_flush(h);
            gl_dma.owner=NULL;
        }
        return 1;
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/* Display output                                                      */

/* Convert the current display area to XRGB8888. Returns 0 when the display
 * is disabled (the frame is then black). out must hold 640*480 pixels. */
static void display_size(H*h,int*width,int*height)
{
    uint32_t st = h->gpu_status;
    static const int hres_tab[4] = {256, 320, 512, 640};
    int w = (st & (1u << 16)) ? 368 : hres_tab[(st >> 17) & 3];
    int interlace480 = (st & (1u << 19)) && (st & (1u << 22));
    int ht = interlace480 ? 480 : 240;
    unsigned y1 = h->gpu_display[2] & 1023, y2 = (h->gpu_display[2] >> 10) & 1023;
    if (y2 > y1) {
        int lines = (int)(y2 - y1) * (interlace480 ? 2 : 1);
        if (lines < ht)
            ht = lines;
    }
    if (ht <= 0) ht = interlace480 ? 480 : 240;
    if (ht > 480) ht = 480;
    if (w > 640) w = 640;
    *width = w;
    *height = ht;
}
int gpu_frame(H *h, uint32_t *out, int *width, int *height){
 nr_flush(h);
    display_size(h,width,height);int w=*width,ht=*height;uint32_t st=h->gpu_status;
    if (st & (1u << 23)) {
        memset(out, 0, (size_t)w * ht * 4);
        return 0;
    }
    unsigned sx = h->gpu_display[0] & 1023, sy = (h->gpu_display[0] >> 10) & 511;
    int rgb24 = (st >> 21) & 1;
    const uint32_t *full=full_active(h)?color_px:NULL;
    for (int y = 0; y < ht; y++) {
        unsigned row = ((sy + (unsigned)y) & 511) * 1024;
        uint32_t *o = out + (size_t)y * w;
        if (!rgb24) {
            visual_display_row(o,h->vram+row,full?full+row:NULL,sx,(size_t)w,1024);
        } else {
            /* 24-bit mode: three bytes per pixel packed across halfwords. */
            for (int x = 0; x < w; x++) {
                unsigned bo = (row + sx) * 2 + (unsigned)x * 3;
                uint32_t c[3];
                for (int k = 0; k < 3; k++) {
                    unsigned b = (bo + (unsigned)k) % (1024u * 512u * 2u);
                    c[k] = (h->vram[b / 2] >> ((b & 1) * 8)) & 0xff;
                }
                o[x] = (c[0] << 16) | (c[1] << 8) | c[2];
            }
        }
    }
    return 1;
}


/* Integer supersampling grid, at least the requested viewport dimensions
 * up to the bounded 8x raster scale. Resample only for final presentation. */
void gpu_window_prepare(H*h,int w,int ht){
 if(!(pc_options&PC_WINDOW_3D)||w<=0||ht<=0){gpu_window_release(h);return;}
 if(w>4096)w=4096;
 if(ht>3072)ht=3072;
 int nw,nh;display_size(h,&nw,&nh);
 int sx=(w+nw-1)/nw,sy=(ht+nh-1)/nh;if(sx>8)sx=8;if(sy>8)sy=8;
 if(sx<1)sx=1;
 if(sy<1)sy=1;
 if(glr_pair_faulted())gpu_window_release(h);
 if(high.owner==h&&high.px&&high.sx==sx&&high.sy==sy&&!!high.rgb==!!full_active(h)){high.tw=w;high.th=ht;glr_begin(high.px,high.rgb,sx,sy);return;}
 gpu_window_release(h);
 /* The previous owner can exist in multi-fixture development tests. */
 if(high.px){glr_discard();free(high.px);free(high.rgb);memset(&high,0,sizeof high);}
 high.px=malloc((size_t)1024*512*sx*sy*sizeof(uint16_t));if(!high.px)return;
 if(full_active(h))high.rgb=malloc((size_t)1024*512*sx*sy*4);
 high.owner=h;high.sx=sx;high.sy=sy;high.w=1024*sx;high.ht=512*sy;high.tw=w;high.th=ht;
 for(unsigned i=0;i<1024u*512u;i++)high_mirror(h,i,h->vram[i]);
 glr_begin(high.px,high.rgb,sx,sy);
}
int gpu_window_present(H*h,int dw,int dh){
 if(glr_pair_faulted()||!high_active(h)||!glr_active()||(h->gpu_status&(1u<<21)))return 0;
 int nw,nh;display_size(h,&nw,&nh);return glr_present(h->gpu_display[0]&1023,(h->gpu_display[0]>>10)&511,nw,nh,high.tw,high.th,!!(h->gpu_status&(1u<<23)),dw,dh);
}
int gpu_window_frame(H*h,uint32_t*out,int*w,int*ht){
 nr_flush(h);
 if(!high_active(h)||(h->gpu_status&(1u<<21)))return gpu_frame(h,out,w,ht);
 if(!glr_sync_cpu()){fprintf(stderr,"Resident GL: unable to recover enhanced frame; restoring native display.\n");gpu_window_release(h);return gpu_frame(h,out,w,ht);}
 int nw,nh;display_size(h,&nw,&nh);*w=high.tw;*ht=high.th;
 if(h->gpu_status&(1u<<23)){memset(out,0,(size_t)(*w)*(*ht)*4);return 0;}
 unsigned sx=h->gpu_display[0]&1023,sy=(h->gpu_display[0]>>10)&511;
 /* Exact integer-scale viewports (e.g. 320x240 -> 1920x1440) can
  * read contiguous spans. Do not rescale or reduce the raster surface. */
 if(nw*high.sx==*w){
  unsigned col=sx*high.sx,n=(unsigned)*w;
  for(int y=0;y<*ht;y++){
   size_t row=(size_t)((sy*high.sy+(unsigned)((uint64_t)y*nh*high.sy/ *ht))%high.ht)*high.w;
   uint32_t *o=out+(size_t)y*n;
   visual_display_row(o,high.px+row,high.rgb?high.rgb+row:NULL,col,n,high.w);
  }
 }else{
  unsigned col[4096];for(int x=0;x<*w;x++)col[x]=(sx*high.sx+(unsigned)((uint64_t)x*nw*high.sx/ *w))%high.w;
  for(int y=0;y<*ht;y++){
   size_t row=(size_t)((sy*high.sy+(unsigned)((uint64_t)y*nh*high.sy/ *ht))%high.ht)*high.w;
   uint32_t *o=out+(size_t)y*(*w);
   if(high.rgb){for(int x=0;x<*w;x++)o[x]=high.rgb[row+col[x]];}
   else {for(int x=0;x<*w;x++)o[x]=rgb15(high.px[row+col[x]]);}
  }
 }
 return 1;
}

#include "qs_gpu.h"
