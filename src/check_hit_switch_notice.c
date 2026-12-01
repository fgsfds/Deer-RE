/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_check_hit_switch_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
char check_hit_switch_notice(void)
{
    print_notice(notice_check_hit_switch_notice);
    return 0;
}
