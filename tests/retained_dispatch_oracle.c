/* Test-only adapter. Real retained stack switching, all renderer/angle/diagnostic
 * boundaries logged; no claim that the intercepted functions rendered. */
#define aot_dispatch unused_raw_dispatch_adapter
#include "retained_oracle.c"
#undef aot_dispatch
#include <assert.h>
uint32_t dispatch_trace[16][10],dispatch_count,dispatch_angle;
int aot_dispatch(H*h){
 unsigned n=0;
 switch(h->pc){case 0x8002bae4:case 0x8002d760:n=4;break;case 0x8002cd68:case 0x8002e0ac:n=3;break;case 0x8002bfc0:case 0x8002b32c:case 0x8002c768:case 0x800285b4:case 0x8009d5b4:n=2;break;default:return OFN(aot_dispatch,int(*)(H*))(h);}
 assert(dispatch_count<16);uint32_t*t=dispatch_trace[dispatch_count++];t[0]=h->pc;t[1]=h->r[31];t[2]=h->r[29];for(unsigned i=0;i<n;i++)t[3+i]=h->r[4+i];t[7]=readmem(h,h->r[16]+8,4);t[8]=readmem(h,h->r[16]+0x18,2);t[9]=readmem(h,readmem(h,h->r[28]+0x1534,4),2);
 h->r[2]=h->pc==0x8009d5b4?dispatch_angle:0x12345678;h->pc=h->r[31];return 1;
}
