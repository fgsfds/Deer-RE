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
extern const char text_screen_file[];
extern char load_from_group_only;
int open_game_file(const char *,char);
#pragma aux open_game_file modify exact [eax ebx edx]
int read_game_file(int,void *,int);
#pragma aux read_game_file modify exact [eax ebx edx]
void close_game_file(int);
#pragma aux close_game_file modify exact [eax]
void binscreen(void)
{
    long file;file=open_game_file(text_screen_file,load_from_group_only);
    if(file==-1) return;
    read_game_file(file,(char *)0xb8000,4000);close_game_file(file);
}
