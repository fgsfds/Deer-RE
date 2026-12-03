/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_call_sound_player_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int call_sound_player_notice(void)
{
    print_notice(notice_call_sound_player_notice);
    return 0;
}
