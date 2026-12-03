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
void get_z_range(int,int,int,short,int *,int *,int *,int *,int,unsigned);
#pragma aux get_z_range modify exact [eax ebx ecx edx]
short badguy(struct sprite *);
#pragma aux badguy modify exact [eax]
int ssp(short,unsigned);
#pragma aux ssp modify exact [eax]
void get_global_z(short i) {
    int hz,lz,zr;
    struct sprite *s=&sprites[i];
    if(s->statnum==10 || s->statnum==6 || s->statnum==2 || s->statnum==1 || s->statnum==4) {
        if(s->statnum==4) zr=4;
        else zr=127;
        get_z_range(s->x,s->y,s->z-256,s->sectnum,&hit_states[i].ceilingz,&hz,&hit_states[i].floorz,&lz,zr,0x10001);
        if((lz&49152)==49152 && (sprites[lz&4095].cstat&48)==0) {
            lz&=4095;
            if(badguy(&sprites[lz]) && sprites[lz].pal!=1) {
                if(s->statnum!=4) {
                    hit_states[i].dispicnum=-4;
                    s->xvel=-256;
                    ssp(i,0x10001);
                }
            }
            else if(sprites[lz].picnum==3845 && badguy(s)) {
                hit_states[i].dispicnum=-4;
                s->xvel=-256;
                ssp(i,0x10001);
            }
            else if(s->statnum==4 && sprites[lz].picnum==3845) if(s->owner==lz) {
                hit_states[i].ceilingz=sectors[s->sectnum].ceilingz;
                hit_states[i].floorz=sectors[s->sectnum].floorz;
            }
        }
    }
    else {
        hit_states[i].ceilingz=sectors[s->sectnum].ceilingz;
        hit_states[i].floorz=sectors[s->sectnum].floorz;
    }
}
