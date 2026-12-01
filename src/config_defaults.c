/*
 * Adapted from NBlood/Redneck-Rampage-RE CONFIG.C, CONFIG_SetDefaults.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/CONFIG.C
 */
// Packed field offsets are measured from Deer relocation targets.
struct settings {
    unsigned char state_bf9f4;
    unsigned char reserved_bf9f5[310];
    int state_bfb2b;
    int state_bfb2f;
    unsigned char reserved_bfb33[28];
    int screen_size;
    int state_bfb53;
    int state_bfb57;
    unsigned char reserved_bfb5b[1136];
    int state_bffcb;
    int state_bffcf;
    unsigned char reserved_bffd3[32];
    int state_bfff3;
};
extern struct settings settings;
extern int sound, music, voice, ambience, effects_volume, music_volume, reverse_stereo;
extern unsigned char initial_aim;
void config_defaults(void)
{
    sound = 1;
    music = 1;
    voice = 1;
    ambience = 1;
    effects_volume = 192;
    music_volume = 128;
    reverse_stereo = 0;
    initial_aim = 0;
    settings.screen_size = 8;
    settings.state_bfb2b = 1;
    settings.state_bfb2f = 1;
    settings.state_bffcb = 1;
    settings.state_bfb53 = 0;
    settings.state_bf9f4 = 0;
    settings.state_bfb57 = 0;
    settings.state_bfff3 = 1;
    settings.state_bffcf = 1;
}
