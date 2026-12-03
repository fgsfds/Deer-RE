/*
 * Adapted from NBlood/Redneck-Rampage-RE CONFIG.C, CONFIG_ReadSetup and CONFIG_SetDefaults.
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
typedef unsigned int uint32;
char *strchr(const char *, int);
#pragma intrinsic(strchr)
extern char setup_path[], missing_setup_message[], config_source[], comm_setup[], screen_setup[], misc_setup[], sound_setup[], controls[];
extern char map_path[], name_option[], map_option[], map_extension[], map_message[], choice_format[], text_buffer[];
extern char chat_macros[10][40], player_name[13];
extern char **argument_vector;
extern int script_handle, controller_type, setup_read, execution_count, weapon_order[10];
int file_exists(char *);
#pragma aux file_exists parm [eax] modify exact [eax]
void __cdecl setup_error(char *, ...);
int load_script(char *);
#pragma aux load_script parm [eax] modify exact [eax]
void get_string(int, char *, char *, void *);
#pragma aux get_string parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void get_number(int, char *, char *, void *);
#pragma aux get_number parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
unsigned char find_option(char *);
#pragma aux find_option parm [eax] value [al] modify exact [eax ebx ecx edx]
/* Callee removes the final stack argument; other arguments use registers. */
void copy_option(char *destination, char *source, unsigned limit, char *file, unsigned line);
#pragma aux copy_option parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void append_extension(char *destination, char *source, char *file, unsigned line, unsigned limit);
#pragma aux append_extension parm routine [eax] [edx] [ebx] [ecx] modify exact [eax edx]
void __pascal set_format_context(char *, unsigned);
#pragma aux (__pascal) set_format_context modify exact [eax ebx ecx edx]
void __pascal set_index_context(char *, unsigned);
#pragma aux (__pascal) set_index_context modify exact [eax ebx ecx edx]
int __cdecl print_message(char *, ...);
uint32 __cdecl format_key(uint32, uint32, ...);
#pragma aux format_key modify exact [eax]
void clear_mappings(void);
#pragma aux clear_mappings modify exact [eax ebx ecx edx]
void read_keys(void);
#pragma aux read_keys modify exact [eax ebx ecx edx]
void setup_mouse(int handle);
#pragma aux setup_mouse parm [eax] modify exact [eax]
void setup_joystick(int handle);
#pragma aux setup_joystick parm [eax] modify exact [eax]
void setup_gamepad(int handle);
#pragma aux setup_gamepad parm [eax] modify exact [eax]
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

