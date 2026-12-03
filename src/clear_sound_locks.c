/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, testcallback and clearsoundlocks.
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
void clear_sound_locks(void)
{
    int i;
    for (i=0; i<500; i++)
        if (sounds[i].lock >= 200) sounds[i].lock = 199;
}
