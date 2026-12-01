/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern volatile int clock;
extern int screen_width,screen_height;
struct menu_actor {int state,x,offset,scale_delta;short angle,tile;int step_clock,dormant_clock,active_clock,trigger_clock,event;};
extern struct menu_actor menu_actor;
int random_ambient_call(void);
#pragma aux random_ambient_call modify exact [eax]
int game_random(void);
#pragma aux game_random modify exact [eax]
void rotate_sprite(int,int,int,int,int,int,int,int,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
int value_dx(int);
#pragma aux value_dx = parm nomemory [edx] value [edx] modify exact [edx];
int offset_bx(int);
#pragma aux offset_bx = parm nomemory [ebx] value [ebx] modify exact [ebx];
int zero_bx(int);
#pragma aux zero_bx = parm nomemory [ebx] value [ebx] modify exact [ebx];
int hold_bx(int);
#pragma aux hold_bx = parm nomemory [ebx] value [ebx] modify exact [ebx];
int next_di(int);
#pragma aux next_di = parm nomemory [edi] value [edi] modify exact [edi];
int delta_ax(int);
#pragma aux delta_ax = parm nomemory [eax] value [eax] modify exact [];
int zero_si(int);
#pragma aux zero_si = parm nomemory [esi] value [esi] modify exact [esi];
int one_di(int);
#pragma aux one_di = parm nomemory [edi] value [edi] modify exact [edi];
int offset_cx(int);
#pragma aux offset_cx = parm nomemory [ecx] value [ecx] modify exact [ecx];
/* Four-state menu sprite animation reacts to the ambient-call result.
 * Empty ABI identities preserve the original integer/register lifetimes.
 * Two guards retain independent draw setup and decrement/store ordering. */
void draw_menu_options(void) {
 if(random_ambient_call() && !menu_actor.trigger_clock) menu_actor.trigger_clock=clock;
 {int hold=hold_bx(menu_actor.trigger_clock);if(hold && value_dx(clock)-hold>40) {menu_actor.trigger_clock=zero_si(0);menu_actor.event=one_di(1);}}
 switch(menu_actor.state) {
 case 0:
  if(value_dx(clock)-menu_actor.dormant_clock<240 || !menu_actor.event || (game_random()&63)>=32) break;
  menu_actor.state=1;
  menu_actor.x=160-(value_dx(value_dx(game_random())&255)-128);
  menu_actor.angle=value_dx(((value_dx(game_random())&127)+1984)&2047);
  menu_actor.scale_delta=(value_dx(game_random())&4095)-4090;
  menu_actor.tile=value_dx((value_dx(game_random())&15)+896);
  break;
 case 1:
  {int off=offset_bx(menu_actor.offset);if(off<54) {
   if(value_dx(clock)-menu_actor.step_clock>2) {menu_actor.step_clock=clock;menu_actor.offset=next_di(off+2);}
  } else {menu_actor.state=2;menu_actor.active_clock=clock;}}
  rotate_sprite(menu_actor.x<<16,(240-menu_actor.offset)<<16,32768-delta_ax(menu_actor.scale_delta),menu_actor.angle,menu_actor.tile,0,0,10,0,0,screen_width-1,screen_height-1);
  break;
 case 2:
  if(menu_actor.event==1) {if((game_random()&63)>32) menu_actor.tile--;else menu_actor.tile++;}
  else if((game_random()&127)==48 && value_dx(clock)-menu_actor.active_clock>240) menu_actor.state=3;
  if(menu_actor.tile<896) menu_actor.tile=911;
  if(menu_actor.tile>911) menu_actor.tile=896;
  rotate_sprite(menu_actor.x<<16,(240-menu_actor.offset)<<16,32768-menu_actor.scale_delta,menu_actor.angle,menu_actor.tile,0,0,10,0,0,screen_width-1,screen_height-1);
  if(value_dx(clock)-menu_actor.active_clock>960) menu_actor.state=3;
  break;
 case 3:
  if(menu_actor.offset>0) {
   if(value_dx(clock)-menu_actor.step_clock>2) {menu_actor.step_clock=clock;menu_actor.offset=offset_cx(menu_actor.offset)-2;}
   rotate_sprite(menu_actor.x<<16,(240-menu_actor.offset)<<16,32768-menu_actor.scale_delta,menu_actor.angle,menu_actor.tile,0,0,10,0,0,screen_width-1,screen_height-1);
  } else {menu_actor.dormant_clock=clock;menu_actor.state=value_dx(0);}
  break;
 }
 menu_actor.event=zero_bx(0);
}
