/*
 * Adapted from NBlood/Redneck-Rampage-RE game8.c, playback and prediction.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game8.c
 */
struct input { signed char avel,horz;short fvel,svel;unsigned bits; };
struct player {
 char gap0[0x214];int posx,posy,posz,horiz,ohoriz,ohorizoff;char gap22c[12];
 int oposx,oposy,oposz;char gap244[8];int posxv,posyv,poszv;char gap258[0x3c];
 short ang,oang,angvel,cursectnum;char gap29c[0x32];short horizoff;
 char gap2d0[12];short jumping_counter;char gap2de[0x18];short on_crane,i;
 char gap2fa[0x242];char gm,on_warping_sector;char gap53e[2];
 char jumping_toggle,rapid_fire_hold,on_ground;char gap543[0x17];char aim_mode;
 char gap55b[0x12];char *palette;char gap571[4];char hard_landing;char gap576[9];
 char return_to_center;char tail[0xa3];
};
extern struct player players[16];
extern short myconnectindex,connecthead,connectpoint2[16],view_player;
extern int move_fifo_end[16];
extern char ready_to_send,pub,pus,in_menu,which_demo;
extern int rec_count,multimode,rec_file,lockclock;
extern volatile int totalclock;
extern char engine_palette[],type_buf[];
extern struct input rec_sync[2520],input_fifo[256][16];
extern unsigned buttons;
extern short input_loc,last_camera_sprite,camera_sprite;
extern int camera_time,playback_status;
extern volatile char key_status[256];
extern const char screenshot_name[];
void get_packets(void);
#pragma aux get_packets modify exact [eax]
char do_move_things(void);
#pragma aux do_move_things modify exact [eax]
void flush_perms(void);
#pragma aux flush_perms modify exact [eax]
void fade_palette(int,int,int,int);
#pragma aux fade_palette modify exact [eax ebx ecx edx]
void draw_background(void);
#pragma aux draw_background modify exact [eax]
void menu(void);
#pragma aux menu modify exact [eax]
void next_page(void);
#pragma aux next_page modify exact [eax]
int key_waiting(void);
#pragma aux key_waiting modify exact [eax]
void stop_all_sounds(void);
#pragma aux stop_all_sounds modify exact [eax]
void clear_sound_locks(void);
#pragma aux clear_sound_locks modify exact [eax]
void flush_keyboard(void);
#pragma aux flush_keyboard modify exact [eax]
void nonshared_keys(void);
#pragma aux nonshared_keys modify exact [eax]
int read_demo(void *,int,int,int);
#pragma aux read_demo modify exact [eax ebx ecx edx]
void display_rooms(short,int);
#pragma aux display_rooms modify exact [eax]
void draw_screen_overlays(int);
#pragma aux draw_screen_overlays modify exact [eax]
void draw_typing_overlay(void);
#pragma aux draw_typing_overlay modify exact [eax]
struct control_info { int dx,dy,dz,dyaw,dpitch,droll; };
void get_control_input(struct control_info *);
#pragma aux get_control_input modify exact [eax]
void clear_control_button(int);
#pragma aux clear_control_button modify exact [eax]
void draw_quotes(void);
#pragma aux draw_quotes modify exact [eax]
void screenshot(const char *,int);
#pragma aux screenshot modify exact [eax]
void show_playback_status(int,int);
#pragma aux show_playback_status modify exact [eax]
void close_game_file(int);
#pragma aux close_game_file modify exact [eax]
#define minimum(a,b) ((a)<(b)?(a):(b))
#define maximum(a,b) ((a)>(b)?(a):(b))
/* Ken Silverman byte-copy helper; see BUILDLIC.TXT and upstream PRAGMAS.H. */
int copy_bytes();
#pragma aux copy_bytes =  "cmp ecx,4" "jae copy_dwords"  "test cl,1" "jz copy_words" "movsb"  "copy_words:" "shr ecx,1" "rep movsw" "jmp copy_done"  "copy_dwords:" "test edi,1" "jz copy_aligned_word" "movsb" "dec ecx"  "copy_aligned_word:" "test edi,2" "jz copy_aligned_dword" "movsw" "sub ecx,2"  "copy_aligned_dword:" "mov ebx,ecx" "shr ecx,2" "rep movsd"  "test bl,2" "jz copy_last_byte" "movsw"  "copy_last_byte:" "test bl,1" "jz copy_done" "movsb" "copy_done:"  parm [esi] [edi] [ecx] modify [ebx];
/* Retain the FIFO row index in EDI without emitting instructions. */
int keep_di(int);
#pragma aux keep_di = parm nomemory [edi] value [edi] modify exact [];
int playback(void) {
 int i,j,k,l,t;short p;char foundemo;
 if(ready_to_send) return 0;
recheck:
 in_menu=players[myconnectindex].gm&1;pub=1;pus=1;foundemo=0;flush_perms();
 if(which_demo>1) {which_demo=1;goto recheck;}
 for(t=0;t<63;t+=7) fade_palette(0,0,0,t);
 draw_background();menu();players[myconnectindex].palette=engine_palette;next_page();
 for(t=63;t>0;t-=7) fade_palette(0,0,0,t);
 rec_count=0;
 if(foundemo==0 || in_menu || key_waiting() || multimode>1) {
  stop_all_sounds();clear_sound_locks();players[myconnectindex].gm|=1;
 }
 ready_to_send=0;i=0;flush_keyboard();k=0;
 while(rec_count>0 || foundemo==0) {
  if(foundemo) while(totalclock>=lockclock+4) {
   if(i==0 || i>=2520) {
    i=0;l=minimum(rec_count,2520);read_demo(rec_sync,10*multimode,l/multimode,rec_file);
   }
   for(j=connecthead;j>=0;j=connectpoint2[j]) {
    copy_bytes(&rec_sync[i],&input_fifo[keep_di(move_fifo_end[j]&255)][j],sizeof(struct input));
    move_fifo_end[j]++;i++;rec_count--;
   }
   do_move_things();
  }
  if(foundemo==0) draw_background();
  else {
   nonshared_keys();j=minimum(maximum((totalclock-lockclock)*16384,0),65536);
   display_rooms(view_player,j);draw_screen_overlays(j);
   if(multimode>1 && players[myconnectindex].gm) get_packets();
  }
  if((players[myconnectindex].gm&1) && (players[myconnectindex].gm&8)) goto recheck;
  if(players[myconnectindex].gm&16) {
   draw_typing_overlay();if((players[myconnectindex].gm&16)!=16) players[myconnectindex].gm=1;
  } else {
   menu();if(multimode>1) {
    struct control_info noshareinfo;get_control_input(&noshareinfo);
    if((buttons>>5)&1) {
     flush_keyboard();clear_control_button(37);players[myconnectindex].gm=16;type_buf[0]=0;input_loc=0;
    }
   }
  }
  draw_quotes();
  if(last_camera_sprite!=camera_sprite) {last_camera_sprite=camera_sprite;camera_time=totalclock+240;}
  get_packets();
  if(key_status[88]) {key_status[88]=0;screenshot(screenshot_name,0);}
  next_page();
  if(playback_status==1) {show_playback_status(6,0);playback_status=0;}
  if(players[myconnectindex].gm==128 || players[myconnectindex].gm==4) {close_game_file(rec_file);return 0;}
 }
 close_game_file(rec_file);if(players[myconnectindex].gm&1) goto recheck;return 1;
}
