/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_aim_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int aim_notice(void)
{
    print_notice(notice_aim_notice);
    return 0;
}
