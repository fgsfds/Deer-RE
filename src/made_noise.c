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
int made_noise(short snum) { struct player *p; p=&players[snum]; p->noise=1;p->noise_x=p->posx;p->noise_y=p->posy;return 1; }
