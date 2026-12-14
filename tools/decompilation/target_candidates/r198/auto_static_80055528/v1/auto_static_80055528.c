extern volatile int tick,subtick,pause,active,game_tick,other_tick;
extern volatile int input,accum,record_mode,record_index;
extern volatile unsigned counts[];
extern volatile int samples[][7];
extern volatile int countdown_enabled,blocked,frames,seconds,minutes,expired;
extern volatile short mode;
extern int poll_input(void);
extern void play_notice(int,int,int);
int auto_static_80055528(void){
 unsigned n; int keys;
 tick++; n=++subtick;
 if(pause || n<16)return 0; {
  if(active){game_tick++;other_tick++;}
  subtick=0; keys=poll_input(); input=keys;accum|=keys;
  if(record_mode==1 && active){int i=record_index;unsigned slot=counts[i];if(slot<6){samples[i][slot]=keys;counts[i]++;}}
  if(!record_mode)record_mode=2;
  if(active && countdown_enabled && !blocked && --frames<0){
   int sec;frames=59;sec=--seconds;
   if(mode==8){if(minutes==15 && sec==3)play_notice(4,8,1);if(minutes==10 && seconds==3)play_notice(4,7,1);if(minutes==5 && seconds==3)play_notice(4,6,1);}
   if(seconds<0){--minutes;seconds=59;if(minutes<0){expired=1;minutes=0;seconds=0;}}
  }
 }
 return 0;
}
