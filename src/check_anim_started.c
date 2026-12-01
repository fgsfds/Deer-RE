/*
 * Adapted from NBlood/Redneck-Rampage-RE ANIMLIB.C, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/ANIMLIB.C
 */
extern int anim_started;
extern const char anim_error_format[];
void __cdecl anim_error(const char *,...);
#pragma aux (__cdecl) anim_error modify exact [eax]
void check_anim_started(const char *funcname) { if(!anim_started) anim_error(anim_error_format,funcname); }
