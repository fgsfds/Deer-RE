/*
 * Adapted from NBlood/Redneck-Rampage-RE actors1.c, actor update helpers.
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
struct sector {
 short wallptr,wallnum;int ceilingz,floorz;short ceilingstat,floorstat;
 short ceilingpicnum,ceilingheinum;signed char ceilingshade;unsigned char ceilingpal,ceilingxpanning,ceilingypanning;
 short floorpicnum,floorheinum;signed char floorshade;unsigned char floorpal,floorxpanning,floorypanning;
 char visibility,filler;short lotag,hitag,extra;
};

struct player {char prefix[0x214];int posx,posy,posz,horiz;char gap224[0x14];int oposx,oposy;char gap240[0xc];int posxv,posyv;char gap254[0x80];short newowner;char gap2d6[0x22];short i;char gap2fa[0x14];short actorsqu;char tail[0x313];};
struct wall {int x,y;short point2,nextwall,nextsector,cstat,picnum,overpicnum;signed char shade;unsigned char pal,xrepeat,yrepeat,xpanning,ypanning;short lotag,hitag,extra;};
extern struct sprite sprite[4096];
extern struct sector sector[1024];
extern struct wall wall[8192];
extern struct hit_state hittype[4096];
extern struct player ps[16];
extern short tilesizy[9216],sintable[2048];
extern int msx[2048],msy[2048];
extern short spriteq[1024],spriteqloc,spriteqamount;
#define TICSPERFRAME 4
#define TRAND krand()
#define MINION 5120
#define MONEY 1310
#define SECT sprite[i].sectnum
#define T2 hittype[i].temp_data[1]
#define T3 hittype[i].temp_data[2]
short badguy(struct sprite *);
#pragma aux badguy modify exact [eax]
int krand(void);
#pragma aux krand modify exact [eax]
int setsprite(short,int,int,int);
#pragma aux setsprite modify exact [eax ebx ecx edx]
int changespritesect(short,short);
#pragma aux changespritesect modify exact [eax edx]
int clipmove(int *,int *,int *,short *,int,int,int,int,int,unsigned);
#pragma aux clipmove modify exact [eax ebx ecx edx]
short EGS(short,int,int,int,short,signed char,signed char,signed char,short,short,int,short,signed char);
#pragma aux EGS modify exact [eax ebx ecx edx]
int getflorzofslope(short,int,int);
#pragma aux getflorzofslope modify exact [eax ebx edx]
void setinterpolation(int *);
#pragma aux setinterpolation modify exact [eax]
void stopinterpolation(int *);
#pragma aux stopinterpolation modify exact [eax]
void rotatepoint(int,int,int,int,short,int *,int *);
#pragma aux rotatepoint modify exact [eax ebx ecx edx]
void dragpoint(short,int,int);
#pragma aux dragpoint modify exact [eax ebx edx]
int movesprite(short,int,int,int,unsigned);
#pragma aux movesprite modify exact [eax ebx ecx edx]

void spawn_guts(struct sprite *s,short gtype, short n, short p)
{
    long gutz,floorz;
    short i,a,j;
    char sx,sy;
    signed char pal;

    if(badguy(s) && s->xrepeat < 16)
        sx = sy = 8;
    else sx = sy = 32;

    gutz = s->z-(8<<8);
    floorz = getflorzofslope(s->sectnum,s->x,s->y);

    if( gutz > ( floorz-(8<<8) ) )
        gutz = floorz-(8<<8);

    if( badguy(s) && s->pal == 6)
        pal = 6;
    else if (s->picnum == MINION && s->pal == 8)
        pal = 8;
    else if (s->picnum == MINION && s->pal == 19)
        pal = 19;
    else pal = 0;

    for(j=0;j<n;j++)
    {
        a = TRAND&2047;
        i = EGS(s->sectnum,s->x+(TRAND&255)-128,s->y+(TRAND&255)-128,gutz-(TRAND&8191),gtype,-32,sx>>1,sy>>1,a,48+(TRAND&31),-512-(TRAND&2047),ps[p].i,5);
        if(pal == 6)
            sprite[i].pal = 6;
        else if(pal == 8)
            sprite[i].pal = 8;
        else if(pal == 19)
            sprite[i].pal = 19;
    }
}
