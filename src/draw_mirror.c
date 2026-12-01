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
struct sprite_record {
    int x,y,z; short cstat,picnum;
    signed char shade; unsigned char details[7];
    short sector,statnum,angle; unsigned char remainder[14];
};
extern struct sprite_record sprites[4096];
extern int tile_offsets[9216];
extern short tile_widths[9216],tile_heights[9216];
extern unsigned char display_mirror;
void load_tile(short);
#pragma aux load_tile parm [eax] modify exact [eax]
void set_view_to_tile(short,short,short);
#pragma aux set_view_to_tile parm [eax] [edx] [ebx] modify exact [eax ebx ecx edx]
void draw_rooms(int,int,int,short,int,short);
#pragma aux draw_rooms parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void animate_sprites(int,int,short,int);
#pragma aux animate_sprites parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void draw_masks(void);
#pragma aux draw_masks modify exact [eax ebx ecx edx]
void set_view_back(void);
#pragma aux set_view_back modify exact [eax ebx ecx edx]
void rotate_tile(short);
#pragma aux rotate_tile parm [eax] modify exact [eax]
void draw_mirror(short index,short tile)
{
    if (tile_offsets[tile]==0) load_tile(tile);
    set_view_to_tile(tile,tile_heights[tile],tile_widths[tile]);
    draw_rooms(sprites[index].x,sprites[index].y,sprites[index].z,sprites[index].angle,100+sprites[index].shade,sprites[index].sector);
    display_mirror=1;
    animate_sprites(sprites[index].x,sprites[index].y,sprites[index].angle,65536);
    display_mirror=0;
    draw_masks();
    set_view_back();
    rotate_tile(tile);
}
