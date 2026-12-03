/*
 * Adapted from NBlood/Redneck-Rampage-RE CONFIG.C, CONFIG_SetupJoystick.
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
extern const char source_file[], controls[], clicked_button[];
extern const char digital_negative[], digital_positive[], analog_axis[], analog_scale[];
extern const char joystick_button[], port_key[], enable_rudder[];
extern unsigned char joystick_port;
void __pascal debug_line(uint32 file, uint32 line);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
uint32 __cdecl format_key(uint32 destination, uint32 format, ...);
#pragma aux format_key modify exact [eax edx]
void clear_value(void *destination, int value, int length,
                 const char *file, int line, int checked_length);
#pragma aux clear_value parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx edx]
void get_string(int handle, const char *section, char *key, char *value);
#pragma aux get_string parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void get_number(int handle, const char *section, const char *key, int *value);
#pragma aux get_number parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int action_lookup(uint32 name);
#pragma aux action_lookup parm [eax] value [eax] modify exact [eax]
void map_button(int function, int button, int clicked);
#pragma aux map_button parm [eax] [edx] [ebx] modify exact [eax ebx ecx edx]
void map_digital_axis(int axis, int function, int direction);
#pragma aux map_digital_axis parm [eax] [edx] [ebx] modify exact [eax ebx ecx edx]
extern int rudder_state;
int analog_name_to_index(uint32 name);
#pragma aux analog_name_to_index parm [eax] value [eax] modify exact [eax ecx]
void map_analog_axis(int axis, int function);
#pragma aux map_analog_axis parm [eax] [edx] modify exact [eax ebx ecx edx]
void set_axis_scale(int axis, int scale);
#pragma aux set_axis_scale parm [eax] [edx] modify exact [eax ebx ecx edx]
void setup_joystick(int handle);
#pragma aux setup_joystick parm [eax] modify exact [eax]
void setup_joystick(int handle)
{
    int i;
    char key[80], value[80];
    int function, scale;
    for (i = 0; i < 8; ++i) {
        debug_line((uint32)source_file, 454);
        format_key((uint32)key, (uint32)joystick_button, i);
        clear_value(value, 0, 80, source_file, 455, 80);
        get_string(handle, controls, key, value);
        function = action_lookup((uint32)value);
        if (function != -1)
            map_button(function, i, 0);
        debug_line((uint32)source_file, 460);
        format_key((uint32)key, (uint32)clicked_button, i);
        clear_value(value, 0, 80, source_file, 461, 80);
        get_string(handle, controls, key, value);
        function = action_lookup((uint32)value);
        if (function != -1)
            map_button(function, i, 1);
    }
    for (i = 0; i < 4; ++i) {
        debug_line((uint32)source_file, 470);
        format_key((uint32)key, (uint32)analog_axis, i);
        clear_value(value, 0, 80, source_file, 471, 80);
        get_string(handle, controls, key, value);
        function = analog_name_to_index((uint32)value);
        if (function != -1)
            map_analog_axis(i, function);
        debug_line((uint32)source_file, 478);
        format_key((uint32)key, (uint32)digital_negative, i);
        clear_value(value, 0, 80, source_file, 479, 80);
        get_string(handle, controls, key, value);
        function = action_lookup((uint32)value);
        if (function != -1)
            map_digital_axis(i, function, 0);
        debug_line((uint32)source_file, 484);
        format_key((uint32)key, (uint32)digital_positive, i);
        clear_value(value, 0, 80, source_file, 485, 80);
        get_string(handle, controls, key, value);
        function = action_lookup((uint32)value);
        if (function != -1)
            map_digital_axis(i, function, 1);
        debug_line((uint32)source_file, 490);
        format_key((uint32)key, (uint32)analog_scale, i);
        get_number(handle, controls, key, &scale);
        set_axis_scale(i, scale);
    }
    get_number(handle, controls, port_key, &function);
    joystick_port = (unsigned char)function;
    get_number(handle, controls, enable_rudder, &rudder_state);
}
