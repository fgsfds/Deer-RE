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
    char gap_230[20];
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
    char gap_296[2];
    short angvel;
    short cursectnum;
    short look_ang;
    char gap_29e[2];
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
    char gap_52c[2];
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
    char gap_55a[1];
    char gotweapon[17];
    char refresh_inventory;
    int palette_address;
    char toggle_key_flag;
    char knuckle_incs;
    char walking_snd_toggle;
    char gap_574[1];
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
struct user_defs {
    char gap_0[267];
    short last_level;
    char gap_10d[70];
    int m_coop;
    int coop;
    int screen_size;
    char gap_15f[1100];
    int respawn_monsters;
    int respawn_items;
    int respawn_inventory;
    int recstat;
    int monsters_off;
    char gap_5bf[4];
    int m_respawn_items;
    int m_respawn_monsters;
    int m_respawn_inventory;
    int m_recstat;
    int m_monsters_off;
    char gap_5d7[4];
    int m_ffire;
    int ffire;
    char gap_5e3[4];
    int m_level_number;
    int m_volume_number;
    char gap_5ef[8];
    int level_number;
    int volume_number;
    int m_marker;
    int marker;
};
extern struct user_defs settings;
struct sprite { char prefix[24]; short sectnum; char tail[18]; };
struct sector { char prefix[24]; short floorpicnum; char tail[14]; };
struct sound_state { char prefix[4]; volatile unsigned char lock; char tail[8]; };
extern struct sprite sprites[4096];extern struct sector sectors[1024];extern struct sound_state sounds[500];
extern short myconnectindex,screenpeek,lastlevel,globalskillsound,connecthead,connectpoint2[16],global_random;
extern int numinterpolations;
extern char boardfilename[128],tempbuf[2048],level_file_names[44][128],palette[768];
extern const char endgame_map[],source_name[],map_error[],abort_text[];
extern unsigned char needed_tiles[1152],playerquitflag[16],restorepalette,waitabort,cachedebug,automapping,everyothertime;
extern int *curipos[2048],bakipos[2048];
extern int myx,omyx,myy,omyy,myz,omyz,myxvel,myyvel,myzvel;
extern short myang,omyang,myhoriz,omyhoriz,myhorizoff,omyhorizoff,mycursectnum,myjumpingcounter;
extern char myjumpingtoggle,myonground,myhardlanding,myreturntocenter,ready2send;
extern int vel,svel,angvel,horiz,totalclock,ototalclock,lockclock;
void show_front_screens(void);
#pragma aux show_front_screens modify exact [eax]
void resize_view(void);
#pragma aux resize_view modify exact [eax]
void code_51684(void);
#pragma aux code_51684 modify exact [eax]
int load_board(const char *,int *,int *,int *,short *,short *);
#pragma aux load_board modify exact [eax ebx ecx edx]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void player_level_setup(char);
#pragma aux player_level_setup modify exact [eax]
void reset_player_sprites(char);
#pragma aux reset_player_sprites modify exact [eax]
void cache_level_tiles(void);
#pragma aux cache_level_tiles modify exact [eax]
void cache_needed_tiles(void);
#pragma aux cache_needed_tiles modify exact [eax]
void stop_all_sounds(void);
#pragma aux stop_all_sounds modify exact [eax]
void clear_sound_locks(void);
#pragma aux clear_sound_locks modify exact [eax]
void set_reverb(int);
#pragma aux set_reverb modify exact [eax]
void code_53154(int);
#pragma aux code_53154 modify exact [eax]
void open_demo_write(void);
#pragma aux open_demo_write modify exact [eax]
void reset_weapons(short);
#pragma aux reset_weapons modify exact [eax]
void reset_inventory(short);
#pragma aux reset_inventory modify exact [eax]
void palette_to(int,int,int,int);
#pragma aux palette_to modify exact [eax ebx ecx edx]
void set_player_palette(struct player *);
#pragma aux set_player_palette modify exact [eax]
void flush_perms(void);
#pragma aux flush_perms modify exact [eax]
void clear_fifo(void);
#pragma aux clear_fifo modify exact [eax]
void flush_packets(void);
#pragma aux flush_packets modify exact [eax]
void wait_for_everybody(void);
#pragma aux wait_for_everybody modify exact [eax]
void clear_view(int);
#pragma aux clear_view modify exact [eax]
void draw_background(void);
#pragma aux draw_background modify exact [eax]
void display_rooms(int,int);
#pragma aux display_rooms modify exact [eax edx]
void display_rest(int);
#pragma aux display_rest modify exact [eax]
void next_page(void);
#pragma aux next_page modify exact [eax]
void clear_frags(void);
#pragma aux clear_frags modify exact [eax]
void __pascal debug_location(const char *,int);
int __cdecl format_error(char *,const char *,...);
void *memset(void *,int,unsigned);
#pragma intrinsic(memset)
/* Empty ABI identity: retain the connection index in EBX without code. */
int index_ebx(int);
#pragma aux index_ebx = parm nomemory [ebx] value [ebx] modify exact [];
void enter_level(char g)
{
    short i,j;
    if((g&2)!=2) settings.recstat=settings.m_recstat;
    settings.respawn_monsters=settings.m_respawn_monsters;
    settings.respawn_items=settings.m_respawn_items;
    settings.respawn_inventory=settings.m_respawn_inventory;
    settings.monsters_off=settings.m_monsters_off;
    settings.coop=settings.m_coop;settings.marker=settings.m_marker;settings.ffire=settings.m_ffire;
    if((g&2)==0 && settings.recstat==2) settings.recstat=0;
    i=settings.screen_size;settings.screen_size=0;show_front_screens();resize_view();settings.screen_size=i;
    code_51684();
    if(lastlevel) {
        if(load_board(endgame_map,&players[0].posx,&players[0].posy,&players[0].posz,&players[0].ang,&players[0].cursectnum)==-1) {
            debug_location(source_name,0x4f4);format_error(tempbuf,map_error,boardfilename);game_exit(tempbuf);
        }
    } else if(boardfilename[0] && settings.m_level_number==7 && settings.m_volume_number==0) {
        if(load_board(boardfilename,&players[0].posx,&players[0].posy,&players[0].posz,&players[0].ang,&players[0].cursectnum)==-1) {
            debug_location(source_name,0x4fd);format_error(tempbuf,map_error,boardfilename);game_exit(tempbuf);
        }
    } else if(load_board(level_file_names[settings.volume_number*7+settings.level_number],&players[0].posx,&players[0].posy,&players[0].posz,&players[0].ang,&players[0].cursectnum)==-1) {
        debug_location(source_name,0x503);format_error(tempbuf,map_error,level_file_names[settings.volume_number*8+settings.level_number]);game_exit(tempbuf);
    }
    memset(needed_tiles,0,sizeof(needed_tiles));
    player_level_setup(g);reset_player_sprites(g);cachedebug=0;automapping=0;
    cache_level_tiles();cache_needed_tiles();
    if(globalskillsound>=0) while(sounds[globalskillsound].lock>=200);
    globalskillsound=-1;
    stop_all_sounds();clear_sound_locks();set_reverb(0);code_53154(settings.level_number);
    if((g&4)||(g&8)) players[myconnectindex].gm=4;
    else if(g&32) { if(settings.recstat==2) players[myconnectindex].gm=2;else players[myconnectindex].gm=4; }
    if(settings.recstat==1 && (g&32)!=32) open_demo_write();
    for(i=connecthead;i>=0;i=connectpoint2[index_ebx(i)]) switch(sectors[sprites[players[i].i].sectnum].floorpicnum) {
    case 132:case 1276:case 2221:
        reset_weapons(i);reset_inventory(i);
        players[i].gotweapon[1]=0;players[i].ammo_amount[1]=0;players[i].curr_weapon=0;players[i].kickback_pic=0;break;
    }
    myx=omyx=players[myconnectindex].posx;myy=omyy=players[myconnectindex].posy;myz=omyz=players[myconnectindex].posz;
    myxvel=myyvel=myzvel=0;
    myang=omyang=players[myconnectindex].ang;myhoriz=omyhoriz=players[myconnectindex].horiz;
    myhorizoff=omyhorizoff=players[myconnectindex].horizoff;
    mycursectnum=players[myconnectindex].cursectnum;myjumpingcounter=players[myconnectindex].jumping_counter;
    myjumpingtoggle=players[myconnectindex].jumping_toggle;myonground=players[myconnectindex].on_ground;
    myhardlanding=players[myconnectindex].hard_landing;myreturntocenter=players[myconnectindex].return_to_center;
    players[myconnectindex].palette_address=(int)palette;palette_to(0,0,0,0);
    set_player_palette(&players[myconnectindex]);flush_perms();everyothertime=0;global_random=0;
    settings.last_level=settings.level_number+1;clear_fifo();
    for(i=numinterpolations-1;i>=0;i--) bakipos[i]=*curipos[i];
    restorepalette=1;flush_packets();wait_for_everybody();palette_to(0,0,0,0);resize_view();clear_view(0);draw_background();
    display_rooms(screenpeek,65536);display_rest(screenpeek);next_page();
    memset(playerquitflag,1,sizeof(playerquitflag));
    if(waitabort==1) game_exit(abort_text);
    players[myconnectindex].over_shoulder_on=0;
    clear_frags();
    vel=svel=angvel=horiz=0;totalclock=0;ototalclock=0;lockclock=0;ready2send=1;
}

