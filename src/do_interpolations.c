/*
 * Adapted from NBlood/Redneck-Rampage-RE actors1.c, dointerpolations.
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
extern long interpolation_previous[], interpolation_saved[];
// Return the low 32 bits of the signed 64-bit product shifted right by 16.
long scale16(long difference, long factor);
#pragma aux scale16 = "imul edx" "shrd eax,edx,16" parm [eax] [edx] value [eax] modify exact [eax edx];
void do_interpolations(long ratio);
#pragma aux do_interpolations parm [eax] modify exact [eax]
void do_interpolations(long ratio)
{
    long i, scaled, previous_difference, difference;
    difference = 0;
    scaled = 0;
    for (i = interpolation_count - 1; i >= 0; --i) {
        interpolation_saved[i] = *interpolation_targets[i];
        previous_difference = difference;
        difference = (long)((unsigned long)*interpolation_targets[i] -
                            (unsigned long)interpolation_previous[i]);
        if (previous_difference != difference)
            scaled = scale16(difference, ratio);
        *interpolation_targets[i] = (long)((unsigned long)interpolation_previous[i] +
                                          (unsigned long)scaled);
    }
}
