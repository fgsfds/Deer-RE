/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, Deer audio diagnostic wrappers.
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
extern char message[];
void print_sound_notice(char *,int);
#pragma aux print_sound_notice parm [eax] [edx] modify exact [eax edx]
/* The original entry removes one unused stack argument. */
int music_notice_stub(short number,int ignored_stack_argument);
#pragma aux music_notice_stub parm routine [eax] value [eax] modify exact [eax edx]
int music_notice_stub(short number,int ignored_stack_argument)
{
    print_sound_notice(message,number);
    return 0;
}
