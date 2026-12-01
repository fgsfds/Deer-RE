/*
 * Adapted from NBlood/Redneck-Rampage-RE game2.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game2.c
 */
struct player { char prefix[666];short cursectnum;char gap[72];short fta,ftq;char tail[827]; };
extern struct player players[16];
struct sector { char prefix[29];char floorpal;char tail[10]; };
extern struct sector sectors[1024];
extern short view_player;
extern int window_x1,window_y1,window_x2,window_y2;
void rotate_sprite(int,int,int,short,short,signed char,unsigned char,unsigned char,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
extern short user_quote_time,connecthead,connectpoint2[16];
extern char *user_quote;
extern char quote_text[192][64];
extern int coop,screen_size,multimode,fta_on;
extern char pub,pus;
int draw_text(int,int,char *,char);
#pragma aux draw_text modify exact [eax ebx ecx edx]
void set_player_quote(short q,struct player *p)
{
    if(fta_on==1) {
        if(p->fta>0 && q!=115 && q!=116)
            if(p->ftq==115 || p->ftq==116) return;
        p->fta=100;
        if(p->ftq!=q) {pub=1;pus=1;p->ftq=q;}
    }
}
