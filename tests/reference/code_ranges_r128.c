#include "runtime.h"
static const uint32_t ranges[][2]={
{0x000165b4u,0x0006c900u},
{0x0006c908u,0x0006c918u},
{0x0006c920u,0x0006c9bcu},
{0x0006c9c0u,0x0006ca78u},
{0x0006ca80u,0x0006d3f8u},
{0x0006d414u,0x0006e2acu},
{0x0006e2b4u,0x0006e334u},
{0x0006e33cu,0x0006e448u},
{0x0006e44cu,0x0006e698u},
{0x0006e69cu,0x0006e6c0u},
{0x0006e6ccu,0x0006e894u},
{0x0006e89cu,0x0006ee34u},
{0x0006ee6cu,0x00084cc8u},
{0x00084cd0u,0x00084ce0u},
{0x00084ce8u,0x00085858u},
{0x0009d5b4u,0x0009d9c4u},
{0x0009d9d0u,0x0009e3ecu},
};
int code_overlap(uint32_t p,unsigned n){size_t lo=0,hi=sizeof ranges/sizeof ranges[0];while(lo<hi){size_t m=lo+(hi-lo)/2;if(ranges[m][1]<=p)lo=m+1;else hi=m;}return lo<sizeof ranges/sizeof ranges[0]&&p+n>ranges[lo][0];}
