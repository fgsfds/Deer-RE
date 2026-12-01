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
struct user_defs {
    char gap_0[261];
    short from_bonus;
    char gap_107[4];
    short last_level;
    short secretlevel;
    char gap_10f[68];
    int m_coop;
    int coop;
    char gap_15b[1140];
    int m_recstat;
    char gap_5d3[28];
    int multimode;
    int player_skill;
    int level_number;
    int volume_number;
};
extern struct user_defs settings;
struct player {
    int zoom; char gap[668]; short ammo_amount[17]; char gap2[6];
    short curr_weapon,last_weapon; char gap3[624]; char gm;
    char gap4[30]; char gotweapon[17]; char tail[183];
};
extern struct player players[16];
extern char ready2send,display_mirror;
extern unsigned char playerswhenstarted;
extern short numplayers,lastsavedpos,connecthead,connectpoint2[16];
extern int show_shareware;
void wait_for_everybody(void);
#pragma aux wait_for_everybody modify exact [eax]
void do_bonus(int);
#pragma aux do_bonus parm [eax] modify exact [eax]
void do_bonus2(int);
#pragma aux do_bonus2 parm [eax] modify exact [eax]
void new_game(char vn,char ln,char sk)
{
    struct player *p=&players[0];
    short i;
    ready2send=0;
    wait_for_everybody();
    if(settings.m_recstat!=2 && settings.last_level>=0 && settings.multimode>1 && settings.coop!=1) {
        if(playerswhenstarted>1 || numplayers>1) do_bonus(1);else do_bonus2(1);
    }
    show_shareware=884;
    settings.level_number=ln;settings.volume_number=vn;settings.player_skill=sk;
    settings.secretlevel=0;settings.from_bonus=0;
    settings.last_level=-1;lastsavedpos=-1;
    p->zoom=768;p->gm=0;
    if(settings.m_coop!=1) {
        p->curr_weapon=1;p->gotweapon[1]=1;p->gotweapon[0]=1;
        p->ammo_amount[1]=48;p->gotweapon[15]=1;p->ammo_amount[15]=1;
        p->ammo_amount[0]=1;p->last_weapon=-1;
    }
    display_mirror=0;
    if(settings.multimode>1) {
        if(numplayers<2) {
            connecthead=0;
            for(i=0;i<16;i++) connectpoint2[i]=i+1;
            connectpoint2[settings.multimode-1]=-1;
        }
    } else { connecthead=0;connectpoint2[0]=-1; }
}
