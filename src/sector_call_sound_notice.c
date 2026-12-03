/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_sector_call_sound_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int sector_call_sound_notice(void)
{
    print_notice(notice_sector_call_sound_notice);
    return 0;
}
