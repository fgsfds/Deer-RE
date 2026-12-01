/*
 * Adapted from NBlood/Redneck-Rampage-RE game3.c and PRAGMAS.H, view helpers.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle, Ken Silverman.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game3.c
 * Fixed-point reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/PRAGMAS.H
 */
extern int screen_height,coop,multimode,screen_size,record_state;
extern char ready_to_send;
void flush_perms(void);
#pragma aux flush_perms modify exact [eax]
void draw_background_content(void);
#pragma aux draw_background_content modify exact [eax]
int scale_background(int,int,int);
#pragma aux scale_background = "imul edx" "idiv ecx" parm nomemory [eax] [edx] [ecx] value [eax] modify exact [eax edx];
void draw_background(void)
{
    int y1,y2;
    flush_perms();y1=0;y2=screen_height;
    if(ready_to_send || record_state==2) {
        if(coop!=1) {
            if(multimode>1) y1+=scale_background(screen_height,8,200);
            if(multimode>4) y1+=scale_background(screen_height,8,200);
        }
        if(screen_size>=8) y2=scale_background(screen_height,166,200);
    }
    draw_background_content();
}
