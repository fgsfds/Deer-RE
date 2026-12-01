/*
 * Adapted from NBlood/Redneck-Rampage-RE premap.c and DUKE3D.H, player and level helpers.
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
struct sprite { char prefix[14]; short picnum; char suffix[28]; };
extern struct sprite sprites[4096];
extern int tile_offsets[9216];
extern char needed_tiles[1152];
/* Empty ABI identity keeps the final mask in BL. */
char keep_mask(char);
#pragma aux keep_mask = parm nomemory [bl] value [bl] modify exact [];
#define MARK_TILE(j) (needed_tiles[(j)>>3] |= 1<<((j)&7))
void cache_sprite_tiles(short i)
{
    short j;
    switch(sprites[i].picnum) {
    case 4945:
        for(j=4945;j<=5013;j++) if(tile_offsets[j]==0) MARK_TILE(j);
        break;
    case 5635:
        for(j=5635;j<=5805;j++) if(tile_offsets[j]==0) MARK_TILE(j);
        break;
    case 4260:
        for(j=4260;j<=4381;j++) if(tile_offsets[j]==0) MARK_TILE(j);
        break;
    case 6658:
        for(j=6658;j<=6836;j++) if(tile_offsets[j]==0)
            needed_tiles[j>>3] |= keep_mask(1<<(j&7));
        break;
    }
}

