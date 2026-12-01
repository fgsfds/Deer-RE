/*
 * Adapted from NBlood/Redneck-Rampage-RE actors2.c, actor update loops.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/actors2.c
 */

#define MAXSECTORS 1024
#define MAXWALLS 8192
#define MAXSPRITES 4096
#define MAXTILES 9216
#define MAXSTATUS 1024
#define MAXPLAYERS 16
#define CLIPMASK0 (((1L)<<16)+1L)
#define MAXSLEEPDIST  16384
#define SLEEPTIME 24*64
#define FOURSLEIGHT (1<<8)
#define NUM_SOUNDS 500
#define    PHEIGHT (40<<8)
#define MODE_MENU       1
#define MODE_RESTART    32
#define random_angle 8
#define TRAND krand()
#define MAX_WEAPONS  17
#define KNEE_WEAPON    0
#define rnd(X) ((TRAND>>8)>=(255-(X)))
#define ACTIVATOR 2
#define DESTRUCTO 36
#define RRTILE63 63
#define NAKED1 1115
#define STATUE 1168
#define BLOODPOOL 1303
#define JIBS6 1515
#define SCRAP1 1605
#define SHOTSPARK1 1764
#define APLAYER 3845
#define DRONE 4916
#define FEM10 5581
#define ATOMICHEALTH 5595
#define EMPTYBOAT 7233
#define RRTILE7768 7768
#define RRTILE7820 7820
#define TORNADO 1930
#define DOGRUN 4260
#define HEN 4861
#define MINION 5120
#define COW 5317
#define COOT 5376
#define BIKER 5995
#define MINIONBOAT 7192
#define HULKBOAT 7199
#define RABBIT 7280
#define ROCK 8035
#define ROCK2 8036
#define SQUISHED                        69
#define DUKE_GOTHEALTHATLOW            229
typedef struct
{
	short wallptr, wallnum;
	long ceilingz, floorz;
	short ceilingstat, floorstat;
	short ceilingpicnum, ceilingheinum;
	signed char ceilingshade;
	char ceilingpal, ceilingxpanning, ceilingypanning;
	short floorpicnum, floorheinum;
	signed char floorshade;
	char floorpal, floorxpanning, floorypanning;
	char visibility, filler;
	short lotag, hitag, extra;
} sectortype;
typedef struct
{
	long x, y;
	short point2, nextwall, nextsector, cstat;
	short picnum, overpicnum;
	signed char shade;
	char pal, xrepeat, yrepeat, xpanning, ypanning;
	short lotag, hitag, extra;
} walltype;
typedef struct
{
	long x, y, z;
	short cstat, picnum;
	signed char shade;
	char pal, clipdist, filler;
	unsigned char xrepeat, yrepeat;
	signed char xoffset, yoffset;
	short sectnum, statnum;
	short ang, owner, xvel, yvel, zvel;
	short lotag, hitag, extra;
} spritetype;
typedef struct player_struct
{
    long zoom,exitx,exity,loogiex[64],loogiey[64],numloogs,loogcnt;
    long posx, posy, posz, horiz, ohoriz, ohorizoff, invdisptime;
    long bobposx,bobposy,oposx,oposy,oposz,pyoff,opyoff;
    long posxv,posyv,poszv,last_pissed_time,truefz,truecz;
    long player_par,visibility;
    long bobcounter,weapon_sway;
    long pals_time,randomflamex,crack_time;
    long at280; // stairs
    short fogtype; // unused
    long at286, at28a; // noisepos
    short at28e; // donoise
    long at290; // noiseradius

    short ang,oang,angvel,cursectnum,look_ang,last_extra;
    short ammo_amount[MAX_WEAPONS],wackedbyactor,frag,fraggedself;

    short curr_weapon, last_weapon, tipincs, horizoff, wantweaponfire;
    short holoduke_amount,newowner,hurt_delay,hurt_delay2,hbomb_hold_delay;
    short jumping_counter,airleft,knee_incs,access_incs;
    short fta,ftq,access_wallnum,access_spritenum;
    short kickback_pic,got_access,weapon_ang,firstaid_amount;
    short somethingonplayer,on_crane,i,one_parallax_sectnum;
    short over_shoulder_on,random_club_frame,fist_incs;
    short one_eighty_count,cheat_phase;
    short dummyplayersprite,extra_extra8,quick_kick;
    short heat_amount,actorsqu,timebeforeexit,customexitsound;

    short weaprecs[256],weapreccnt,interface_toggle_flag;

    short rotscrnang,dead_flag,show_empty_weapon;
    short scuba_amount,jetpack_amount,steroids_amount,shield_amount;
    short holoduke_on,pycount,weapon_pos,frag_ps,subweapon;
    short transporter_hold,last_full_weapon,footprintshade,boot_amount;

    int scream_voice;

    char gm,on_warping_sector,footprintcount;
    char hbomb_on,jumping_toggle,rapid_fire_hold,on_ground;
    char name[13],inven_icon,buttonpalette;

    char jetpack_on,spritebridge,lastrandomspot;
    char scuba_on,footprintpal,heat_on;

    char  holster_weapon,falling_counter,aim_mode;
    char  gotweapon[MAX_WEAPONS],refresh_inventory,*palette;

    char toggle_key_flag,knuckle_incs; // ,select_dir;
    char walking_snd_toggle, palookup, hard_landing;
    char max_secret_rooms,secret_rooms,/*fire_flag,*/pals[3];
    short max_actors_killed,actors_killed;
    char return_to_center;
    short keys[5];
    short at57c; // hbomb_time
    long at57e; // hbomb_offset
    long at582; // unused ?
    short drunkang, eatang, drink_amt, eat;
    long at58e, at592; // drunk, eat timer
    char at596, at597, at598, at599, at59a; // justdrunk, justeat, unused, shotstate[2]
    short at59b, at59d; // recoil, yehaa
    long OnMotorcycle;
    long MotoOnGround;
    long raat5b5;
    long raat5b9;
    short MotoSpeed;
    short TiltStatus;
    short raat5c1;
    short VBumpTarget;
    short VBumpNow;
    long raat5c7;
    short TurbCount;
    short raat5cd;
    short raat5cf;
    long OnBoat, NotOnWater, raat5d9, raat5dd, raat5e1, SeaSick, nocheat, DrugMode;
    short raat5f1, raat5f3, raat5f5;
    long raat5f7;
    short SlotWin;
    long raat5fd, raat601;
    short raat605, raat607, raat609;
    long raat60b;
    long deer_at60f;char deer_tail[16];
};

