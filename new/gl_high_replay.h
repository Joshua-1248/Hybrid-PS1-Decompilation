#ifndef HYBRID_GL_HIGH_REPLAY_H
#define HYBRID_GL_HIGH_REPLAY_H
/* Original host-only exact texture dependency snapshot. No hash shortcuts.
 * The shader wraps X at 1024 and reads the complete possible texture page
 * and CLUT. Caller has already validated all GP0 bounds. */
static size_t glh_replay_source_words(const int32_t*p){
 if(!(p[10]&GLP_TEXTURED))return 0;
 size_t width=p[13]==0?64:p[13]==1?128:256;
 return width*256+(p[13]==0?16:p[13]==1?256:0);
}
static int glh_replay_row(const uint16_t*vram,int x,int y,int w,uint16_t*save,int compare){
 int first=1024-x;if(first>w)first=w;
 const uint16_t*row=vram+(size_t)y*1024;
 if(compare)return !memcmp(save,row+x,(size_t)first*2)&&!memcmp(save+first,row,(size_t)(w-first)*2);
 memcpy(save,row+x,(size_t)first*2);memcpy(save+first,row,(size_t)(w-first)*2);return 1;
}
static int glh_replay_source(const int32_t*p,const uint16_t*vram,uint16_t*save,int compare){
 if(!(p[10]&GLP_TEXTURED))return 1;
 int width=p[13]==0?64:p[13]==1?128:256;
 for(int y=0;y<256;y++,save+=width)if(!glh_replay_row(vram,p[11],p[12]+y,width,save,compare))return 0;
 return p[13]>=2||glh_replay_row(vram,p[15],p[16],p[13]==0?16:256,save,compare);
}
#endif
