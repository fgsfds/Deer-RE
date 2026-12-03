/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_quick_kill_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void quick_kill_notice(void)
{
    print_notice(notice_quick_kill_notice);
}
