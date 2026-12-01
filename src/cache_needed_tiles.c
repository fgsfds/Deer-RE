/*
 * Adapted from NBlood/Redneck-Rampage-RE premap.c, level helpers.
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
extern unsigned char needed_tiles[1152];
extern int tile_offsets[9216];
void load_tile(short);
#pragma aux load_tile parm [eax] modify exact [eax]
void get_packets(void);
#pragma aux get_packets modify exact [eax]
void *memset(void *,int,unsigned);
#pragma intrinsic(memset)
void cache_needed_tiles(void)
{
    int i,j;
    j=0;
    for (i=0;i<9216;i++)
        if ((needed_tiles[i>>3]&(1<<(i&7))) && tile_offsets[i]==0) {
            load_tile((short)i);
            j++;
            if ((j&7)==0) get_packets();
        }
    memset(needed_tiles,0,sizeof(needed_tiles));
}
