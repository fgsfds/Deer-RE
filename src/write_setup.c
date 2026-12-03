typedef unsigned int uint32;
extern int setup_read, script_handle, controller_type;
extern short current_player;
extern const char screen[], sound[], misc[], controls[], setup_path[], source_file[];
extern const char password_key[], aim_key[], choice_format[], sensitivity_key[];
extern char password[], choice_buffer[];
struct player_state { unsigned char aim_mode; unsigned char reserved[1570]; };
extern struct player_state players[];
extern int weapon_choice[][17];
void put_number(int handle, const char *section, const char *key, int value, int flags, int base);
#pragma aux put_number parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void put_string(int handle, const char *section, const char *key, char *value);
#pragma aux put_string parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void __pascal debug_line(uint32 file, uint32 line);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
uint32 __cdecl format_key(uint32 destination, uint32 format, ...);
#pragma aux format_key modify exact [eax ebx ecx edx]
int mouse_sensitivity(void);
#pragma aux mouse_sensitivity value [eax] modify exact [eax ebx ecx edx]
void save_script(int handle, const char *path);
#pragma aux save_script parm [eax] [edx] modify exact [eax ebx ecx edx]
void free_script(int handle);
#pragma aux free_script parm [eax] modify exact [eax ebx ecx edx]
extern const char key_660[];
extern int data_bfb2f;
extern const char key_684[];
extern int data_bffcb;
extern const char key_68c[];
extern int data_bfb2b;
extern const char key_694[];
extern int data_bfb33;
extern const char key_6e0[];
extern int data_bfb53;
extern const char key_740[];
extern int data_c00a0;
extern const char key_74c[];
extern int data_c00a4;
extern const char key_758[];
extern int data_c0058;
extern const char key_770[];
extern int data_c005c;
extern const char key_77c[];
extern int data_c0060;
extern const char key_764[];
extern int data_c0054;
extern const char key_818[];
extern int data_c007c;
extern const char key_6d4[];
extern int data_bfb4f;
extern const char key_6c8[];
extern int data_bffb3;
extern const char key_6e4[];
extern int data_bfb37;
extern const char key_6f8[];
extern int data_bfb3b;
extern const char key_700[];
extern int data_bfb57;
extern const char key_838[];
extern int data_bfffb;
void write_setup(void)
{
    int i, sensitivity;
    if (setup_read == 0)
        return;
    put_number(script_handle, screen, key_660, data_bfb2f, 0, 0);
    put_string(script_handle, screen, password_key, password);
    put_number(script_handle, screen, key_684, data_bffcb, 0, 0);
    put_number(script_handle, screen, key_68c, data_bfb2b, 0, 0);
    put_number(script_handle, screen, key_694, data_bfb33, 0, 0);
    put_number(script_handle, screen, key_6e0, data_bfb53, 0, 0);
    put_number(script_handle, sound, key_740, data_c00a0, 0, 0);
    put_number(script_handle, sound, key_74c, data_c00a4, 0, 0);
    put_number(script_handle, sound, key_758, data_c0058, 0, 0);
    put_number(script_handle, sound, key_770, data_c005c, 0, 0);
    put_number(script_handle, sound, key_77c, data_c0060, 0, 0);
    put_number(script_handle, sound, key_764, data_c0054, 0, 0);
    put_number(script_handle, sound, key_818, data_c007c, 0, 0);
    put_number(script_handle, screen, key_6d4, data_bfb4f, 0, 0);
    put_number(script_handle, screen, key_6c8, data_bffb3, 0, 0);
    put_number(script_handle, misc, key_6e4, data_bfb37, 0, 0);
    put_number(script_handle, misc, key_6f8, data_bfb3b, 0, 0);
    put_number(script_handle, misc, key_700, data_bfb57, 0, 0);
    put_number(script_handle, controls, key_838, data_bfffb, 0, 0);
    put_number(script_handle, controls, aim_key, players[current_player].aim_mode, 0, 0);
    for (i = 0; i < 10; ++i) {
        debug_line((uint32)source_file, 719);
        format_key((uint32)choice_buffer, (uint32)choice_format, i);
        put_number(script_handle, misc, choice_buffer, weapon_choice[current_player][i], 0, 0);
    }
    switch (controller_type) {
    case 1:
        sensitivity = mouse_sensitivity();
        put_number(script_handle, controls, sensitivity_key, sensitivity, 0, 0);
        break;
    }
    save_script(script_handle, setup_path);
    free_script(script_handle);
}
