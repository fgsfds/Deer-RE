/*
 * Adapted from NBlood/Redneck-Rampage-RE game1.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game1.c
 */
extern short tile_width[4096];
extern int screen_width,screen_height;
void rotate_sprite(int,int,int,short,short,char,unsigned char,unsigned char,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
extern void *timer_handle;
void remove_timer(void *);
#pragma aux remove_timer modify exact [eax ebx edx]
void stop_timer(void);
#pragma aux stop_timer modify exact [eax]
void stop_game_timer(void)
{
    if(timer_handle) remove_timer(timer_handle);
    timer_handle=0;stop_timer();
}
