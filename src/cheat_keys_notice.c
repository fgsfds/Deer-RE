/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_cheat_keys_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void cheat_keys_notice(void)
{
    print_notice(notice_cheat_keys_notice);
}
