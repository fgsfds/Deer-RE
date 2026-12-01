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
struct wall { char prefix[16]; short picnum,overpicnum; char tail[12]; };
struct sector { char prefix[16]; short ceilingpicnum; char gap[6]; short floorpicnum; char tail[14]; };
struct sprite { char prefix[12]; short cstat,picnum; char gap[4]; unsigned char xrepeat,yrepeat; char tail[22]; };
extern struct wall walls[8192];
extern struct sector sectors[1024];
extern struct sprite sprites[4096];
extern short numwalls,numsectors,headsprite_sector[1024],nextsprite_sector[4096];
extern int tile_offsets[9216];
extern unsigned char needed_tiles[1152];
void cache_sprite_tiles(short);
#pragma aux cache_sprite_tiles parm [eax] modify exact [eax]
/* Empty ABI identities retain the original register choices without code. */
int keep_ebx(int);
#pragma aux keep_ebx = parm nomemory [ebx] value [ebx] modify exact [];
int keep_eax(int);
#pragma aux keep_eax = parm nomemory [eax] value [eax] modify exact [];
short tile_in_ax(short);
#pragma aux tile_in_ax = parm nomemory [ax] value [ax] modify exact [];
#define MARK_TILE(value) { short tile=tile_in_ax(value); needed_tiles[tile>>3] |= 1<<(tile&7); }
void cache_level_tiles(void)
{
    short i,j;
    for(i=0;i<numwalls;i++) if(tile_offsets[walls[i].picnum]==0) {
        if(tile_offsets[walls[i].picnum]==0) MARK_TILE(walls[i].picnum);
        if(walls[i].overpicnum>=0 && tile_offsets[keep_ebx(walls[i].overpicnum)]==0) MARK_TILE(walls[i].overpicnum);
    }
    for(i=0;i<numsectors;i++) {
        if(tile_offsets[keep_ebx(sectors[i].floorpicnum)]==0) MARK_TILE(sectors[i].floorpicnum);
        if(tile_offsets[sectors[i].ceilingpicnum]==0) MARK_TILE(sectors[i].ceilingpicnum);
        j=headsprite_sector[keep_eax(i)];
        while(j>=0) {
            if(sprites[j].xrepeat!=0 && sprites[j].yrepeat!=0 && (sprites[j].cstat&32768)==0)
                if(tile_offsets[sprites[j].picnum]==0) cache_sprite_tiles(j);
            j=nextsprite_sector[j];
        }
    }
}

