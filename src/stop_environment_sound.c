/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, spritesound, stopsound and stopenvsound.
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
struct sound_owner { short index; int voice; };
extern struct sound_state sounds[500];
extern struct sound_owner owners[500][4];
void print_notice(char *);
#pragma aux print_notice parm [eax] modify exact [eax]
void stop_voice(int);
#pragma aux stop_voice parm [eax] modify exact [eax]
extern char invalid_environment_message[];

void stop_environment_sound(short number, short index)
{
    short j, count;
    if (number < 0 || number >= 500) {
        print_notice(invalid_environment_message);
        return;
    }
    if (sounds[number].count > 0) {
        count = sounds[number].count;
        for (j=0; j<count; j++)
            if (owners[number][j].index == index) {
                stop_voice(owners[number][j].voice);
                break;
            }
    }
}
