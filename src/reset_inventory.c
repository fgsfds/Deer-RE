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
    char reserved_268[4];
    int bobcounter;
    int weapon_sway;
    char reserved_274[8];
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
    char reserved_2f8[6];
    short random_club_frame;
    short fist_incs;
    short one_eighty_count;
    short cheat_phase;
    short dummyplayersprite;
    short extra_extra8;
    short quick_kick;
    short heat_amount;
    short actorsqu;
    char reserved_310[520];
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
    char reserved_53f[1];
    char jumping_toggle;
    char rapid_fire_hold;
    char on_ground;
    char reserved_543[13];
    char inven_icon;
    char buttonpalette;
    char jetpack_on;
    char spritebridge;
    char reserved_554[1];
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
    char reserved_576[9];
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

extern int max_armour_amount;
extern short numplayers;
struct user_defs { char prefix[343]; int coop; char gap[1160]; int m_player_skill; char gap2[8]; int multimode; };
extern struct user_defs settings;
extern short ufospawn,ufocnt,hulkspawn;
void reset_inventory(short snum)
{
    struct player *p;
    short i;
    p=&players[snum];
    p->inven_icon=0;
    p->boot_amount=0;
    p->scuba_on=0; p->scuba_amount=0;
    p->heat_amount=0; p->heat_on=0;
    p->jetpack_on=0; p->jetpack_amount=0;
    p->holoduke_on=-1;
    p->holoduke_amount=0;
    p->firstaid_amount=0;
    p->steroids_amount=0;
    p->shield_amount=max_armour_amount;
    p->inven_icon=0;
    if(settings.multimode>1 && settings.coop!=1) {
        p->keys[0]=1;p->keys[1]=1;p->keys[2]=1;p->keys[3]=1;p->keys[4]=1;
    } else {
        p->keys[0]=0;p->keys[1]=0;p->keys[2]=0;p->keys[3]=0;p->keys[4]=0;
    }
    p->at582=0;p->drunkang=1647;p->eatang=1647;p->drink_amt=0;p->eat=0;
    p->at58e=0;p->at592=0;p->at596=1;p->at597=1;p->at598=0;p->at599=0;p->at59a=0;
    p->at57c=0;p->at57e=0;p->at59b=0;p->at59d=0;
    if(numplayers<2) {
        ufospawn=settings.m_player_skill*4+1;
        if(ufospawn>32) ufospawn=32;
        ufocnt=0;hulkspawn=settings.m_player_skill+1;
    } else { ufospawn=32;ufocnt=0;hulkspawn=2; }
}
