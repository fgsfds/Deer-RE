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
struct sprite_record { int x,y,z; char remainder[32]; };
extern struct sprite_record sprites[4096];
int xyz_sound(short, short, int, int, int);
#pragma aux xyz_sound parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]

int sprite_sound(unsigned short number, short index)
{
    if (number >= 500) return -1;
    return xyz_sound((short)number, index, sprites[index].x, sprites[index].y, sprites[index].z);
}
