/*
 * Adapted from NBlood/Redneck-Rampage-RE game8.c, main loop.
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
extern const char log_opened[],source_name[],blank_text_line[],title_text[],title_display[],copyright_text[],rights_text[],low_memory_error[],newlines[],group_file_name[],uart_1[],uart_2[],uart_3[],uart_4[],uart_5[],uart_6[],uart_7[],multi_slot_text[],single_slot_text[],slot_error_text[],loading_text[],vesa_error_text[],quit_message[],screenshot_name[];
extern char sixteen[],todd[],trees[],board_filename[];
extern int multimode,music_device,m_level_number,m_volume_number,m_monsters_off,m_player_skill;
extern char eightytwofifty,warp_on,players_when_started,vidoption,wait_abort;
extern volatile char key_status[256];
#define escape_pressed key_status[1]
extern short last_level,numplayers,myconnectindex,view_player,probe_y;
extern int joystick_enabled,screen_mode,screen_width,screen_height,xdim,ydim;
extern int record_state,screen_size,level_number;
extern char show_help,ready_to_send,end_of_game,debug_on;
#define screenshot_pressed key_status[88]
extern volatile int totalclock;
extern int old_totalclock;
struct player { char gap0[0x53c];char gm;char tail[0xe6]; };
extern struct player players[16];
unsigned strlen(const char *);
#pragma intrinsic(strlen)
void set_video_mode(int);
#pragma aux set_video_mode = "int 10h" parm [eax] modify exact [eax];
void debug_fill(void *,int,unsigned,const char *,int,int);
#pragma aux debug_fill modify exact [eax ebx edx]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax]
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax]
int check_hunt_startup(void);
#pragma aux check_hunt_startup modify exact [eax]
void initialize_hunt(void);
#pragma aux initialize_hunt modify exact [eax]
void open_log(void);
#pragma aux open_log modify exact [eax]
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void select_config(void);
#pragma aux select_config modify exact [eax]
void read_setup(void);
#pragma aux read_setup modify exact [eax]
void write_text_screen(short,short,char *,char);
#pragma aux write_text_screen modify exact [eax ebx ecx edx]
int available_heap(void);
#pragma aux available_heap modify exact [eax]
int puts(const char *);
#pragma aux puts modify exact [eax]
void exit(int);
#pragma aux exit modify exact [eax]
int init_group_file(const char *);
#pragma aux init_group_file modify exact [eax]
void set_game_defaults(int,char **);
#pragma aux set_game_defaults modify exact [eax]
void shutdown(void);
#pragma aux shutdown modify exact [eax]
void register_shutdown(void (*)(void));
#pragma aux register_shutdown modify exact [eax]
void startup(void);
#pragma aux startup modify exact [eax]
int key_waiting(void);
#pragma aux key_waiting modify exact [eax]
void send_logon(void);
#pragma aux send_logon modify exact [eax]
void get_names(void);
#pragma aux get_names modify exact [eax]
void center_joystick(void (*)(void),void (*)(void),void (*)(void),void (*)(void),void (*)(void));
#pragma aux center_joystick modify exact [eax]
void center_center(void);
void upper_left(void);
void lower_right(void);
void center_throttle(void);
void center_rudder(void);
int load_player(signed char);
#pragma aux load_player modify exact [eax]
int set_game_mode(int,int,int);
#pragma aux set_game_mode modify exact [eax]
void generate_sprite_remaps(void);
#pragma aux generate_sprite_remaps modify exact [eax]
void startup_cdrom(void);
#pragma aux startup_cdrom modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void do_intro(void);
#pragma aux do_intro modify exact [eax]
void stop_all_sounds(void);
#pragma aux stop_all_sounds modify exact [eax]
void clear_sound_locks(void);
#pragma aux clear_sound_locks modify exact [eax]
void prepare_hunt_round(void);
#pragma aux prepare_hunt_round modify exact [eax]
void new_game(char,char,char);
#pragma aux new_game modify exact [eax]
void enter_level(char);
#pragma aux enter_level modify exact [eax]
void resize_view(void);
#pragma aux resize_view modify exact [eax]
int playback(void);
#pragma aux playback modify exact [eax]
char move_loop(void);
#pragma aux move_loop modify exact [eax]
void close_demo_write(void);
#pragma aux close_demo_write modify exact [eax]
void show_bonus(char);
#pragma aux show_bonus modify exact [eax]
void show_bonus_single(char);
#pragma aux show_bonus_single modify exact [eax]
void change_menu(short);
#pragma aux change_menu modify exact [eax]
void display_rooms(short,int);
#pragma aux display_rooms modify exact [eax]
void draw_screen_overlays(int);
#pragma aux draw_screen_overlays modify exact [eax]
void hunt_frame(void);
#pragma aux hunt_frame modify exact [eax]
void draw_locked_cache_entries(void);
#pragma aux draw_locked_cache_entries modify exact [eax]
void screenshot(const char *,int);
#pragma aux screenshot modify exact [eax]
void set_player_quote(short,struct player *);
#pragma aux set_player_quote modify exact [eax]
void check_sync(void);
#pragma aux check_sync modify exact [eax]
void next_page(void);
#pragma aux next_page modify exact [eax]
#define minimum(a,b) ((a)<(b)?(a):(b))
#define maximum(a,b) ((a)>(b)?(a):(b))
/* Preserve argv in ESI; this ABI constraint emits no instructions. */
char **keep_si(char **);
#pragma aux keep_si = parm nomemory [esi] value [esi] modify exact [];
void main(int argc,char **argv)
{
 int i,var_10,k,l;
 argv=keep_si(argv);
 if(!check_hunt_startup()) exit(0);
 initialize_hunt();open_log();print_notice(log_opened);
 todd[0]='T';sixteen[0]='D';trees[0]='I';
 select_config();read_setup();debug_fill(board_filename,0,128,source_name,127,128);
 set_video_mode(3);
 write_text_screen(0,0,(char *)blank_text_line,111);
 write_text_screen(40-(strlen(title_text)>>1)-3,0,(char *)title_display,111);
 multimode=1;write_text_screen(0,1,(char *)copyright_text,111);
 write_text_screen(0,2,(char *)rights_text,111);
 l=available_heap();if(l<2842000) {puts(low_memory_error);exit(0);}
 debug_line((unsigned)source_name,152);printf(newlines);
 init_group_file(group_file_name);set_game_defaults(argc,argv);
 register_shutdown(shutdown);startup();
 if(eightytwofifty && numplayers>1 && music_device!=13) {
  puts(uart_1);puts(uart_2);puts(uart_3);puts(uart_4);puts(uart_5);puts(uart_6);puts(uart_7);
  while(!key_waiting()) {}
 }
 if(numplayers>1) {multimode=numplayers;send_logon();}
 else if(board_filename[0]) {m_level_number=7;m_volume_number=0;warp_on=1;}
 get_names();
 if(multimode>1) {
  players_when_started=multimode;
  if(warp_on==0) {m_monsters_off=1;m_player_skill=0;}
 }
 last_level=-1;
 if(joystick_enabled) center_joystick(center_center,upper_left,lower_right,center_throttle,center_rudder);
 if(warp_on>1) {
  if(numplayers>1) {
   debug_line((unsigned)source_name,198);printf(multi_slot_text,warp_on-2);
   var_10=load_player(-warp_on+1);
  } else {
   debug_line((unsigned)source_name,202);printf(single_slot_text,warp_on-2);
   var_10=load_player(warp_on-2);
  }
  if(var_10==-1) {debug_line((unsigned)source_name,206);printf(slot_error_text,warp_on-2);warp_on=0;}
 }
 puts(loading_text);
 if(set_game_mode(screen_mode,screen_width,screen_height)<0) {
  debug_line((unsigned)source_name,213);printf(vesa_error_text,xdim,ydim);
  vidoption=screen_mode=2;set_game_mode(screen_mode,screen_width,screen_height);
 }
 generate_sprite_remaps();if(numplayers<2) startup_cdrom();
 if(escape_pressed) game_exit(quit_message);
 do_intro();
restart:
 stop_all_sounds();clear_sound_locks();prepare_hunt_round();
 if(warp_on==1) {new_game(m_volume_number,m_level_number,m_player_skill);enter_level(4);}
 else resize_view();
 if(warp_on==0 && playback()) goto restart;
 warp_on=0;if(wait_abort) goto restart;
 while(!(players[myconnectindex].gm&128)) {
  if(record_state==2 || multimode>1 || (show_help==0 && (players[myconnectindex].gm&1)!=1))
   if(players[myconnectindex].gm&4) if(move_loop()) continue;
  if((players[myconnectindex].gm&8) || (players[myconnectindex].gm&32)) {
   if(players[myconnectindex].gm&8) {
    close_demo_write();ready_to_send=0;i=screen_size;screen_size=0;resize_view();screen_size=i;
    if(players_when_started>1 || numplayers>1) show_bonus(0);else show_bonus_single(0);
    if(end_of_game) {
     end_of_game=0;
     if(multimode<2) {players[myconnectindex].gm=1;change_menu(0);probe_y=0;goto restart;}
     else {m_level_number=0;level_number=0;}
    }
   }
   if(numplayers>1) players[myconnectindex].gm=4;
   enter_level(players[myconnectindex].gm);continue;
  }
  if((show_help==0 && multimode<2 && !(players[myconnectindex].gm&1)) || multimode>1 || record_state==2)
   i=minimum(maximum((totalclock-old_totalclock)*16384,0),65536);
  else i=65536;
  display_rooms(view_player,i);draw_screen_overlays(i);hunt_frame();
  if(players[myconnectindex].gm&2) goto restart;
  if(debug_on) draw_locked_cache_entries();
  if(screenshot_pressed) {screenshot_pressed=0;screenshot(screenshot_name,0);set_player_quote(103,&players[myconnectindex]);}
  check_sync();next_page();
 }
 game_exit(quit_message);
}
