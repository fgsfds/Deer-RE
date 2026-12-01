/*
 * Adapted from NBlood/Redneck-Rampage-RE game6.c/game7.c, startup helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game7.c
 */
extern const char intro_index_error[];
extern char engine_palette[];
extern short myconnectindex,view_player;
struct player { char gap0[0x55a];char aim_mode;char gap55b[0x12];char *palette;char tail[0xb2]; };
extern struct player players[16];
extern int screen_width,screen_height;
extern volatile int totalclock;
extern int notice_timeout;
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void set_view(int,int,int,int);
#pragma aux set_view modify exact [eax ebx ecx edx]
void clear_view(int);
#pragma aux clear_view modify exact [eax]
void next_page(void);
#pragma aux next_page modify exact [eax]
void flush_keyboard(void);
#pragma aux flush_keyboard modify exact [eax]
void fade_palette(int,int,int,int);
#pragma aux fade_palette modify exact [eax ebx ecx edx]
void rotate_sprite(int,int,int,short,short,signed char,unsigned char,unsigned char,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
int key_waiting(void);
#pragma aux key_waiting modify exact [eax]
void stop_all_sounds(void);
#pragma aux stop_all_sounds modify exact [eax]
void clear_sound_locks(void);
#pragma aux clear_sound_locks modify exact [eax]
void do_intro(void) {
 short i;
 if(myconnectindex<0 || view_player<0) {print_notice(intro_index_error);return;}
 players[myconnectindex].palette=engine_palette;
 set_view(0,0,screen_width,screen_height);clear_view(0);next_page();
 set_view(0,0,screen_width-1,screen_height-1);flush_keyboard();
 players[view_player].palette=engine_palette;
 for(i=0;i<63;i++) fade_palette(0,0,0,i);
 clear_view(0);
 rotate_sprite(0,0,65536,0,0x1bc2,0,0,218,0,0,screen_width-1,screen_height-1);
 next_page();for(i=63;i>0;i--) fade_palette(0,0,0,i);
 notice_timeout=totalclock+360;
 while(!key_waiting() && totalclock<notice_timeout) {}
 flush_keyboard();stop_all_sounds();clear_sound_locks();
 for(i=0;i<63;i++) fade_palette(0,0,0,i);
 clear_view(0);next_page();
 set_view(0,0,screen_width-1,screen_height-1);flush_keyboard();
 players[view_player].palette=engine_palette;
 rotate_sprite(0,0,65536,0,0x1bc3,0,0,218,0,0,screen_width-1,screen_height-1);
 next_page();for(i=63;i>0;i--) fade_palette(0,0,0,i);
 notice_timeout=totalclock+360;
 while(!key_waiting() && totalclock<notice_timeout) {}
 flush_keyboard();stop_all_sounds();clear_sound_locks();
 for(i=0;i<63;i++) fade_palette(0,0,0,i);
 clear_view(0);next_page();
}
