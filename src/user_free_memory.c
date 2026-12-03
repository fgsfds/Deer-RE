/*
 * Adapted from NBlood/Redneck-Rampage-RE usrhooks.c, USRHOOKS_FreeMem.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/usrhooks.c
 */
extern char source_name[];
void debug_free(void *,char *,int);
#pragma aux debug_free parm [eax] [edx] [ebx] modify exact [eax ebx edx]
int user_free_memory(void *pointer)
{
    if (pointer==0) return -1;
    debug_free(pointer,source_name,66);
    return 0;
}
