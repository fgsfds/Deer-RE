/*
 * Adapted from NBlood/Redneck-Rampage-RE game8.c, main loop.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game8.c
 */
extern const char open_demo_read_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
char open_demo_read(void) {print_notice(open_demo_read_notice);return 0;}
