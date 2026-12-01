/*
 * Adapted from NBlood/Redneck-Rampage-RE noise.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/noise.c
 */
struct player { char prefix[532]; int posx,posy; char gap[106]; int noise_x,noise_y; short noise; int radius; char tail[911]; };
extern struct player players[16];
struct sprite { int x,y; char prefix[9]; unsigned char pal; char tail[26]; };
extern struct sprite sprites[4096];
int wake_up(short i,short snum) {
    struct player *p;int radius;p=&players[snum];
    if(!p->noise) return 0;
    if(sprites[i].pal==30 || sprites[i].pal==32 || sprites[i].pal==33 || sprites[i].pal==8) return 0;
    radius=p->radius;
    if(sprites[i].x>p->noise_x-radius && sprites[i].x<p->noise_x+radius && sprites[i].y>p->noise_y-radius && sprites[i].y<p->noise_y+radius) return 1;
    return 0;
}
