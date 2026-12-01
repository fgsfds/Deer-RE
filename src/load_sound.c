/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, loadsound.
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
struct sound_state {
    char *pointer;
    volatile unsigned char lock;
    unsigned char remaining[8];
};
extern int sound_enabled, fx_device;
extern unsigned char group_only;
extern char sound_names[500][14];
extern int sound_sizes[500];
extern struct sound_state sounds[500];
extern char missing_sound_format[];
int open_sound(char *, unsigned char);
#pragma aux open_sound parm [eax] [edx] modify exact [eax edx]
int file_length(int);
#pragma aux file_length parm [eax] modify exact [eax]
void cache_allocate(char **, int, unsigned char *);
#pragma aux cache_allocate parm [eax] [edx] [ebx] modify exact [eax ebx edx]
int read_file(int, void *, int);
#pragma aux read_file parm [eax] [edx] [ebx] modify exact [eax ebx edx]
void close_file(int);
#pragma aux close_file parm [eax] modify exact [eax]
void sound_notice(char *, int);
#pragma aux sound_notice parm [eax] [edx] modify exact [eax edx]
char load_sound(unsigned short number)
{
    int handle, length;
    if (number >= 500 || sound_enabled == 0) return 0;
    if (fx_device == 13) return 0;
    handle = open_sound(sound_names[number], group_only);
    if (handle == -1) {
        sound_notice(missing_sound_format, number);
        return 0;
    }
    length = file_length(handle);
    sound_sizes[number] = length;
    sounds[number].lock = 200;
    cache_allocate(&sounds[number].pointer, length, &sounds[number].lock);
    read_file(handle, sounds[number].pointer, length);
    close_file(handle);
    return 1;
}