typedef struct weaponhit
{
    char cgg;
    short picnum,ang,extra,owner,movflag;
    short tempang,actorstayput,dispicnum;
    short timetosleep;
    long floorz,ceilingz,lastvx,lastvy,bposx,bposy,bposz;
    long temp_data[6];
};


typedef struct
{
    char *ptr;
    volatile char lock;
    int  length, num;
} SAMPLE;
typedef struct
{
    short i;
    int voice;
} SOUNDOWNER;
struct user_defs
{
    char god,warp_on,cashman,eog,showallmap;
    char show_help,scrollmode,clipping;
    char user_name[16][32];
    char user_pals[16];
    char ridecule[10][40];
    char savegame[10][22];
    char pwlockout[128],rtsname[128];
    char overhead_on,last_overhead,showweapons;

    short pause_on,from_bonus;
    short camerasprite,last_camsprite;
    short last_level,secretlevel;

    long const_visibility,uw_framerate;
    long camera_time,folfvel,folavel,folx,foly,fola;
    long reccnt;

    int entered_name,screen_tilting,shadows,fta_on,executions,auto_run;
    int coords,tickrate,m_coop,coop,screen_size,lockout,crosshair;
    int wchoice[16][17],playerai;

    int respawn_monsters,respawn_items,respawn_inventory,recstat,monsters_off,brightness;
    int m_respawn_items,m_respawn_monsters,m_respawn_inventory,m_recstat,m_monsters_off,detail;
    int m_ffire,ffire,m_player_skill,m_level_number,m_volume_number,multimode;
    int player_skill,level_number,volume_number,m_marker,marker,mouseflip;

};
extern struct user_defs ud;

extern spritetype sprite[MAXSPRITES],*g_sp;
extern sectortype sector[MAXSECTORS];
extern walltype wall[MAXWALLS];
extern struct player_struct ps[MAXPLAYERS];
extern struct weaponhit hittype[MAXSPRITES];
extern short g_i,g_p,otherp,WindTime,WindDir,word_119BD8,word_119BDA,word_119BDC;
extern long g_x,*g_t,*insptr,*actorscrptr[MAXTILES];
extern char killit_flag;
extern SAMPLE Sound[NUM_SOUNDS];
extern SOUNDOWNER SoundOwner[NUM_SOUNDS][4];
extern short headspritesect[MAXSECTORS+1],nextspritesect[MAXSPRITES];
extern short headspritestat[MAXSTATUS+1],nextspritestat[MAXSPRITES];

