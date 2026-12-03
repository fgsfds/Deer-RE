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
int upper_character(int);
#pragma aux upper_character modify exact [eax]
int draw_small_uppercase_text_with_flags(int x,int y,char *t,char shade,char pal,char flags)
{
    short ac;
    while(*t) {
        *t=upper_character(*t);
        if(*t==32) {x+=5;t++;continue;}
        else ac=*t-'!'+718;
        rotate_sprite(x<<16,y<<16,32768L,0,ac,shade,pal,flags,0,0,screen_width-1,screen_height-1);
        x+=4;t++;
    }
    return x;
}
