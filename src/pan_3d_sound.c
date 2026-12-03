/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, pan3dsound; PRAGMAS.H, divscale14.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle, Ken Silverman.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/SOUNDS.C
 */
struct sound_state { char *pointer; volatile unsigned char lock; int reserved; int count; };
struct sound_owner { short index; int voice; };
struct sprite_record {
    int x,y,z; short cstat,picnum;
    char sprite_details[8]; short sector,statnum,angle,owner,xvel,yvel,zvel,lotag,hitag,extra;
};
struct sector_record { char before_lotag[30]; short lotag; char remainder[8]; };
struct player_record {
    char before_old_position[568]; int old_x,old_y,old_z;
    char before_angle[80]; short angle;
    char before_sector[4]; short sector,look_angle;
    char remainder[901];
};
extern struct sound_state sounds[500];
extern struct sound_owner owners[500][4];
extern struct sprite_record sprites[4096];
extern struct sector_record sectors[1024];
extern struct player_record players[16];
extern int environmental_sounds;
extern short camera_sprite, screen_peek, sound_distance[500];
extern unsigned char sound_flags[500];
int get_angle(int, int);
#pragma aux get_angle parm [eax] [edx] modify exact [eax edx]
int distance_3d(int, int, int);
#pragma aux distance_3d parm [eax] [edx] [ebx] modify exact [eax ebx edx]
int can_see(int, int, int, short, int, int, int, short);
#pragma aux can_see parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
char load_sound(unsigned short);
#pragma aux load_sound parm [eax] value [al] modify exact [eax]
void stop_sound(short);
#pragma aux stop_sound parm [eax] modify exact [eax]
void pan_voice(int, int, int);
#pragma aux pan_voice parm [eax] [edx] [ebx] modify exact [eax ebx edx]
/* Watcom 10.5 has no 64-bit C integer type for this intermediate. */
int scale_distance(int, int);
#pragma aux scale_distance = "mov edx,eax" "sar edx,18" "shl eax,14" "idiv ebx" parm nomemory [eax] [ebx] value [eax] modify exact [eax edx];
void pan_3d_sound(void)
{
    int distance,sx,sy,sz,cx,cy,cz;
    short angle,camera_angle,j,k,i,cs;
    environmental_sounds = 0;
    if (camera_sprite == -1) {
        cx=players[screen_peek].old_x;
        cy=players[screen_peek].old_y;
        cz=players[screen_peek].old_z;
        cs=players[screen_peek].sector;
        camera_angle=players[screen_peek].angle+players[screen_peek].look_angle;
    } else {
        cx=sprites[camera_sprite].x;
        cy=sprites[camera_sprite].y;
        cz=sprites[camera_sprite].z;
        cs=sprites[camera_sprite].sector;
        camera_angle=sprites[camera_sprite].angle;
    }
    for (j=0; j<500; j++) for (k=0; k<sounds[j].count; k++) {
        i=owners[j][k].index;
        sx=sprites[i].x; sy=sprites[i].y; sz=sprites[i].z;
        if (sprites[i].picnum==3845 && sprites[i].yvel==screen_peek) {
            angle=0; distance=0;
        } else {
            angle=2048+camera_angle-get_angle(cx-sx,cy-sy);
            angle &= 2047;
            distance=distance_3d(cx-sx,cy-sy,(cz-sz)>>4);
            if (i>=0 && (sound_flags[j]&16)==0 && sprites[i].picnum==5 && sprites[i].lotag<999 && (sectors[sprites[i].sector].lotag&255)<9)
                distance=scale_distance(distance,sprites[i].hitag+1);
        }
        distance+=sound_distance[j];
        if (distance && sprites[i].picnum!=5 && !can_see(cx,cy,cz-6144,cs,sx,sy,sz-6144,sprites[i].sector))
            distance+=distance>>2;
        if (sprites[i].picnum==5 && sprites[i].lotag<999) environmental_sounds++;
        if (distance>31444 && sprites[i].picnum!=5) {
            stop_sound(j); continue;
        }
        if (sounds[j].pointer==0 && load_sound(j)==0) continue;
        if (sound_flags[j]&16) distance=0;
        if (distance<6720) distance=6720;
        pan_voice(owners[j][k].voice,angle>>6,distance>>6);
    }
}
