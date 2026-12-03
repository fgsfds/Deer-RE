/*
 * Adapted from NBlood/Redneck-Rampage-RE SOUNDS.C, audio startup/shutdown.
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
extern int fx_device;
int fx_shutdown(void);
#pragma aux fx_shutdown modify exact [eax]
char *fx_error_string(int);
#pragma aux fx_error_string parm [eax] modify exact [eax]
void __cdecl setup_error(char *, ...);
#pragma aux (__cdecl) setup_error modify exact [eax]

void sound_shutdown(void)
{
    int status;
    if (fx_device == 13) return;
    status = fx_shutdown();
    if (status != 0) setup_error(fx_error_string(-1));
}
