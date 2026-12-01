/*
 * Adapted from NBlood/Redneck-Rampage-RE player3.c, Deer player input.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/player3.c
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
    long deer_at60f,deer_at613,deer_at617,deer_at61b,deer_at61f;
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

typedef struct {long dx,dy,dz,dyaw,dpitch,droll;} ControlInfo;
struct input {signed char avel,horz;short fvel,svel;unsigned long bits;};
extern struct input loc;
extern long vel,svel,angvel,horiz,totalclock,lastcontroltime,turnheldtime;
extern long sneak_time,sneak_on,last_input_z,input_poll_count;
extern long fricxv,fricyv;
extern unsigned long CONTROL_ButtonState1,CONTROL_ButtonState2;
extern int CONTROL_JoystickEnabled;
extern unsigned char keystatus[256],gamequit;
extern char multiflag;
extern signed char multiwhat,multipos;
extern short numplayers,myang,sintable[2048];
#define BUTTON(x) (((x)>31)?((CONTROL_ButtonState2>>((x)-32))&1):((CONTROL_ButtonState1>>(x))&1))
void CONTROL_GetInput(ControlInfo *);
#pragma aux CONTROL_GetInput modify exact [eax]
int get_hunt_pause(void);
#pragma aux get_hunt_pause modify exact [eax]
void random_say_it(unsigned long);
#pragma aux random_say_it modify exact [eax]
void hunt_key_input(void);
#pragma aux hunt_key_input modify exact [eax]
extern char shoot_label[],invalid_weapon_player[];
void check_player(short,const char *);
#pragma aux check_player modify exact [eax]
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void fire_weapon0(short);
#pragma aux fire_weapon0 modify exact [eax]
void fire_weapon12(short);
#pragma aux fire_weapon12 modify exact [eax]
void fire_weapon3(short);
#pragma aux fire_weapon3 modify exact [eax]
void fire_weapon4(short);
#pragma aux fire_weapon4 modify exact [eax]
void display_weapon0(short);
#pragma aux display_weapon0 modify exact [eax]
void display_weapon12(short,int);
#pragma aux display_weapon12 modify exact [eax edx]
void display_weapon3(short);
#pragma aux display_weapon3 modify exact [eax]
void display_weapon4(short);
#pragma aux display_weapon4 modify exact [eax]
void display_hunt_weapon(short snum)
{
 if(snum<0 || snum>=numplayers){print_notice(invalid_weapon_player);return;}
 switch(ps[snum].deer_at61f)
 {
 case 0:display_weapon0(snum);break;
 case 1:display_weapon12(snum,0);break;
 case 2:display_weapon12(snum,1);break;
 case 3:display_weapon3(snum);break;
 case 4:display_weapon4(snum);break;
 }
}
