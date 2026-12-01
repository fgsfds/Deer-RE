/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef2.c, actor movement.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/gamedef2.c
 */
struct sprite {
    int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;
    unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;
    short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;
};
extern const char dodge_trace[];
void trace_sprite(struct sprite *,const char *);
#pragma aux trace_sprite modify exact [eax]
unsigned short game_random(void);
#pragma aux game_random modify exact [eax]
char dodge(struct sprite *s) {
    trace_sprite(s,dodge_trace);
    s->ang+=((game_random()&255)-127)*2;
    s->ang&=2047;
    return 0;
}
