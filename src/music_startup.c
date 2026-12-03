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
struct blaster_config { int address, type, irq, dma8, dma16, midi, reserved; };
extern struct blaster_config blaster_config;
extern int music_device, fx_device, midi_port, music_volume, music_error;
extern unsigned char serial_game;
extern short player_count;
int fx_setup_blaster(struct blaster_config, int *, int *, int *);
#pragma aux fx_setup_blaster modify exact [eax ebx ecx edx]
int music_init(int, int);
#pragma aux music_init parm [eax] [edx] modify exact [eax ebx ecx edx]
void music_set_volume(int);
#pragma aux music_set_volume parm [eax] modify exact [eax]
char *music_error_string(int);
#pragma aux music_error_string parm [eax] modify exact [eax]
void __cdecl setup_error(char *, ...);
#pragma aux (__cdecl) setup_error modify exact [eax]

void music_startup(void)
{
    int status;
    if (music_device == 13 || (serial_game && player_count > 1)) return;
    blaster_config.midi = midi_port;
    if (fx_device == 0 || fx_device == 6) {
        int max_voices, max_bits, max_channels;
        fx_setup_blaster(blaster_config, &max_voices, &max_bits, &max_channels);
    }
    status = music_init(music_device, midi_port);
    if (status == 0) music_set_volume(music_volume);
    else setup_error(music_error_string(music_error));
}
