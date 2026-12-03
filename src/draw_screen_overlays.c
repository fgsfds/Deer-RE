/*
 * Adapted from NBlood/Redneck-Rampage-RE game3.c, screen overlays.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game3.c
 */
struct player {char prefix[0x238];int field_238,field_23c;char gap[0x2fc];unsigned char gm;char gap2[0x30];char *palette;char tail[0xb2];};
extern struct player players[16];
extern int show_tics,show_coords;
extern short view_player,local_player,paused;
extern char view_mode;
extern const char pause_text[];
void draw_player_debug(void);
void draw_tics(void);
void draw_hunt_status(void);
void display_weapon(short);
void draw_map_view(int,int,int,short);
void draw_quotes(void);
void draw_typing_overlay(void);
void draw_menu(void);
void draw_coords(int);
void draw_menu_text(int,int,int,int,const char *);
#pragma aux draw_player_debug modify exact [eax]
#pragma aux draw_tics modify exact [eax]
#pragma aux draw_hunt_status modify exact [eax]
#pragma aux display_weapon modify exact [eax]
#pragma aux draw_map_view modify exact [eax ebx ecx edx]
#pragma aux draw_quotes modify exact [eax]
#pragma aux draw_typing_overlay modify exact [eax]
#pragma aux draw_menu modify exact [eax]
#pragma aux draw_coords modify exact [eax]
#pragma aux draw_menu_text modify exact [eax ebx ecx edx]
/* Deer keeps only these overlay paths. Weapon display consumes view_player. */
void draw_screen_overlays(void) {
    struct player *p;
    if(show_tics==1) {
        draw_player_debug();
        draw_tics();
    }
    draw_hunt_status();
    p=&players[view_player];
    if(view_mode!=2) display_weapon(view_player);
    draw_map_view(p->field_238,p->field_23c,20,0x600);
    draw_quotes();
    if(players[local_player].gm&16) draw_typing_overlay();
    else draw_menu();
    if(paused==1 && !(players[local_player].gm&1)) draw_menu_text(160,100,0,0,pause_text);
    if(show_coords) draw_coords(view_player);
}
