/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, xyzsound; PRAGMAS.H, divscale14.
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
    char before_exit_time[114]; short exit_time;
    char before_mode[554]; int mode; char remainder[227];
};
extern struct sound_state sounds[500];
extern struct sound_owner owners[500][4];
extern struct sprite_record sprites[4096];
extern struct sector_record sectors[1024];
extern struct player_record players[16];
extern int fx_device,sound_enabled,voice_enabled,lockout,multiplayer_mode,cooperative;
extern short local_player;
extern short pitch_starts[500],pitch_ends[500];
extern unsigned char sound_priority[500];
extern int sound_sizes[500];
extern char invalid_sprite_message[];
extern short screen_peek, sound_distance[500];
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
/* Watcom 10.5 has no 64-bit C integer type for this intermediate. */
int scale_distance(int, int);
#pragma aux scale_distance = "mov edx,eax" "sar edx,18" "shl eax,14" "idiv ebx" parm nomemory [eax] [ebx] value [eax] modify exact [eax edx];
int voice_available(int);
#pragma aux voice_available parm [eax] modify exact [eax]
int random_number(void);
#pragma aux random_number modify exact [eax]
void print_notice(char *);
#pragma aux print_notice parm [eax] modify exact [eax]
short is_enemy(struct sprite_record *);
#pragma aux is_enemy parm [eax] value [ax] modify exact [eax]
int play_looped_voc(char *,long,long,int,int,int,int,int,unsigned long);
#pragma aux play_looped_voc parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int play_looped_wav(char *,long,long,int,int,int,int,int,unsigned long);
#pragma aux play_looped_wav parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int play_voc_3d(char *,int,int,int,int,unsigned long);
#pragma aux play_voc_3d parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int play_wav_3d(char *,int,int,int,int,unsigned long);
#pragma aux play_wav_3d parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
/* The pinned compiler emits the upstream register helper directly. */
int pitch_absolute(int);
#pragma aux pitch_absolute = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
int xyz_sound(short number,short index,int x,int y,int z);
#pragma aux xyz_sound parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int xyz_sound(short number,short index,int x,int y,int z)
{
    int distance,cx,cy,cz,j,k;
    short end,start,cs;
    int voice,angle,camera_angle,pitch;
    if (index<0 || index>=4096) {
        print_notice(invalid_sprite_message);
        return -1;
    }
    if (number>=500 || fx_device==13 || ((sound_flags[number]&8) && lockout) ||
        sound_enabled==0 || sounds[number].count>3 || voice_available(sound_priority[number])==0 ||
        (players[local_player].exit_time>0 && players[local_player].exit_time<=78) ||
        (players[local_player].mode&1)) return -1;
    if (sound_flags[number]&4) {
        if (voice_enabled==0 || (multiplayer_mode>1 && sprites[index].picnum==3845 &&
            sprites[index].yvel!=screen_peek && cooperative!=1)) return -1;
        for (j=0; j<500; j++)
            for (k=0; k<sounds[j].count; k++)
                if (sounds[j].count>0 && (sound_flags[j]&4)) return -1;
    }
    cx=players[screen_peek].old_x;
    cy=players[screen_peek].old_y;
    cz=players[screen_peek].old_z;
    cs=players[screen_peek].sector;
    camera_angle=players[screen_peek].angle+players[screen_peek].look_angle;
    distance=distance_3d(cx-x,cy-y,(cz-z)>>4);
    if (index>=0 && (sound_flags[number]&16)==0 && sprites[index].picnum==5 &&
        sprites[index].lotag<999 && (sectors[sprites[index].sector].lotag&255)<9)
        distance=scale_distance(distance,sprites[index].hitag+1);
    start=pitch_starts[number]; end=pitch_ends[number];
    cx=pitch_absolute(end-start);
    if (cx) {
        if (start<end) pitch=start+(random_number()%cx);
        else pitch=end+(random_number()%cx);
    } else pitch=start;
    distance+=sound_distance[number];
    /* The original reuses cx for pitch range before visibility and angle. */
    if (distance && sprites[index].picnum!=5 && !can_see(cx,cy,cz-6144,cs,
        sprites[index].x,sprites[index].y,sprites[index].z-6144,sprites[index].sector))
        distance+=distance>>2;
    if (sectors[players[screen_peek].sector].lotag==2 && (sound_flags[number]&4)==0) pitch=-768;
    if (distance>31444 && sprites[index].picnum!=5) return -1;
    if (sounds[number].count>0 && sprites[index].picnum!=5) {
        if (owners[number][0].index==index) stop_sound(number);
        else if (sounds[number].count>1) stop_sound(number);
        else if (is_enemy(&sprites[index]) && sprites[index].extra<=0) stop_sound(number);
    }
    if (sprites[index].picnum==3845 && sprites[index].yvel==screen_peek) {
        angle=0; distance=0;
    } else {
        angle=2048+camera_angle-get_angle(cx-x,cy-y);
        angle &= 2047;
    }
    if (sounds[number].pointer==0) { if (load_sound(number)==0) return 0; }
    else {
        if (sounds[number].lock<200) sounds[number].lock=200;
        else sounds[number].lock++;
    }
    if (sound_flags[number]&16) distance=0;
    if (distance<6720) distance=6720;
    if (sound_flags[number]&1) {
        unsigned short loop_start;
        if (sounds[number].count>0) return -1;
        loop_start=*(unsigned short *)(sounds[number].pointer+0x14);
        if (*sounds[number].pointer=='C')
            voice=play_looped_voc(sounds[number].pointer,loop_start,loop_start+sound_sizes[number],pitch,distance>>6,distance>>6,0,sound_priority[number],number);
        else
            voice=play_looped_wav(sounds[number].pointer,loop_start,loop_start+sound_sizes[number],pitch,distance>>6,distance>>6,0,sound_priority[number],number);
    } else {
        if (*sounds[number].pointer=='C')
            voice=play_voc_3d(sounds[number].pointer,pitch,angle>>6,distance>>6,sound_priority[number],number);
        else
            voice=play_wav_3d(sounds[number].pointer,pitch,angle>>6,distance>>6,sound_priority[number],number);
    }
    if (voice>0) {
        owners[number][sounds[number].count].index=index;
        owners[number][sounds[number].count].voice=voice;
        sounds[number].count++;
    } else sounds[number].lock--;
    return voice;
}
