/*
 * Adapted from NBlood/Redneck-Rampage-RE premap.c and DUKE3D.H, player and level helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/premap.c
 */
struct player { char prefix[708]; short frag,fraggedself; char tail[859]; };
extern struct player players[16];
extern short frags[16][16];
void *memset(void *,int,unsigned);
#pragma intrinsic(memset)
void clear_frags(void) {
    short i;
    for(i=0;i<16;i++) players[i].frag=players[i].fraggedself=0;
    memset(frags,0,sizeof(frags));
}
