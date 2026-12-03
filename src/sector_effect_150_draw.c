/*
 * Adapted from NBlood/Redneck-Rampage-RE game3.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game3.c
 */
/* Deer retains this entry point as a diagnostic notice only. */
extern const char sector_effect_150_draw_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int sector_effect_150_draw(int arg0,int arg1,int arg2,int arg3,int arg4,int arg5,int arg6) {print_notice(sector_effect_150_draw_notice);return 0;}
