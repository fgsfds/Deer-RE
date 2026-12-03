/*
 * Adapted from NBlood/Redneck-Rampage-RE player4.c, reduced Deer player movement.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/player4.c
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

struct input {signed char avel,horz;short fvel,svel;unsigned long bits;};
extern struct input sync[16];
extern short numsectors,myconnectindex,connecthead,connectpoint2[16],sintable[2048];
extern char pub,pus;
extern long gc,rdnkfriction;
extern const char input_player_label[],input_pointer_label[],input_sprite_label[],invalid_sector_label[],invalid_sector_again_label[];
#define OFFSETOF(type,field) ((unsigned)&(((type *)0)->field))
typedef char player_size_check[(sizeof(struct player_struct)==0x623)?1:-1];
typedef char motorcycle_offset_check[(OFFSETOF(struct player_struct,OnMotorcycle)==0x5ad)?1:-1];
typedef char not_on_water_offset_check[(OFFSETOF(struct player_struct,NotOnWater)==0x5d5)?1:-1];
typedef char recoil_offset_check[(OFFSETOF(struct player_struct,at59b)==0x5a9)?1:-1];
void check_player(short,const char *);
#pragma aux check_player modify exact [eax]
void check_player_pointer(struct player_struct *,const char *);
#pragma aux check_player_pointer modify exact [eax]
void check_sprite(short,const char *);
#pragma aux check_sprite modify exact [eax]
void log_number(const char *,long);
#pragma aux log_number modify exact [eax]
void getzrange(long,long,long,long,long *,long *,long *,long *,long,unsigned long);
#pragma aux getzrange modify exact [eax ebx ecx edx]
long getflorzofslope(long,long,long);
#pragma aux getflorzofslope modify exact [eax ebx edx]
long getceilzofslope(long,long,long);
#pragma aux getceilzofslope modify exact [eax ebx edx]
short badguy(spritetype *);
#pragma aux badguy modify exact [eax]
long getangle(long,long);
#pragma aux getangle modify exact [eax edx]
long ksqrt(long);
#pragma aux ksqrt modify exact [eax]
void stop_all_sounds(void);
#pragma aux stop_all_sounds modify exact [eax]
void clear_sound_locks(void);
#pragma aux clear_sound_locks modify exact [eax]
void sound(short);
#pragma aux sound modify exact [eax]
void FTA(short,struct player_struct *);
#pragma aux FTA modify exact [eax]
char doincrements(struct player_struct *);
#pragma aux doincrements modify exact [eax]
void player_step_sound(short,short);
#pragma aux player_step_sound modify exact [eax]
void animal_call_sound(short,short);
#pragma aux animal_call_sound modify exact [eax]
void hunt_touch_sprite(short,short);
#pragma aux hunt_touch_sprite modify exact [eax]
void updatesector(long,long,short *);
#pragma aux updatesector modify exact [eax ebx edx]
int changespritesect(short,short);
#pragma aux changespritesect modify exact [eax edx]
int clipmove(long *,long *,long *,short *,long,long,long,long,long,unsigned long);
#pragma aux clipmove modify exact [eax ebx ecx edx]
int pushmove(long *,long *,long *,short *,long,long,long,unsigned long);
#pragma aux pushmove modify exact [eax ebx ecx edx]
int setsprite(short,long,long,long);
#pragma aux setsprite modify exact [eax ebx ecx edx]
short furthestangle(short,short);
#pragma aux furthestangle modify exact [eax edx]
void shoot(short);
#pragma aux shoot modify exact [eax]
long klabs(long);
#pragma aux klabs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
long ksgn(signed char);
#pragma aux ksgn = "add ebx,ebx" "sbb eax,eax" "cmp eax,ebx" "adc al,0" parm nomemory [ebx] value [eax] modify exact [eax ebx];
long sgn(long);
#pragma aux sgn = "add ebx,ebx" "sbb eax,eax" "cmp eax,ebx" "adc eax,0" parm nomemory [ebx] value [eax] modify exact [eax ebx];
long mulscale(long,long,long);
#pragma aux mulscale = "imul edx" "shrd eax,edx,cl" parm nomemory [eax][edx][ecx] value [eax] modify exact [eax edx];
int abs(int);
#pragma intrinsic(abs)

void process_player_input(short snum)
{
    long j,i,k,doubvel,fz,cz,hz,lz,truefdist,x,y;
    unsigned long sb_snum;
    short psect,psectlotag,tempsect,pi;
    struct player_struct *p;
    spritetype *s;
    check_player(snum,input_player_label);
    p=&ps[snum];
    check_player_pointer(p,input_pointer_label);
    pi=p->i;
    check_sprite(pi,input_sprite_label);
    s=&sprite[pi];s->cstat=0;
    if(p->cheat_phase<=0)sb_snum=sync[snum].bits;else sb_snum=0;
    psect=p->cursectnum;
    if(psect<0 || psect>=numsectors){log_number(invalid_sector_label,psect);goto END;}
    if(psect<0 || psect>=numsectors){log_number(invalid_sector_again_label,psect);return;}
    psectlotag=sector[psect].lotag;
    s->clipdist=64;p->spritebridge=0;
    getzrange(p->posx,p->posy,p->posz,psect,&cz,&hz,&fz,&lz,163L,CLIPMASK0);
    j=getflorzofslope(psect,p->posx,p->posy);
    p->truefz=j;p->truecz=getceilzofslope(psect,p->posx,p->posy);
    truefdist=klabs(p->posz-j);
    if((lz&49152)==16384 && psectlotag==1 && truefdist>PHEIGHT+(16<<8))psectlotag=0;
    hittype[pi].floorz=fz;hittype[pi].ceilingz=cz;
    p->ohoriz=p->horiz;p->ohorizoff=p->horizoff;
    if(p->horizoff>0)p->horizoff-=((p->horizoff>>3)+1);
    else if(p->horizoff<0)p->horizoff+=(((-p->horizoff)>>3)+1);
    if(hz>=0 && (hz&49152)==49152)
    {
        hz&=4095;
        if(sprite[hz].statnum==1 && sprite[hz].extra>=0){hz=0;cz=p->truecz;}
    }
    if(lz>=0 && (lz&49152)==49152)
    {
        j=lz&4095;
        if((sprite[j].cstat&33)==33){psectlotag=0;p->footprintcount=0;p->spritebridge=1;}
        if(badguy(&sprite[j]) && sprite[j].xrepeat>24 && klabs(s->z-sprite[j].z)<(84<<8))
        {
            j=getangle(sprite[j].x-p->posx,sprite[j].y-p->posy);
            p->posxv-=sintable[(j+512)&2047]<<4;p->posyv-=sintable[j&2047]<<4;
        }
    }
    s->extra=32;p->shield_amount=0;p->last_extra=s->extra;
    if(p->loogcnt>0)p->loogcnt--;else p->loogcnt=0;
    if(p->timebeforeexit>1 && p->last_extra>0)
    {
        p->timebeforeexit--;
        if(p->timebeforeexit==130)
        {
            stop_all_sounds();clear_sound_locks();
            if(p->customexitsound>=0){sound(p->customexitsound);FTA(102,p);}
        }
        else if(p->timebeforeexit==1)
        {
            for(i=connecthead;i>=0;i=connectpoint2[i])ps[i].gm=8;
            ud.level_number++;ud.m_level_number=ud.level_number;return;
        }
    }
    if(p->pals_time>0)p->pals_time--;
    if(p->fta>0){p->fta--;if(p->fta==0){pub=1;pus=1;p->ftq=0;}}
    if(p->newowner>=0)
    {
        i=p->newowner;
        p->posx=sprite[i].x;p->posy=sprite[i].y;p->posz=sprite[i].z;p->ang=sprite[i].ang;
        p->posxv=p->posyv=s->xvel=0;p->look_ang=0;p->rotscrnang=0;
        doincrements(p);return;
    }
    doubvel=4;
    if(p->rotscrnang>0)p->rotscrnang-=((p->rotscrnang>>1)+1);
    else if(p->rotscrnang<0)p->rotscrnang+=(((-p->rotscrnang)>>1)+1);
    p->look_ang-=(p->look_ang>>2);
    if((sb_snum&64) && !p->OnMotorcycle){p->look_ang-=152;p->rotscrnang+=24;}
    if((sb_snum&128) && !p->OnMotorcycle){p->look_ang+=152;p->rotscrnang-=24;}
    j=ksgn(sync[snum].avel);
    if(s->xvel<32 || p->on_ground==0 || p->bobcounter==1024)
    {
        if((p->weapon_sway&2047)>1120)p->weapon_sway-=96;
        else if((p->weapon_sway&2047)<928)p->weapon_sway+=96;
        else p->weapon_sway=1024;
    }
    else p->weapon_sway=p->bobcounter;
    s->xvel=ksqrt((p->posx-p->bobposx)*(p->posx-p->bobposx)+(p->posy-p->bobposy)*(p->posy-p->bobposy));
    if(p->on_ground)p->bobcounter+=sprite[p->i].xvel>>1;
    if(p->cursectnum<0 || p->cursectnum>=1024){p->posx=p->oposx;p->posy=p->oposy;}
    else {p->oposx=p->posx;p->oposy=p->posy;}
    p->bobposx=p->posx;p->bobposy=p->posy;p->oposz=p->posz;p->opyoff=p->pyoff;p->oang=p->ang;
    if(p->one_eighty_count<0){p->one_eighty_count+=128;p->ang+=128;}
    i=40;
    if(psectlotag!=2)
    {
        p->scuba_on=0;
        if(p->posz<fz-(40<<8))
        {
            if((sb_snum&3)==0 && p->on_ground && (sector[psect].floorstat&2) && p->posz>=fz-(40<<8)-4096)p->posz=fz-(40<<8);
            else
            {
                p->on_ground=0;p->poszv+=gc+80;if(p->poszv>=6144)p->poszv=6144;
                if(p->poszv>2400 && p->falling_counter<255)p->falling_counter++;
                if(p->posz+p->poszv>=fz-(i<<8))player_step_sound(snum,1);
            }
        }
        else
        {
            p->falling_counter=0;
            if(psectlotag!=1 && psectlotag!=2 && p->on_ground==0 && p->poszv>3072)p->hard_landing=p->poszv>>10;
            p->on_ground=1;
            if(i==40)
            {
                k=((fz-(i<<8))-p->posz)>>1;if(klabs(k)<256)k=0;
                p->posz+=k;p->poszv-=768;if(p->poszv<0)p->poszv=0;
            }
            else if(p->jumping_counter==0)
            {
                p->posz+=((fz-(i<<7))-p->posz)>>1;
                if(p->on_warping_sector==0 && p->posz>fz-4096){p->posz=fz-4096;p->poszv>>=1;}
            }
            p->on_warping_sector=0;
            if((sb_snum&2) && !p->OnMotorcycle){p->crack_time=777;p->posz+=2816;}
            if((sb_snum&1)==0 && !p->OnMotorcycle && p->jumping_toggle==1)p->jumping_toggle=0;
            else if((sb_snum&1) && !p->OnMotorcycle && p->jumping_toggle==0)
                if(p->jumping_counter==0)if(fz-cz>14336){p->jumping_counter=1;p->jumping_toggle=1;}
        }
        if(p->jumping_counter)
        {
            if((sb_snum&1)==0 && !p->OnMotorcycle && p->jumping_toggle==1)p->jumping_toggle=0;
            if(p->jumping_counter<768)
            {
                if(psectlotag==1 && p->jumping_counter>768){p->jumping_counter=0;p->poszv=-512;}
                else {p->poszv-=sintable[(1920+p->jumping_counter)&2047]/12;p->jumping_counter+=180;p->on_ground=0;}
            }
            else {p->jumping_counter=0;p->poszv=0;}
        }
        p->posz+=p->poszv;
        if(p->posz<cz+1024){p->jumping_counter=0;if(p->poszv<0)p->posxv=p->posyv=0;p->poszv=128;p->posz=cz+1024;}
    }
    if(p->fist_incs || p->transporter_hold>2 || p->hard_landing || p->access_incs>0 || p->knee_incs>0)
    {doubvel=0;p->posxv=0;p->posyv=0;}
    else if(sync[snum].avel)
    {
        long tempang;
        tempang=sync[snum].avel<<1;
        if(psectlotag==2)p->angvel=(tempang-(tempang>>3))*sgn(doubvel);
        else p->angvel=tempang*sgn(doubvel);
        p->ang+=p->angvel;p->ang&=2047;p->crack_time=777;
    }
    if(p->posxv || p->posyv || sync[snum].fvel || sync[snum].svel)
    {
        p->crack_time=777;p->NotOnWater=1;
        p->posxv+=(sync[snum].fvel*doubvel)<<6;p->posyv+=(sync[snum].svel*doubvel)<<6;
        p->posxv=mulscale(p->posxv,rdnkfriction,16);p->posyv=mulscale(p->posyv,rdnkfriction,16);
        if(abs(p->posxv)<2048 && abs(p->posyv)<2048)p->posxv=p->posyv=0;
    }
    if(psectlotag==1 || p->spritebridge==1)i=1024;else i=5120;
    if(sector[p->cursectnum].lotag==2)k=0;else k=1;
    if(ud.clipping)
    {
        j=0;p->posx+=p->posxv>>14;p->posy+=p->posyv>>14;
        updatesector(p->posx,p->posy,&p->cursectnum);changespritesect(pi,p->cursectnum);
    }
    else
    {
        tempsect=p->cursectnum;
        j=clipmove(&p->posx,&p->posy,&p->posz,&p->cursectnum,p->posxv,p->posyv,164,1024,i,CLIPMASK0);
        if(p->cursectnum>=0 && p->cursectnum<numsectors && sector[p->cursectnum].hitag==2002)
        {
            FTA(152,&ps[myconnectindex]);
            p->posx=p->oposx;p->posy=p->oposy;p->posz=p->oposz;p->cursectnum=tempsect;
            clipmove(&p->posx,&p->posy,&p->posz,&p->cursectnum,0,0,164,1024,i,CLIPMASK0);
        }
    }
    k=0;if(sector[p->cursectnum].hitag==2003){k=1;p->posz+=2048;}
    if((j&49152)==32768){}
    if((j&49152)==49152){x=j&4095;animal_call_sound(x,snum);hunt_touch_sprite(x,snum);}
    if(p->jetpack_on==0)
    {
        if(sync[snum].fvel && p->on_ground)
        {
            p->pycount+=64;p->pycount&=2047;
            if(sync[snum].bits&2){p->pyoff=klabs(sintable[p->pycount]>>6);player_step_sound(snum,2);}
            else if(sync[snum].bits&32){p->pyoff=klabs(sintable[p->pycount]>>5);p->pyoff+=256;if(k)p->pyoff+=512;player_step_sound(snum,1);}
            else {p->pyoff=klabs(sintable[p->pycount]>>6);p->pyoff+=16;if(k)p->pyoff+=512;player_step_sound(snum,0);}
        }
        else p->pyoff=0;
    }
    setsprite(pi,p->posx,p->posy,p->posz+10240);
    if(p->cursectnum!=s->sectnum)changespritesect(pi,p->cursectnum);
    if(ud.clipping==0)k=pushmove(&p->posx,&p->posy,&p->posz,&p->cursectnum,128,1024,1024,CLIPMASK0)<0 && furthestangle(pi,8)<512;
    if((sb_snum&(1<<18)) || p->hard_landing)p->return_to_center=9;
    if(sb_snum&(1<<13)){p->return_to_center=9;if(sb_snum&32)p->horiz+=12;p->horiz+=12;}
    else if(sb_snum&(1<<14)){p->return_to_center=9;if(sb_snum&32)p->horiz-=12;p->horiz-=12;}
    else if((sb_snum&8) && !p->OnMotorcycle){if(sb_snum&32)p->horiz+=6;p->horiz+=2;}
    else if((sb_snum&16) && !p->OnMotorcycle){if(sb_snum&32)p->horiz-=6;p->horiz-=2;}
    if(p->at59b && p->kickback_pic==0)
    {
        short d=p->at59b>>1;if(!d)d=1;p->at59b-=d;p->horiz-=d;
    }
    else if(p->return_to_center>0)if((sb_snum&(1<<13))==0 && (sb_snum&(1<<14))==0){p->return_to_center--;p->horiz+=33-(p->horiz/3);}
    if(p->hard_landing>0){p->hard_landing--;p->horiz-=p->hard_landing<<4;}
    if(p->aim_mode)p->horiz+=sync[snum].horz>>1;
    else if(!p->at59b){if(p->horiz>95 && p->horiz<105)p->horiz=100;if(p->horizoff>-5 && p->horizoff<5)p->horizoff=0;}
    if(p->horiz>250)p->horiz=250;else if(p->horiz<-90)p->horiz=-90;
    if(sb_snum&4)shoot(snum);
END:;
}
