/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_check_activator_motion_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int check_activator_motion_notice(void)
{
    print_notice(notice_check_activator_motion_notice);
    return 0;
}
