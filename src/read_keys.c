/*
 * Adapted from NBlood/Redneck-Rampage-RE CONFIG.C, CONFIG_ReadKeys.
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
extern int script_handle;
extern const char key_definitions[], source_file[];
int number_entries(int handle, const char *section);
#pragma aux number_entries parm [eax] [edx] value [eax] modify [eax ebx ecx edx]
char *script_entry(int handle, const char *section, int index);
#pragma aux script_entry parm [eax] [edx] [ebx] value [eax] modify [eax ebx edx]
int action_lookup(unsigned int name);
#pragma aux action_lookup parm [eax] value [eax] modify [eax]
void clear_buffer(void *destination, int value, int length,
                  const char *file, int line, int checked_length);
#pragma aux clear_buffer parm routine [eax] [edx] [ebx] [ecx] modify [eax ebx edx]
void get_double_string(int handle, const char *section, char *entry,
                       char *first, char *second);
#pragma aux get_double_string parm routine [eax] [edx] [ebx] [ecx] modify [eax ebx ecx edx]
unsigned char key_scan_code(char *name);
#pragma aux key_scan_code parm [eax] value [al] modify [eax]
void map_key(int action, int first, int second);
#pragma aux map_key parm [eax] [edx] [ebx] modify [eax ebx ecx edx]
void read_keys(void)
{
    int i, count, action;
    char first[80], second[80];
    unsigned char key1, key2;
    count = number_entries(script_handle, key_definitions);
    for (i = 0; i < count; ++i) {
        action = action_lookup((unsigned int)
            script_entry(script_handle, key_definitions, i));
        if (action != -1) {
            clear_buffer(first, 0, 80, source_file, 298, 80);
            clear_buffer(second, 0, 80, source_file, 299, 80);
            get_double_string(script_handle, key_definitions,
                script_entry(script_handle, key_definitions, i), first, second);
            key1 = 0;
            key2 = 0;
            if (first[0])
                key1 = key_scan_code(first);
            if (second[0])
                key2 = key_scan_code(second);
            map_key(action, key1, key2);
        }
    }
}
