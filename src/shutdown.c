/*
 * Adapted from NBlood/Redneck-Rampage-RE game6.c/game7.c, startup helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game7.c
 */
void sound_shutdown(void);
#pragma aux sound_shutdown modify exact [eax]
void music_shutdown(void);
#pragma aux music_shutdown modify exact [eax]
void stop_game_timer(void);
#pragma aux stop_game_timer modify exact [eax]
void uninit_engine(void);
#pragma aux uninit_engine modify exact [eax]
void control_shutdown(void);
#pragma aux control_shutdown modify exact [eax]
void write_setup(void);
#pragma aux write_setup modify exact [eax]
void keyboard_shutdown(void);
#pragma aux keyboard_shutdown modify exact [eax]
void set_video_mode(int);
#pragma aux set_video_mode = "int 10h" parm [eax] modify exact [eax];
void shutdown(void) {
 sound_shutdown();music_shutdown();stop_game_timer();uninit_engine();
 set_video_mode(3);control_shutdown();write_setup();keyboard_shutdown();
}
