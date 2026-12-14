#ifndef HYBRID_RENDERER_SDL_H
#define HYBRID_RENDERER_SDL_H
/* Included after the SDL ABI declarations and dynamic function table.
 * Original CPU GP0 rasterizer, VRAM and display extraction remain authoritative.
 * No third-party code copied; use SDL2's existing OpenGL presentation driver. */
#include "renderer_policy.h"
static SDL_Renderer *renderer_create(SDL_Window *win,int requested,int *active,int *fallback){
 *active=RENDERER_SOFTWARE;*fallback=0;
 if(requested==RENDERER_HARDWARE){
  int count=p_SDL_GetNumRenderDrivers();
  for(int pass=0;pass<2;pass++)for(int i=0;i<count;i++){
   SDL_RendererInfo driver={0},actual={0};
   if(p_SDL_GetRenderDriverInfo(i,&driver)||!renderer_gl_candidate(driver.name)||strcmp(driver.name,pass?"opengles2":"opengl")||!(driver.flags&SDL_RENDERER_ACCELERATED))continue;
   SDL_Renderer *r=p_SDL_CreateRenderer(win,i,SDL_RENDERER_ACCELERATED);
   if(!r)continue;
   /* Clear makes SDL's GL context current before asking the actual driver. */
   const unsigned char *(*get_string)(unsigned)=NULL;
   if(!p_SDL_GetRendererInfo(r,&actual)&&renderer_gl_candidate(actual.name)&&(actual.flags&SDL_RENDERER_ACCELERATED)&&!p_SDL_RenderClear(r)){
    *(void **)(&get_string)=p_SDL_GL_GetProcAddress("glGetString");
    const char *device=get_string?(const char *)get_string(0x1F01u):NULL; /* GL_RENDERER */
    if(renderer_gl_candidate_device(device)){
     const char *version=(const char *)get_string(0x1F02u); /* GL_VERSION */
     const char *vendor=(const char *)get_string(0x1F00u); /* GL_VENDOR */
     fprintf(stderr,"Renderer: Hardware (%s; %s; OpenGL presentation)\n",actual.name,device);
     fprintf(stderr,"OpenGL driver: %s; version: %s\n",vendor?vendor:"unknown",version?version:"unknown");
     *active=RENDERER_HARDWARE;return r;
    }
    fprintf(stderr,"OpenGL renderer rejected: %s\n",device?device:"no GL renderer string");
   }
   p_SDL_DestroyRenderer(r);
  }
  *fallback=1;
  fprintf(stderr,"Hardware OpenGL unavailable; falling back to Software.\n");
 }
 /* Explicit software driver rather than the default accelerated SDL path. */
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){
  SDL_RendererInfo d={0},a={0};
  if(p_SDL_GetRenderDriverInfo(i,&d)||!d.name||strcmp(d.name,"software"))continue;
  SDL_Renderer *r=p_SDL_CreateRenderer(win,i,SDL_RENDERER_SOFTWARE);
  if(!r)continue;
  if(!p_SDL_GetRendererInfo(r,&a)&&(a.flags&SDL_RENDERER_SOFTWARE)&&a.name&&!strcmp(a.name,"software")){fprintf(stderr,"Renderer: Software\n");return r;}
  p_SDL_DestroyRenderer(r);
 }
 return NULL;
}
#endif
