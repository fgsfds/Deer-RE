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
extern int music_device, music_error;
extern unsigned char serial_game;
extern short player_count;
int music_shutdown_impl(void);
#pragma aux music_shutdown_impl modify exact [eax]
char *music_error_string(int);
#pragma aux music_error_string parm [eax] modify exact [eax]
void __cdecl setup_error(char *, ...);
#pragma aux (__cdecl) setup_error modify exact [eax]

void music_shutdown(void)
{
    int status;
    if (music_device == 13 || (serial_game && player_count > 1)) return;
    status = music_shutdown_impl();
    if (status != 0) setup_error(music_error_string(music_error));
}
