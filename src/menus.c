/*
 * Adapted from NBlood/Redneck-Rampage-RE menus2.c, menu dispatcher.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/menus2.c
 */

extern int controller,mouse_present,current_menu,screen_width,screen_height;
extern volatile int totalclock;
extern int oldtotalclock,lastclock,clockstep,quittimer;
extern short buttonstat,onbar,sh,last_zero,last_fifty,probey,numplayers,myconnectindex,connecthead,screenpeek;
extern int previous_menu;
extern short previous_menu_short;
extern unsigned short selection;
extern unsigned char gametype,gamequit,ready2send;
extern unsigned char walock_menu,walock_cursor;
extern volatile unsigned char key_y,key_n,key_space;
extern short sintable[2048];
struct player_menu {short fta; char pad0[598]; unsigned char gm; char pad1[48];int ambient;char pad2[174];int choice;char tail[0x623-0x33b-4];};
extern struct player_menu players[16];
struct menu_actor {int state,x,offset,scale_delta;short angle,tile;int step_clock,dormant_clock;};
extern struct menu_actor actor;
int mouse_buttons(void);
#pragma aux mouse_buttons modify exact [eax]
void get_packets(void);
#pragma aux get_packets modify exact [eax]
void vscrn(void);
#pragma aux vscrn modify exact [eax]
void draw_menu_options(void);
#pragma aux draw_menu_options modify exact [eax]
void cmenu(int);
#pragma aux cmenu modify exact [eax]
short probe(int,int,int,int,int);
#pragma aux probe modify exact [eax]
void menu_text(int,int,int,int,const char *);
#pragma aux menu_text modify exact [eax ebx ecx edx]
void rotate_sprite(int,int,int,int,int,int,int,int,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
void flush_keyboard(void);
#pragma aux flush_keyboard modify exact [eax]
void clear_keys(void);
#pragma aux clear_keys modify exact [eax]
void new_game(char,char,char);
#pragma aux new_game modify exact [eax]
void enter_level(char);
#pragma aux enter_level modify exact [eax]
void bar(int,int,short *,short,char,short,short);
#pragma aux bar modify exact [eax ebx ecx edx]
void brightness(int,int);
#pragma aux brightness modify exact [eax ebx ecx edx]
int music_volume(void);
#pragma aux music_volume modify exact [eax]
void set_music_volume(int);
#pragma aux set_music_volume modify exact [eax]
int any_key(void);
#pragma aux any_key modify exact [eax]
void trophy_menu(void);
#pragma aux trophy_menu modify exact [eax]
void hunt_menu(int);
#pragma aux hunt_menu modify exact [eax]
void hunt_key(int);
#pragma aux hunt_key modify exact [eax]
void flush_perms(void);
#pragma aux flush_perms modify exact [eax]
void draw_text(int,int,const char *,int);
#pragma aux draw_text modify exact [eax ebx ecx edx]
void send_quit(void);
#pragma aux send_quit modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
extern const char text_2c30[];
extern const char text_2c40[];
extern const char text_2c50[];
extern const char text_2c5c[];
extern const char text_2c68[];
extern const char text_2c70[];
extern const char text_2c78[];
extern const char text_2c88[];
extern const char text_2c90[];
extern const char text_2c9c[];
extern const char text_2cac[];
extern const char text_2cbc[];
extern const char text_2ccc[];
extern const char text_2cdc[];
extern const char text_2cf0[];
extern const char text_2d00[];
extern const char text_2d10[];
extern const char text_2d20[];
extern const char text_2d30[];
extern const char text_2d38[];
extern const char text_2d40[];
extern const char text_2d54[];
extern const char text_2d60[];
extern const char text_2d6c[];
extern const char text_2d78[];
extern const char text_2d8c[];
extern const char text_2da0[];
extern const char text_2da4[];
extern const char text_2dac[];
extern const char text_2dbc[];
extern const char text_2dc4[];
extern const char text_2dc8[];
extern const char text_2dd4[];
extern const char text_2df0[];
struct user_defs
{
    char god,warp_on,cashman,eog,showallmap;
    char show_help,scrollmode,clipping;
    char user_name[16][32];
    char user_pals[16];
    char ridecule[10][40];
    char savegame[10][22];
    char pwlockout[128],rtsname[128];
    char overhead_on,last_overhead,showweapons;

    short pause_on,from_bonus;
    short camerasprite,last_camsprite;
    short last_level,secretlevel;

    long const_visibility,uw_framerate;
    long camera_time,folfvel,folavel,folx,foly,fola;
    long reccnt;

    int entered_name,screen_tilting,shadows,fta_on,executions,auto_run;
    int coords,tickrate,m_coop,coop,screen_size,lockout,crosshair;
    int wchoice[16][17],playerai;

    int respawn_monsters,respawn_items,respawn_inventory,recstat,monsters_off,brightness;
    int m_respawn_items,m_respawn_monsters,m_respawn_inventory,m_recstat,m_monsters_off,detail;
    int m_ffire,ffire,m_player_skill,m_level_number,m_volume_number,multimode;
    int player_skill,level_number,volume_number,m_marker,marker,mouseflip;

};
extern struct user_defs ud;

extern int level,setting_1,setting_2,setting_3,setting_4,setting_5,setting_6,brightness_level;
int value_ax(int);
#pragma aux value_ax = parm nomemory [eax] value [eax] modify exact [eax];
int value_bx(int);
#pragma aux value_bx = parm nomemory [ebx] value [ebx] modify exact [ebx];
int value_cx(int);
#pragma aux value_cx = parm nomemory [ecx] value [ecx] modify exact [ecx];
int value_dx(int);
#pragma aux value_dx = parm nomemory [edx] value [edx] modify exact [edx];
int value_si(int);
#pragma aux value_si = parm nomemory [esi] value [esi] modify exact [esi];
int value_di(int);
#pragma aux value_di = parm nomemory [edi] value [edi] modify exact [edi];
/* Deer retains ten menu states from the shared menus2.c structure.
 * Player offsets are relative to fta (0x8c0f4); sizeof(player_menu) is 0x623.
 * setting_1..6 bind the measured fields at bffbb, bffaf, bffc7, bffb7,
 * bffbf and bffd7. Do not infer their meanings from the upstream layout.
 * Empty register identities emit no instructions. Guarded differences retain
 * original independent setup order, frame slots and local branch encodings.
 * previous_menu is written as an int and read through its original short alias.
 */
void menus(void)
{
 short c,x;
 volatile long l;
 if(controller==1 && mouse_present) {
  if(buttonstat && !onbar) {x=mouse_buttons()<<3;if(x)buttonstat=x<<3;else buttonstat=0;}
  else buttonstat=mouse_buttons();
 }else buttonstat=0;
 if(!(players[myconnectindex].gm&1)) {walock_menu=1;return;}
 players[myconnectindex].gm&=0xef;
 players[myconnectindex].fta=0;
 x=0;
 if(numplayers>1) {get_packets();if(players[myconnectindex].gm==4)return;}
 sh=4-(sintable[(totalclock<<4)&2047]>>11);
 if(current_menu<1000 || current_menu>2999)
  if(!(current_menu>=300 && current_menu<=369))vscrn();
 switch(current_menu) {
 case 0:
  draw_menu_options();
  c=160;
  rotate_sprite(c<<16,32<<16,20480,0,1682,0,0,10,0,0,screen_width-1,screen_height-1);
  x=probe(c,84,18,6,0);
  if(x>=0) {
   if(ud.multimode>1 && x==0 && ud.recstat!=2) {last_zero=x;cmenu(600);}
   else {
    last_zero=x;
    switch(x) {
    case 0:
     if(gametype==4 && myconnectindex!=connecthead)break;
     {int a=value_ax(0),b=value_bx(0),d=value_dx(0),e=value_di(0);actor.state=a;actor.x=a;actor.offset=a;actor.scale_delta=a;actor.tile=d;actor.step_clock=e;actor.angle=value_ax(0);actor.dormant_clock=b;}
     cmenu(110);break;
    case 1:
     {int a=value_di(0),b=value_bx(0),d=value_cx(0);actor.state=a;actor.x=a;actor.offset=a;actor.scale_delta=a;actor.tile=d;actor.step_clock=a;actor.dormant_clock=a;actor.angle=value_bx(b^a);}
     cmenu(115);break;
    case 2:
     if(gametype==4 && connecthead!=myconnectindex)break;
     {int a=value_cx(0),b=value_ax(0),d=value_dx(0);actor.state=a;actor.x=a;actor.offset=a;actor.scale_delta=a;actor.step_clock=a;actor.dormant_clock=a;actor.angle=value_ax(b^a);actor.tile=value_dx(d^a);}
     cmenu(300);break;
    case 3:
     {int a=value_bx(0),d=value_dx(0);actor.state=a;actor.x=a;actor.offset=a;actor.scale_delta=a;actor.step_clock=d;actor.dormant_clock=d;{int z=value_bx(0);actor.angle=z;actor.tile=z;}}
     cmenu(200);break;
    case 4:
     {int a=value_dx(0),b=value_bx(0),d=value_ax(0);actor.state=a;actor.x=a;actor.offset=a;actor.scale_delta=a;actor.angle=d;actor.step_clock=b;actor.dormant_clock=b;actor.tile=value_dx(0);}
     cmenu(400);break;
    case 5:
     {int a=value_ax(0),b=value_cx(0),d=value_di(0);actor.state=a;actor.x=a;actor.offset=a;actor.scale_delta=a;actor.tile=d;actor.step_clock=a;actor.dormant_clock=a;actor.angle=value_cx(b^a);}
     cmenu(500);break;
    }
   }
  }else if(x==-1) {cmenu(500);flush_keyboard();}
  menu_text(c,84,0,0,text_2c30);menu_text(c,102,0,0,text_2c40);
  menu_text(c,120,0,0,text_2c50);menu_text(c,138,0,0,text_2c5c);
  menu_text(c,156,0,0,text_2c68);menu_text(c,174,0,0,text_2c70);
  break;
 case 50:
  c=160;
  x=probe(c,72,18,5,0);
  switch(x) {
  case 1:last_fifty=1;cmenu(300);break;
  case 2:last_fifty=2;flush_keyboard();cmenu(200);break;
  case 3:last_fifty=3;flush_keyboard();cmenu(400);break;
  case 4:last_fifty=4;cmenu(501);break;
  case 0:case -1:
   clear_keys();players[myconnectindex].gm&=0xfe;last_fifty=0;
   if(ud.multimode<2 && ud.recstat!=2) {ready2send=1;totalclock=oldtotalclock;lastclock=totalclock;clockstep=value_dx(65536);}
   walock_cursor=199;vscrn();break;
  }
  if(level<4) {
   menu_text(c,72,0,0,text_2c78);menu_text(c,90,0,0,text_2c50);
   menu_text(c,108,0,0,text_2c5c);menu_text(c,126,0,0,text_2c88);menu_text(c,144,0,0,text_2c90);
  }else {
   menu_text(c,72,0,0,text_2c9c);menu_text(c,90,0,0,text_2cac);
   menu_text(c,108,0,0,text_2c5c);menu_text(c,126,0,0,text_2c88);menu_text(c,144,0,0,text_2cbc);
  }
  break;
 case 110:
  c=160;
  {short a;int t,h;
   switch(selection) {
   default:case 0:t=value_ax(7098);h=value_si(7041);a=value_dx(16);break;
   case 1:t=value_ax(7099);h=value_si(7042);a=value_dx(2032);break;
   case 2:t=value_ax(7100);h=value_si(7043);a=value_dx(16);break;
   case 3:t=value_ax(7101);h=value_si(7044);a=value_dx(2032);break;
   }
   rotate_sprite(240<<16,56<<16,24576,a,t,2,0,74,0,0,screen_width-1,screen_height-1);
   rotate_sprite(240<<16,42<<16,24576,a,7104,2,0,10,0,0,screen_width-1,screen_height-1);
   rotate_sprite(20<<16,10<<16,32768,0,h,-64,0,154,0,0,screen_width-1,screen_height-1);
  }
  x=probe(c,116,18,4,0);
  if(x>=0) {
   level=value_ax(x);setting_1=0;setting_2=0;
   setting_3=0;setting_4=0;setting_5=0;
   setting_6=1;ud.multimode=1;flush_keyboard();previous_menu=value_cx(110);cmenu(125);
  }else if(x==-1) {cmenu(0);flush_keyboard();}
  if(x<0) {menu_text(c,116,0,0,text_2ccc);menu_text(c,134,0,0,text_2cdc);menu_text(c,152,0,0,text_2cf0);menu_text(c,170,0,0,text_2d00);}
  break;
 case 115:
  c=160;
  {short a;int t,h;
   switch(selection) {
   default:case 0:t=value_dx(7102);h=value_di(7045);a=value_ax(16);break;
   case 1:t=value_dx(7103);h=value_di(7046);a=value_ax(2032);break;
   }
   rotate_sprite(240<<16,56<<16,24576,a,t,2,0,74,0,0,screen_width-1,screen_height-1);
   rotate_sprite(240<<16,42<<16,24576,a,7104,2,0,10,0,0,screen_width-1,screen_height-1);
   rotate_sprite(20<<16,10<<16,32768,0,h,-64,0,154,0,0,screen_width-1,screen_height-1);
  }
  x=probe(c,116,18,2,0);
  if(x>=0) {
   setting_6=1;setting_1=0;setting_2=0;
   setting_3=0;setting_4=0;setting_5=0;
   ud.multimode=1;level=x+4;flush_keyboard();previous_menu=value_di(115);cmenu(125);
  }else if(x==-1) {cmenu(0);flush_keyboard();}
  if(x<0) {menu_text(c,116,0,0,text_2d10);menu_text(c,134,0,0,text_2d20);}
  break;
 case 125:
  c=160;
  {int t,h;
   switch(selection) {
   default:case 0:t=7124;h=7066;break;
   case 1:t=7125;h=7067;break;
   case 2:t=7126;h=7068;break;
   case 3:t=7127;h=7069;break;
   case 4:t=7128;h=7070;break;
   }
   rotate_sprite(240<<16,56<<16,32768,0,t,2,0,74,0,0,screen_width-1,screen_height-1);
   rotate_sprite(8<<16,4<<16,32768,0,h,-64,0,154,0,0,screen_width-1,screen_height-1);
  }
  x=probe(c,120,18,5,0);
  if(x>=0) {players[screenpeek].choice=x;clear_keys();new_game(0,level,1);enter_level(4);}
  else if(x==-1) {flush_keyboard();cmenu(previous_menu_short);}
  if(x<0) {menu_text(c,120,0,0,text_2d30);menu_text(c,138,0,0,text_2d38);menu_text(c,156,0,0,text_2d40);menu_text(c,174,0,0,text_2d54);menu_text(c,192,0,0,text_2d60);}
  break;
 case 200:
  menu_text(160,15,0,0,text_2c5c);
  c=40;
  onbar=(selection==0 || selection==1);
  x=probe(c+6,49,15,3,0);
  if(x==-1) {if(players[myconnectindex].gm&4){clear_keys();cmenu(50);}else cmenu(0);}
  if(!onbar && x==2 && controller==1)ud.mouseflip=1-ud.mouseflip;
  menu_text(c,46,0,0,text_2d6c);
  bar(c+207,46,(short *)&brightness_level,8,x==0,0,0);
  if(x==0)brightness(brightness_level>>2,players[myconnectindex].ambient);
  {short volume;volume=music_volume()>>10;
   menu_text(c,61,0,0,text_2d78);bar(c+207,61,&volume,4,x==1,0,0);set_music_volume(volume<<10);
  }
  menu_text(c,76,0,0,text_2d8c);
  if(ud.mouseflip)menu_text(c+200,76,0,0,text_2da0);else menu_text(c+200,76,0,0,text_2da4);
  break;
 case 300:
  if(any_key() || key_space) {
   if(players[myconnectindex].gm&4){trophy_menu();clear_keys();cmenu(50);return;}
   else {cmenu(0);return;}
  }
  if(players[myconnectindex].gm&4) {
   if(level<4) {rotate_sprite(160<<16,100<<16,65536,0,1730,0,0,10,0,0,screen_width-1,screen_height-1);hunt_key(0);hunt_menu(0);}
   else hunt_menu(2);
  }else {rotate_sprite(160<<16,100<<16,65536,0,1730,0,0,10,0,0,screen_width-1,screen_height-1);hunt_menu(1);}
  break;
 case 400:
  rotate_sprite(160<<16,100<<16,65536,0,7040,0,0,74,0,0,screen_width-1,screen_height-1);
  rotate_sprite(160<<16,100<<16,65536,0,1737,0,0,10,0,0,screen_width-1,screen_height-1);
  if(any_key() || key_space) {
   if(players[myconnectindex].gm&4){clear_keys();cmenu(50);return;}
   else {cmenu(0);return;}
  }
  flush_perms();break;
 case 500:
  draw_text(160,90,text_2dac,0);draw_text(160,100,text_2dbc,0);
  if(key_y) {
   flush_keyboard();
   if(!gamequit && numplayers>1) {
    if(players[myconnectindex].gm&4) {gamequit=1;quittimer=totalclock+120;}
    else {send_quit();game_exit(text_2dc4);}
   }else if(numplayers<2)game_exit(text_2dc4);
   if(totalclock>quittimer && gamequit==1)game_exit(text_2dc8);
  }else {
   if(probe(186,124,0,0,0)==-1 || key_n) {key_n=0;quittimer=0;cmenu(0);}
  }
  break;
 case 501:
  c=160;
  if(level<4)draw_text(160,90,text_2dd4,0);else draw_text(160,90,text_2df0,0);
  draw_text(c,100,text_2dbc,0);
  if(key_y) {flush_keyboard();players[myconnectindex].gm=2;trophy_menu();cmenu(0);}
  else if(probe(186,124,0,0,0)==-1 || key_n){clear_keys();cmenu(50);}
  break;
 }
 if((players[myconnectindex].gm&1)!=1) {vscrn();lastclock=totalclock;clockstep=value_dx(65536);}
}
