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
    char gap_0[528];
    int loogcnt;
    int posx;
    int posy;
    int posz;
    int horiz;
    int ohoriz;
    char gap_228[4];
    int invdisptime;
    int bobposx;
    int bobposy;
    int oposx;
    int oposy;
    int oposz;
    int pyoff;
    int opyoff;
    int posxv;
    int posyv;
    int poszv;
    int last_pissed_time;
    char gap_25c[8];
    int player_par;
    int visibility;
    int bobcounter;
    int weapon_sway;
    int pals_time;
    char gap_278[4];
    int crack_time;
    int at280;
    char gap_284[2];
    int at286;
    int at28a;
    short at28e;
    int at290;
    short ang;
    short oang;
    short angvel;
    short cursectnum;
    short look_ang;
    short last_extra;
    short ammo_amount[17];
    short wackedbyactor;
    char gap_2c4[4];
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
    char gap_2e2[2];
    short fta;
    short ftq;
    char gap_2e8[2];
    short access_spritenum;
    short kickback_pic;
    short got_access;
    short weapon_ang;
    short firstaid_amount;
    short somethingonplayer;
    short on_crane;
    short i;
    short one_parallax_sectnum;
    short over_shoulder_on;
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
    char gap_314[512];
    short weapreccnt;
    char gap_516[2];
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
    short frag_ps;
    short subweapon;
    short transporter_hold;
    short last_full_weapon;
    short footprintshade;
    short boot_amount;
    char gap_538[4];
    char gm;
    char on_warping_sector;
    char footprintcount;
    char hbomb_on;
    char jumping_toggle;
    char rapid_fire_hold;
    char on_ground;
    char gap_543[13];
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
    char aim_mode;
    char gotweapon[17];
    char refresh_inventory;
    int palette_address;
    char toggle_key_flag;
    char knuckle_incs;
    char walking_snd_toggle;
    char palookup;
    char hard_landing;
    char max_secret_rooms;
    char secret_rooms;
    char gap_578[3];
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
    char gap_5dd[4];
    int raat5e1;
    int SeaSick;
    int nocheat;
    int DrugMode;
    short raat5f1;
    short raat5f3;
    short raat5f5;
    int raat5f7;
    char gap_5fb[10];
    short raat605;
    char gap_607[4];
    int raat60b;
    char gap_60f[20];
};
extern struct player players[16];
struct statusbar {
    short frag[16],got_access,last_extra,shield_amount,curr_weapon;
    short ammo_amount[17],holoduke_on;
    char gotweapon[17],inven_icon,jetpack_on,heat_on;
    short firstaid_amount,steroids_amount,holoduke_amount,jetpack_amount,heat_amount,scuba_amount,boot_amount;
    short last_weapon,weapon_pos,kickback_pic;
};
struct sprite { int x,y,z; short cstat,picnum; char shade,pal,clipdist,filler,xrepeat,yrepeat,xoffset,yoffset; short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra; };
struct player_origin { int ox,oy,oz; short oa,os; };
struct hit_state { char prefix[7]; short owner; char gap[26]; int bposx,bposy,bposz; char tail[24]; };
struct settings { char prefix[267]; short last_level; char gap[74]; int coop; char gap2[1116]; int recstat; char gap3[52]; int multimode; };
extern struct settings settings;
extern struct sprite sprites[4096];
extern struct player_origin origins[16];
extern struct hit_state hitstates[4096];
extern short headspritestat[1025],nextspritestat[4096],connecthead,connectpoint2[16],which_palookup;
extern unsigned char numplayersprites,user_palette[16];
extern int max_player_health;
extern const char source_name[],too_many_sprites[];
int insert_game_sprite(short,int,int,int,short,short,short,short,short,short,short,short,short);
#pragma aux insert_game_sprite modify exact [eax ebx ecx edx]
void reset_player_stats(short);
#pragma aux reset_player_stats modify exact [eax]
void *debug_copy(void *,const void *,unsigned,const char *,int,int);
#pragma aux debug_copy modify exact [eax ebx ecx edx]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void update_sector(int,int,short *);
#pragma aux update_sector modify exact [eax ebx edx]
void delete_sprite(short);
#pragma aux delete_sprite modify exact [eax]
void reset_player_sprites(char g)
{
    short i,j,nexti;
    struct sprite *s;
    char aimmode[16];
    struct statusbar tsbar[16];
    insert_game_sprite(players[0].cursectnum,players[0].posx,players[0].posy,players[0].posz,3845,0,0,0,players[0].ang,0,0,0,10);
    if(settings.recstat!=2) for(i=0;i<16;i++) {
        aimmode[i]=players[i].aim_mode;
        if(settings.multimode>1 && settings.coop==1 && settings.last_level>=0) {
            for(j=0;j<17;j++) { tsbar[i].ammo_amount[j]=players[i].ammo_amount[j];tsbar[i].gotweapon[j]=players[i].gotweapon[j]; }
            tsbar[i].shield_amount=players[i].shield_amount;tsbar[i].curr_weapon=players[i].curr_weapon;tsbar[i].inven_icon=players[i].inven_icon;
            tsbar[i].firstaid_amount=players[i].firstaid_amount;tsbar[i].steroids_amount=players[i].steroids_amount;
            tsbar[i].holoduke_amount=players[i].holoduke_amount;tsbar[i].jetpack_amount=players[i].jetpack_amount;
            tsbar[i].heat_amount=players[i].heat_amount;tsbar[i].scuba_amount=players[i].scuba_amount;tsbar[i].boot_amount=players[i].boot_amount;
        }
    }
    reset_player_stats(0);
    for(i=1;i<16;i++) debug_copy(&players[i],&players[0],sizeof(players[0]),source_name,0x335,4);
    if(settings.recstat!=2) for(i=0;i<16;i++) {
        players[i].aim_mode=aimmode[i];
        if(settings.multimode>1 && settings.coop==1 && settings.last_level>=0) {
            for(j=0;j<17;j++) { players[i].ammo_amount[j]=tsbar[i].ammo_amount[j];players[i].gotweapon[j]=tsbar[i].gotweapon[j]; }
            players[i].shield_amount=tsbar[i].shield_amount;players[i].curr_weapon=tsbar[i].curr_weapon;players[i].inven_icon=tsbar[i].inven_icon;
            players[i].firstaid_amount=tsbar[i].firstaid_amount;players[i].steroids_amount=tsbar[i].steroids_amount;
            players[i].holoduke_amount=tsbar[i].holoduke_amount;players[i].jetpack_amount=tsbar[i].jetpack_amount;
            players[i].heat_amount=tsbar[i].heat_amount;players[i].scuba_amount=tsbar[i].scuba_amount;players[i].boot_amount=tsbar[i].boot_amount;
        }
    }
    numplayersprites=0;
    which_palookup=9;j=connecthead;i=headspritestat[10];
    while(i>=0) {
        nexti=nextspritestat[i];s=&sprites[i];
        if(numplayersprites==16) game_exit(too_many_sprites);
        origins[numplayersprites].ox=s->x;origins[numplayersprites].oy=s->y;origins[numplayersprites].oz=s->z;
        origins[numplayersprites].oa=s->ang;origins[numplayersprites].os=s->sectnum;
        numplayersprites++;
        if(j>=0) {
            s->owner=i;s->shade=0;s->xrepeat=24;s->yrepeat=17;s->cstat=257;s->xoffset=0;s->clipdist=64;
            if((g&8)!=8 || players[j].last_extra==0) { players[j].last_extra=max_player_health;s->extra=max_player_health; }
            else s->extra=players[j].last_extra;
            s->yvel=j;
            if(settings.last_level==-1) {
                if(s->pal==0) {
                    s->pal=players[j].palookup=which_palookup;user_palette[j]=which_palookup;
                    which_palookup++;if(which_palookup==17) which_palookup=9;
                } else user_palette[j]=players[j].palookup=s->pal;
            } else s->pal=players[j].palookup=user_palette[j];
            players[j].i=i;players[j].frag_ps=j;hitstates[i].owner=i;
            hitstates[i].bposx=players[j].bobposx=players[j].oposx=players[j].posx=s->x;
            hitstates[i].bposy=players[j].bobposy=players[j].oposy=players[j].posy=s->y;
            hitstates[i].bposz=players[j].oposz=players[j].posz=s->z;
            players[j].oang=players[j].ang=s->ang;
            update_sector(s->x,s->y,&players[j].cursectnum);
            j=connectpoint2[j];
        } else delete_sprite(i);
        i=nexti;
    }
}

