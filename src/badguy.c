/*
 * Adapted from NBlood/Redneck-Rampage-RE game2.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game2.c
 */
struct sprite { char prefix[14];short picnum;char tail[28]; };
extern char actor_type[9216];
short badguy(struct sprite *s)
{
    switch(s->picnum) {
        case 0x10a4:case 0x1351:case 0x1603:case 0x1a02:return 1;
    }
    if(actor_type[s->picnum]) return 1;
    return 0;
}
