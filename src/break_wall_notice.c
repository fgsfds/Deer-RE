/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_break_wall_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void break_wall_notice(void)
{
    print_notice(notice_break_wall_notice);
}
