/*
 * Adapted from NBlood/Redneck-Rampage-RE usrhooks.c, USRHOOKS_GetMem.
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
void *debug_allocate(unsigned long,char *,int);
#pragma aux debug_allocate parm [eax] [edx] [ebx] modify exact [eax]
int user_get_memory(void **pointer,unsigned long size)
{
    void *memory=debug_allocate(size,source_name,37);
    if (memory==0) return -1;
    *pointer=memory;
    return 0;
}
