/*
 * Adapted from NBlood/Redneck-Rampage-RE game1.c, synchronization checks.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game1.c
 */
struct player {
 char gap0[0x220];
 int horiz;
 char gap224[0x60];
 short fogtype;
 char gap286[0x292];
 short rotscrnang;
 char gap51a[0x28];
 unsigned char on_ground;
 char gap543[0x10];
 unsigned char spritebridge;
 char gap554[0x44];
 short drink_amt;
 char gap59a[0x13];
 int OnMotorcycle;
 int MotoOnGround;
 char gap5b5[0x8];
 short MotoSpeed;
 short TiltStatus;
 char gap5c1[0x2];
 short VBumpTarget;
 short VBumpNow;
 char gap5c7[0x4];
 short TurbCount;
 char gap5cd[0x4];
 int OnBoat;
 int NotOnWater;
 int raat5d9;
 char gap5dd[0x8];
 int SeaSick;
 char gap5e9[0x4];
 int DrugMode;
 char gap5f1[0xa];
 short SlotWin;
 char tail[0x26];
};
extern struct player ps[16];
extern short connecthead,connectpoint2[16],screenpeek,bike_turn,myconnectindex,BellTime;
extern int syncvaltottail,syncvalhead[16],player_skill,level_number,volume_number,WindDir,WindTime;
extern char syncval[16][256],syncstat,syncstate;
extern const char source_name[];
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl sprintf(char *,const char *,...);
#pragma aux (__cdecl) sprintf modify exact [eax]
void printext256(int,int,short,short,const char *,char);
#pragma aux printext256 modify exact [eax ebx ecx edx]
extern const char out_of_sync_text[];
extern const char sync_help_text[];
extern const char missed_packet_text[];
extern const char missed_packet_help_text[];
extern const char drink_amount_format[];
extern const char tilt_status_format[];
extern const char motorcycle_speed_format[];
extern const char bump_target_format[];
extern const char bump_current_format[];
extern const char horizon_format[];
extern const char turbulence_count_format[];
extern const char motorcycle_on_ground_format[];
extern const char player_skill_format[];
extern const char drug_mode_format[];
extern const char wind_direction_format[];
extern const char wind_time_format[];
extern const char on_motorcycle_format[];
extern const char bike_turn_format[];
extern const char local_player_format[];
extern const char on_boat_format[];
extern const char not_on_water_format[];
extern const char seasick_format[];
extern const char screen_rotation_format[];
extern const char level_number_format[];
extern const char volume_number_format[];
extern const char on_ground_format[];
extern const char fog_type_format[];
extern const char slot_win_format[];
extern const char sprite_bridge_format[];
extern const char bell_time_format[];
void check_sync(void) {
    struct player *p;
    long i, k;
    for(i=connecthead;i>=0;i=connectpoint2[i]) if (syncvalhead[i] == syncvaltottail) break;
    if (i < 0) {
        syncstat = 0;
        do {
            for(i=connectpoint2[connecthead];i>=0;i=connectpoint2[i]) if (syncval[i][syncvaltottail&255] != syncval[connecthead][syncvaltottail&255]) syncstat = 1;
            syncvaltottail++;
            for(i=connecthead;i>=0;i=connectpoint2[i]) if (syncvalhead[i] == syncvaltottail) break;
        }
        while (i < 0);
    }
    if (connectpoint2[connecthead] < 0) syncstat = 0;
    if (syncstat) {
        printext256(4L,130L,31,0,out_of_sync_text,0);
        printext256(4L,138L,31,0,sync_help_text,0);
    }
    if (syncstate) {
        printext256(4L,160L,31,0,missed_packet_text,0);
        printext256(4L,138L,31,0,missed_packet_help_text,0);
    }
    p = &ps[screenpeek];
    if (p->raat5d9) {
        char tbuf[40];
        debug_line((unsigned)source_name,0x3c4);
        sprintf(tbuf,drink_amount_format,p->drink_amt);
        printext256(4,16,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3c6);
        sprintf(tbuf,tilt_status_format,p->TiltStatus);
        printext256(4,32,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3c8);
        sprintf(tbuf,motorcycle_speed_format,p->MotoSpeed);
        printext256(4,48,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3ca);
        sprintf(tbuf,bump_target_format,p->VBumpTarget);
        printext256(4,64,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3cc);
        sprintf(tbuf,bump_current_format,p->VBumpNow);
        printext256(4,80,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3ce);
        sprintf(tbuf,horizon_format,p->horiz);
        printext256(4,96,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3d0);
        sprintf(tbuf,turbulence_count_format,p->TurbCount);
        printext256(4,112,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3d2);
        sprintf(tbuf,motorcycle_on_ground_format,p->MotoOnGround);
        printext256(4,128,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3d4);
        sprintf(tbuf,player_skill_format,player_skill);
        printext256(4,144,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3d6);
        sprintf(tbuf,drug_mode_format,p->DrugMode);
        printext256(4,160,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3d8);
        sprintf(tbuf,wind_direction_format,WindDir);
        printext256(4,176,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3da);
        sprintf(tbuf,wind_time_format,WindTime);
        printext256(4,192,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3dc);
        sprintf(tbuf,on_motorcycle_format,p->OnMotorcycle);
        printext256(4,208,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3de);
        sprintf(tbuf,bike_turn_format,bike_turn);
        printext256(4,224,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3e0);
        sprintf(tbuf,local_player_format,myconnectindex);
        printext256(4,240,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3e2);
        sprintf(tbuf,on_boat_format,p->OnBoat);
        printext256(4,256,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3e4);
        sprintf(tbuf,not_on_water_format,p->NotOnWater);
        printext256(4,272,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3e6);
        sprintf(tbuf,seasick_format,p->SeaSick);
        printext256(4,288,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3e8);
        sprintf(tbuf,screen_rotation_format,p->rotscrnang);
        printext256(4,304,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3ea);
        sprintf(tbuf,level_number_format,level_number);
        printext256(4,320,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3ec);
        sprintf(tbuf,volume_number_format,volume_number);
        printext256(4,336,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3ee);
        sprintf(tbuf,on_ground_format,p->on_ground);
        printext256(4,352,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3f0);
        sprintf(tbuf,fog_type_format,p->fogtype);
        printext256(4,368,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3f2);
        sprintf(tbuf,slot_win_format,p->SlotWin);
        printext256(4,384,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3f4);
        sprintf(tbuf,sprite_bridge_format,p->spritebridge);
        printext256(4,400,31,0,tbuf,0);
        debug_line((unsigned)source_name,0x3f6);
        sprintf(tbuf,bell_time_format,BellTime);
        printext256(4,416,31,0,tbuf,0);
    }
}
