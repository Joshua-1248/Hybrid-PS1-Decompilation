#ifndef HYBRID_GL_HIGH_PAIR_BRIDGE_H
#define HYBRID_GL_HIGH_PAIR_BRIDGE_H
/* Scoped GP0 quad transaction. Only opaque independent geometry can
 * reorder the high pass ahead of the two native draws. The backend rejects
 * even conservative texture/CLUT band overlap with either destination. */
static int high_try_quad(H*h,const Mode*m,Vtx*v){
 if(!high_active(h)||!glh_pair_enabled()||m->semi||(h->gpu_env[5]&2))return 0;
 /* R55: inspect the actual jobs, not global enhancement switches.
  * Untagged quads are ordinary affine draws even with all switches on. */
 HighJob jobs[2];GLHighPrimitive g[2];int warp;
 for(int k=0;k<2;k++){
  for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)
   if(abs(v[k+i].x-v[k+j].x)>=1024||abs(v[k+i].y-v[k+j].y)>=512)return 0;
  if(!high_triangle_job(h,m,v[k],v[k+1],v[k+2],jobs+k,&warp)||jobs[k].seam||
     !high_gl_prepare(jobs+k,warp,g+k))return 0;
 }
 int result=glh_try_pair(h->vram,g,high.px,high.rgb,high.w);
 if(!result)return 0;
 if(result==2){high_dispatch(jobs);high_dispatch(jobs+1);glh_verify_pair(high.px,high.rgb,high.w);}
 high.suppress=1;
 native_triangle(h,m,v[0],v[1],v[2],NULL);
 native_triangle(h,m,v[1],v[2],v[3],NULL);
 high.suppress=0;return 1;
}
#endif
