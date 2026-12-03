/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, non-positional sound playback.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/SOUNDS.C
 */
struct sound_state { char *pointer; volatile unsigned char lock; int reserved; int count; };
extern struct sound_state sounds[500];
extern int fx_device,sound_enabled,voice_enabled,lockout;
extern unsigned char sound_flags[500],sound_priority[500];
extern short pitch_start[500],pitch_end[500];
extern int sound_sizes[500];
int voice_available(int);
#pragma aux voice_available parm [eax] modify exact [eax]
int random_number(void);
#pragma aux random_number modify exact [eax]
char load_sound(unsigned short);
#pragma aux load_sound parm [eax] value [al] modify exact [eax]
int play_looped_voc(char *,long,long,int,int,int,int,int,unsigned long);
#pragma aux play_looped_voc parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int play_looped_wav(char *,long,long,int,int,int,int,int,unsigned long);
#pragma aux play_looped_wav parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int play_voc_3d(char *,int,int,int,int,unsigned long);
#pragma aux play_voc_3d parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int play_wav_3d(char *,int,int,int,int,unsigned long);
#pragma aux play_wav_3d parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
/* Empty ABI identities constrain allocation and emit no instructions. */
int hold_eax(int);
#pragma aux hold_eax = parm nomemory [eax] value [eax] modify exact [];
short hold_edx(short);
#pragma aux hold_edx = parm nomemory [edx] value [dx] modify exact [];
void play_sound(short number)
{
    short pitch,end,start,range;
    int voice, delta;
    int loop_start;
    if (number >= 500 || sound_enabled==0 || fx_device==13 || sound_enabled==0) return;
    if (voice_enabled==0 && (sound_flags[number]&4)) return;
    if ((sound_flags[number]&8) && lockout) return;
    if (voice_available(sound_priority[number])==0) return;
    start=hold_edx(pitch_start[number]); end=pitch_end[number];
    delta=hold_eax(end-start);
    if (delta<0) delta=-delta;
    range=delta;
    if (range) {
        if (start<end) pitch=start+(random_number()%range);
        else pitch=end+(random_number()%range);
    } else pitch=start;
    if (sounds[number].pointer==0) { if (load_sound(number)==0) return; }
    else {
        if (sounds[number].lock<200) sounds[number].lock=200;
        else sounds[number].lock++;
    }
    if (sound_flags[number]&1) {
        if (*sounds[number].pointer=='C') {
            loop_start=*(unsigned short *)(sounds[number].pointer+0x14);
            voice=play_looped_voc(sounds[number].pointer,loop_start,loop_start+sound_sizes[number],pitch,150,150,150,sound_priority[number],number);
        } else {
            loop_start=*(unsigned short *)(sounds[number].pointer+0x14);
            voice=play_looped_wav(sounds[number].pointer,loop_start,loop_start+sound_sizes[number],pitch,150,150,150,sound_priority[number],number);
        }
    } else {
        if (*sounds[number].pointer=='C')
            voice=play_voc_3d(sounds[number].pointer,pitch,0,105,sound_priority[number],number);
        else voice=play_wav_3d(sounds[number].pointer,pitch,0,105,sound_priority[number],number);
    }
    if (voice>0) return;
    sounds[number].lock--;
}
