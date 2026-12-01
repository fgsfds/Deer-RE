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
long mulscale9(long,short);
#pragma aux mulscale9 = "imul edx" "shrd eax,edx,9" parm nomemory [eax][edx] value [eax] modify exact [eax edx];

void clear_sneaking(void)
{
 sneak_time=0;sneak_on=0;
}
int get_sneaking(void)
{
    if(totalclock-sneak_time>=30 && BUTTON(10))
    {
        sneak_time=totalclock;
        sneak_on^=1;
    }
    return sneak_on;
}
void get_player_input(short snum)
{
    ControlInfo info;
    long tics;
    /* Retain the original stack-resident sneak state across input updates. */
    volatile int sneaking;int running,strafe,forward,backward,jumping;
    long turnamount,keymove,momx,momy;
    short daang;
    struct player_struct *p;
    p=&ps[snum];
    momx=momy=0;
    CONTROL_GetInput(&info);
    if((p->gm&1)||(p->gm&16)||(ud.pause_on && !(keystatus[89]!=0)))
    {
        loc.fvel=vel=0;
        loc.svel=svel=0;
        loc.avel=angvel=0;
        loc.horz=horiz=0;
        loc.bits=((long)gamequit)<<26;
        info.dz=info.dyaw=0;
        return;
    }
    tics=totalclock-lastcontroltime;
    lastcontroltime=totalclock;
    running=ud.auto_run|BUTTON(7);
    strafe=BUTTON(4);
    sneaking=get_sneaking();
    if(sneaking)running=0;
    forward=BUTTON(0);backward=BUTTON(1);
    jumping=BUTTON(9);
    if(sector[p->cursectnum].hitag==2003)jumping=0;
    loc.bits=jumping|(sneaking<<1);
    if(loc.bits&2)loc.bits&=~1;
    loc.bits|=BUTTON(5)<<2;
    loc.bits|=BUTTON(17)<<3;
    loc.bits|=BUTTON(18)<<4;
    loc.bits|=running<<5;
    loc.bits|=BUTTON(12)<<14;
    loc.bits|=BUTTON(11)<<13;
    if(multiflag==1)
    {
        loc.bits|=1<<17;
        loc.bits|=multiwhat<<18;
        loc.bits|=multipos<<19;
        multiflag=0;
        return;
    }
    loc.bits|=BUTTON(41)<<18;
    loc.bits|=(keystatus[89]!=0)<<21;
    loc.bits|=1<<23;
    loc.bits|=BUTTON(36)<<28;
    svel=vel=angvel=horiz=0;
    if(CONTROL_JoystickEnabled)if(running)info.dz*=2;
    if(strafe)svel=-info.dyaw/8;
    else angvel=info.dyaw/64;
    if(ud.mouseflip)horiz-=info.dz/186;
    else horiz+=info.dz/186;
    info.dz=0;
    svel-=info.dx;
    vel=-info.dz>>6;
    if(sneaking){turnamount=2;keymove=3;}
    else if(running){turnamount=16;keymove=24;}
    else {turnamount=8;keymove=12;}
    if(strafe)
    {
        if(BUTTON(2))svel+=keymove;
        if(BUTTON(3))svel-=keymove;
    }
    else
    {
        if(BUTTON(2))
        {
            turnheldtime+=tics;
            if(turnheldtime>=15)angvel-=turnamount;
            else angvel-=5;
        }
        else if(BUTTON(3))
        {
            turnheldtime+=tics;
            if(turnheldtime>=15)angvel+=turnamount;
            else angvel+=5;
        }
        else turnheldtime=0;
    }
    if(forward)vel+=keymove;
    if(backward)vel-=keymove>>1;
    if(sector[p->cursectnum].hitag==2003)vel>>=1;
    if(vel < -34)vel=-34;
    if(vel > 34)vel=34;
    if(svel < -12)svel=-12;
    if(svel > 12)svel=12;
    if(angvel < -127)angvel=-127;
    if(angvel > 127)angvel=127;
    if(horiz < -127)horiz=-127;
    if(horiz > 127)horiz=127;
    if(running && get_hunt_pause())vel<<=3;
    if(numplayers>1)daang=myang;
    else daang=p->ang;
    momx=mulscale9(vel,sintable[(daang+2560)&2047]);
    momy=mulscale9(vel,sintable[(daang+2048)&2047]);
    momx+=mulscale9(svel,sintable[(daang+2048)&2047]);
    momy+=mulscale9(svel,sintable[(daang+1536)&2047]);
    momx+=fricxv;momy+=fricyv;
    loc.fvel=momx;loc.svel=momy;loc.avel=angvel;loc.horz=horiz;
    p->deer_at60f=0;
    if(loc.fvel || loc.svel || loc.avel || (loc.bits&4) || last_input_z!=p->posz)p->deer_at60f=1;
    last_input_z=p->posz;
    p->deer_at617=running;
    if(vel==0)p->deer_at617=0;
    p->deer_at613=forward|backward;
    if(p->deer_at60f)random_say_it(256);
    input_poll_count++;
    if(input_poll_count==2)
    {
        hunt_key_input();input_poll_count=0;
    }
}
