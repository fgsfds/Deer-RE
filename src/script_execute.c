/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef2.c, runtime script interpreter.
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
char parse(void);
#pragma aux parse modify exact [eax]
long klabs(long);
#pragma aux klabs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
long ksgn(long);
#pragma aux ksgn = "add ebx,ebx" "sbb eax,eax" "cmp eax,ebx" "adc al,0" parm nomemory [ebx] value [eax] modify exact [eax ebx];
extern short EGS(short whatsect,long s_x,long s_y,long s_z,short s_pn,signed char s_s,signed char s_xr,signed char s_yr,short s_a,short s_ve,long s_zv,short s_ow,signed char s_ss);
#pragma aux EGS modify exact [eax ebx ecx edx]
extern void FTA(short q,struct player_struct *p);
#pragma aux FTA modify exact [eax]
extern short actorfella(spritetype *s);
#pragma aux actorfella modify exact [eax]
extern void addammo(short weapon,struct player_struct *p,short amount);
#pragma aux addammo modify exact [eax]
extern void addweapon(struct player_struct *p,short weapon);
#pragma aux addweapon modify exact [eax]
extern short badguy(spritetype *s);
#pragma aux badguy modify exact [eax]
extern long ceilingspace(short sectnum);
#pragma aux ceilingspace modify exact [eax]
			 changespritesect();
#pragma aux changespritesect modify exact [eax edx]
extern void checkweapons(struct player_struct *p);
#pragma aux checkweapons modify exact [eax]
extern void cmenu(short cm);
#pragma aux cmenu modify exact [eax]
			 deletesprite(short spritenum);
#pragma aux deletesprite modify exact [eax]
extern char dodge(spritetype *s);
#pragma aux dodge modify exact [eax]
extern long floorspace(short sectnum);
#pragma aux floorspace modify exact [eax]
extern void forceplayerangle(struct player_struct *p);
#pragma aux forceplayerangle modify exact [eax]
extern short furthestcanseepoint(short i,spritetype *ts,long *dax,long *day);
#pragma aux furthestcanseepoint modify exact [eax]
extern void getglobalz(short i);
#pragma aux getglobalz modify exact [eax]
extern short getincangle(short a,short na);
#pragma aux getincangle modify exact [eax edx]
extern void guts(spritetype *s,short gtype,short n,short p);
#pragma aux guts modify exact [eax ebx ecx edx]
extern long hitasprite(short i,short *hitsp);
#pragma aux hitasprite modify exact [eax edx]
extern void hitradius(short i,long r,long hp1,long hp2,long hp3,long hp4);
#pragma aux hitradius modify exact [eax]
extern short ifhitbyweapon(short sn);
#pragma aux ifhitbyweapon modify exact [eax]
extern long ifsquished(short i,short p);
#pragma aux ifsquished modify exact [eax]
extern short inventory(spritetype *s);
#pragma aux inventory modify exact [eax]
extern char isanearoperator(short lotag);
#pragma aux isanearoperator modify exact [eax]
extern void lotsofmoney(spritetype *s,short n);
#pragma aux lotsofmoney modify exact [eax edx]
extern int movesprite(short spritenum,long xchange,long ychange,long zchange,unsigned long cliptype);
#pragma aux movesprite modify exact [eax ebx ecx edx]
extern void operateactivators(short low,short snum);
#pragma aux operateactivators modify exact [eax]
extern void operaterespawns(short low);
#pragma aux operaterespawns modify exact [eax]
extern void operatesectors(short sn,short ii);
#pragma aux operatesectors modify exact [eax]
extern void pickrandomspot(short snum);
#pragma aux pickrandomspot modify exact [eax]
#pragma aux printf modify exact [eax]
extern void resetinventory(short snum);
#pragma aux resetinventory modify exact [eax]
extern void resetweapons(short snum);
#pragma aux resetweapons modify exact [eax]
extern void setpal(struct player_struct *p);
#pragma aux setpal modify exact [eax]
extern void shoot(short i,short atwith);
#pragma aux shoot modify exact [eax ebx ecx edx]
extern short spawn(short j,short pn);
#pragma aux spawn modify exact [eax edx]
extern void spriteglass(short i,short n);
#pragma aux spriteglass modify exact [eax]
extern int spritesound(unsigned short num,short i);
#pragma aux spritesound modify exact [eax]
extern void stopsound(short num);
#pragma aux stopsound modify exact [eax]
int krand(void);
#pragma aux krand modify exact [eax]
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax]


extern char earthquaketime;
extern short tilesizy[MAXTILES],sintable[2048],ambientlotag[64],ambienthitag[64];
extern short screenpeek,myconnectindex,lastsavedpos,numplayers;
extern long gc,max_player_health,max_armour_amount,max_ammo_amount[MAX_WEAPONS];
extern short weaponsandammosprites[15];
extern short neartagsector,neartagwall,neartagsprite;
extern long neartaghitdist;
int cansee(long,long,long,short,long,long,long,short);
#pragma aux cansee modify exact [eax ebx ecx edx]
short getangle(long,long);
#pragma aux getangle modify exact [eax edx]
void lotsofmail(spritetype *,short);
#pragma aux lotsofmail modify exact [eax edx]
void lotsofpaper(spritetype *,short);
#pragma aux lotsofpaper modify exact [eax edx]
void neartag();
#pragma aux neartag modify exact [eax ebx ecx edx]
int pushmove(long *,long *,long *,long *,long,long,long,unsigned);
#pragma aux pushmove modify exact [eax ebx ecx edx]
int setsprite(short,long,long,long);
#pragma aux setsprite modify exact [eax ebx ecx edx]
void updatesector(long,long,short *);
#pragma aux updatesector modify exact [eax ebx edx]
extern unsigned char space_pressed;
#define KB_ClearKeyDown(x) (space_pressed=0)
#define sc_Space 57
extern long cameradist,cameraclock;
extern volatile long totalclock;
struct input {signed char avel,horz;short fvel,svel;unsigned long bits;};
extern struct input sync[MAXPLAYERS];
/* The original runtime inlines this conditional helper. Its unused standalone
 * body is omitted during placement; the following six compiler tables remain.
 * Deer's hunting callbacks, sector tags and player extensions follow RDH.EXE.
 */
void parseifelse(long condition)
{
    if( condition )
    {
        insptr+=2;
        parse();
    }
    else
    {
        insptr = (long *) *(insptr+1);
        if(*insptr == 10)
        {
            insptr+=2;
            parse();
        }
    }
}

// long *it = 0x00589a04;


