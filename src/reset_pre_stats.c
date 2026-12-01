/*
 * Adapted from NBlood/Redneck-Rampage-RE premap.c and DUKE3D.H, player and level helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/premap.c
 */
struct player {
    char reserved_000[528];
    int loogcnt;
    char reserved_214[12];
    int horiz;
    int ohoriz;
    char reserved_228[4];
    int invdisptime;
    char reserved_230[20];
    int pyoff;
    int opyoff;
    int posxv;
    int posyv;
    int poszv;
    int last_pissed_time;
    char reserved_25c[8];
    int player_par;
    int visibility;
    int bobcounter;
    int weapon_sway;
    int pals_time;
    char reserved_278[4];
    int crack_time;
    int at280;
    char reserved_284[2];
    int at286;
    int at28a;
    short at28e;
    int at290;
    char reserved_294[4];
    short angvel;
    char reserved_29a[2];
    short look_ang;
    char reserved_29e[2];
    short ammo_amount[17];
    short wackedbyactor;
    char reserved_2c4[4];
    short curr_weapon;
    short last_weapon;
    short tipincs;
    short horizoff;
    short wantweaponfire;
    short holoduke_amount;
    short newowner;
    short hurt_delay;
    short hurt_delay2;
    short hbomb_hold_delay;
    short jumping_counter;
    short airleft;
    short knee_incs;
    char reserved_2e2[2];
    short fta;
    short ftq;
    char reserved_2e8[2];
    short access_spritenum;
    short kickback_pic;
    short got_access;
    short weapon_ang;
    short firstaid_amount;
    short somethingonplayer;
    short on_crane;
    char reserved_2f8[2];
    short one_parallax_sectnum;
    char reserved_2fc[2];
    short random_club_frame;
    short fist_incs;
    short one_eighty_count;
    short cheat_phase;
    short dummyplayersprite;
    short extra_extra8;
    short quick_kick;
    short heat_amount;
    short actorsqu;
    short timebeforeexit;
    short customexitsound;
    char reserved_314[512];
    short weapreccnt;
    char reserved_516[2];
    short rotscrnang;
    short dead_flag;
    short show_empty_weapon;
    short scuba_amount;
    short jetpack_amount;
    short steroids_amount;
    short shield_amount;
    short holoduke_on;
    short pycount;
    short weapon_pos;
    char reserved_52c[2];
    short subweapon;
    short transporter_hold;
    short last_full_weapon;
    short footprintshade;
    short boot_amount;
    char reserved_538[5];
    char on_warping_sector;
    char footprintcount;
    char hbomb_on;
    char jumping_toggle;
    char rapid_fire_hold;
    char on_ground;
    char reserved_543[13];
    char inven_icon;
    char buttonpalette;
    char jetpack_on;
    char spritebridge;
    char lastrandomspot;
    char scuba_on;
    char footprintpal;
    char heat_on;
    char holster_weapon;
    char falling_counter;
    char reserved_55a[1];
    char gotweapon[17];
    char refresh_inventory;
    int palette_address;
    char toggle_key_flag;
    char knuckle_incs;
    char walking_snd_toggle;
    char reserved_574[1];
    char hard_landing;
    char max_secret_rooms;
    char secret_rooms;
    char reserved_578[3];
    short max_actors_killed;
    short actors_killed;
    char return_to_center;
    short keys[5];
    short at57c;
    int at57e;
    int at582;
    short drunkang;
    short eatang;
    short drink_amt;
    short eat;
    int at58e;
    int at592;
    char at596;
    char at597;
    char at598;
    char at599;
    char at59a;
    short at59b;
    short at59d;
    int OnMotorcycle;
    int MotoOnGround;
    int raat5b5;
    int raat5b9;
    short MotoSpeed;
    short TiltStatus;
    short raat5c1;
    short VBumpTarget;
    short VBumpNow;
    int raat5c7;
    short TurbCount;
    short raat5cd;
    short raat5cf;
    int OnBoat;
    int NotOnWater;
    int raat5d9;
    char reserved_5dd[4];
    int raat5e1;
    int SeaSick;
    int nocheat;
    int DrugMode;
    short raat5f1;
    short raat5f3;
    short raat5f5;
    int raat5f7;
    char reserved_5fb[10];
    short raat605;
    char reserved_607[4];
    int raat60b;
    char reserved_60f[20];
};
extern struct player players[16];
struct user_defs { char prefix[271]; int const_visibility; char gap[68]; int coop; char gap2[1160]; int m_player_skill; char gap3[8]; int multimode; };
extern struct user_defs settings;
extern short spriteqloc,spriteqamount,spriteq[1024];
extern short screenpeek,myconnectindex,numanimwalls,numcyclers,camerasprite,camsprite;
extern int randomseed,tempwallptr,animatecnt;
extern short pause_on;
extern char earthquaketime,parallaxtype;
extern int WindTime,WindDir,numinterpolations,startofdynamicinterpolations;
extern short word_119BD8,word_119BE2,BellTime,word_119BE0;
extern short numplayers,ufospawn,ufocnt,hulkspawn;
void reset_weapons(short);
#pragma aux reset_weapons parm [eax] modify exact [eax]
void reset_inventory(short);
#pragma aux reset_inventory parm [eax] modify exact [eax]
void reset_pre_stats(short snum,char g)
{
    struct player *p;
    short i,amount;
    p=&players[snum];
    /* Preserve the original cached amount and its two redundant writes. */
    amount=spriteqamount;
    spriteqloc=0;
    for(i=0;i<amount;i++) spriteq[i]=-1;
    p->hbomb_on=0;
    p->cheat_phase=0;
    p->pals_time=0;
    p->toggle_key_flag=0;
    p->secret_rooms=0;
    p->max_secret_rooms=0;
    p->actors_killed=0;
    p->max_actors_killed=0;
    p->lastrandomspot=0;
    p->weapon_pos=6;
    p->kickback_pic=5;
    p->last_weapon=-1;
    p->weapreccnt=0;
    p->show_empty_weapon=0;
    p->holster_weapon=0;
    p->last_pissed_time=0;
    p->one_parallax_sectnum=-1;
    p->visibility=settings.const_visibility;
    spriteqamount=amount;
    screenpeek=myconnectindex;
    numanimwalls=0;
    numcyclers=0;
    animatecnt=0;
    parallaxtype=0;
    randomseed=17;
    pause_on=0;
    camerasprite=-1;
    tempwallptr=0;
    camsprite=-1;
    earthquaketime=0;
    WindTime=0;WindDir=0;word_119BD8=0;word_119BE2=0;BellTime=0;word_119BE0=0;
    numinterpolations=0;
    startofdynamicinterpolations=0;
    if(((g&8)!=8 && numplayers<2) || (settings.coop!=1 && numplayers>1)) {
        reset_weapons(snum);reset_inventory(snum);
    } else if(p->curr_weapon==10) { p->ammo_amount[4]++;p->curr_weapon=4; }
    amount=spriteqamount;
    p->timebeforeexit=0;p->customexitsound=0;
    p->at280=0;p->at286=131072;p->at28a=131072;p->at28e=0;p->at290=0;
    if(settings.multimode>1 && settings.coop!=1) {
        p->keys[0]=1;p->keys[1]=1;p->keys[2]=1;p->keys[3]=1;p->keys[4]=1;
    } else { p->keys[0]=0;p->keys[1]=0;p->keys[2]=0;p->keys[3]=0;p->keys[4]=0; }
    p->at582=0;p->drunkang=1647;p->eatang=1647;p->drink_amt=0;p->eat=0;
    p->at58e=0;p->at592=0;p->at596=1;p->at597=1;p->at598=0;p->at599=0;p->at59a=0;
    p->at57c=0;p->at57e=0;p->at59b=0;p->at59d=0;
    if(numplayers<2) { ufospawn=settings.m_player_skill*4+1;if(ufospawn>32) ufospawn=32;ufocnt=0;hulkspawn=settings.m_player_skill+1; }
    else { ufospawn=32;ufocnt=0;hulkspawn=2; }
    spriteqamount=amount;
}
