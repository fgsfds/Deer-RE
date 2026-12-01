/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, USRHOOKS_GetMem/USRHOOKS_FreeMem.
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
void *safe_malloc(unsigned);
#pragma aux safe_malloc parm [eax] value [eax] modify exact [eax]
int audio_get_memory(char **pointer, unsigned size)
{
    *pointer = safe_malloc(size);
    if (*pointer == 0) return -1;
    return 0;
}
