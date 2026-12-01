/*
 * Adapted from NBlood/Redneck-Rampage-RE actors1.c, setinterpolation.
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
 * Reference revision 0752cbc8d55af21dfe77a33e15fedbd7b7b1bc31.
 */
extern long interpolation_count;
extern long *interpolation_targets[];
extern long interpolation_previous[];
void set_interpolation(long *target);
#pragma aux set_interpolation parm [eax] modify exact [eax]
void set_interpolation(long *target)
{
    long i;
    if (interpolation_count >= 2048) return;
    for (i = interpolation_count - 1; i >= 0; --i)
        if (interpolation_targets[i] == target) return;
    interpolation_targets[interpolation_count] = target;
    interpolation_previous[interpolation_count] = *target;
    ++interpolation_count;
}
