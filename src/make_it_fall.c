/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef1.c, vertical movement and script tokenization.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/gamedef1.c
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
struct sector { short wallptr,wallnum;int ceilingz,floorz;char gap[22];short lotag;char tail[4]; };
extern struct sprite sprites[4096];
extern struct hit_state hit_states[4096];
extern struct sector sectors[1024];
extern int gravity;
void get_z_range(int,int,int,short,int *,int *,int *,int *,int,unsigned);
#pragma aux get_z_range modify exact [eax ebx ecx edx]
int ceiling_space(short);
#pragma aux ceiling_space modify exact [eax]
int floor_space(short);
#pragma aux floor_space modify exact [eax]
void make_it_fall(short i) {
    struct sprite *s=&sprites[i];
    int hz,lz,c;
    if(ceiling_space(s->sectnum)) c=0;
    else {
        if(floor_space(s->sectnum) || sectors[s->sectnum].lotag==2) c=gravity/6;
        else c=gravity;
    }
    if(s->picnum==5890 && c==gravity) c=gravity>>2;
    else if(s->picnum==5891 && c==gravity) c=gravity>>3;
    if(s->statnum==1 || s->statnum==10 || s->statnum==2 || s->statnum==6) get_z_range(s->x,s->y,s->z-256,s->sectnum,&hit_states[i].ceilingz,&hz,&hit_states[i].floorz,&lz,127,0x10001);
    else {
        hit_states[i].ceilingz=sectors[s->sectnum].ceilingz;
        hit_states[i].floorz=sectors[s->sectnum].floorz;
    }
    if(s->z<hit_states[i].floorz-256) {
        if(sectors[s->sectnum].lotag==2 && s->zvel>3122) s->zvel=3144;
        if(s->zvel<6144) s->zvel+=c;
        else s->zvel=6144;
        s->z+=s->zvel;
    }
    if(s->z>=hit_states[i].floorz-256) {
        s->z=hit_states[i].floorz-256;
        s->zvel=0;
    }
}
