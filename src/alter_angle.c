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
struct hit_state {
    char cgg;short picnum,ang,extra,owner,movflag,tempang,actorstayput,dispicnum,timetosleep;
    int floorz,ceilingz,lastvx,lastvy,bposx,bposy,bposz,temp_data[6];
};
struct player {char prefix[0x2f8];short i;char tail[0x329];};
extern struct sprite sprites[4096],*g_sp;
extern struct player players[16];
extern struct hit_state hit_states[4096];
extern long *g_t;
extern short g_i,g_p;
extern long wind_direction;
int krand(void);
#pragma aux krand modify exact [eax]
short get_angle(int,int);
#pragma aux get_angle modify exact [eax edx]
short get_inc_angle(short,short);
#pragma aux get_inc_angle modify exact [eax edx]
int hits(short);
#pragma aux hits modify exact [eax]
short furthest_angle(short,short);
#pragma aux furthest_angle modify exact [eax edx]
/* Upstream PRAGMAS.H absolute value kernel; counted as inline assembly. */
int actor_abs(int);
#pragma aux actor_abs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
/* The verifier retains wind assignment registers and the original coordinate
 * evaluation order in two guarded regions (57 bytes). */
void alter_angle(short a) {
    short aang,angdif,goalang,j;
    long ticselapsed,*moveptr;
    moveptr=(long *)g_t[1];
    ticselapsed=g_t[0]&31;
    aang=g_sp->ang;
    g_sp->xvel+=(*moveptr-g_sp->xvel)/5;
    if(g_sp->zvel<648) g_sp->zvel+=((moveptr[1]<<4)-g_sp->zvel)/5;
    if(a&0x4000) g_sp->ang=wind_direction;
    else if(a&512) {
        g_sp->owner=players[g_p].i;
        if(sprites[g_sp->owner].picnum==3845) {
            long goalx,goaly;
            goalx=hit_states[g_i].lastvx-g_sp->x;
            goaly=hit_states[g_i].lastvy-g_sp->y;
            goalang=get_angle(goalx,goaly);
        }
        else goalang=get_angle(sprites[g_sp->owner].x-g_sp->x,sprites[g_sp->owner].y-g_sp->y);
        if(g_sp->xvel && g_sp->picnum!=4916) {
            angdif=get_inc_angle(aang,goalang);
            if(ticselapsed<2) {
                if(actor_abs(angdif)<256) {
                    j=128-(krand()&256);
                    g_sp->ang+=j;
                    if(hits(g_i)<844) g_sp->ang-=j;
                }
            }
            else if(ticselapsed>18 && ticselapsed<26) {
                if(actor_abs(angdif>>2)<128) g_sp->ang=goalang;
                else g_sp->ang+=angdif>>2;
            }
        }
        else g_sp->ang=goalang;
    }
    if(ticselapsed<1) {
        j=2;
        if(a&1024) {
            goalang=furthest_angle(g_i,j);
            g_sp->ang=goalang;
            g_sp->owner=players[g_p].i;
        }
        if(a&128) {
            goalang=furthest_angle(g_i,j);
            g_sp->ang=goalang;
        }
    }
}
