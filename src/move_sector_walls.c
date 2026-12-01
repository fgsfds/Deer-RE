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
void rotatepoint(long,long,long,long,long,long *,long *);
#pragma aux rotatepoint parm [eax] [edx] [ecx] [ebx] modify exact [eax ebx ecx edx]
void dragpoint(short,int,int);
#pragma aux dragpoint modify exact [eax ebx edx]
int movesprite(short,int,int,int,unsigned);
#pragma aux movesprite modify exact [eax ebx ecx edx]

void move_sector_walls(short i)
{
    //T1,T2 and T3 are used for all the sector moving stuff!!!

    short startwall,endwall,x;
    long tx,ty,j,k;
    struct sprite *s;

    s = &sprite[i];

    s->x += (s->xvel*(sintable[(s->ang+512)&2047]))>>14;
    s->y += (s->xvel*(sintable[s->ang&2047]))>>14;

    j = T2;
    k = T3;

    startwall = sector[s->sectnum].wallptr;
    endwall = startwall+sector[s->sectnum].wallnum;
    for(x=startwall;x<endwall;x++)
    {
        rotatepoint(
            0,0,
            msx[j],msy[j],
            k&2047,&tx,&ty);

        dragpoint(x,s->x+tx,s->y+ty);

        j++;
    }
}
