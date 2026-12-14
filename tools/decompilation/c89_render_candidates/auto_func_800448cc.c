#include "r177_packet_emitters.h"
/* Four flat line packets in top, bottom, left, right order. */
void auto_func_800448cc(CTX uint32_t x,uint32_t y,uint32_t width,uint32_t height,uint32_t r,uint32_t g,uint32_t b){
 uint32_t right=x+width,bottom=y+height;
 line(PASS x,y,right,y,r,g,b);
 line(PASS x,bottom,right,bottom,r,g,b);
 line(PASS x,y,x,bottom,r,g,b);
 line(PASS right,y,right,bottom,r,g,b);
}
