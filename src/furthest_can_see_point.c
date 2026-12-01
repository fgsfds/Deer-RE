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
extern struct sprite sprites[4096];
extern int *g_t,multimode,player_skill;
extern short sintable[2048];
int krand(void);
#pragma aux krand modify exact [eax]
void hitscan(int,int,int,short,int,int,int,short *,short *,short *,int *,int *,int *,unsigned);
#pragma aux hitscan modify exact [eax ebx ecx edx]
int can_see(int,int,int,short,int,int,int,short);
#pragma aux can_see modify exact [eax ebx ecx edx]
/* Upstream PRAGMAS.H absolute value kernel; counted as inline assembly. */
int actor_abs(int);
#pragma aux actor_abs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
short furthest_can_see_point(short i,struct sprite *ts,int *dax,int *day) {
    short j,hitsect,hitwall,hitspr,angincs,tempang;
    int hx,hy,hz,d,da;
    struct sprite *s=&sprites[i];
    if(g_t[0]&63) return -1;
    if(multimode<2 && player_skill<3) angincs=1024;
    else angincs=2048/(1+(krand()&1));
    for(j=ts->ang;j<2048+ts->ang;j+=angincs-(krand()&511)) {
        hitscan(ts->x,ts->y,ts->z-4096,ts->sectnum,sintable[(j+512)&2047],sintable[j&2047],16384-(krand()&32767),&hitsect,&hitwall,&hitspr,&hx,&hy,&hz,0x1000040);
        d=actor_abs(hx-ts->x)+actor_abs(hy-ts->y);
        da=actor_abs(hx-s->x)+actor_abs(hy-s->y);
        if(d<da) if(can_see(hx,hy,hz,hitsect,s->x,s->y,s->z-4096,s->sectnum)) {
            *dax=hx;
            *day=hy;
            return hitsect;
        }
    }
    return -1;
}
