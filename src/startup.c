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
extern const char art_header_text[],art_filename[],multiplayer_text[],music_init_text[],sound_init_text[];
extern char controller_type,networkmode;
extern int command_sound_off,command_music_off,sound_toggle,music_toggle,mmx_overlay;
extern char engine_palette[],player_ready[16];
extern short tilesizx[9216],tilesizy[9216],numplayers,myconnectindex;
struct player { char gap0[0x55a];char aim_mode;char gap55b[0x12];char *palette;char tail[0xb2]; };
extern struct player players[16];
void keyboard_startup(void);
#pragma aux keyboard_startup modify exact [eax]
void init_game_pointers(void);
#pragma aux init_game_pointers modify exact [eax]
int get_time(void);
void control_startup(int,int (*)(void),int);
#pragma aux control_startup modify exact [eax ebx edx]
void init_engine(void);
#pragma aux init_engine modify exact [eax]
void start_game_timer(void);
#pragma aux start_game_timer modify exact [eax]
int puts(const char *);
#pragma aux puts modify exact [eax]
void load_pics(const char *);
#pragma aux load_pics modify exact [eax]
void initialize_trophies(void);
#pragma aux initialize_trophies modify exact [eax]
void init_multiplayers(int,int,int);
#pragma aux init_multiplayers modify exact [eax]
void setup_game_buttons(void);
#pragma aux setup_game_buttons modify exact [eax]
void music_startup(void);
#pragma aux music_startup modify exact [eax]
void sound_startup(void);
#pragma aux sound_startup modify exact [eax]
void startup(void) {
 int i;
 keyboard_startup();init_game_pointers();
 if(command_sound_off) sound_toggle=0;
 if(command_music_off) music_toggle=0;
 control_startup(controller_type,get_time,120);
 mmx_overlay=0;init_engine();start_game_timer();
 puts(art_header_text);load_pics(art_filename);initialize_trophies();
 tilesizx[1089]=tilesizy[1089]=0;
 for(i=0;i<16;i++) player_ready[i]=0;
 init_multiplayers(0,0,0);
 if(numplayers>1) puts(multiplayer_text);
 players[myconnectindex].palette=engine_palette;setup_game_buttons();
 if(networkmode==255) {
  if(numplayers>1 && numplayers<=4) networkmode=1;else networkmode=0;
 }
 puts(music_init_text);music_startup();puts(sound_init_text);sound_startup();
}
