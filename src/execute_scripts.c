/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef2.c, actor script execution.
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

struct player {char prefix[0x214];int posx,posy,posz,horiz;char gap224[0x14];int oposx,oposy;char gap240[0xc];int posxv,posyv;char gap254[0x80];short newowner;char gap2d6[0x22];short i;char gap2fa[0x14];short actorsqu;char gap310[0x26d];short actors_killed;char tail[0xa4];};
extern struct sprite sprite[4096],*g_sp;
extern struct hit_state hittype[4096];
extern struct player ps[16];
extern short g_i,g_p;
extern long g_x,*g_t,*insptr,*actorscrptr[4096];
extern char killit_flag;
char parse(void);
#pragma aux parse modify exact [eax]
short badguy(struct sprite *);
#pragma aux badguy modify exact [eax]
int deletesprite(short);
#pragma aux deletesprite modify exact [eax]
void move(void);
#pragma aux move modify exact [eax ebx ecx edx]
int changespritestat(short,short);
#pragma aux changespritestat modify exact [eax ebx ecx edx]
long klabs(long);
#pragma aux klabs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
#define MAXSECTORS 1024
#define TICSPERFRAME 4
#define RUBBERCAN 1268
#define EXPLODINGBARREL 1315
#define WOODENHORSE 1187
#define HORSEONSIDE 1251
#define CANWITHSOMETHING 1309
#define FIREBARREL 1317
#define NUKEBARREL 1304
#define NUKEBARRELDENTED 1305
#define NUKEBARRELLEAKED 1306
#define EGG 1147

/* Deer retains the statnum-1 early return and only sleeps the statnum-6
 * prop cases below. The Redneck statnum-1 sleep block is absent. */
void execute_scripts(short i,short p,long x)
{
    char done;

    g_i = i;
    g_p = p;
    g_x = x;
    g_sp = &sprite[g_i];
    g_t = &hittype[g_i].temp_data[0];

    if( actorscrptr[g_sp->picnum] == 0 ) return;

    insptr = 4 + (actorscrptr[g_sp->picnum]);

    killit_flag = 0;

    if(g_sp->sectnum < 0 || g_sp->sectnum >= MAXSECTORS)
    {
        if(badguy(g_sp))
            ps[g_p].actors_killed++;
        deletesprite(g_i);
        return;
    }

    if(g_t[4])
    {
        g_sp->lotag += TICSPERFRAME;
        if(g_sp->lotag > *(long *)(g_t[4]+16) )
        {
            g_t[2]++;
            g_sp->lotag = 0;
            g_t[3] +=  *(long *)( g_t[4]+12 );
        }
        if( klabs(g_t[3]) >= klabs( *(long *)(g_t[4]+4) * *(long *)(g_t[4]+12) ) )
            g_t[3] = 0;
    }

    do
        done = parse();
    while( done == 0 );

    if(killit_flag == 1)
    {
        if(ps[g_p].actorsqu == g_i)
            ps[g_p].actorsqu = -1;
        deletesprite(g_i);
    }
    else
    {
        move();

        if(g_sp->statnum == 1) return;
        else if(g_sp->statnum == 6)
            switch(g_sp->picnum)
            {
                case RUBBERCAN:
                case EXPLODINGBARREL:
                case WOODENHORSE:
                case HORSEONSIDE:
                case CANWITHSOMETHING:
                case FIREBARREL:
                case NUKEBARREL:
                case NUKEBARRELDENTED:
                case NUKEBARRELLEAKED:
                case EGG:
                    if(hittype[g_i].timetosleep > 1)
                        hittype[g_i].timetosleep--;
                    else if(hittype[g_i].timetosleep == 1)
                        changespritestat(g_i,2);
                    break;
            }
    }
}

