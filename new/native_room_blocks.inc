/* R122: native first-visit room tile/strip construction and traversal.
 * Independently reconstructed from authenticated Japanese instructions and
 * R103 staged geometry. Preserve scratchpad stores and block boundaries. */
#define ROOM_S 0x1f800000u
static const unsigned room_n[]={76,41,41,41,41,10,10,10,10,10,10,15,5,13,6,6,6,1,4,8,6};
static uint64_t room_hits[21];
void native_room_stats(uint64_t counts[21]){memcpy(counts,room_hits,sizeof room_hits);}
static void room_store(H*h,uint32_t pc,uint32_t a,uint32_t v,unsigned n){h->at=pc;wr(h,a,v,n);}
static uint32_t room_word(H*h,unsigned off){return rd(h,ROOM_S+off,4);}
static void room_pair(H*h,uint32_t pc,unsigned off,uint32_t v){room_store(h,pc,ROOM_S+off,v,4);}
static int native_room_tile(H*h,uint32_t *next){
 uint32_t*r=h->r,s=ROOM_S,p=r[22],q=r[16],gp=r[28]+0x1550;
 /* Original fixed scratchpad destinations, excluding aliases with grid. */
 if(p!=s+0x94||q!=s+0xb4||!ram(gp,4,4))return 0;
 uint32_t x0=room_word(h,0x58),z0=room_word(h,0x5c),x2=room_word(h,0x68),z2=room_word(h,0x6c);
 room_pair(h,0x80031270,0x50,x0);room_pair(h,0x80031278,0x54,z0);room_pair(h,0x80031290,0x60,x2);room_pair(h,0x80031298,0x64,z2);
 uint32_t x1=x0+room_word(h,0x70),z1=z0+room_word(h,0x74),x3=x2+room_word(h,0x78),z3=z2+room_word(h,0x7c);
 r[10]=(uint32_t)(int32_t)(int16_t)(x0>>16);r[7]=x1>>16;r[8]=x3>>16;r[6]=z1>>16;
 room_pair(h,0x800312e4,0x58,x1);room_pair(h,0x800312f4,0x68,x3);room_pair(h,0x80031310,0x5c,z1);room_pair(h,0x80031320,0x6c,z3);
 r[9]=(uint32_t)(int32_t)(int16_t)(z0>>16);r[4]=x2>>16;r[5]=z2>>16;r[3]=z3>>16;
 const uint32_t v[]={r[10],r[9],r[7],r[6],r[4],r[5],r[8],r[3]};
 const unsigned off[]={0,4,8,12,16,20,24,28};
 const uint32_t sites[]={0x80031324,0x80031348,0x80031350,0x80031358,0x80031360,0x80031368,0x80031370,0x80031380};
 for(unsigned i=0;i<8;i++){room_store(h,sites[i],p+off[i],v[i],2);room_store(h,sites[i]+(i==7?8:4),q+off[i],v[i],2);}
 r[1]=s;r[2]=rd(h,gp,4);*next=(int32_t)r[2]<0?0x800313e0:0x8003138c;return 1;
}
static int native_room_strip(H*h,uint32_t pc,uint32_t *next){
 uint32_t*r=h->r,s=ROOM_S,p=r[16];if(p!=s+0xd4)return 0;
 uint32_t x=room_word(h,0x28),z=room_word(h,0x2c),nx=x+room_word(h,0x40),nz=z+room_word(h,0x44);
 room_pair(h,pc+20,0x20,x);room_pair(h,pc+28,0x24,z);room_pair(h,pc+76,0x28,nx);room_pair(h,pc+108,0x2c,nz);
 r[4]=(uint32_t)(int32_t)(int16_t)(x>>16);r[3]=(uint32_t)(int32_t)(int16_t)(z>>16);r[5]=nx>>16;r[6]=nz>>16;
 const unsigned off[]={0,16,8,24,12,28,4,20};const unsigned slots[]={116,120,124,128,132,136,144,148};
 const uint32_t val[]={r[4],r[4],r[5],r[5],r[6],r[6],r[3],r[3]};
 for(unsigned i=0;i<8;i++)room_store(h,pc+slots[i],p+off[i],val[i],2);
 r[1]=s;r[2]=r[3]+720;*next=pc+((int32_t)r[3]<=0?188:164);return 1;
}
static int native_room_block(H*h,unsigned k){
 if(h->limit-h->steps<room_n[k])return 0;
 static int enabled=-1;if(enabled<0){const char*a=getenv("HYBRID_NATIVE_GEOMETRY"),*b=getenv("HYBRID_NATIVE_ROOM");enabled=(!a||strcmp(a,"0"))&&(!b||strcmp(b,"0"));}if(!enabled)return 0;
 uint32_t*r=h->r,s=ROOM_S,pc=h->pc,next=pc+4*room_n[k],p;
 if(k==0){if(!native_room_tile(h,&next))return 0;}
 else if(k<=4){if(!native_room_strip(h,pc,&next))return 0;}
 else if(k<=10){static const uint32_t back[]={0x8003125c,0x80030f58,0x8003183c,0x80031a0c,0x80031c58,0x80031e50};unsigned off=k==6?0x124:0x120,lim=k==5?0x134:k==6?0x138:0x108;r[3]=room_word(h,lim);r[2]=room_word(h,off)+1;r[1]=s;room_pair(h,pc+24,off,r[2]);r[2]=r[2]<r[3];if(r[2])next=back[k-5];}
 else switch(k){
 case 11:r[19]+=4;r[17]++;r[3]=room_word(h,0x130)>>1;r[1]=s;room_pair(h,pc+36,0x12c,room_word(h,0x12c)>>1);room_pair(h,pc+48,0x130,r[3]);r[2]=(int32_t)r[17]<4;r[20]+=4;if(r[2])next=0x800314f0;break;
 case 12:r[2]=room_word(h,0x12c);if(!r[2])next=0x80031ff0;break;
 case 13:r[17]=0;r[21]=s;r[30]=0x8009e5b8;r[23]=0x80101d90;r[16]=s+0xd4;r[2]=r[19]=0x8008a3f0;r[20]=r[19]+4;break;
 case 14:r[2]=room_word(h,0x12c)&0x11;r[15]=0;if(!r[2])next=0x80031f48;break;
 case 15:r[2]=room_word(h,0x134);r[1]=s;room_pair(h,pc+12,0x120,0);if(!r[2])next=0x80031480;break;
 case 16:p=r[28]+0x154c;if(!guest(r[5]+4,2,2)||!ram(p,4,4))return 0;r[3]=(uint32_t)(int32_t)(int16_t)rd(h,r[5]+4,2);r[2]=(int32_t)r[3]<(int32_t)rd(h,p,4);if(!r[2])next=0x8003083c;break;
 case 17:p=r[28]+0x154c;if(!writable(p,4))return 0;room_store(h,pc,p,r[3],4);break;
 case 18:r[17]++;r[2]=(int32_t)r[17]<4;r[5]+=8;if(r[2])next=0x80030820;break;
 case 19:r[3]=rd(h,0x8009e860,4);r[2]=rd(h,0x8009e888,4)<r[3];if(!r[2])next=0x80032018;break;
 case 20:if(!guest(r[29]+88,4,4))return 0;p=rd(h,r[29]+88,4);if(!guest(p,1,1))return 0;r[15]=p;r[2]=(uint32_t)(int32_t)(int8_t)rd(h,p,1);if(!r[2])next=0x80030bb8;break;
 default:return 0;
 }
 finish(h,room_n[k],pc+4*(room_n[k]-1),next);room_hits[k]++;return 1;
}
#undef ROOM_S