extern char data_624[];
extern char data_bfa74[];
extern char data_658[];
extern char data_bfb2f[];
extern char data_660[];
extern char data_bf9f4[];
extern char data_678[];
extern char data_bffcb[];
extern char data_684[];
extern char data_bfb2b[];
extern char data_68c[];
extern char data_bfb33[];
extern char data_694[];
extern char data_c0080[];
extern char data_6a0[];
extern char data_c0064[];
extern char data_6ac[];
extern char data_c0070[];
extern char data_6bc[];
extern char data_bffb3[];
extern char data_6c8[];
extern char data_bfb4f[];
extern char data_6d4[];
extern char data_bfb53[];
extern char data_6e0[];
extern char data_6e4[];
extern char data_bfb57[];
extern char data_700[];
extern char data_c00b8[];
extern char data_71c[];
extern char data_c00b4[];
extern char data_734[];
extern char data_c00a0[];
extern char data_740[];
extern char data_c00a4[];
extern char data_74c[];
extern char data_c0058[];
extern char data_758[];
extern char data_c0054[];
extern char data_764[];
extern char data_c005c[];
extern char data_770[];
extern char data_c0060[];
extern char data_77c[];
extern char data_c00a8[];
extern char data_78c[];
extern char data_c00ac[];
extern char data_798[];
extern char data_c00b0[];
extern char data_7a4[];
extern char data_c0068[];
extern char data_7ac[];
extern char data_c0074[];
extern char data_7b4[];
extern char data_bfffb[];
extern char data_838[];
extern char data_c006c[];
extern char data_844[];
extern char data_8c36a[];
extern char data_850[];
extern char data_7c0[];
extern char data_c0084[];
extern char data_7d0[];
extern char data_c0088[];
extern char data_7dc[];
extern char data_c008c[];
extern char data_7f0[];
extern char data_c0090[];
extern char data_7fc[];
extern char data_c0094[];
extern char data_80c[];
extern char data_c009c[];
extern char data_818[];
extern char data_c007c[];
extern char data_828[];
extern char data_6f8[], data_bfb3b[];
void read_setup(void)
{
    int dummy;
    char macro_name[] = "RedneckMacro# ";
    if (!file_exists(setup_path)) setup_error(missing_setup_message, setup_path);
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
    script_handle = load_script(setup_path);
    for (dummy = 0; dummy < 10; dummy++) {
        macro_name[13] = dummy + '0';
        get_string(script_handle, comm_setup, macro_name, chat_macros[dummy]);
    }
    get_string(script_handle, comm_setup, data_624, player_name);
    dummy = find_option(name_option);
    if (dummy) copy_option(player_name, argument_vector[dummy + 1], 13, config_source, 0x22b);
    dummy = find_option(map_option);
    if (dummy) {
        copy_option(map_path, argument_vector[dummy + 1], 128, config_source, 0x230);
        if (!strchr(map_path, '.')) append_extension(map_path, map_extension, config_source, 0x232, 128);
        set_format_context(config_source, 0x233);
        print_message(map_message, map_path);
    } else map_path[0] = 0;
    get_string(script_handle, comm_setup, data_658, &data_bfa74);
    get_number(script_handle, screen_setup, data_660, &data_bfb2f);
    get_string(script_handle, screen_setup, data_678, &data_bf9f4);
    get_number(script_handle, screen_setup, data_684, &data_bffcb);
    get_number(script_handle, screen_setup, data_68c, &data_bfb2b);
    get_number(script_handle, screen_setup, data_694, &data_bfb33);
    get_number(script_handle, screen_setup, data_6a0, &data_c0080);
    get_number(script_handle, screen_setup, data_6ac, &data_c0064);
    get_number(script_handle, screen_setup, data_6bc, &data_c0070);
    get_number(script_handle, screen_setup, data_6c8, &data_bffb3);
    get_number(script_handle, screen_setup, data_6d4, &data_bfb4f);
    get_number(script_handle, screen_setup, data_6e0, &data_bfb53);
    get_number(script_handle, misc_setup, data_6e4, &execution_count);
    execution_count++;
    get_number(script_handle, misc_setup, data_6f8, &data_bfb3b);
    get_number(script_handle, misc_setup, data_700, &data_bfb57);

    if (!weapon_order[0] && !weapon_order[1]) {
        weapon_order[0]=3; weapon_order[1]=4; weapon_order[2]=5; weapon_order[3]=7;
        weapon_order[4]=8; weapon_order[5]=6; weapon_order[6]=0; weapon_order[7]=2;
        weapon_order[8]=9; weapon_order[9]=1;
        for (dummy=0; dummy<10; dummy++) {
            set_index_context(config_source, 0x25d);
            format_key((uint32)text_buffer, (uint32)choice_format, dummy);
            get_number(script_handle, misc_setup, text_buffer, &weapon_order[dummy]);
        }
    }
    get_number(script_handle, sound_setup, data_71c, &data_c00b8);
    get_number(script_handle, sound_setup, data_734, &data_c00b4);
    get_number(script_handle, sound_setup, data_740, &data_c00a0);
    get_number(script_handle, sound_setup, data_74c, &data_c00a4);
    get_number(script_handle, sound_setup, data_758, &data_c0058);
    get_number(script_handle, sound_setup, data_764, &data_c0054);
    get_number(script_handle, sound_setup, data_770, &data_c005c);
    get_number(script_handle, sound_setup, data_77c, &data_c0060);
    get_number(script_handle, sound_setup, data_78c, &data_c00a8);
    get_number(script_handle, sound_setup, data_798, &data_c00ac);
    get_number(script_handle, sound_setup, data_7a4, &data_c00b0);
    get_number(script_handle, sound_setup, data_7ac, &data_c0068);
    get_number(script_handle, sound_setup, data_7b4, &data_c0074);
    get_number(script_handle, sound_setup, data_7c0, &dummy);
    *(int *)&data_c0084 = dummy;
    get_number(script_handle, sound_setup, data_7d0, &dummy);
    *(int *)&data_c0088 = dummy;
    get_number(script_handle, sound_setup, data_7dc, &dummy);
    *(int *)&data_c008c = dummy;
    get_number(script_handle, sound_setup, data_7f0, &dummy);
    *(int *)&data_c0090 = dummy;
    get_number(script_handle, sound_setup, data_7fc, &dummy);
    *(int *)&data_c0094 = dummy;
    get_number(script_handle, sound_setup, data_80c, &dummy);
    *(int *)&data_c009c = dummy;
    get_number(script_handle, sound_setup, data_818, &dummy);
    *(int *)&data_c007c = dummy;
    get_number(script_handle, controls, data_828, &controller_type);
    get_number(script_handle, controls, data_838, &data_bfffb);
    get_number(script_handle, controls, data_844, &data_c006c);
    get_number(script_handle, controls, data_850, &data_8c36a);
    clear_mappings();
    read_keys();
    switch (controller_type) {
    case 1:
        setup_mouse(script_handle);
        break;
    default:
        setup_mouse(script_handle);
    case 2:
    case 5:
    case 6:
        setup_joystick(script_handle);
        break;
    case 4:
        setup_gamepad(script_handle);
        break;
    }
    setup_read = 1;
}