#define SX sprite[i].x
#define SY sprite[i].y
#define SZ sprite[i].z
#define SA sprite[i].ang
#define OW sprite[i].owner
#define CS sprite[i].cstat
#define SHT sprite[i].hitag
#define SECT sprite[i].sectnum
#define T1 hittype[i].temp_data[0]
#define T2 hittype[i].temp_data[1]
#define KILLIT(KX) {deletesprite(KX);goto BOLT;}
#define IFMOVING if(ssp(i,CLIPMASK0))
#define IFHIT j=ifhitbyweapon(i);if(j>=0)
#define RPG 1774
#define RPG2 1781
#define RADIUSEXPLOSION 1426
#define SEENINE 1324
#define OOZFILTER 1273
#define STEAM 1327
#define CEILINGSTEAM 1332
#define SCRAP6 1595
#define RANDOMSCRAP EGS(s->sectnum,s->x+(TRAND&255)-128,s->y+(TRAND&255)-128,s->z-(8<<8)-(TRAND&8191),SCRAP6+(TRAND&15),-8,16,16,TRAND&2047,(TRAND&63)+64,-512-(TRAND&2047),i,5)
extern short myconnectindex;
extern char actor_tog;
extern long gc,max_player_health;
short badguy(spritetype *);
#pragma aux badguy modify exact [eax]
int krand(void);
#pragma aux krand modify exact [eax]
int deletesprite(short);
#pragma aux deletesprite modify exact [eax]
int setsprite(short,long,long,long);
#pragma aux setsprite modify exact [eax ebx ecx edx]
short getangle(long,long);
#pragma aux getangle modify exact [eax edx]
short getincangle(short,short);
#pragma aux getincangle modify exact [eax edx]
void makeitfall(short);
#pragma aux makeitfall modify exact [eax]
long ceilingspace(short);
#pragma aux ceilingspace modify exact [eax]
long floorspace(short);
#pragma aux floorspace modify exact [eax]
void execute(short,short,long);
#pragma aux execute modify exact [eax ebx edx]
short findplayer(spritetype *,long *);
#pragma aux findplayer modify exact [eax edx]
short findotherplayer(short,long *);
#pragma aux findotherplayer modify exact [eax edx]
void quickkill(struct player_struct *);
#pragma aux quickkill modify exact [eax]
short ifhitbyweapon(short);
#pragma aux ifhitbyweapon modify exact [eax]
short ssp(short,unsigned long);
#pragma aux ssp modify exact [eax edx]
short EGS(short,long,long,long,short,signed char,signed char,signed char,short,short,long,short,signed char);
#pragma aux EGS modify exact [eax ebx ecx edx]

void move_players(void) //Players
{
    short i , nexti;
    long otherx;
    spritetype *s;
    struct player_struct *p;

    i = headspritestat[10];
    while(i >= 0)
    {
        nexti = nextspritestat[i];

        s = &sprite[i];
        p = &ps[s->yvel];
        if(s->owner >= 0)
        {
            if(p->newowner >= 0 ) //Looking thru the camera
            {
                s->x = p->oposx;
                s->y = p->oposy;
                hittype[i].bposz = s->z = p->oposz+PHEIGHT;
                s->ang = p->oang;
                setsprite(i,s->x,s->y,s->z);
            }
            else
            {
                if(ud.multimode > 1)
                    otherp = findotherplayer(s->yvel,&otherx);
                else
                {
                    otherp = s->yvel;
                    otherx = 0;
                }

                execute(i,s->yvel,otherx);

                if(ud.multimode > 1)
                    if( sprite[ps[otherp].i].extra > 0 )
                {
                    if( s->yrepeat > 32 && sprite[ps[otherp].i].yrepeat < 32)
                    {
                        if( otherx < 1400 && p->knee_incs == 0 )
                        {
                            p->knee_incs = 1;
                            p->weapon_pos = -1;
                            p->actorsqu = ps[otherp].i;
                        }
                    }
                }
                if(ud.god)
                {
                    s->extra = max_player_health;
                    s->cstat = 257;
                }


                if( s->extra > 0 )
                {
                    hittype[i].owner = i;

                    if(ud.god == 0)
                        if( ceilingspace(s->sectnum) || floorspace(s->sectnum) )
                            quickkill(p);
                }
                else
                {
                    
                    p->posx = s->x;
                    p->posy = s->y;
                    p->posz = s->z-(20<<8);

                    p->newowner = -1;

                    if( p->wackedbyactor >= 0 && sprite[p->wackedbyactor].statnum < MAXSTATUS )
                    {
                        p->ang += getincangle(p->ang,getangle(sprite[p->wackedbyactor].x-p->posx,sprite[p->wackedbyactor].y-p->posy))>>1;
                        p->ang &= 2047;
                    }

                }
                s->ang = p->ang;
            }
        }
        else
        {
            if(p->holoduke_on == -1)
                KILLIT(i);

            hittype[i].bposx = s->x;
            hittype[i].bposy = s->y;
            hittype[i].bposz = s->z;

            s->cstat = 0;

            if(s->xrepeat < 42)
            {
                s->xrepeat += 4;
                s->cstat |= 2;
            }
            else s->xrepeat = 42;
            if(s->yrepeat < 36)
                s->yrepeat += 4;
            else
            {
                s->yrepeat = 36;
                if(sector[s->sectnum].lotag != 2)
                    makeitfall(i);
                if(s->zvel == 0 && sector[s->sectnum].lotag == 1)
                    s->z += (32<<8);
            }

            if(s->extra < 8)
            {
                s->xvel = 128;
                s->ang = p->ang;
                s->extra++;
                IFMOVING;
            }
            else
            {
                s->ang = 2047-p->ang;
                setsprite(i,s->x,s->y,s->z);
            }
        }

        if (sector[s->sectnum].ceilingstat&1)
            s->shade += (sector[s->sectnum].ceilingshade-s->shade)>>1;
        else
            s->shade += (sector[s->sectnum].floorshade-s->shade)>>1;

        BOLT:
        i = nexti;
    }
}