int hunt_hit(short);
#pragma aux hunt_hit modify exact [eax]
int get_hunt_pause(void);
#pragma aux get_hunt_pause modify exact [eax]
void hunt_status_actor(short);
#pragma aux hunt_status_actor modify exact [eax]
int find_new_spot(short);
#pragma aux find_new_spot modify exact [eax]
void hunt_world_actor(short);
#pragma aux hunt_world_actor modify exact [eax]
void hunt_place_actor(short);
#pragma aux hunt_place_actor modify exact [eax]
int hunt_world_condition(short,short);
#pragma aux hunt_world_condition modify exact [eax]
int player_touched_sprite(spritetype *,short);
#pragma aux player_touched_sprite modify exact [eax]
int footstep_sound(spritetype *,short);
#pragma aux footstep_sound modify exact [eax]
int player_fired_gun_near(spritetype *,short);
#pragma aux player_fired_gun_near modify exact [eax]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
extern const char source_name[],integer_format[];
void hunt_sprite_sound(unsigned short,short);
#pragma aux hunt_sprite_sound modify exact [eax edx]
char parse(void)
{
    long j, l, s, nextj;

    if(killit_flag) return 1;

//    if(*it == 1668249134L) gameexit("\nERR");

    switch(*insptr)
    {
        case 3:
            insptr++;
            parseifelse( rnd(*insptr));
            break;
        case 45:

            if(g_x > 1024)
            {
                short temphit, sclip, angdif;

                if( badguy(g_sp) && g_sp->xrepeat > 56 )
                {
                    sclip = 3084;
                    angdif = 48;
                }
                else
                {
                    sclip = 768;
                    angdif = 16;
                }

                j = hitasprite(g_i,&temphit);
                if(j == (1<<30))
                {
                    parseifelse(1);
                    break;
                }
                if(j > sclip)
                {
                    if(temphit >= 0 && sprite[temphit].picnum == g_sp->picnum)
                        j = 0;
                    else
                    {
                        g_sp->ang += angdif;j = hitasprite(g_i,&temphit);g_sp->ang -= angdif;
                        if(j > sclip)
                        {
                            if(temphit >= 0 && sprite[temphit].picnum == g_sp->picnum)
                                j = 0;
                            else
                            {
                                g_sp->ang -= angdif;j = hitasprite(g_i,&temphit);g_sp->ang += angdif;
                                if( j > 768 )
                                {
                                    if(temphit >= 0 && sprite[temphit].picnum == g_sp->picnum)
                                        j = 0;
                                    else j = 1;
                                }
                                else j = 0;
                            }
                        }
                        else j = 0;
                    }
                }
                else j =  0;
            }
            else j = 1;

            parseifelse(j);
            break;
        case 91:
            j = cansee(g_sp->x,g_sp->y,g_sp->z-((TRAND&41)<<8),g_sp->sectnum,ps[g_p].posx,ps[g_p].posy,ps[g_p].posz/*-((TRAND&41)<<8)*/,sprite[ps[g_p].i].sectnum);
            parseifelse(j);
            if( j ) hittype[g_i].timetosleep = SLEEPTIME;
            break;
        case 110:
            j = cansee(g_sp->x,g_sp->y,g_sp->z,g_sp->sectnum,ps[g_p].posx,ps[g_p].posy,ps[g_p].posz,sprite[ps[g_p].i].sectnum);
            parseifelse(j);
            if( j ) hittype[g_i].timetosleep = SLEEPTIME;
            break;

        case 49:
            parseifelse(hittype[g_i].actorstayput == -1);
            break;
        case 5:
        {
            spritetype *s;
            short sect;
            s=&sprite[ps[g_p].i];
            if(sintable[g_sp->ang&2047]*(s->y-g_sp->y) +
               sintable[(g_sp->ang+512)&2047]*(s->x-g_sp->x) >= 0)
                j=cansee(g_sp->x,g_sp->y,g_sp->z-(TRAND%(52<<8)),g_sp->sectnum,
                    s->x,s->y,ps[g_p].oposz-(TRAND%(32<<8)),ps[g_p].cursectnum);
            else j=0;
            parseifelse(j==1);
            break;
        }
        case 6:
            parseifelse(hunt_hit(g_i) == 1);
            break;
        case 27:
            parseifelse( ifsquished(g_i, g_p) == 1);
            break;
        case 26:
            {
                j = g_sp->extra;
                if(g_sp->picnum == APLAYER)
                    j--;
                parseifelse(j < 0);
            }
            break;
        case 24:
            insptr++;
            g_t[5] = *insptr;
            g_t[4] = *(long *)(g_t[5]);       // Action
            g_t[1] = *(long *)(g_t[5]+4);       // move
            g_sp->hitag = *(long *)(g_t[5]+8);    // Ai
            g_t[0] = g_t[2] = g_t[3] = 0;
            if(g_sp->hitag&random_angle)
                g_sp->ang = TRAND&2047;
            insptr++;
            break;
        case 7:
            insptr++;
            g_t[2] = 0;
            g_t[3] = 0;
            g_t[4] = *insptr;
            insptr++;
            break;

        case 8:
            insptr++;
            if(get_hunt_pause()) parseifelse(0);
            else parseifelse(g_x < *insptr);
            if(g_x > MAXSLEEPDIST && hittype[g_i].timetosleep == 0)
                hittype[g_i].timetosleep = SLEEPTIME;
            break;
        case 9:
            insptr++;
            parseifelse(g_x > *insptr);
            if(g_x > MAXSLEEPDIST && hittype[g_i].timetosleep == 0)
                hittype[g_i].timetosleep = SLEEPTIME;
            break;
        case 10:
            insptr = (long *) *(insptr+1);
            break;
        case 100:
            insptr++;
            g_sp->extra += *insptr;
            insptr++;
            break;
        case 11:
            insptr++;
            g_sp->extra = *insptr;
            insptr++;
            break;
        case 133:
            switch (TRAND&1)
            {
            case 0:
                g_sp->ang = (+512+g_sp->ang+(TRAND&511))&2047;
                break;
            case 1:
                g_sp->ang = (-512+g_sp->ang-(TRAND&511))&2047;
                break;
            }
            insptr++;
            break;
        case 136:
            word_119BD8++;
            switch(word_119BD8) {
                case 1:spawn(g_i,5120);break;
                case 2:spawn(g_i,5120);break;
                case 3:spawn(g_i,5120);break;
                case 4:operateactivators(666,ps[g_p].i);break;
            }
            insptr++;
            break;
        case 146:
            g_sp->ang = TRAND&2047;
            g_sp->xvel = 25;
            insptr++;
            break;
        case 137:
            operateactivators(667,ps[g_p].i);
            insptr++;
            break;
        case 138:
            if (word_119BDA)
            {
                word_119BDA--;
                spawn(g_i, RABBIT);
            }
            insptr++;
            break;
        case 139:
            if (g_sp->pal == 31)
                earthquaketime = 4;
            else if (g_sp->pal == 32)
                earthquaketime = 6;
            insptr++;
            break;
        case 143:
            if (word_119BDC == 0)
            {
                short rnum = (TRAND&3)+1;
                if (rnum == 4)
                {
                    spritesound(262, g_i);
                    word_119BDC = 262;
                }
                else if (rnum == 1)
                {
                    spritesound(272, g_i);
                    word_119BDC = 272;
                }
                else if (rnum == 2)
                {
                    spritesound(273, g_i);
                    word_119BDC = 273;
                }
                else
                {
                    spritesound(273, g_i);
                    word_119BDC = 273;
                }
            }
            else
            {
                if (Sound[word_119BDC].num == 0)
                    spritesound(word_119BDC, g_i);
            }
            insptr++;
            break;
        case 144:
            if (Sound[411].num == 0)
                spritesound(411, g_i);
            insptr++;
            break;
        case 94:
            insptr++;

            if(ud.coop >= 1 && ud.multimode > 1)
            {
                if(*insptr == 0)
                {
                    for(j=0;j < ps[g_p].weapreccnt;j++)
                        if( ps[g_p].weaprecs[j] == g_sp->picnum )
                            break;

                    parseifelse(j < ps[g_p].weapreccnt && g_sp->owner == g_i);
                }
                else if(ps[g_p].weapreccnt < 256)
                {
                    ps[g_p].weaprecs[ps[g_p].weapreccnt++] = g_sp->picnum;
                    parseifelse(g_sp->owner == g_i);
                }
            }
            else parseifelse(0);
            break;
        case 95:
            insptr++;
            if(g_sp->picnum == APLAYER)
                g_sp->pal = ps[g_sp->yvel].palookup;
            else g_sp->pal = hittype[g_i].tempang;
            hittype[g_i].tempang = 0;
            break;
        case 104:
            insptr++;
            checkweapons(&ps[g_sp->yvel]);
            break;
        case 106:
            insptr++;
            break;
        case 97:
            insptr++;
            if(Sound[g_sp->yvel].num == 0)
                spritesound(g_sp->yvel,g_i);
            break;
        case 96:
            insptr++;

            if( ud.multimode > 1 && g_sp->picnum == APLAYER )
            {
                if(ps[otherp].quick_kick == 0)
                    ps[otherp].quick_kick = 14;
            }
            else if(g_sp->picnum != APLAYER && ps[g_p].quick_kick == 0)
                ps[g_p].quick_kick = 14;
            break;
        case 28:
            insptr++;

            j = ((*insptr)-g_sp->xrepeat)<<1;
            g_sp->xrepeat += ksgn(j);

            insptr++;

            if( ( g_sp->picnum == APLAYER && g_sp->yrepeat < 36 ) || *insptr < g_sp->yrepeat || ((g_sp->yrepeat*(tilesizy[g_sp->picnum]+8))<<2) < (hittype[g_i].floorz - hittype[g_i].ceilingz) )
            {
                j = ((*insptr)-g_sp->yrepeat)<<1;
                if( klabs(j) ) g_sp->yrepeat += ksgn(j);
            }

            insptr++;

            break;
        case 99:
            insptr++;
            g_sp->xrepeat = (char) *insptr;
            insptr++;
            g_sp->yrepeat = (char) *insptr;
            insptr++;
            break;
        case 13:
            break;
        case 127:
            insptr++;
            parseifelse((short)*insptr == ambientlotag[g_sp->ang]);
            break;
        case 128:
            insptr++;
            if (*insptr == 0)
                parseifelse(ambienthitag[g_sp->ang] > g_x);
            else if (*insptr == 1)
                parseifelse(ambienthitag[g_sp->ang] < g_x);
            insptr++;
            break;
        case 126:
            insptr++;
            hunt_sprite_sound(ambientlotag[g_sp->ang],g_i);
            break;
        case 125:
            insptr++;
            if (Sound[ambientlotag[g_sp->ang]].num == 0)
                hunt_sprite_sound(ambientlotag[g_sp->ang],g_i);
            break;
        case 87:
            insptr++;
            if( Sound[*insptr].num == 0 )
                hunt_sprite_sound((short) *insptr,g_i);
            insptr++;
            break;
        case 89:
            insptr++;
            if( Sound[*insptr].num > 0 )
                stopsound((short)*insptr);
            insptr++;
            break;
        case 92:
            insptr++;
            if(g_p == screenpeek || ud.coop==1)
                hunt_sprite_sound((short) *insptr,ps[screenpeek].i);
            insptr++;
            break;
        case 124:
            insptr++;
            hunt_status_actor(g_i);
            break;
        case 141:
            insptr++;
            ps[myconnectindex].raat609 = 150;
            break;
        case 119:
            insptr++;
            parseifelse(g_sp->extra > (short)*insptr);
            break;
        case 120:
            insptr++;
            parseifelse(g_sp->extra < (short)*insptr);
            break;
        case 15:
            insptr++;
            hunt_sprite_sound((short) *insptr,g_i);
            insptr++;
            break;
        case 84:
            insptr++;
            ps[g_p].tipincs = 26;
            break;
        case 112:
            if (g_sp->filler == 1)
            {
                j = 1;
                g_sp->filler++;
            }
            else
                j = 0;
            parseifelse(j > 0);
            break;
        case 111:
            parseifelse(find_new_spot(g_i));
            break;
        case 123:
            insptr++;
            hunt_world_actor(g_i);
            break;
        case 16:
            insptr++;
            g_sp->xoffset = 0;
            g_sp->yoffset = 0;
//            if(!gotz)
            {
                long c;
                short sphit;
                
                sphit = 0;
                if (sector[g_sp->sectnum].lotag == 801)
                {
                    if (g_sp->picnum == ROCK)
                    {
                        spawn(g_i, ROCK2);
                        spawn(g_i, ROCK2);
                        deletesprite(g_i);
                    }
                }
                else if (sector[g_sp->sectnum].lotag == 802)
                {
                    if (g_sp->picnum != APLAYER && badguy(g_sp) && g_sp->z == hittype[g_i].floorz-FOURSLEIGHT)
                    {
                        guts(g_sp, JIBS6, 5, g_p);
                        spritesound(SQUISHED, g_i);
                        deletesprite(g_i);
                    }
                }
                else if (sector[g_sp->sectnum].lotag == 803)
                {
                    if (g_sp->picnum == ROCK2)
                        deletesprite(g_i);
                }
                else
                if(sector[g_sp->sectnum].lotag == 800)
                {
                    if (g_sp->picnum == 40)
                    {
                        deletesprite(g_i);
                        break;
                    }
                    if (g_sp->picnum != APLAYER && (badguy(g_sp) || g_sp->picnum == HEN || g_sp->picnum == COW || g_sp->picnum == DOGRUN || g_sp->picnum == RABBIT) && g_sp->filler < 128)
                    {
                        g_sp->z = hittype[g_i].floorz-FOURSLEIGHT;
                        g_sp->zvel = 8000;
                        g_sp->extra = 0;
                        g_sp->filler++;
                        sphit = 1;
                    }
                    else if (g_sp->picnum != APLAYER)
                    {
                        if (!g_sp->filler)
                            deletesprite(g_i);
                        break;
                    }
                    hittype[g_i].picnum = SHOTSPARK1;
                    hittype[g_i].extra = 1;
                }
                else if (sector[g_sp->sectnum].floorpicnum == RRTILE7820 || sector[g_sp->sectnum].floorpicnum == RRTILE7768)
                {
                    if (g_sp->picnum != MINION && g_sp->pal != 19)
                    {
                        if ((TRAND&3) == 1)
                        {
                            hittype[g_i].picnum = SHOTSPARK1;
                            hittype[g_i].extra = 5;
                        }
                    }
                }
                if( floorspace(g_sp->sectnum) )
                    c = 0;
                else
                {
                    if( ceilingspace(g_sp->sectnum) || sector[g_sp->sectnum].lotag == 2)
                        c = gc/6;
                    else c = gc;
                }

                if( hittype[g_i].cgg <= 0 || (sector[g_sp->sectnum].floorstat&2) )
                {
                    getglobalz(g_i);
                    hittype[g_i].cgg = 6;
                }
                else hittype[g_i].cgg --;

                if( g_sp->z < (hittype[g_i].floorz-FOURSLEIGHT) )
                {
                    g_sp->zvel += c;
                    g_sp->z+=g_sp->zvel;

                    if(g_sp->zvel > 6144) g_sp->zvel = 6144;
                }
                else
                {
                    g_sp->z = hittype[g_i].floorz - FOURSLEIGHT;

                    if( badguy(g_sp) || ( g_sp->picnum == APLAYER && g_sp->owner >= 0) )
                    {

                        if( g_sp->zvel > 3084 && g_sp->extra <= 1)
                        {
                            if(g_sp->pal != 1 && g_sp->picnum != DRONE)
                            {
                                if(g_sp->picnum == APLAYER && g_sp->extra > 0)
                                    goto SKIPJIBS;
                                if (sphit)
                                {
                                    guts(g_sp,JIBS6,5,g_p);
                                    spritesound(69,g_i);
                                }
                                else
                                {
                                    guts(g_sp,JIBS6,15,g_p);
                                    spritesound(69,g_i);
                                    spawn(g_i,BLOODPOOL);
                                }
                            }

                            SKIPJIBS:

                            hittype[g_i].picnum = SHOTSPARK1;
                            hittype[g_i].extra = 1;
                            g_sp->zvel = 0;
                        }
                        else if(g_sp->zvel > 2048 && sector[g_sp->sectnum].lotag != 1)
                        {

                            j = g_sp->sectnum;
                            pushmove(&g_sp->x,&g_sp->y,&g_sp->z,&j,128L,(4L<<8),(4L<<8),CLIPMASK0);
                            if(j != g_sp->sectnum && j >= 0 && j < MAXSECTORS)
                                changespritesect(g_i,j);


                        }
                    }
                    if(sector[g_sp->sectnum].lotag == 1)
                        switch (g_sp->picnum)
                        {
                            case HULKBOAT:
                                g_sp->z += (12<<8);
                                break;
                            case MINIONBOAT:
                                g_sp->z += (3<<8);
                                break;
                            case EMPTYBOAT:
                                g_sp->z += (6<<8);
                                break;
                            case DRONE:
                                break;
                            case BIKER:
                                g_sp->z += (24<<8);
                                break;
                            default:
                                g_sp->z += (24<<8);
                                break;
                        }
                    else g_sp->zvel = 0;
                }
            }
            break;
        case 4:
        case 12:
        case 18:
            return 1;
        case 30:
            insptr++;
            return 1;
        case 2:
            insptr++;
            if( ps[g_p].ammo_amount[*insptr] >= max_ammo_amount[*insptr] )
            {
                killit_flag = 2;
                break;
            }
            addammo( *insptr, &ps[g_p], *(insptr+1) );
            if(ps[g_p].curr_weapon == KNEE_WEAPON)
                if( ps[g_p].gotweapon[*insptr] )
                    addweapon( &ps[g_p], *insptr );
            insptr += 2;
            break;
        case 86:
            insptr++;
            lotsofmoney(g_sp,*insptr);
            insptr++;
            break;
        case 102:
            insptr++;
            lotsofmail(g_sp,*insptr);
            insptr++;
            break;
        case 105:
            insptr++;
            hittype[g_i].timetosleep = (short)*insptr;
            insptr++;
            break;
        case 103:
            insptr++;
            lotsofpaper(g_sp,*insptr);
            insptr++;
            break;
        case 88:
            insptr++;
            insptr++;
            break;
        case 93:
            insptr++;
            spriteglass(g_i,*insptr);
            insptr++;
            break;
        case 22:
            insptr++;
            killit_flag = 1;
            break;
        case 23:
            insptr++;
            if( ps[g_p].gotweapon[*insptr] == 0 ) addweapon( &ps[g_p], *insptr );
            else if( ps[g_p].ammo_amount[*insptr] >= max_ammo_amount[*insptr] )
            {
                 killit_flag = 2;
                 break;
            }
            addammo( *insptr, &ps[g_p], *(insptr+1) );
            if(ps[g_p].curr_weapon == KNEE_WEAPON)
                if( ps[g_p].gotweapon[*insptr] )
                    addweapon( &ps[g_p], *insptr );
            insptr+=2;
            break;
        case 68:
            insptr++;
            debug_line((unsigned)source_name,0x555);
            printf(integer_format,*insptr);
            insptr++;
            break;
        case 69:
            insptr++;
            ps[g_p].timebeforeexit = *insptr;
            ps[g_p].customexitsound = -1;
            ud.eog = 1;
            insptr++;
            break;
        case 113:
            insptr++;
            ps[g_p].drink_amt += *insptr;
            j = sprite[ps[g_p].i].extra;
            if (j > 0)
                j += *insptr;
            if (j > max_player_health * 2)
                j = max_player_health * 2;
            if (j < 0)
                j = 0;

            if(ud.god == 0)
            {
                if(*insptr > 0)
                {
                    if( ( j - *insptr ) < (max_player_health>>2) &&
                        j >= (max_player_health>>2) )
                            spritesound(DUKE_GOTHEALTHATLOW,ps[g_p].i);

                    ps[g_p].last_extra = j;
                }

                sprite[ps[g_p].i].extra = j;
            }
            if (ps[g_p].drink_amt > 100)
                ps[g_p].drink_amt = 100;
            ps[g_p].at596 = 1;

            if (sprite[ps[g_p].i].extra >= max_player_health)
            {
                sprite[ps[g_p].i].extra = max_player_health;
                ps[g_p].last_extra = max_player_health;
            }
            insptr++;
            break;
        case 117:
            insptr++;
            movesprite(g_i,sintable[(g_sp->ang+1024)&2047]>>10,sintable[(g_sp->ang+512)&2047]>>10,g_sp->zvel,CLIPMASK0);
            break;
        case 118:
            insptr++;
            movesprite(g_i,sintable[(g_sp->ang-0)&2047]>>10,sintable[(g_sp->ang-512)&2047]>>10,g_sp->zvel,CLIPMASK0);
            break;
        case 116:
            insptr++;
            hunt_place_actor(g_i);
            break;
        case 115:
            insptr++;
            {
                spritetype *js;
                short lotag, hitag;
                short k, jj;
                short wi, wj;
                short spr;
                short nextk, nextjj;
                short wallstart2, wallend2;
                short sectnum;
                short wallstart, wallend;

                hitag = 0;
                k = headspritesect[g_sp->sectnum];
                while (k != -1)
                {
                    nextk = nextspritesect[k];
                    if (sprite[k].picnum == RRTILE63)
                    {
                        lotag = sprite[k].lotag;
                        spr = k;
                        if (sprite[k].hitag)
                            hitag = sprite[k].hitag;
                    }
                    k = nextk;
                }
                jj = headspritestat[100];
                while (jj >= 0)
                {
                    nextjj = nextspritestat[jj];
                    js = &sprite[jj];
                    if (hitag)
                        if (hitag == js->hitag)
                    {
                        k = headspritesect[js->sectnum];
                        while (k != -1)
                        {
                            nextk = nextspritesect[k];
                            if (sprite[k].picnum == DESTRUCTO)
                            {
                                hittype[k].picnum = SHOTSPARK1;
                                hittype[k].extra = 1;
                            }
                            k = nextk;
                        }
                    }
                    if (sprite[spr].sectnum != js->sectnum)
                        if (lotag == js->lotag)
                    {
                        sectnum = sprite[spr].sectnum;
                        wallstart = sector[sectnum].wallptr;
                        wallend = wallstart+sector[sectnum].wallnum;
                        wallstart2 = sector[js->sectnum].wallptr;
                        wallend2 = wallstart2+sector[js->sectnum].wallnum;
                        for (wi = wallstart,wj = wallstart2; wi < wallend; wi++,wj++)
                        {
                            wall[wi].picnum = wall[wj].picnum;
                            wall[wi].overpicnum = wall[wj].overpicnum;
                            wall[wi].shade = wall[wj].shade;
                            wall[wi].xrepeat = wall[wj].xrepeat;
                            wall[wi].yrepeat = wall[wj].yrepeat;
                            wall[wi].xpanning = wall[wj].xpanning;
                            wall[wi].ypanning = wall[wj].ypanning;
                            if (wall[wi].nextwall != -1)
                            {
                                wall[wi].cstat = 0;
                                wall[wall[wi].nextwall].cstat = 0;
                            }
                        }
                        sector[sectnum].floorz = sector[js->sectnum].floorz;
                        sector[sectnum].ceilingz = sector[js->sectnum].ceilingz;
                        sector[sectnum].ceilingstat = sector[js->sectnum].ceilingstat;
                        sector[sectnum].floorstat = sector[js->sectnum].floorstat;
                        sector[sectnum].ceilingpicnum = sector[js->sectnum].ceilingpicnum;
                        sector[sectnum].ceilingheinum = sector[js->sectnum].ceilingheinum;
                        sector[sectnum].ceilingshade = sector[js->sectnum].ceilingshade;
                        sector[sectnum].ceilingpal = sector[js->sectnum].ceilingpal;
                        sector[sectnum].ceilingxpanning = sector[js->sectnum].ceilingxpanning;
                        sector[sectnum].ceilingypanning = sector[js->sectnum].ceilingypanning;
                        sector[sectnum].floorpicnum = sector[js->sectnum].floorpicnum;
                        sector[sectnum].floorheinum = sector[js->sectnum].floorheinum;
                        sector[sectnum].floorshade = sector[js->sectnum].floorshade;
                        sector[sectnum].floorpal = sector[js->sectnum].floorpal;
                        sector[sectnum].floorxpanning = sector[js->sectnum].floorxpanning;
                        sector[sectnum].floorypanning = sector[js->sectnum].floorypanning;
                        sector[sectnum].visibility = sector[js->sectnum].visibility;
                        sector[sectnum].filler = sector[js->sectnum].filler;
                        sector[sectnum].lotag = sector[js->sectnum].lotag;
                        sector[sectnum].hitag = sector[js->sectnum].hitag;
                        sector[sectnum].extra = sector[js->sectnum].extra;
                    }
                    jj = nextjj;
                }
                k = headspritesect[g_sp->sectnum];
                while (k != -1)
                {
                    nextk = nextspritesect[k];
                    switch (sprite[k].picnum)
                    {
                        case DESTRUCTO:
                        case RRTILE63:
                        case TORNADO:
                        case APLAYER:
                        case COOT:
                            break;
                        default:
                            deletesprite(k);
                            break;
                    }
                    k = nextk;
                }
            }
            break;
        case 114:
            insptr++;
            ps[g_p].eat += *insptr;
            if (ps[g_p].eat > 100)
            {
                ps[g_p].eat = 100;
            }
            ps[g_p].drink_amt -= *insptr;
            if (ps[g_p].drink_amt < 0)
                ps[g_p].drink_amt = 0;
            j = sprite[ps[g_p].i].extra;
            if (g_sp->picnum != ATOMICHEALTH)
            {
                if (j > max_player_health && *insptr > 0)
                {
                    insptr++;
                    break;
                }
                else
                {
                    if (j > 0)
                        j += (*insptr)*3;
                    if ( j > max_player_health && *insptr > 0 )
                        j = max_player_health;
                }
            }
            else
            {
                if( j > 0 )
                    j += *insptr;
                if ( j > (max_player_health<<1) )
                    j = (max_player_health<<1);
            }

            if(j < 0) j = 0;

            if(ud.god == 0)
            {
                if(*insptr > 0)
                {
                    if( ( j - *insptr ) < (max_player_health>>2) &&
                        j >= (max_player_health>>2) )
                            spritesound(229,ps[g_p].i);

                    ps[g_p].last_extra = j;
                }

                sprite[ps[g_p].i].extra = j;
            }

            insptr++;
            break;
        case 25:
            insptr++;

            j = sprite[ps[g_p].i].extra;

            if(g_sp->picnum != ATOMICHEALTH)
            {
                if( j > max_player_health && *insptr > 0 )
                {
                    insptr++;
                    break;
                }
                else
                {
                    if(j > 0)
                        j += *insptr;
                    if ( j > max_player_health && *insptr > 0 )
                        j = max_player_health;
                }
            }
            else
            {
                if( j > 0 )
                    j += *insptr;
                if ( j > (max_player_health<<1) )
                    j = (max_player_health<<1);
            }

            if(j < 0) j = 0;

            if(ud.god == 0)
            {
                if(*insptr > 0)
                {
                    if( ( j - *insptr ) < (max_player_health>>2) &&
                        j >= (max_player_health>>2) )
                            spritesound(229,ps[g_p].i);

                    ps[g_p].last_extra = j;
                }

                sprite[ps[g_p].i].extra = j;
            }

            insptr++;
            break;
        case 17:
            {
                long *tempscrptr;

                tempscrptr = insptr+2;

                insptr = (long *) *(insptr+1);
                while(1) if(parse()) break;
                insptr = tempscrptr;
            }
            break;
        case 29:
            insptr++;
            while(1) if(parse()) break;
            break;
        case 32:
            g_t[0]=0;
            insptr++;
            g_t[1] = *insptr;
            insptr++;
            g_sp->hitag = *insptr;
            insptr++;
            if(g_sp->hitag&random_angle)
                g_sp->ang = TRAND&2047;
            break;
        case 31:
            insptr++;
            if(g_sp->sectnum >= 0 && g_sp->sectnum < MAXSECTORS)
                spawn(g_i,*insptr);
            insptr++;
            break;
        case 33:
            insptr++;
            parseifelse( hittype[g_i].picnum == *insptr);
            break;
        case 21:
            insptr++;
            parseifelse(g_t[5] == *insptr);
            break;
        case 34:
            insptr++;
            parseifelse(g_t[4] == *insptr);
            break;
        case 35:
            insptr++;
            parseifelse(g_t[2] >= *insptr);
            break;
        case 36:
            insptr++;
            g_t[2] = 0;
            break;
        case 37:
            {
                short dnum;

                insptr++;
                dnum = *insptr;
                insptr++;

                if(g_sp->sectnum >= 0 && g_sp->sectnum < MAXSECTORS)
                    for(j=(*insptr)-1;j>=0;j--)
                {
                    if(dnum == SCRAP1)
                        s = 0;
                    else s = (TRAND%3);

                    l = EGS(g_sp->sectnum,
                            g_sp->x+(TRAND&255)-128,g_sp->y+(TRAND&255)-128,g_sp->z-(8<<8)-(TRAND&8191),
                            dnum+s,g_sp->shade,32+(TRAND&15),32+(TRAND&15),
                            TRAND&2047,(TRAND&127)+32,
                            -(TRAND&2047),g_i,5);
                    if(dnum == SCRAP1)
                        sprite[l].yvel = weaponsandammosprites[j%14];
                    else sprite[l].yvel = -1;
                    sprite[l].pal = g_sp->pal;
                }
                insptr++;
            }
            break;
        case 52:
            insptr++;
            g_t[0] = (short) *insptr;
            insptr++;
            break;
        case 101:
            insptr++;
            g_sp->cstat |= (short)*insptr;
            insptr++;
            break;
        case 40:
            insptr++;
            g_sp->cstat = (short) *insptr;
            insptr++;
            break;
        case 140:
            insptr++;
            g_sp->clipdist = (char)*insptr;
            insptr++;
            break;
        case 142:
            insptr++;
            g_sp->picnum = (short)*insptr;
            insptr++;
            break;
        case 41:
            insptr++;
            parseifelse(g_t[1] == *insptr);
            break;
        case 42:
            insptr++;

            if(ud.multimode < 2)
            {
                if( lastsavedpos >= 0 && ud.recstat != 2 )
                {
                    ps[g_p].gm = MODE_MENU;
                    KB_ClearKeyDown(sc_Space);
                    cmenu(15000);
                }
                else ps[g_p].gm = MODE_RESTART;
                killit_flag = 2;
            }
            else
            {
                pickrandomspot(g_p);
                g_sp->x = hittype[g_i].bposx = ps[g_p].bobposx = ps[g_p].oposx = ps[g_p].posx;
                g_sp->y = hittype[g_i].bposy = ps[g_p].bobposy = ps[g_p].oposy =ps[g_p].posy;
                g_sp->z = hittype[g_i].bposy = ps[g_p].oposz =ps[g_p].posz;
                updatesector(ps[g_p].posx,ps[g_p].posy,&ps[g_p].cursectnum);
                setsprite(ps[g_p].i,ps[g_p].posx,ps[g_p].posy,ps[g_p].posz+PHEIGHT);
                g_sp->cstat = 257;

                g_sp->shade = -12;
                g_sp->clipdist = 32;
                g_sp->xrepeat = 24;
                g_sp->yrepeat = 17;
                g_sp->owner = g_i;
                g_sp->xoffset = 0;
                g_sp->pal = ps[g_p].palookup;

                ps[g_p].last_extra = g_sp->extra = max_player_health;
                ps[g_p].wantweaponfire = -1;
                ps[g_p].horiz = 100;
                ps[g_p].on_crane = -1;
                ps[g_p].frag_ps = g_p;
                ps[g_p].horizoff = 0;
                ps[g_p].opyoff = 0;
                ps[g_p].wackedbyactor = -1;
                ps[g_p].shield_amount = max_armour_amount;
                ps[g_p].dead_flag = 0;
                ps[g_p].pals_time = 0;
                ps[g_p].footprintcount = 0;
                ps[g_p].weapreccnt = 0;
                ps[g_p].fta = 0;
                ps[g_p].ftq = 0;
                ps[g_p].posxv = ps[g_p].posyv = 0;

                ps[g_p].falling_counter = 0;

                hittype[g_i].extra = -1;
                hittype[g_i].owner = g_i;

                hittype[g_i].cgg = 0;
                hittype[g_i].movflag = 0;
                hittype[g_i].tempang = 0;
                hittype[g_i].actorstayput = -1;
                hittype[g_i].dispicnum = 0;
                hittype[g_i].owner = ps[g_p].i;

                resetinventory(g_p);
                resetweapons(g_p);

                cameradist = 0;
                cameraclock = totalclock;
            }
            setpal(&ps[g_p]);

            break;
        case 130:
            parseifelse(ud.coop || numplayers > 2);
            break;
        case 129:
            parseifelse( klabs(g_sp->z-sector[g_sp->sectnum].floorz) < (32<<8) && sector[g_sp->sectnum].floorpicnum == 3073);
            break;
        case 43:
            parseifelse(sector[g_sp->sectnum].hitag == 2003);
            break;
        case 131:
            parseifelse(ps[g_p].MotoSpeed > 60);
            break;
        case 134:
            parseifelse(ps[g_p].OnMotorcycle == 1);
            break;
        case 135:
            parseifelse(ps[g_p].OnBoat == 1);
            break;
        case 145:
            g_sp->xrepeat--;
            g_sp->yrepeat--;
            parseifelse(g_sp->xrepeat <= 5);
            break;
        case 132:
            parseifelse(hunt_world_condition(g_i,g_p));
            break;
        case 44:
            parseifelse(sector[g_sp->sectnum].hitag == 2003 && klabs(g_sp->z-sector[g_sp->sectnum].floorz) < (32<<8));
            break;
        case 46:
            insptr++;
            parseifelse(g_t[0] >= *insptr);
            break;
        case 53:
            insptr++;
            parseifelse(g_sp->picnum == *insptr);
            break;
        case 47:
            insptr++;
            g_t[0] = 0;
            break;
        case 48:
            insptr+=2;
            switch(*(insptr-1))
            {
                case 0:
                    ps[g_p].steroids_amount = *insptr;
                    ps[g_p].inven_icon = 2;
                    break;
                case 1:
                    ps[g_p].shield_amount +=          *insptr;// 100;
                    if(ps[g_p].shield_amount > max_player_health)
                        ps[g_p].shield_amount = max_player_health;
                    break;
                case 2:
                    ps[g_p].scuba_amount =             *insptr;// 1600;
                    ps[g_p].inven_icon = 6;
                    break;
                case 3:
                    ps[g_p].holoduke_amount =          *insptr;// 1600;
                    ps[g_p].inven_icon = 3;
                    break;
                case 4:
                    ps[g_p].jetpack_amount =           *insptr;// 1600;
                    ps[g_p].inven_icon = 4;
                    break;
                case 6:
                    switch(g_sp->lotag)
                    {
                        case 100: ps[g_p].keys[1] = 1;break;
                        case 101: ps[g_p].keys[2] = 1;break;
                        case 102: ps[g_p].keys[3] = 1;break;
                        case 103: ps[g_p].keys[4] = 1;break;
                    }
                    break;
                case 7:
                    ps[g_p].heat_amount = *insptr;
                    ps[g_p].inven_icon = 5;
                    break;
                case 9:
                    ps[g_p].inven_icon = 1;
                    ps[g_p].firstaid_amount = *insptr;
                    break;
                case 10:
                    ps[g_p].inven_icon = 7;
                    ps[g_p].boot_amount = *insptr;
                    break;
            }
            insptr++;
            break;
        case 50:
            hitradius(g_i,*(insptr+1),*(insptr+2),*(insptr+3),*(insptr+4),*(insptr+5));
            insptr+=6;
            break;
        case 51:
            {
                insptr++;

                l = *insptr;
                j = 0;

                s = g_sp->xvel;

                if( (l&8) && ps[g_p].on_ground && (sync[g_p].bits&2) )
                       j = 1;
                else if( (l&16) && ps[g_p].jumping_counter == 0 && !ps[g_p].on_ground &&
                    ps[g_p].poszv > 2048 )
                        j = 1;
                else if( (l&32) && ps[g_p].jumping_counter > 348 )
                       j = 1;
                else if( (l&1) && s >= 0 && s < 8)
                       j = 1;
                else if( (l&2) && s >= 8 && !(sync[g_p].bits&(1<<5)) )
                       j = 1;
                else if( (l&4) && s >= 8 && sync[g_p].bits&(1<<5) )
                       j = 1;
                else if( (l&64) && ps[g_p].posz < (g_sp->z-(48<<8)) )
                       j = 1;
                else if( (l&128) && s <= -8 && !(sync[g_p].bits&(1<<5)) )
                       j = 1;
                else if( (l&256) && s <= -8 && (sync[g_p].bits&(1<<5)) )
                       j = 1;
                else if( (l&512) && player_touched_sprite(g_sp,g_p) )
                       j = 1;
                else if( (l&1024) && ps[g_p].deer_at60f && !get_hunt_pause() )
                       j = 1;
                else if( (l&2048) && ps[g_p].jetpack_on )
                       j = 1;
                else if( (l&4096) && footstep_sound(g_sp,g_p) )
                       j = 1;
                else if( (l&8192) && player_fired_gun_near(g_sp,g_p))
                       j = 1;
                else if( (l&16384) && sprite[ps[g_p].i].xrepeat > 8 && sprite[ps[g_p].i].extra > 0 && ps[g_p].timebeforeexit == 0 )
                       j = 1;
                else if( (l&32768) && sprite[ps[g_p].i].extra <= 0)
                       j = 1;
                else if( (l&65536L) )
                {
                    if(g_sp->picnum == APLAYER && ud.multimode > 1)
                        j = getincangle(ps[otherp].ang,getangle(ps[g_p].posx-ps[otherp].posx,ps[g_p].posy-ps[otherp].posy));
                    else
                        j = getincangle(ps[g_p].ang,getangle(g_sp->x-ps[g_p].posx,g_sp->y-ps[g_p].posy));

                    if( j > -128 && j < 128 )
                        j = 1;
                    else
                        j = 0;
                }

                parseifelse((long) j);

            }
            break;
        case 56:
            insptr++;
            parseifelse(g_sp->extra <= *insptr);
            break;
        case 58:
            insptr += 2;
            guts(g_sp,*(insptr-1),*insptr,g_p);
            insptr++;
            break;
        case 59:
            insptr++;
//            if(g_sp->owner >= 0 && sprite[g_sp->owner].picnum == *insptr)
  //              parseifelse(1);
//            else
            parseifelse( hittype[g_i].picnum == *insptr);
            break;
        case 121:
            insptr++;
            forceplayerangle(&ps[g_p]);
            ps[g_p].posxv -= sintable[(ps[g_p].ang+512)&2047]<<7;
            ps[g_p].posyv -= sintable[ps[g_p].ang&2047]<<7;
            return 0;
        case 61:
            insptr++;
            ps[g_p].posxv -= sintable[(ps[g_p].ang+512)&2047]<<10;
            ps[g_p].posyv -= sintable[ps[g_p].ang&2047]<<10;
            ps[g_p].jumping_counter = 767;
            ps[g_p].jumping_toggle = 1;
            return 0;
        case 62:
            insptr++;
            parseifelse( (( hittype[g_i].floorz - hittype[g_i].ceilingz ) >> 8 ) < *insptr);
            break;
        case 63:
            parseifelse( sync[g_p].bits&(1<<29));
            break;
        case 64:
            parseifelse(sector[g_sp->sectnum].hitag==2000);
            break;
        case 65:
            parseifelse(ud.multimode > 1);
            break;
        case 66:
            insptr++;
            if( sector[g_sp->sectnum].lotag == 0 )
            {
                neartag(g_sp->x,g_sp->y,g_sp->z-(32<<8),g_sp->sectnum,g_sp->ang,&neartagsector,&neartagwall,&neartagsprite,&neartaghitdist,768L,1);
                if( neartagsector >= 0 && isanearoperator(sector[neartagsector].lotag) )
                    if( (sector[neartagsector].lotag&0xff) == 23 || sector[neartagsector].floorz == sector[neartagsector].ceilingz )
                        if( (sector[neartagsector].lotag&16384) == 0 )
                            if( (sector[neartagsector].lotag&32768) == 0 )
                        {
                            j = headspritesect[neartagsector];
                            while(j >= 0)
                            {
                                if(sprite[j].picnum == ACTIVATOR)
                                    break;
                                j = nextspritesect[j];
                            }
                            if(j == -1)
                                operatesectors(neartagsector,g_i);
                        }
            }
            break;
        case 67:
            parseifelse(ceilingspace(g_sp->sectnum));
            break;

        case 74:
            insptr++;
            if(g_sp->picnum != APLAYER)
                hittype[g_i].tempang = g_sp->pal;
            g_sp->pal = *insptr;
            insptr++;
            break;

        case 77:
            insptr++;
            g_sp->picnum = *insptr;
            insptr++;
            break;

        case 70:
            parseifelse( dodge(g_sp) == 1);
            break;
        case 71:
            if( badguy(g_sp) )
                parseifelse( ud.respawn_monsters );
            else if( inventory(g_sp) )
                parseifelse( ud.respawn_inventory );
            else
                parseifelse( ud.respawn_items );
            break;
        case 72:
            insptr++;
//            getglobalz(g_i);
            parseifelse( (hittype[g_i].floorz - g_sp->z) <= ((*insptr)<<8));
            break;
        case 73:
            insptr++;
//            getglobalz(g_i);
            parseifelse( ( g_sp->z - hittype[g_i].ceilingz ) <= ((*insptr)<<8));
            break;
        case 14:

            insptr++;
            ps[g_p].pals_time = *insptr;
            insptr++;
            for(j=0;j<3;j++)
            {
                ps[g_p].pals[j] = *insptr;
                insptr++;
            }
            break;

/*        case 74:
            insptr++;
            getglobalz(g_i);
            parseifelse( (( hittype[g_i].floorz - hittype[g_i].ceilingz ) >> 8 ) >= *insptr);
            break;
*/
        case 78:
            insptr++;
            parseifelse( sprite[ps[g_p].i].extra < *insptr);
            break;

        case 75:
            {
                insptr++;
                j = 0;
                switch(*(insptr++))
                {
                    case 0:if( ps[g_p].steroids_amount != *insptr)
                           j = 1;
                        break;
                    case 1:if(ps[g_p].shield_amount != max_player_health )
                            j = 1;
                        break;
                    case 2:if(ps[g_p].scuba_amount != *insptr) j = 1;break;
                    case 3:if(ps[g_p].holoduke_amount != *insptr) j = 1;break;
                    case 4:if(ps[g_p].jetpack_amount != *insptr) j = 1;break;
                    case 6:
                        switch(g_sp->lotag)
                        {
                            case 100: if(ps[g_p].keys[1]) j = 1;break;
                            case 101: if(ps[g_p].keys[2]) j = 1;break;
                            case 102: if(ps[g_p].keys[3]) j = 1;break;
                            case 103: if(ps[g_p].keys[4]) j = 1;break;
                        }
                        break;
                    case 7:if(ps[g_p].heat_amount != *insptr) j = 1;break;
                    case 9:
                        if(ps[g_p].firstaid_amount != *insptr) j = 1;break;
                    case 10:
                        if(ps[g_p].boot_amount != *insptr) j = 1;break;
                }

                parseifelse(j);
                break;
            }
        case 38:
            insptr++;
            if( ps[g_p].knee_incs == 0 && sprite[ps[g_p].i].xrepeat >= 9 )
                if( cansee(g_sp->x,g_sp->y,g_sp->z-(4<<8),g_sp->sectnum,ps[g_p].posx,ps[g_p].posy,ps[g_p].posz+(16<<8),sprite[ps[g_p].i].sectnum) )
            {
                ps[g_p].knee_incs = 1;
                if(ps[g_p].weapon_pos == 0)
                    ps[g_p].weapon_pos = -1;
                ps[g_p].actorsqu = g_i;
            }
            break;
        case 90:
            {
                short s1;

                s1 = g_sp->sectnum;

                j = 0;

                    updatesector(g_sp->x+108,g_sp->y+108,&s1);
                    if( s1 == g_sp->sectnum )
                    {
                        updatesector(g_sp->x-108,g_sp->y-108,&s1);
                        if( s1 == g_sp->sectnum )
                        {
                            updatesector(g_sp->x+108,g_sp->y-108,&s1);
                            if( s1 == g_sp->sectnum )
                            {
                                updatesector(g_sp->x-108,g_sp->y+108,&s1);
                                if( s1 == g_sp->sectnum )
                                    j = 1;
                            }
                        }
                    }
                    parseifelse( j );
            }

            break;
        case 80:
            insptr++;
            FTA(*insptr,&ps[g_p]);
            insptr++;
            break;
        case 81:
            parseifelse( floorspace(g_sp->sectnum));
            break;
        case 82:
            parseifelse( (hittype[g_i].movflag&49152) > 16384 );
            break;
        case 83:
            insptr++;
            switch(g_sp->picnum)
            {
                case FEM10:
                case NAKED1:
                case STATUE:
                    if(g_sp->yvel) operaterespawns(g_sp->yvel);
                    break;
                default:
                    if(g_sp->hitag >= 0) operaterespawns(g_sp->hitag);
                    break;
            }
            break;
        case 85:
            insptr++;
            parseifelse( g_sp->pal == *insptr);
            break;

        case 109:

            for(j=0;j<NUM_SOUNDS;j++)
                if( SoundOwner[j][0].i == g_i )
                    break;

            parseifelse( j == NUM_SOUNDS );
            break;
        default:
            killit_flag = 1;
            break;
    }
    return 0;
}

