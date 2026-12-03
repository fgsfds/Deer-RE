/*
 * Adapted from NBlood/Redneck-Rampage-RE game4.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game4.c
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
short insert_sprite(short,short);
#pragma aux insert_sprite modify exact [eax ecx edx]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
extern const char sprite_limit_error[];
short egs(short,int,int,int,short,signed char,signed char,signed char,short,short,int,short,signed char);
#pragma aux egs modify exact [eax ebx ecx edx]
char wall_switch_check(short);
#pragma aux wall_switch_check modify exact [eax]
int change_sprite_stat();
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
struct player {
    char gap_0[0x21c];int posz,horiz;char gap_224[0x20];int pyoff;
    char gap_248[0x3c];short fogtype;char gap_286[0xe];short ang;
    char gap_296[0x38];short horizoff;char gap_2d0[0x2ab];short max_actors_killed;
    char tail[0xa6];
};
extern struct player players[16];
extern short myconnectindex,view_player,sintable[2048];
/* Read-only low-word binding for the engine impact-damage value. */
extern short impact_damage;
extern int coop,multimode,player_skill,monsters_off;
short spawn(short source,short pn)
{
    short i,s,startwall,endwall,sect,clostest,j;
    int x,y,d;struct sprite *sp;
    /* A local copy retains the original Deer index allocation. */
    j=source;
    if(j>=0) {
        i=egs(sprites[j].sectnum,sprites[j].x,sprites[j].y,sprites[j].z,pn,0,0,0,0,0,0,j,0);
        hit_states[i].picnum=sprites[j].picnum;
    } else {
        i=pn;
        hit_states[i].picnum=PN;hit_states[i].timetosleep=0;hit_states[i].extra=-1;
        hit_states[i].bposx=SX;hit_states[i].bposy=SY;hit_states[i].bposz=SZ;
        OW=hit_states[i].owner=i;hit_states[i].cgg=0;hit_states[i].movflag=0;
        hit_states[i].tempang=0;hit_states[i].dispicnum=0;
        hit_states[i].floorz=sectors[SECT].floorz;hit_states[i].ceilingz=sectors[SECT].ceilingz;
        hit_states[i].lastvx=0;hit_states[i].lastvy=0;hit_states[i].actorstayput=-1;
        T1=T2=T3=T4=T5=T6=0;
        if(CS&48) if(!(PN>=0x433 && PN<=0x436)) {
            if(SS==127) return i;
            if(wall_switch_check(i)==1 && (CS&16)) {
                if(PN!=0x52 && PN!=0x81 && sprites[i].pal) {
                    if(multimode<2 || (multimode>1 && coop==1)) {
                        sprites[i].xrepeat=sprites[i].yrepeat=0;
                        sprites[i].cstat=SLT=SHT=0;return i;
                    }
                }
                CS|=257;
                if(sprites[i].pal && PN!=0x52 && PN!=0x81) sprites[i].pal=0;
                return i;
            }
            if(SHT) {change_sprite_stat(i,12);CS|=257;SH=impact_damage;return i;}
        }
        s=PN;if(CS&1) CS|=256;
        if(actor_scripts[s]) {
            SH=actor_scripts[s][0];T5=actor_scripts[s][1];T2=actor_scripts[s][2];
            if(actor_scripts[s][3] && SHT==0) SHT=actor_scripts[s][3];
        } else T2=T5=0;
    }
    sp=&sprites[i];sect=sp->sectnum;
    switch(sp->picnum) {
    default:
        if(actor_scripts[sp->picnum]) {
            if(j==-1 && sp->lotag>player_skill) {sp->xrepeat=sp->yrepeat=0;change_sprite_stat(i,5);break;}
            if(sp->xrepeat==0 || sp->yrepeat==0) sp->xrepeat=sp->yrepeat=1;
            if(actor_type[sp->picnum]&3) {
                if(monsters_off==1) {sp->xrepeat=sp->yrepeat=0;change_sprite_stat(i,5);break;}
                make_it_fall(i);
                if(actor_type[sp->picnum]&2) hit_states[i].actorstayput=sp->sectnum;
                if(actor_fella(sp)) players[myconnectindex].max_actors_killed++;
                sp->clipdist=80;
                if(j>=0) {
                    if(sprites[j].picnum==9) hit_states[i].tempang=sprites[i].pal=sprites[j].pal;
                    change_sprite_stat(i,1);
                } else change_sprite_stat(i,2);
            } else {sp->clipdist=40;sp->owner=i;change_sprite_stat(i,1);}
            hit_states[i].timetosleep=0;
            if(j>=0) sp->ang=sprites[j].ang;
        }
        break;
    case 0x1f00:
        sp->xrepeat=0;sp->yrepeat=0;set_fog(2);players[view_player].fogtype=2;break;
    case 0x6a6:case 0x6a8:
        if(j>=0) {
            short snum,a;
            if(sprites[j].picnum==0xf05) {
                snum=sprites[j].yvel;a=players[snum].ang-(krand()&63)+8;
                T1=krand()&1;
                if(sp->picnum==0x6a8) sp->z=1536+players[snum].pyoff+players[snum].posz-((players[snum].horizoff+players[snum].horiz-100)<<4);
                else sp->z=768+players[snum].pyoff+players[snum].posz-((players[snum].horizoff+players[snum].horiz-100)<<4);
                sp->zvel=-(krand()&255);
            } else {a=sp->ang;sp->z=sprites[j].z-8448;}
            sp->x=sprites[j].x+(sintable[(a+512)&2047]>>7);
            sp->y=sprites[j].y+(sintable[a&2047]>>7);
            sp->shade=-8;sp->ang=a-512;sp->xvel=20;
            if(sp->picnum==0x6a6) sp->xrepeat=sp->yrepeat=2;
            else sp->xrepeat=sp->yrepeat=4;
            change_sprite_stat(i,5);
        }
        break;
    case 9:sp->extra=53;break;
    case 0xf05:
        sp->xrepeat=sp->yrepeat=0;j=coop;if(j==2) j=0;
        if(multimode<2 || (multimode>1 && j!=sp->lotag)) change_sprite_stat(i,5);
        else change_sprite_stat(i,10);
        break;
    }
    return i;
}
