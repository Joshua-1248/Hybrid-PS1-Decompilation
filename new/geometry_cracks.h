#include "geometry_projection.h"
/* R78 optional host-side geometry repairs. Included after the GPU vertex
 * and mode definitions. Do not infer depth for untagged primitives. */
static int crack_tag_count(Vtx a,Vtx b,Vtx c){
 return (a.projected.invz>0)+(b.projected.invz>0)+(c.projected.invz>0);
}
static int crack_partial(const Mode*m,int tags){
 return !m->model&&(pc_options&PC_GEOMETRY_CRACK_FIX)&&(!m->semi||m->textured)&&(tags>0||m->world);
}
static int crack_oversized(Vtx a,Vtx b,Vtx c){
 Vtx v[3]={a,b,c};
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++){
  int dx=v[i].x-v[j].x,dy=v[i].y-v[j].y;
  if(dx>=1024||dx<=-1024||dy>=512||dy<=-512)return 1;
 }
 return 0;
}
static int crack_large_triangle(const Mode*m,Vtx a,Vtx b,Vtx c){
 /* Preserve the R79 fully tagged path. For authentic room/model
  * packets, copied SXY words may have lost their projection tags. Accept
  * only canonical, unsaturated signed integer coordinates in that case;
  * no inferred depth or perspective correction. Semi-enabled packets
  * still restore only opaque texels. */
 int tags=crack_tag_count(a,b,c);
 if(!crack_partial(m,tags))return 0;
 if(tags==3&&(!m->semi||(m->textured&&m->world)))return 1;
 return m->world&&(!m->semi||m->textured)&&a.raw_safe&&b.raw_safe&&c.raw_safe;
}
static int crack_vertex_warp(int warp,Vtx v){return warp&&v.projected.invz>0;}
/* The old half-pixel margin is retained for generic projected polygons.
 * Retail world/model packet provenance also covers copied or rejected SXY
 * metadata. One native pixel per edge handles mismatched subdivision edges. */
static int crack_radius(const Mode*m){return m->world?256:128;}
static int crack_fringe(const int64_t e[3],const int64_t dx[3],const int64_t dy[3]){
 for(int i=0;i<3;i++)if(e[i]<0||(e[i]==0&&!(dy[i]<0||(dy[i]==0&&dx[i]>0))))return 1;
 return 0;
}

/* Only repair triangles the native GPU would reject anyway. Every vertex
 * must have an actual GTE tag; never guess a near-plane intersection or
 * reinterpret arbitrary saturated packet words. Coordinates stay bounded. */
/* Validate without mutating: callers may need to restore all four corners
 * as a transaction, rather than independently moving a shared vertex. */
static int crack_saturation_vertex(H*h,Vtx v){
 PCVertex p=v.projected;
 if(p.invz!=PC_GEOMETRY_SATURATED)return p.invz>0&&v.raw_safe?0:-1;
 if(!(p.x>=-PC_GEOMETRY_COORD_LIMIT&&p.x<=PC_GEOMETRY_COORD_LIMIT&&p.y>=-PC_GEOMETRY_COORD_LIMIT&&p.y<=PC_GEOMETRY_COORD_LIMIT))return -1;
 int x=(int)p.x,y=(int)p.y;
 if(x!=p.x||y!=p.y)return -1;
 int cx=x<-1024?-1024:x>1023?1023:x,cy=y<-1024?-1024:y>1023?1023:y;
 if((x==cx&&y==cy)||cx+off_x(h)!=v.x||cy+off_y(h)!=v.y)return -1;
 return 1;
}
static void crack_apply_saturation(H*h,Vtx*v){
 v->x=(int)v->projected.x+off_x(h);v->y=(int)v->projected.y+off_y(h);v->raw_safe=1;
}
static int crack_restore_saturation(H*h,const Mode*m,Vtx v[3]){
 if(!(pc_options&PC_GEOMETRY_CRACK_FIX)||!m->world||(m->semi&&!m->textured)||!crack_oversized(v[0],v[1],v[2]))return 0;
 unsigned mask=0;
 for(int i=0;i<3;i++){int status=crack_saturation_vertex(h,v[i]);if(status<0)return 0;if(status)mask|=1u<<i;}
 for(int i=0;i<3;i++)if(mask&(1u<<i))crack_apply_saturation(h,v+i);
 return mask!=0;
}
/* A shared saturated corner belongs to both triangles. If either half
 * needs oversized recovery, restore the whole authenticated quad using
 * one set of coordinates. Do not guess missing depth/coordinates. */
static unsigned crack_restore_quad_saturation(H*h,const Mode*m,Vtx v[4]){
 if(!(pc_options&PC_GEOMETRY_CRACK_FIX)||!m->world||(m->semi&&!m->textured)||
    (!crack_oversized(v[0],v[1],v[2])&&!crack_oversized(v[1],v[2],v[3])))return 0;
 unsigned mask=0;
 for(int i=0;i<4;i++){int status=crack_saturation_vertex(h,v[i]);if(status<0)return 0;if(status)mask|=1u<<i;}
 /* Only shared corners require quad-level recovery. Preserve the previous
  * independent behavior for saturation confined to an exterior corner. */
 if(!(mask&6))return 0;
 for(int i=0;i<4;i++)if(mask&(1u<<i))crack_apply_saturation(h,v+i);
 return mask;
}

/* A GP0 quad has two constituent triangles. Their shared vertices must use
 * the same correction policy; mixing perspective with affine UVs on that
 * diagonal splits sprites and textured faces. Never enlarge the internal
 * diagonal of an ordinary quad: exterior seam repair is independent.
 * Oversize and near-clipped packets retain their separate recovery rules. */
static void crack_quad_policy(Mode*m,Vtx*v){
 if(!(pc_options&(PC_GEOMETRY_CRACK_FIX|PC_NO_WARP|PC_NO_AFFINE)))return;
 /* A noncanonical SXY word or repair-only tag is not a reason to
  * let the two halves pick different interpolation policies. It is a
  * reason to make the complete ordinary quad fall back to raw SXY. */
 int safe=1;
 for(int i=0;i<4;i++)if(!v[i].raw_safe||v[i].projected.invz<0)safe=0;
 m->quad_tags=safe?crack_tag_count(v[0],v[1],v[2])+(v[3].projected.invz>0):0;
 m->quad_coherent=1;
 for(int i=0;i<4;i++)v[i].quad_corner=(unsigned)i+1;
}
static void crack_policy(const Mode*m,int tags,int*seam,int*warp,int*persp){
 int complete=tags==3;
 if(m->quad_coherent){tags=m->quad_tags;complete=tags==4;}
 *seam=crack_partial(m,tags);
 /* A partly tagged ordinary quad must not move only some corners. */
 *warp=(complete||(!m->quad_coherent&&*seam&&!m->semi))&&!!(pc_options&PC_NO_WARP);
 *persp=complete&&m->textured&&!!(pc_options&PC_NO_AFFINE);
}
static int crack_shared_diagonal(const Mode*m,Vtx a,Vtx b){
 return m->quad_coherent&&((a.quad_corner==2&&b.quad_corner==3)||(a.quad_corner==3&&b.quad_corner==2));
}
