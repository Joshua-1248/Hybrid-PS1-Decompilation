#ifndef HYBRID_INVENTORY_CHEATS_H
#define HYBRID_INVENTORY_CHEATS_H
/* JP 5.877 native pickup dispatcher 8001e0c4, weapon table, player ECD,
 * countdown callback 80055528 and mine deployment 80026760. Host-only. */
static inline void pc_cure_tainted(H*h){writemem(h,0x80156db4u,0,4);writemem(h,0x80156db8u,0,4);}
static inline void pc_give_ammo(H*h,unsigned i){writemem(h,0x800db638u+2*i,readmem(h,0x80089c0cu+2*i,2),2);}
static inline void pc_give_weapon(H*h,unsigned i){uint32_t a=0x8008968cu+44*i;int cap=(int8_t)readmem(h,a+11,1);writemem(h,a+18,1,2);if(cap>0)writemem(h,a+9,cap,1);}
static inline void pc_give_item(H*h,unsigned i){
 if(i<=10){writemem(h,0x800dbed2u+2*i,0,2);if(i==1)writemem(h,0x8009e864u,2,4);}
 else if(i<=13)writemem(h,0x80156dc4u,readmem(h,0x80156dc4u,4)|(1u<<(i-11)),4);
 else if(i==14)writemem(h,0x800db646u,3,2);
 else if(i<=17)writemem(h,0x800dbee8u+2*(i-15),0,2);
}
static inline void pc_give_power(H*h,unsigned i){
 static const uint32_t flag[]={0x80156d9cu,0x80156dacu,0x80156d8cu,0x800ee2d4u,0x80156da0u,0,0x80156db4u};
 static const uint32_t timer[]={0x80156da4u,0x80156db0u,0x80156d90u,0x80156dc0u,0x80156da8u,0,0x80156db8u};
 static const uint32_t table[]={0x80089c1cu,0x80089c24u,0x80089c34u,0x80089c3cu,0x80089c44u,0,0x80089c2cu};
 if(i>=10)return;
 if(i==7){int hp=(int16_t)readmem(h,0x800ee318u,2),max=(int32_t)readmem(h,0x80156ddcu,4)+100;writemem(h,0x800ee318u,hp+5>max?max:hp+5,2);pc_cure_tainted(h);return;}
 if(i==8){if(readmem(h,0x80156d8cu,4)){unsigned d=readmem(h,0x8009e764u,2);if(d>3)d=0;writemem(h,0x80156d90u,readmem(h,0x80089c34u+2*d,2),4);}return;}
 if(i==9){int hp=(int16_t)readmem(h,0x800ee318u,2),max=(int32_t)readmem(h,0x80156ddcu,4)+100;int armor=(int16_t)readmem(h,0x800ee31au,2);int d=(int16_t)readmem(h,0x8009e764u,2);if(d<0||d>2)d=2;armor+=150-50*d;writemem(h,0x800ee318u,hp+100>max?max:hp+100,2);writemem(h,0x800ee31au,armor>200?200:armor,2);return;}

 int health=(int16_t)readmem(h,0x800ee318u,2),cap=(int32_t)readmem(h,0x80156ddcu,4)+100;
 if(i==5){writemem(h,0x800ee318u,health-15,2);return;}
 if(i==6&&health<cap){health+=5;writemem(h,0x800ee318u,health>cap?cap:health,2);}
 unsigned d=readmem(h,0x8009e764u,2);if(d>3)d=0;
 writemem(h,flag[i],i==3?readmem(h,flag[i],4)|0x20000000u:1u,4);
 writemem(h,timer[i],(int16_t)readmem(h,table[i]+2*d,2),4);
}
static inline void pc_give_select(H*h,unsigned command){
 if(command==GIVE_CURE){pc_cure_tainted(h);return;}
 unsigned group=command>>8,index=command&255;
 static const unsigned count[]={0,20,4,6,18,10,1,5,1};
 static const unsigned key[]={1,4,2,8};
 if(group>8||!group||!index||(index!=GIVE_ALL&&index>count[group]))return;
 unsigned start=index==GIVE_ALL?0:index-1,end=index==GIVE_ALL?count[group]:index;
 /* All powerups includes the explicitly requested harmful pickups last,
  * so an antidote does not undo the requested tainted effect. */
 if(group==GIVE_HEALTH&&index==GIVE_ALL){writemem(h,0x800ee318u,readmem(h,0x80156ddcu,4)+100,2);return;}
 if(group==GIVE_POWER&&index==GIVE_ALL){for(unsigned i=0;i<10;i++)if(i!=5&&i!=6)pc_give_power(h,i);pc_give_power(h,5);pc_give_power(h,6);return;}
 for(unsigned i=start;i<end;i++)switch(group){
 case GIVE_WEAPON:pc_give_weapon(h,i<16?i+8:i-12);break;
 case GIVE_KEY:writemem(h,0x80156e40u,readmem(h,0x80156e40u,4)|key[i],4);break;
 case GIVE_AMMO:pc_give_ammo(h,i);break;
 case GIVE_ITEM:pc_give_item(h,i);break;
 case GIVE_POWER:pc_give_power(h,i);break;
 case GIVE_MINE:if(index==GIVE_ALL)pc_give_ammo(h,6);else{unsigned n=readmem(h,0x800db644u,2),cap=readmem(h,0x80089c18u,2);if(n<cap)writemem(h,0x800db644u,n+1,2);}break;
 case GIVE_HEALTH:{int hp=(int16_t)readmem(h,0x800ee318u,2),base=(int32_t)readmem(h,0x80156ddcu,4),cap=base+100;
 if(index==GIVE_ALL||i==0)hp=cap;
 else if(i==1||i==2){if(hp<base){hp+=i==1?12:30;if(hp>base)hp=base;}}
 else if(i==3){int d=(int16_t)readmem(h,0x8009e764u,2);int add=d>=2?25:50;hp=hp<add?hp+add:2*hp;if(hp>cap)hp=cap;}
 else if(i==4){pc_give_power(h,9);break;}writemem(h,0x800ee318u,hp,2);break;}

 case GIVE_SHIELD:{int a=index==GIVE_ALL?200:(int16_t)readmem(h,0x800ee31au,2)+50;writemem(h,0x800ee31au,a>200?200:a,2);break;}
 }
}
/* R158: hide at submission and reject at collection, not deferred removal.
 * The original placement manager can recreate entities marked for deletion
 * unless the placement is consumed. Neither the slot nor placement is
 * modified here: toggling a modifier does not consume an uncollected item. */
