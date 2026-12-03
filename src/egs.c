/*
 * Adapted from NBlood/Redneck-Rampage-RE game3.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game3.c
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
struct sector { short wallptr,wallnum;int ceilingz,floorz;char tail[28]; };
extern struct sprite sprites[4096];
extern struct hit_state hit_states[4096];
extern struct sector sectors[1024];
extern int *actor_scripts[9216];
extern char actor_type[9216];
extern unsigned char show2d_sectors[128],show2d_sprites[512];
int insert_sprite(int,int);
#pragma aux insert_sprite modify exact [eax ecx edx]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
extern const char sprite_limit_error[];
short egs(short,int,int,int,short,signed char,signed char,signed char,short,short,int,short,signed char);
#pragma aux egs modify exact [eax ebx ecx edx]
char wall_switch_check(short);
#pragma aux wall_switch_check modify exact [eax]
void change_sprite_stat(short,short);
#pragma aux change_sprite_stat modify exact [eax edx]
short actor_fella(struct sprite *);
#pragma aux actor_fella modify exact [eax]
void make_it_fall(short);
#pragma aux make_it_fall modify exact [eax]
int krand(void);
#pragma aux krand modify exact [eax]
void set_fog(short);
#pragma aux set_fog modify exact [eax]
#define T1 hit_states[i].temp_data[0]
#define T2 hit_states[i].temp_data[1]
#define T3 hit_states[i].temp_data[2]
#define T4 hit_states[i].temp_data[3]
#define T5 hit_states[i].temp_data[4]
#define T6 hit_states[i].temp_data[5]
#define PN sprites[i].picnum
#define SX sprites[i].x
#define SY sprites[i].y
#define SZ sprites[i].z
#define CS sprites[i].cstat
#define SS sprites[i].shade
#define SHT sprites[i].hitag
#define SLT sprites[i].lotag
#define SH sprites[i].extra
#define OW sprites[i].owner
#define SECT sprites[i].sectnum
short egs(short whatsect,int s_x,int s_y,int s_z,short s_pn,signed char s_s,signed char s_xr,signed char s_yr,short s_a,short s_ve,int s_zv,short s_ow,signed char s_ss)
{
    short i;struct sprite *s;
    if(s_ow<0) return 0;
    i=insert_sprite(whatsect,s_ss);
    if(i<0) game_exit(sprite_limit_error);
    hit_states[i].bposx=s_x;hit_states[i].bposy=s_y;hit_states[i].bposz=s_z;
    s=&sprites[i];
    s->x=s_x;s->y=s_y;s->z=s_z;s->cstat=0;s->picnum=s_pn;s->shade=s_s;
    s->xrepeat=s_xr;s->yrepeat=s_yr;s->pal=0;
    s->ang=s_a;s->xvel=s_ve;s->zvel=s_zv;s->owner=s_ow;
    s->xoffset=0;s->yoffset=0;s->yvel=0;s->clipdist=0;s->pal=0;s->lotag=0;
    hit_states[i].picnum=sprites[s_ow].picnum;
    hit_states[i].lastvx=0;hit_states[i].lastvy=0;
    hit_states[i].timetosleep=0;hit_states[i].actorstayput=-1;hit_states[i].extra=-1;
    hit_states[i].owner=s_ow;hit_states[i].cgg=0;hit_states[i].movflag=0;
    hit_states[i].tempang=0;hit_states[i].dispicnum=0;
    hit_states[i].floorz=hit_states[s_ow].floorz;hit_states[i].ceilingz=hit_states[s_ow].ceilingz;
    T1=T3=T4=T6=0;
    if(actor_scripts[s_pn]) {
        s->extra=*actor_scripts[s_pn];T5=actor_scripts[s_pn][1];T2=actor_scripts[s_pn][2];s->hitag=actor_scripts[s_pn][3];
    } else {T2=T5=0;s->extra=0;s->hitag=0;}
    if(show2d_sectors[SECT>>3]&(1<<(SECT&7))) show2d_sprites[i>>3]|=1<<(i&7);
    else show2d_sprites[i>>3]&=~(1<<(i&7));
    return i;
}
