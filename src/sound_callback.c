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
struct sound_owner { short index; int voice; };
struct sprite_record {
    char before_picnum[14]; short picnum;
    char before_sector[8]; short sector;
    char before_lotag[12]; short lotag;
    char remainder[4];
};
struct sector_record { char before_lotag[30]; short lotag; char remainder[8]; };
struct actor_record { char before_temp_data[47]; int temp_data[6]; };
extern struct sound_owner owners[500][4];
extern struct sprite_record sprites[4096];
extern struct sector_record sectors[1024];
/* Actor base and packed fields are bound from Deer relocation evidence. */
extern struct actor_record actors[4096];
extern unsigned char sound_flags[500];
void sound_callback(int number)
{
    int i, j, count;
    /* Deer rejects invalid callbacks and has no negative lump-lock path. */
    if (number < 0 || number >= 500) return;
    if (sounds[number].count > 0) {
        count = sounds[number].count;
        if ((sound_flags[number] & 16) == 0)
            for (j=0; j<count; j++) {
                i = owners[number][j].index;
                if (sprites[i].picnum == 5 && sectors[sprites[i].sector].lotag < 3 && sprites[i].lotag < 999) {
                    actors[i].temp_data[0] = 0;
                    if (j+1 < count) {
                        owners[number][j].voice = owners[number][count-1].voice;
                        owners[number][j].index = owners[number][count-1].index;
                    }
                    break;
                }
            }
        sounds[number].count--;
        owners[number][count-1].index = -1;
    }
    sounds[number].lock--;
}