static inline int pc_bad_pickup_filtered(H*h,uint32_t e){
 if(!(pc_extra_cheats&(PCX_REMOVE_POISON|PCX_REMOVE_TAINTED)))return 0;
 /* ECD pointer in the guest's RAM. Exclude non-pickup entities (e.g. effects
  * with a coincidentally equal field at +0x1a). */
 if(e<0x80000000u||e>0x801fffa0u||!(readmem(h,e+4,4)&32u))return 0;
 unsigned t=readmem(h,e+0x1a,2);
 return (t==42&&(pc_extra_cheats&PCX_REMOVE_POISON))||
        (t==43&&(pc_extra_cheats&PCX_REMOVE_TAINTED));
}
/* The native HUD prints 80156ebc:80156ec0 (80057c90/94).
 * Freeze the actual root-counter callback before the decrement, including
 * IRQ-context execution. Earlier counters and level initialization continue.
 * Keep the old exact decrement boundary as a defensive second entry. */
static inline int pc_freeze_countdown_hook(H*h){
 if(!(pc_extra_cheats&PCX_FREEZE_TIMER)||h->ldreg)return 0;
 if(h->pc==0x800556b4u||h->pc==0x800556ccu){h->pc=0x80055808u;return 1;}
 return 0;
}
static inline int pc_extra_cheat_hook(H*h){
 if(h->irq_active)return 0;
 if(h->pc==0x8001e0c4u||h->pc==0x8002ef20u){
  /* The original prologue consumes a pending load before using a0.
   * Commit that load when returning without executing the prologue. */
  uint32_t e=h->ldreg==4?h->ldval:h->r[4];
  if(pc_bad_pickup_filtered(h,e)){
   int collect=h->pc==0x8001e0c4u;
   tick(h,0,0,0,0);
   if(collect)h->r[2]=0; /* native pickup scan treats zero as rejected */
   h->pc=h->r[31];return 1;
  }
 }
 if(h->ldreg)return 0;
 if(pc_extra_cheats&PCX_INFINITE_MINES){
 if(h->pc==0x80026760u&&(int16_t)readmem(h,0x800db644u,2)<=0)pc_give_ammo(h,6);
 if(h->pc==0x80026778u)h->r[3]++;
 }
 return 0;
}
#endif
